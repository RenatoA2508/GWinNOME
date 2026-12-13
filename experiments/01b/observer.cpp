#include "monitor.hpp"
#include <oleacc.h>
#include <wtsapi32.h>
#include <array>

using namespace observation;
namespace {
struct Subscription { DWORD event; Kind kind; };
constexpr Subscription subscriptions[] = {
    {EVENT_OBJECT_CREATE,Kind::create}, {EVENT_OBJECT_DESTROY,Kind::destroy},
    {EVENT_OBJECT_SHOW,Kind::show}, {EVENT_OBJECT_HIDE,Kind::hide},
    {EVENT_OBJECT_LOCATIONCHANGE,Kind::location}, {EVENT_OBJECT_CLOAKED,Kind::cloak},
    {EVENT_OBJECT_UNCLOAKED,Kind::uncloak}, {EVENT_SYSTEM_FOREGROUND,Kind::foreground},
    {EVENT_SYSTEM_MINIMIZESTART,Kind::minimize}, {EVENT_SYSTEM_MINIMIZEEND,Kind::restore},
    {EVENT_SYSTEM_MOVESIZESTART,Kind::moveStart}, {EVENT_SYSTEM_MOVESIZEEND,Kind::moveEnd}
};
struct Context {
    Model model;
    HWND host{}, edit{};
    bool quit{}, refresh{}, suspended{}, posted{};
    explicit Context(unsigned capacity) : model(capacity) {}
};
thread_local Context* active{};
constexpr UINT wake = WM_APP+1;
void CALLBACK receive(HWINEVENTHOOK, DWORD event, HWND w, LONG object, LONG child,
                      DWORD, DWORD) noexcept {
    const auto now = lab::qpc();
    Span elapsed{Stage::receive};
    if (!active || active->suspended) return;
    if (event >= EVENT_OBJECT_CREATE && (!w || object != OBJID_WINDOW || child != CHILDID_SELF)) return;
    for (const auto& item : subscriptions) {
        if (item.event != event) continue;
        if (!observeControl(item.kind,key(w),key(active->edit))) {
            count(Stage::filteredControl);
            return;
        }
        active->model.queue.push(key(w),item.kind,now);
        if (!active->posted) active->posted = PostMessageW(active->host,wake,0,0) != FALSE;
        break;
    }
}

struct Hooks {
    std::array<HWINEVENTHOOK,std::size(subscriptions)> handles{};
    HWND host;
    bool wts{};
    unsigned count{};
    Hooks(const Hooks&) = delete;
    Hooks& operator=(const Hooks&) = delete;
    explicit Hooks(Context& app) : host(app.host) { active = &app; }
    bool start(unsigned failAt) {
        wts = WTSRegisterSessionNotification(host,NOTIFY_FOR_THIS_SESSION) != FALSE;
        if (!wts) return false;
        for (const auto& item : subscriptions) {
            if (failAt == count+1) return false;
            auto h = SetWinEventHook(item.event,item.event,nullptr,receive,0,0,WINEVENT_OUTOFCONTEXT);
            if (!h) return false;
            handles[count++] = h;
        }
        return true;
    }
    void stop() noexcept {
        active = nullptr;
        for (auto& h : handles) if (h && UnhookWinEvent(h)) { h = nullptr; --count; }
        if (wts && WTSUnRegisterSessionNotification(host)) wts = false;
    }
    ~Hooks() { stop(); }
};

LRESULT CALLBACK proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) noexcept {
    if (active) {
        switch (msg) {
        case wake: active->posted = false; return 0;
        case WM_CLOSE: active->quit = true; return 0;
        case WM_SIZE:
            if (active->edit) MoveWindow(active->edit,0,0,LOWORD(lp),HIWORD(lp),TRUE);
            return 0;
        case WM_SETFOCUS:
            if (active->edit) SetFocus(active->edit);
            return 0;
        case WM_WTSSESSION_CHANGE:
            active->model.sessionChange();
            if (wp == WTS_SESSION_LOCK || wp == WTS_SESSION_LOGOFF ||
                wp == WTS_CONSOLE_DISCONNECT || wp == WTS_REMOTE_DISCONNECT) active->suspended = true;
            if (wp == WTS_SESSION_UNLOCK || wp == WTS_SESSION_LOGON ||
                wp == WTS_CONSOLE_CONNECT || wp == WTS_REMOTE_CONNECT) active->suspended = false;
            return 0;
        }
    }
    return DefWindowProcW(hwnd,msg,wp,lp);
}

void pumpMessages(Context& app, int limit) noexcept {
    const auto pump = stamp();
    MSG message{};
    for (int i=0; i<limit && !app.quit && PeekMessageW(&message,nullptr,0,0,PM_REMOVE); ++i) {
        if (message.message == WM_QUIT ||
            (message.message == WM_KEYDOWN && message.wParam == VK_ESCAPE)) app.quit = true;
        else if (message.message == WM_KEYDOWN && message.wParam == VK_F5) app.refresh = true;
        else { TranslateMessage(&message); DispatchMessageW(&message); }
    }
    cost(Stage::pump).sample(pump,stamp());
}

int run() {
    if (!lab::standardUser() ||
        !SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2)) return 1;
    lab::Args args;
    unsigned capacity=1024, health{}, seconds{}, audit{}, failAt{};
    bool es = PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_SPANISH;
    bool measure{};
    Key probe{};
    DWORD expectedPid{};
    std::filesystem::path path;
    Trace trace;
    while (args.index < args.count) {
        std::wstring_view a(args.next());
        if (a == L"--capacity") capacity = args.number(65536);
        else if (a == L"--seconds") seconds = args.number(86400);
        else if (a == L"--health") health = args.number(3600);
        else if (a == L"--probe") {
            expectedPid = args.number(0xffffffffu);
            const auto value = args.next();
            wchar_t* end{};
            probe = std::wcstoull(value,&end,10);
            if (!probe || *end) return 2;
            audit = 250;
        }
        else if (a == L"--audit") audit = 250;
        else if (a == L"--profile") timer = lab::qpc;
        else if (a == L"--measure") measure = true;
        else if (a == L"--summary") trace.summary = true;
        else if (a == L"--log") path = args.next();
        else if (a == L"--es") es = true;
        else if (a == L"--en") es = false;
        else if (a == L"--fail-hook") failAt = args.number(12);
        else return 2;
    }
    if (measure && (!seconds || path.empty())) return 2;
    trace.start(path,audit!=0);
    Context app(capacity);
    auto& m = app.model;
    WNDCLASSW wc{};
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"GWinNOME.01B.Observer";
    wc.lpfnWndProc = proc;
    wc.hCursor = LoadCursorW(nullptr,IDC_ARROW);
    if (!RegisterClassW(&wc)) return 1;
    lab::Window window;
    window.handle = app.host = CreateWindowExW(0,wc.lpszClassName,
        es ? L"GWinNOME | Observador de ventanas | F5 actualizar, Esc salir" :
             L"GWinNOME | Window observer | F5 refresh, Esc exit",
        WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,900,600,nullptr,nullptr,wc.hInstance,nullptr);
    if (!app.host) return 1;
    Hooks hooks(app);
    if (!measure) {
        app.edit = CreateWindowExW(0,L"EDIT",L"",WS_CHILD|WS_VISIBLE|WS_TABSTOP|ES_MULTILINE|
            ES_READONLY|WS_VSCROLL|WS_HSCROLL|ES_AUTOHSCROLL,0,0,870,550,app.host,nullptr,wc.hInstance,nullptr);
        if (!app.edit) return 1;
        ShowWindow(app.host,SW_SHOW);
        SetFocus(app.edit);
    }
    if (!hooks.start(failAt)) {
        m.lastError = failAt ? ERROR_CANCELLED : GetLastError();
        hooks.stop();
        trace.record(m,"stop",hooks.count,hooks.wts);
        return 1;
    }

    const auto start = GetTickCount64();
    constexpr ULONGLONG never = ~ULONGLONG{};
    auto end = seconds ? start+1000ULL*seconds : never;
    Health check(health,start);
    auto verify = audit ? start+audit : never;
    auto retry = never;
    bool first = true;
    std::wstring auditText = L"-";
    bool error{};
    while (!app.quit) {
        pumpMessages(app,256);
        const auto now = GetTickCount64();
        if (app.quit || now >= end) break;
        if (app.suspended) {
            if (m.sessionPending) {
                m.registry.invalidate();
                m.registry.rows.clear();
                m.queue.events.clear();
                if (app.edit) SetWindowTextW(app.edit,es ? L"Suspendido" : L"Suspended");
            }
            retry = verify = never;
            check.suspend();
        } else {
            if (m.sessionPending) {
                if (audit) verify = now+audit;
                check.arm(now);
            }
            const auto version = m.registry.version;
            if (first || m.pending() || app.refresh || check.due(now) || now >= retry) {
                auto cause = first ? "start" : m.sessionPending ? "session" : m.pending() ? "event" :
                             app.refresh ? "manual" : check.due(now) ? "health" : "retry";
                const bool force = first || app.refresh || check.due(now) || now >= retry;
                if (check.due(now)) { count(Stage::health); check.arm(now); }
                const bool attaching = first || m.sessionPending;
                first = app.refresh = false;
                const auto previous = m.t3;
                m.reconcile([attaching] {
                    auto snapshot = inspectDesktop();
                    if (attaching) {
                        // Give queued WinEvents a chance to invalidate the initial read.
                        MSG pending{};
                        PeekMessageW(&pending,nullptr,0,0,PM_NOREMOVE);
                    }
                    return snapshot;
                },lab::qpc,LocalReader{[]() noexcept { pumpMessages(*active,8); }},force);
                if (timer && previous) cost(Stage::between).sample(previous,m.t2);
                retry = m.retryDelay() ? GetTickCount64()+m.retryDelay() : never;
                trace.record(m,cause,hooks.count,hooks.wts);
                if (app.edit && !app.suspended && (!m.incremental || m.before != 0 || m.registry.degraded))
                    render(app.edit,es,m,hooks.wts,auditText);
            }
            if (now >= verify && !app.suspended) {
                Audit a{m.registry};
                a.probe = probe;
                a.expectedPid = expectedPid;
                a.run();
                trace.audit(a);
                verify = now + audit;
                if (app.edit) {
                    auto value = a.complete ? std::to_wstring(a.missing+a.different+
                        a.extra+a.duplicateKeys+a.duplicateTokens+a.duplicateTags) + L" / ? " + std::to_wstring(a.unknown) : L"?";
                    if (value != auditText) {
                        auditText = value;
                        render(app.edit,es,m,hooks.wts,auditText);
                    }
                }
            }
            if (timer && version != m.registry.version) {
                cost(Stage::ready).sample(m.t3,stamp());
                trace.timeline(m.registry.version);
            }
            if (m.pending()) continue;
        }
        if (app.quit) break;
        auto deadline = std::min({end,check.deadline,verify,retry});
        auto tick = GetTickCount64();
        DWORD wait = deadline == never ? INFINITE :
            static_cast<DWORD>(deadline > tick ? deadline-tick : 0);
        if (MsgWaitForMultipleObjectsEx(0,nullptr,wait,QS_ALLINPUT,MWMO_INPUTAVAILABLE) == WAIT_FAILED) {
            error = true;
            break;
        }
    }
    hooks.stop();
    trace.record(m,"stop",hooks.count,hooks.wts);
    trace.finish();
    return error || hooks.count || hooks.wts ? 1 : 0;
}
}
int WINAPI wWinMain(HINSTANCE,HINSTANCE,PWSTR,int) try { return run(); }
catch (const std::invalid_argument&) { return 2; }
catch (...) { return 1; }
