#include "core/state.hpp"
#include "platform/windows/observation.hpp"
#include "ui/session_inspector/projection.hpp"

#include <shellapi.h>
#include <wtsapi32.h>
#include <string_view>

namespace {
using namespace gwin;
using ui::View;
using UiIntent = ui::Intent;

constexpr UINT_PTR reconcile_timer = 1;
Tick now() { return std::chrono::steady_clock::now(); }

struct App {
    bool safe, spanish;
    ui::Inspector view{this, route, system_message, spanish, safe};
    State state{};
    windows::EventSource events;
    windows::SessionWatch watch;
    windows::InventoryReader reader;
    bool initialized{}, stopping{}, subscribed{}, standard{}, timer{}, posted{}, reconciling{},
        locked{}, suspended{}, display_off{};

    static void route(void* owner, UiIntent intent) { static_cast<App*>(owner)->handle(intent); }
    static void system_message(void* owner, UINT msg, WPARAM w, LPARAM l) {
        static_cast<App*>(owner)->system(msg, w, l);
    }
    static void admit(void* owner, NativeKey key, Kind kind) {
        auto& app = *static_cast<App*>(owner);
        app.state.admit(key, kind, now());
        if (app.state.pending()) app.wake();
    }

    bool readable() const {
        return standard && subscribed && !locked && !suspended && !display_off && windows::readable_session();
    }
    void start() {
        initialized = true;
        standard = windows::standard_user();
        subscribed = watch.start(view.window());
        const bool live = standard && !safe && subscribed && events.start(this, admit);
        state.subscriptions(live, subscribed, watch.error() ? watch.error() : events.error(), now());
        state.provider_enabled(false, 0, now());
        if (safe || !standard) enter_safe();
        else if (readable()) state.open_session(now());
        else state.session_barrier(Session::blocked, now());
        render(true);
        wake();
    }
    void enter_safe() {
        safe = true;
        events.stop();
        state.subscriptions(false, subscribed, watch.error(), now());
        state.safe_mode(now(), readable());
        view.safe_mode();
        render(true);
        wake();
    }
    void wake() {
        if (!posted && !stopping && !timer)
            posted = PostMessageW(view.window(), WM_APP, 0, 0) != FALSE;
    }
    void render(bool purge = false) {
        const auto s = state.snapshot();
        const bool es = view.spanish();
        view.display(ui::summary(*s, es), ui::project(*s, view.view(), es), purge);
    }
    void reconcile() {
        if (reconciling || stopping || !state.pending()) return;
        reconciling = true;
        struct Guard { bool& flag; ~Guard() { flag = false; } } guard{reconciling};
        if (!readable()) { barrier(Session::blocked); return; }
        const auto start = now();
        auto scan = state.plan(start);
        if (!scan) return;
        // Let the view reflect an already-detected loss before native readback.
        if (scan->recovery) render();
        auto gathered = reader.read(*scan);
        if (!readable()) {
            barrier(Session::blocked);
            state.commit(*scan, {}, now(), {});
            return;
        }
        const auto end = now();
        state.commit(*scan, std::move(gathered), end,
                     std::chrono::duration_cast<std::chrono::microseconds>(end - start));
        render();
        if (state.pending()) wake();
    }
    void barrier(Session why) {
        state.session_barrier(why, now());
        render(true);
    }
    void revalidate() {
        if (readable()) {
            if (!state.readable()) state.open_session(now());
            else state.refresh();
            wake();
        }
    }
    void close() {
        if (stopping) return;
        stopping = true;
        KillTimer(view.window(), reconcile_timer);
        events.stop();
        watch.stop();
        state.session_barrier(Session::stopping, now());
        DestroyWindow(view.window());
    }
    void handle(UiIntent intent) {
        switch (intent) {
        case UiIntent::close: if (authorize(Intent::close) == Decision::local) close(); break;
        case UiIntent::refresh: if (authorize(Intent::refresh) == Decision::local) revalidate(); break;
        case UiIntent::safe_mode: if (authorize(Intent::safe_mode) == Decision::local) enter_safe(); break;
        case UiIntent::language:
            if (authorize(Intent::change_language) == Decision::local) { view.switch_language(); render(true); }
            break;
        case UiIntent::view: render(true); break;
        case UiIntent::export_diagnostics: break;
        }
    }
    void system(UINT msg, WPARAM w, LPARAM l) {
        if (!initialized || stopping) return;
        switch (msg) {
        case WM_APP:
            posted = false;
            if (state.pending()) {
                timer = SetTimer(view.window(), reconcile_timer, 45, nullptr) != 0;
                if (!timer) reconcile();
            }
            break;
        case WM_TIMER:
            if (w == reconcile_timer && timer) {
                KillTimer(view.window(), reconcile_timer);
                timer = false;
                reconcile();
            }
            break;
        case WM_ACTIVATEAPP:
            if (w && !safe) {
                if (!state.readable()) revalidate();
                else admit(this, 0, Kind::foreground);
            }
            break;
        case WM_SETTINGCHANGE:
            if (w != SPI_SETWORKAREA && w != SPI_SETLOGICALDPIOVERRIDE) break;
            [[fallthrough]];
        case WM_DISPLAYCHANGE:
            state.mark_topology(now());
            render();
            wake();
            break;
        case WM_WTSSESSION_CHANGE:
            switch (w) {
            case WTS_SESSION_LOCK: case WTS_SESSION_LOGOFF:
            case WTS_CONSOLE_DISCONNECT: case WTS_REMOTE_DISCONNECT: case WTS_SESSION_REMOTE_CONTROL:
                locked = true;
                barrier(Session::blocked);
                break;
            case WTS_SESSION_UNLOCK: case WTS_SESSION_LOGON:
            case WTS_CONSOLE_CONNECT: case WTS_REMOTE_CONNECT:
                locked = false;
                revalidate();
                break;
            }
            break;
        case WM_POWERBROADCAST:
            if (w == PBT_APMSUSPEND) {
                suspended = true;
                barrier(Session::suspended);
            } else if (w == PBT_APMRESUMEAUTOMATIC || w == PBT_APMRESUMESUSPEND) {
                suspended = false;
                revalidate();
            } else if (w == PBT_POWERSETTINGCHANGE) {
                if (auto on = windows::display_on(l)) {
                    display_off = !*on;
                    if (display_off) barrier(Session::suspended);
                    else revalidate();
                }
            }
            break;
        }
    }
};
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show) {
    int count{};
    const auto args = CommandLineToArgvW(GetCommandLineW(), &count);
    if (!args) return 1;
    bool safe{}, spanish = PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_SPANISH;
    for (int i = 1; i < count; ++i) {
        const std::wstring_view arg = args[i];
        if (arg == L"--safe-mode") safe = true;
        if (arg == L"--es") spanish = true;
        if (arg == L"--en") spanish = false;
    }
    LocalFree(args);
    App app{safe, spanish};
    if (!app.view.create(instance, show)) return 2;
    app.start();
    MSG message{};
    int status{};
    while ((status = GetMessageW(&message, nullptr, 0, 0)) > 0) {
        if (app.view.keyboard(message)) continue;
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return status < 0 ? 3 : static_cast<int>(message.wParam);
}
