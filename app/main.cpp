#include "interaction_diagnostics.hpp"
#include "platform/windows/activation_pilot.hpp"
#include "platform/windows/observation.hpp"
#include "platform/windows/shell_companion.hpp"
#include "platform/windows/workspaces.hpp"
#include "ui/activities_overview/overview_controller.hpp"
#include "ui/top_bar.hpp"
#include "ui/session_inspector/projection.hpp"

#include <commdlg.h>
#include <shellapi.h>
#include <windowsx.h>
#include <wtsapi32.h>
#include <string_view>

namespace {
using namespace gwin;
using ui::View;
using UiIntent = ui::Intent;
using interaction::Power;
using interaction::Reason;
using Pilot = windows::FixtureActivation;
using Origin = ui::InteractionDiagnostics::Origin;
using Action = ui::InteractionDiagnostics::Action;

constexpr UINT_PTR reconcile_timer = 1;
constexpr UINT_PTR workspace_timer = 2;
constexpr UINT_PTR shutdown_timer = 3;
constexpr UINT_PTR interaction_timer = 4;
constexpr UINT_PTR confirmation_timer = 5;
constexpr UINT_PTR appbar_intent_timer = 6;
Tick now() { return std::chrono::steady_clock::now(); }
long long ns(Tick start) {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(now() - start).count();
}

struct App {
    bool safe, spanish, fallback, open_at_start, experimental_previews, fixture_previews, preview_fault,
         overview_creation_fault, experimental_interaction, experimental_activation;
    windows::WorkspaceFault fault;
    Tick started{now()};
    ui::Inspector view{this, route, system_message, spanish, safe, fallback};
    State state{};
    ui::InteractionDiagnostics interaction_log{experimental_interaction};
    Pilot pilot{experimental_activation};
    windows::DwmPreviews previews{fixture_previews, preview_fault};
    ui::OverviewController overview{this, overview_intent, fallback, experimental_previews, fixture_previews,
                                    overview_creation_fault, experimental_interaction, experimental_activation, state, previews};
    ui::TopBar bar{this, bar_action};
    appbar::ShellCompanion shell;
    windows::EventSource events;
    windows::SessionWatch watch;
    windows::InventoryReader reader;
    windows::Workspaces workspaces;
    Tick physical_deadline{};
    std::chrono::microseconds view_start{}, first_inventory{}, presentation_time{};
    bool initialized{}, stopping{}, subscribed{}, standard{}, timer{}, posted{}, reconciling{},
        locked{}, suspended{}, display_off{}, shutdown_wait{}, exporting{};

#ifdef GWIN_ACTIVATION_TEST
#include "activation_checks.inl"
#endif

    static void route(void* owner, UiIntent intent) { static_cast<App*>(owner)->handle(intent); }
    static void system_message(void* owner, UINT msg, WPARAM w, LPARAM l) {
        static_cast<App*>(owner)->system(msg, w, l);
    }
    static void bar_action(void* owner, ui::BarAction action, HWND origin) {
        auto& app = *static_cast<App*>(owner);
        if (!app.bar_monitor(*app.state.snapshot()) || !app.readable()) { app.bar.close(); return; }
        if (action == ui::BarAction::activities) app.open_overview(origin);
        else {
            if (IsIconic(app.view.window())) ShowWindow(app.view.window(), SW_RESTORE);
            SetActiveWindow(app.view.window());
        }
    }
    static void overview_intent(void* owner, ui::OverviewIntent intent, HWND host) {
        auto& app = *static_cast<App*>(owner);
        switch (intent) {
        case ui::OverviewIntent::refresh: app.handle(UiIntent::refresh); break;
        case ui::OverviewIntent::topology: app.topology_changed(); break;
        case ui::OverviewIntent::evaluate: app.assess_activation(); break;
        case ui::OverviewIntent::activate_fixture: app.activate_fixture(host); break;
        case ui::OverviewIntent::applications:
            app.revoke_interaction(Origin::surface_close, Reason::context_changed);
            app.render_diagnostics();
            break;
        case ui::OverviewIntent::selection_changed:
            app.revoke_interaction(Origin::selection, Reason::context_changed);
            if (app.interaction_log.last) {
                app.interaction_log.last.reset();
                app.overview.assessment({});
                app.render_diagnostics();
            }
            break;
        case ui::OverviewIntent::closed:
            if (app.interaction_log.gate.pending() || app.pilot.permit_pending() || app.pilot.pending_confirmation()) {
                app.revoke_interaction(Origin::surface_close, Reason::context_changed);
                app.render_diagnostics();
            }
            break;
        }
    }
    static void admit(void* owner, NativeKey key, Kind kind) {
        auto& app = *static_cast<App*>(owner);
        app.state.admit(key, kind, now());
        if (app.bar.window()) {
            if (kind == Kind::desktop || !app.state.readable()) app.bar.close();
            else if (kind == Kind::foreground) app.bar.validate_foreground();
            else if (kind == Kind::location || kind == Kind::moveEnd || kind == Kind::state ||
                     kind == Kind::show || kind == Kind::hide || kind == Kind::reorder || kind == Kind::destroy)
                app.bar.validate_foreground(key);
        }
        if (app.shell.status() == appbar::Status::active) {
            if (kind == Kind::desktop || !app.state.readable()) app.shell.withdraw();
            else if ((kind == Kind::foreground || kind == Kind::location || kind == Kind::state) &&
                     !ui::TopBar::clear_foreground(kind == Kind::foreground ? 0 : key))
                app.shell.withdraw(appbar::Cause::fullscreen);
        }
        if (app.experimental_activation) {
            app.pilot.admitted(app.state, key, kind);
            if (kind == Kind::foreground && app.pilot.pending_confirmation()) app.confirm_activation(key);
        }
        if (const auto& pending = app.interaction_log.gate.pending()) {
            const auto reason = windows::ActivationObservation::admitted(app.state, pending->target, key, kind);
            if (reason != Reason::ready) app.revoke_interaction(Origin::native_event, reason, static_cast<unsigned>(kind));
        }
        if (!app.previews.admitted(app.state, key, kind)) app.overview.revoke();
        if (app.state.pending()) app.wake();
    }

    bool readable() const {
        return standard && subscribed && !locked && !suspended && !display_off && windows::readable_session();
    }
    const MonitorView* bar_monitor(const Snapshot& snapshot) const {
        if (safe || stopping || !watch.observes_display() || snapshot.events != Capability::available ||
            snapshot.monitor_freshness != Freshness::current || !overview::can_open(snapshot)) return nullptr;
        const auto primary = std::ranges::find(snapshot.displays, true, &MonitorView::primary);
        if (primary == snapshot.displays.end() || !primary->dpi || !*primary->dpi ||
            std::ranges::count(snapshot.displays, true, &MonitorView::primary) != 1) return nullptr;
        return &*primary;
    }
    bool bar_limited(const Snapshot& snapshot) const {
        return snapshot.session != Session::active || snapshot.freshness != Freshness::current ||
            snapshot.workspaces != Capability::available;
    }
    void show_bar() {
        if (shell.status() == appbar::Status::active) { shell.focus_bar(); return; }
        if (shell.busy()) return;
        const auto snapshot = state.snapshot();
        const auto* monitor = bar_monitor(*snapshot);
        if (!monitor || !readable()) { bar.close(); return; }
        if (bar.window()) bar.focus(view.window());
        else bar.open(view.window(), *monitor, view.spanish(), bar_limited(*snapshot));
    }
    void shell_status(bool reserve_available) {
        using appbar::Status;
        using appbar::TrayStatus;
        const auto status = shell.status();
        const auto tray = shell.tray_status();
        const bool es = view.spanish();
        const bool cancel = status == Status::active || status == Status::starting;
        const auto action = cancel ? (es ? L"&Retirar reserva" : L"&Withdraw reservation") :
                                     (es ? L"&Reservar borde superior" : L"&Reserve top edge");
        const auto tray_action = tray == TrayStatus::pending ? (es ? L"Actualizando icono…" : L"Updating tray icon…") :
            shell.tray_requested() ? (es ? L"&Quitar icono" : L"&Remove tray icon") :
                                          (es ? L"&Icono de bandeja" : L"&Tray icon");
        if (status != Status::starting) KillTimer(view.window(), appbar_intent_timer);
        std::wstring detail = appbar::label(status, es);
        if (tray == TrayStatus::unavailable)
            detail += es ? L" · Icono no disponible" : L" · Tray icon unavailable";
        view.shell_controls(!stopping && (cancel || (reserve_available && !shell.busy())),
            !stopping && !safe && standard && tray != TrayStatus::pending, action, tray_action, detail.c_str());
    }
    void open_inspector() {
        if (IsIconic(view.window())) ShowWindow(view.window(), SW_RESTORE);
        SetForegroundWindow(view.window());
    }
    void tray_action(UINT event, LPARAM position) {
        if (shell.tray_status() != appbar::TrayStatus::on || !readable()) return;
        if (event != WM_CONTEXTMENU) { open_inspector(); return; }
        const auto menu = CreatePopupMenu();
        if (!menu) return;
        const bool es = view.spanish();
        AppendMenuW(menu, MF_STRING | MF_GRAYED, 0, appbar::label(shell.status(), es));
        AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(menu, MF_STRING, 1, es ? L"Abrir Inspector" : L"Open Inspector");
        AppendMenuW(menu, MF_STRING | (shell.busy() ? 0 : MF_GRAYED), 2,
                    es ? L"Retirar reserva" : L"Withdraw reservation");
        AppendMenuW(menu, MF_STRING, 3, es ? L"Quitar icono" : L"Remove icon");
        POINT at{GET_X_LPARAM(position), GET_Y_LPARAM(position)};
        if (at.x == -1 && at.y == -1) GetCursorPos(&at);
        SetForegroundWindow(view.window());
        const auto selected = TrackPopupMenuEx(menu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON,
                                               at.x, at.y, view.window(), nullptr);
        DestroyMenu(menu);
        PostMessageW(view.window(), WM_NULL, 0, 0);
        if (selected == 1) open_inspector();
        else if (selected == 2) shell.withdraw();
        else if (selected == 3) shell.remove_tray();
        if (selected != 1) shell.return_tray_focus();
    }
    interaction::Context interaction_context(const Snapshot& snapshot) const {
        return interaction::context(snapshot, overview.opening(), interaction_log.power,
                                    standard && subscribed && !locked && !suspended && !display_off);
    }
    void revoke_interaction(Origin origin, Reason why, unsigned detail = 0) {
        if (experimental_activation) {
            pilot.revoke(why);
            KillTimer(view.window(), confirmation_timer);
        }
        if (!experimental_interaction) return;
        const auto before = interaction_sample();
        const auto start = now();
        interaction_log.revoke(why);
        interaction_log.revoked_at = now();
        interaction_log.logical_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
            interaction_log.revoked_at - start).count();
        KillTimer(view.window(), interaction_timer);
        interaction_log.record({origin, before.pending ? Action::revoked : Action::invalidated,
                                why, start, before, interaction_sample(), detail});
    }
    static Pilot::GestureContext pilot_context(void* owner, const Snapshot& snapshot) {
        const auto& app = *static_cast<const App*>(owner);
        auto context = app.interaction_context(snapshot);
        context.session_readable &= !app.safe && !app.stopping;
        const auto& dwm = app.previews.metrics();
        bool placeholders = app.overview.placeholders() && !dwm.active && !dwm.uncertain;
#ifdef GWIN_ACTIVATION_TEST
        if (app.check_case == L"scope") placeholders = false;
#endif
        return {context, app.overview.selection(), placeholders};
    }
    const wchar_t* pilot_status() const {
        const bool es = view.spanish();
        switch (pilot.sample().result) {
        case Pilot::Result::idle: return L"";
        case Pilot::Result::omitted: return es ? L"Solicitud omitida" : L"Request omitted";
        case Pilot::Result::denied: return es ? L"Solicitud denegada por Windows" : L"Request denied by Windows";
        case Pilot::Result::awaiting: return es ? L"Solicitud aceptada por la API" : L"Request accepted by API";
        case Pilot::Result::confirmed: return es ? L"Activación confirmada" : L"Activation confirmed";
        case Pilot::Result::indeterminate: return es ? L"Resultado indeterminado" : L"Indeterminate result";
        case Pilot::Result::revoked: return es ? L"Contexto revocado" : L"Context revoked";
        }
        return L"";
    }
    void activate_fixture(HWND host) {
        if (!experimental_activation || stopping || !overview.visible() || pilot.pending_confirmation()) return;
        if (interaction_log.gate.pending()) revoke_interaction(Origin::replacement, Reason::context_changed);
        interaction_log.last.reset();
        interaction_log.evaluated_opening = 0;
        pilot.request(state, host, this, pilot_context);
        if (pilot.pending_confirmation() && !SetTimer(view.window(), confirmation_timer, 40, nullptr))
            confirm_activation();
        else finish_activation();
    }
    void confirm_activation(std::optional<NativeKey> event = {}) {
        pilot.confirm(state, this, pilot_context, event);
        if (!pilot.pending_confirmation()) {
            KillTimer(view.window(), confirmation_timer);
            finish_activation();
        }
    }
    void finish_activation() {
        if (pilot.sample().result == Pilot::Result::confirmed) {
            overview.revoke(); // Retire own surfaces without requesting focus.
        } else if (pilot.sample().result != Pilot::Result::idle) {
            auto text = std::wstring(pilot_status());
            if (pilot.sample().reason != Reason::ready)
                text += L" · " + std::wstring(ui::interaction_reason(pilot.sample().reason, view.spanish()));
            overview.assessment(text);
        }
        render_diagnostics();
    }
    std::wstring pilot_report() const {
        const auto& p = pilot.sample();
        return L"\r\n05.5-B · " + std::wstring(pilot_status()) +
            L" · " + ui::interaction_reason(p.reason, view.spanish()) +
            L"\r\ngestures=" + std::to_wstring(p.gestures) + L" issued=" + std::to_wstring(p.issued) +
            L" consumed=" + std::to_wstring(p.consumed) + L" requests=" + std::to_wstring(p.requests) +
            L" accepted=" + std::to_wstring(p.accepted) + L" confirmed=" + std::to_wstring(p.confirmed) +
            L" revoked=" + std::to_wstring(p.revoked) + L" permit_pending=" + std::to_wstring(pilot.permit_pending()) +
            L"\r\nfixture=" + std::to_wstring(p.fixture) + L" revalidation_ns=" + std::to_wstring(p.revalidation_ns) +
            L" issue_ns=" + std::to_wstring(p.issue_ns) + L" consume_ns=" + std::to_wstring(p.consume_ns) +
            L" request_ns=" + std::to_wstring(p.request_ns) + L" confirmation_ns=" + std::to_wstring(p.confirmation_ns) +
            L" close_us=" + std::to_wstring(overview.metrics().close.count()) + L"\r\n";
    }
    void render_diagnostics() {
        if (!stopping && view.view() == View::diagnostics)
            view.display(ui::summary(*state.snapshot(), view.spanish()), diagnostics(), false);
    }
    void validate_interaction(const Snapshot& snapshot, Tick time, Origin origin = Origin::snapshot) {
        if (const auto& pending = interaction_log.gate.pending()) {
            const auto reason = interaction_log.gate.validity(*pending, snapshot, interaction_context(snapshot),
                                                              overview.selection(), time);
            if (reason != Reason::ready) revoke_interaction(origin, reason);
        }
    }
    void assess_activation() {
        if (!experimental_interaction || stopping || !overview.visible()) return;
        if (interaction_log.gate.pending()) revoke_interaction(Origin::replacement, Reason::context_changed);
        const auto snapshot = state.snapshot();
        const auto selected = overview.selection();
        auto ctx = interaction_context(*snapshot);
        const auto started_session = now();
        if (selected && ctx.session_readable && ctx.power == Power::on)
            ctx.session_readable = windows::readable_session();
        interaction_log.native_ns = selected && ctx.power == Power::on ? ns(started_session) : 0;
        ++interaction_log.evaluations;
        const auto before_record = interaction_sample();
        const auto started_build = now();
        Reason admission{};
        const auto intent = interaction_log.gate.record(*snapshot, ctx, selected, started_build, &admission);
        interaction_log.build_ns = ns(started_build);
        interaction_log.record({Origin::evaluation, intent ? Action::created : Action::rejected,
                                admission, started_build, before_record, interaction_sample()});
        const auto started_eval = now();
        auto candidate = interaction::candidate(*snapshot, ctx, selected, Reason::ready);
        interaction_log.desktop = interaction::desktop(*snapshot, selected);
        auto validity = intent ? Reason::ready : candidate;
        interaction_log.eval_ns = ns(started_eval);
        // Desktop availability remains a separate diagnostic. The native probe is
        // read-only and may run even with an unavailable workspace provider.
        if (candidate == Reason::ready || candidate == Reason::desktop_unknown || candidate == Reason::other_desktop) {
            const auto started_native = now();
            const auto row = std::ranges::find(snapshot->windows, *selected, &WindowView::token);
            const auto result = windows::ActivationObservation::read(state, *selected, *row->monitor);
            if (result != Reason::ready) candidate = result;
            if (result == Reason::replaced || result == Reason::stale_identity || result == Reason::inventory ||
                result == Reason::session || result == Reason::topology || result == Reason::desktop_unknown) {
                revoke_interaction(Origin::native_readback, result);
                validity = result;
            }
            interaction_log.native_ns += ns(started_native);
        }
        if (interaction_log.gate.pending() && !SetTimer(view.window(), interaction_timer, 60000, nullptr)) {
            revoke_interaction(Origin::timer_setup, Reason::context_changed);
            validity = Reason::context_changed;
        }
        interaction_log.evaluated_opening = ctx.stamp.opening;
        interaction_log.last = interaction::Evaluation{candidate, validity, interaction::production_authority(),
                                                       interaction::Execution::none};
        const auto evaluated = interaction_sample();
        interaction_log.record({Origin::evaluation, Action::evaluated, candidate, now(), evaluated, evaluated});
        overview.assessment(interaction_log.assessment(view.spanish()));
        render_diagnostics();
    }
    ui::InteractionDiagnostics::Sample interaction_sample() const {
        const auto s = state.snapshot();
        const auto& dwm = previews.metrics();
        return {interaction_log.gate.generation(), s->epoch, s->identity_generation, overview.opening(),
                s->topology, s->inventory, s->provider_generation, interaction_log.gate.pending().has_value(),
                overview.visible() ? overview.hosts().size() : 0, dwm.active, dwm.uncertain,
                interaction_log.gate.pending() ? interaction_log.gate.pending()->serial : 0, s->request};
    }
    void session_message(WPARAM signal) {
        switch (signal) {
        case WTS_SESSION_LOCK: case WTS_SESSION_LOGOFF:
        case WTS_CONSOLE_DISCONNECT: case WTS_REMOTE_DISCONNECT: case WTS_SESSION_REMOTE_CONTROL:
            locked = true;
            barrier(Session::blocked, Origin::session_barrier, static_cast<unsigned>(signal));
            break;
        case WTS_SESSION_UNLOCK: case WTS_SESSION_LOGON:
        case WTS_CONSOLE_CONNECT: case WTS_REMOTE_CONNECT:
            locked = false;
            revalidate();
            break;
        }
    }
    void power_message(WPARAM signal, std::optional<DWORD> display) {
        if (signal == PBT_APMSUSPEND) {
            suspended = true;
            interaction_log.power = Power::blocked;
            barrier(Session::suspended, Origin::power_barrier, static_cast<unsigned>(signal));
        } else if (signal == PBT_APMRESUMEAUTOMATIC || signal == PBT_APMRESUMESUSPEND) {
            revoke_interaction(Origin::power_resume, Reason::power, static_cast<unsigned>(signal));
            open_at_start = false;
            bar.close();
            overview.revoke();
            // An On delivered after suspend may precede the resume notification.
            // Resume alone is not evidence that the display is on.
            if (!display_off && (!suspended || interaction_log.power != Power::on))
                interaction_log.power = Power::unknown;
            suspended = false;
            revalidate();
        } else if (display) {
            display_off = *display != 1;
            interaction_log.power = *display == 1 ? Power::on :
                (*display <= 2 ? Power::blocked : Power::unknown);
            if (display_off) barrier(Session::suspended, Origin::power_barrier, static_cast<unsigned>(signal));
            else revalidate();
        }
    }
    void transition(UINT message, WPARAM signal, LPARAM data) {
        const auto received = now();
        const auto display = message == WM_POWERBROADCAST && signal == PBT_POWERSETTINGCHANGE ?
            windows::session_display_status(data) : std::nullopt;
        ui::InteractionDiagnostics::Transition trace;
        long long sample_ns{};
        const auto revoked_before = interaction_log.revoked;
        const auto gate_before = interaction_log.gate.generation();
        const auto causal_before = interaction_log.causal_written;
        if (experimental_interaction) {
            const auto start = now();
            trace.message = message;
            trace.signal = signal;
            trace.display = display;
            trace.received = received;
            GetSystemTimePreciseAsFileTime(&trace.utc);
            trace.before = interaction_sample();
            sample_ns = ns(start);
        }
        if (message == WM_WTSSESSION_CHANGE) session_message(signal);
        else power_message(signal, display);
        if (experimental_interaction) {
            const auto start = now();
            trace.after = interaction_sample();
            if (const auto last = interaction_log.causal_written; last != causal_before) {
                trace.causal_first = causal_before + 1;
                trace.causal_last = last;
            }
            trace.evaluations = interaction_log.evaluations;
            trace.revoked = interaction_log.revoked - revoked_before;
            trace.power = interaction_log.power;
            if (gate_before != interaction_log.gate.generation()) {
                trace.logical_ns = interaction_log.logical_ns;
                trace.receipt_to_revoke_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
                    interaction_log.revoked_at - received).count();
            }
            trace.transition_ns = ns(received);
            trace.trace_ns = sample_ns + ns(start);
            auto& ring = *interaction_log.trace;
            ring[interaction_log.written++ % ring.size()] = trace;
            render_diagnostics();
        }
    }
    void start() {
        initialized = true;
        standard = windows::standard_user();
        subscribed = watch.start(view.window());
        const bool live = standard && !safe && subscribed && events.start(this, admit);
        state.subscriptions(live, subscribed, events.error(), watch.error(), now());
        const bool provider_started = !safe && standard && subscribed && workspaces.start(fault);
        state.provider_enabled(provider_started, provider_started ? S_OK : E_NOTIMPL, now());
        if (safe || !standard) enter_safe();
        else if (readable()) state.open_session(now());
        else barrier(Session::blocked);
        if (!safe && !experimental_previews && readable()) pilot.start();
        render(true);
        wake();
    }
    void enter_safe() {
        revoke_interaction(Origin::safe_mode, Reason::session);
        overview.revoke();
        bar.close();
        shell.withdraw();
        shell.remove_tray();
        if (!readable()) open_at_start = false;
        safe = true;
        if (experimental_activation) pilot.stop();
        events.stop();
        workspaces.stop();
        state.subscriptions(false, subscribed, 0, watch.error(), now());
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
        const auto start = now();
        const auto s = state.snapshot();
        const bool es = view.spanish();
        overview.update(*s, es);
        const auto* primary = bar_monitor(*s);
        if (bar.window()) {
            if (!primary || !readable()) bar.close();
            else bar.update(*primary, es, bar_limited(*s));
        }
        view.top_bar_available(primary != nullptr);
        shell.language(es);
        shell_status(primary != nullptr && !locked && !suspended && !display_off);
        if (experimental_interaction) {
            validate_interaction(*s, start);
            if (interaction_log.evaluated_opening == overview.opening())
                overview.assessment(interaction_log.assessment(es));
        }
        view.activities_available(!stopping && overview::can_open(*s));
        auto title = ui::summary(*s, es);
        auto body = view.view() == View::diagnostics ? diagnostics() : ui::project(*s, view.view(), es);
        if (shutdown_wait) {
            title = shell.thread() ? (es ? L"Salida pendiente de la integración con Explorer" :
                L"Exit is waiting for Explorer integration") :
                (es ? L"Salida pendiente del proveedor STA" : L"Exit is waiting for the STA provider");
            body = std::wstring(es ? L"PID de GWinNOME " : L"GWinNOME PID ") +
                std::to_wstring(GetCurrentProcessId()) +
                (es ? L". Si sigue bloqueado, verifica gwinnome.exe y este PID en Administrador de tareas."
                    : L". If it stays blocked, verify gwinnome.exe and this PID in Task Manager.");
            if (shell.thread()) body += es ? L" Abre gwinnome.exe --recover desde Administrador de tareas." :
                                           L" Run gwinnome.exe --recover from Task Manager.";
        }
        view.display(std::move(title), std::move(body), purge);
        presentation_time = std::chrono::duration_cast<std::chrono::microseconds>(now() - start);
    }
    void reconcile() {
        if (reconciling || stopping || !state.pending()) return;
        reconciling = true;
        struct Guard { bool& flag; ~Guard() { flag = false; } } guard{reconciling};
        if (!readable()) { barrier(Session::blocked); return; }
        const auto start = now();
        auto scan = state.plan(start);
        if (!scan) return;
        if (!scan->preserve_workspace) workspaces.invalidate();
        // Let the view reflect an already-detected loss before native readback.
        if (scan->recovery) render();
        auto gathered = reader.read(*scan);
        if (!readable()) {
            barrier(Session::blocked);
            state.commit(*scan, {}, now(), {});
            return;
        }
        const auto end = now();
        const auto request = state.snapshot()->request;
        if (state.commit(*scan, std::move(gathered), end,
                         std::chrono::duration_cast<std::chrono::microseconds>(end - start)) &&
            first_inventory.count() == 0)
            first_inventory = std::chrono::duration_cast<std::chrono::microseconds>(now() - started);
        if (scan->preserve_workspace && request && !state.snapshot()->request) workspaces.invalidate();
        schedule_workspace();
        if (open_at_start && overview::can_open(*state.snapshot())) {
            open_at_start = false;
            open_overview();
        }
        render();
        if (state.pending()) wake();
    }
    void barrier(Session why, Origin origin = Origin::session_barrier, unsigned detail = 0) {
        revoke_interaction(origin, why == Session::suspended ? Reason::power : Reason::session, detail);
        open_at_start = false;
        bar.close();
        shell.withdraw();
        overview.revoke();
        workspaces.invalidate();
        state.session_barrier(why, now());
        render(true);
    }
    void topology_changed(bool invalidate_reservation = true) {
        revoke_interaction(Origin::topology, Reason::topology);
        open_at_start = false;
        bar.close();
        if (invalidate_reservation) shell.withdraw(appbar::Cause::display);
        overview.revoke();
        state.mark_topology(now());
        render();
        wake();
    }
    void open_overview(HWND origin = nullptr) {
        if (readable() && state.readable()) {
            const bool already_visible = overview.visible();
            if (overview.open(view.window(), *state.snapshot(), view.spanish(), origin) && !already_visible)
                overview.assessment({});
        }
    }
    void revalidate(bool manual = false) {
        if (manual && GetForegroundWindow() == view.window() && windows::readable_session())
            locked = suspended = display_off = false;
        if (readable()) {
            if (!state.readable()) state.open_session(now());
            else state.refresh();
            wake();
        }
    }
    void close() {
        if (stopping) return;
        stopping = true;
        bar.close();
        shell.stop();
        KillTimer(view.window(), appbar_intent_timer);
        revoke_interaction(Origin::shutdown, Reason::session);
        open_at_start = false;
        overview.revoke();
        if (experimental_activation) pilot.stop();
        KillTimer(view.window(), reconcile_timer);
        KillTimer(view.window(), workspace_timer);
        events.stop();
        watch.stop();
        workspaces.stop();
        overview.applications().source().stop();
        state.session_barrier(Session::stopping, now());
        if (!workers_live()) DestroyWindow(view.window());
        else {
            render(true);
            if (!SetTimer(view.window(), shutdown_timer, 800, nullptr)) {
                shutdown_wait = true;
                render(true);
            }
        }
    }
    bool workers_live() {
        return shell.thread() || workspaces.thread_handle() || overview.applications().source().thread_handle();
    }
    void finish_worker_shutdown() {
        if (!workers_live()) {
            KillTimer(view.window(), shutdown_timer);
            DestroyWindow(view.window());
        }
    }
    void schedule_workspace() {
        if (!workspaces.thread_handle() || workspaces.busy() || stopping) return;
        const auto priority = pilot.workspace_priority(state);
        auto job = state.workspace_job(now(), experimental_activation ? std::span<const Token>(priority) : std::span<const Token>{});
        if (!job) return;
        physical_deadline = job->deadline;
        if (!workspaces.submit(std::move(*job)) || !SetTimer(view.window(), workspace_timer, 2000, nullptr))
            timeout_workspace();
    }
    void timeout_workspace() {
        KillTimer(view.window(), workspace_timer);
        workspaces.stop();
        if (!state.expire_workspace(now())) state.quarantine_workspace(now());
        render();
    }
    void completion() {
        auto result = workspaces.take();
        if (!result || stopping) return;
        KillTimer(view.window(), workspace_timer);
        if (now() >= physical_deadline) timeout_workspace();
        if (state.readable() && !readable()) barrier(Session::blocked);
        state.workspace_result(std::move(*result), now());
        schedule_workspace();
        render();
    }
    void worker_exit() {
        workspaces.reap();
        KillTimer(view.window(), workspace_timer);
        if (stopping) {
            finish_worker_shutdown();
        } else {
            const auto status = state.snapshot();
            if (!status->safe && status->provider != Provider::quarantined)
                state.provider_enabled(false, E_UNEXPECTED, now());
            render();
        }
    }
    std::wstring diagnostics() const {
        const bool es = view.spanish();
        std::wstring header = L"GWinNOME " GWIN_BUILD_REVISION L" · " GWIN_BUILD_CONFIG
            L" · MSVC " GWIN_COMPILER_VERSION L" · SDK " GWIN_SDK_VERSION L"\r\nPID ";
        header += std::to_wstring(GetCurrentProcessId());
        header += view.accelerated() ? L"\r\nRenderer  D2D/DirectWrite\r\n" : L"\r\nRenderer  Win32\r\n";
        header += L"top_bar_visible=" + std::to_wstring(bar.window() != nullptr) + L" clock_updates=" +
            std::to_wstring(bar.clock_updates()) + L"\r\n";
        if (overview.visible())
            header += (es ? L"Caché de iconos de aplicaciones (bytes)  " : L"Application icon cache (bytes)  ") +
                std::to_wstring(overview.applications().icon_cache_bytes()) + L"\r\n";
        if (overview.visible()) {
            const auto active = overview.active_group();
            header += (es ? L"Grupos observados  " : L"Observed groups  ") +
                std::to_wstring(overview.hosts().empty() ? 0 : overview.hosts().front()->group_count()) +
                (es ? L" · Activo  " : L" · Active  ") +
                (active ? std::to_wstring(*active) : std::wstring(L"-")) + L"\r\n";
        }
        header += (es ? L"Inicio hasta interfaz (µs)  " : L"Start to UI (µs)  ") +
            std::to_wstring(view_start.count()) + L"\r\n";
        header += (es ? L"Inicio hasta inventario (µs)  " : L"Start to inventory (µs)  ") +
            std::to_wstring(first_inventory.count()) + L"\r\n";
        header += (es ? L"Última proyección de interfaz (µs)  " : L"Last UI projection (µs)  ") +
            std::to_wstring(presentation_time.count()) + L"\r\n";
        const auto& m = overview.metrics();
        if (m.rolled_back) header += es ? L"Actividades · apertura revertida\r\n" :
                                        L"Activities · opening rolled back\r\n";
        ui::OverviewHostMetrics summary;
        for (const auto& host : overview.hosts()) {
            const auto& h = host->metrics();
            summary.create += h.create;
            summary.layout += h.layout;
            summary.visible += h.visible;
            if (h.painted && (!summary.painted || h.first_paint < summary.first_paint)) summary.first_paint = h.first_paint;
            if (h.drew && (!summary.drew || h.first_draw < summary.first_draw)) summary.first_draw = h.first_draw;
            summary.painted |= h.painted;
            summary.drew |= h.drew;
            summary.accelerated |= h.accelerated;
        }
        if (m.ready.count()) {
            header += es ? L"Actividades · tiempos internos (µs)\r\n" : L"Activities · internal times (µs)\r\n";
            header += (es ? L"  ventana  " : L"  host  ") + std::to_wstring(summary.create.count()) +
                (es ? L"  proyección  " : L"  projection  ") + std::to_wstring(m.project.count()) +
                (es ? L"  distribución  " : L"  layout  ") + std::to_wstring(summary.layout.count()) +
                (es ? L"  navegable  " : L"  ready  ") + std::to_wstring(m.ready.count()) +
                (es ? L"  tarjetas visibles  " : L"  visible cards  ") + std::to_wstring(summary.visible) + L"\r\n";
            if (summary.painted) header += (es ? L"  primer dibujo de ventana  " : L"  first host paint  ") +
                std::to_wstring(summary.first_paint.count()) + L"\r\n";
            if (summary.drew) header += (es ? L"  primer dibujo de tarjeta  " : L"  first card draw  ") +
                std::to_wstring(summary.first_draw.count()) + (es ? L"  Renderizador de actividades  " :
                    L"  Activities renderer  ") + (summary.accelerated ? L"D2D/DirectWrite\r\n" : L"Win32\r\n");
            header += (es ? L"  cierre_us " : L"  close_us ") + std::to_wstring(m.close.count()) +
                (es ? L"  transferencias " : L"  transfers ") + std::to_wstring(m.transfers) +
                (es ? L"  transferencia_us " : L"  transfer_us ") + std::to_wstring(m.transfer.count()) + L"\r\n";
            size_t surface{};
            for (const auto& host : overview.hosts()) {
                header += (es ? L"  superficie " : L"  surface ") + std::to_wstring(++surface) +
                    L" create_us " + std::to_wstring(host->metrics().create.count()) +
                    L" layout_us " + std::to_wstring(host->metrics().layout.count()) + L"\r\n";
            }
        }
        if (experimental_previews) {
            const auto& p = previews.metrics();
            header += es ? L"\r\nMiniaturas DWM experimentales\r\n" : L"\r\nExperimental DWM previews\r\n";
            header += L"DWM active " + std::to_wstring(p.active) + L" uncertain " + std::to_wstring(p.uncertain) +
                L" peak " + std::to_wstring(p.peak) + L" registered " + std::to_wstring(p.registrations) +
                L" updated " + std::to_wstring(p.updates) + L" removed " + std::to_wstring(p.removals) +
                L" invalidated " + std::to_wstring(p.invalidated) + L" errors " + std::to_wstring(p.errors) +
                L" retries " + std::to_wstring(p.retries) + L"\r\n";
            header += L"DWM register_us " + std::to_wstring(p.registration_time.count()) +
                L" update_us " + std::to_wstring(p.update_time.count()) +
                L" remove_us " + std::to_wstring(p.removal_time.count()) +
                L" first_link_us " + std::to_wstring(p.first_link.count()) + L"\r\n";
        }
        if (experimental_interaction) header += interaction_log.report(es);
        if (experimental_activation) header += pilot_report();
        return header + overview.applications().launch_diagnostics(es) + overview.applications().organization_diagnostics() +
            overview.applications().search_diagnostics() +
            ui::project(*state.snapshot(), View::diagnostics, es);
    }
    void save_diagnostics() {
        if (exporting) return;
        exporting = true;
        struct Guard { bool& active; ~Guard() { active = false; } } guard{exporting};
        wchar_t path[MAX_PATH] = L"gwinnome-diagnostics.txt";
        OPENFILENAMEW options{};
        options.lStructSize = sizeof(options);
        options.hwndOwner = view.window();
        options.lpstrFile = path;
        options.nMaxFile = MAX_PATH;
        options.lpstrFilter = L"Text (*.txt)\0*.txt\0\0";
        options.lpstrDefExt = L"txt";
        options.Flags = OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR | OFN_DONTADDTORECENT;
        const bool es = view.spanish();
        options.lpstrTitle = es ? L"Exportar diagnóstico local" : L"Export local diagnostics";
        if (!GetSaveFileNameW(&options) || stopping) return;
        const wchar_t root[]{path[0], L':', L'\\', 0};
        const auto drive = path[1] == L':' && path[2] == L'\\' ? GetDriveTypeW(root) : DRIVE_UNKNOWN;
        const auto raw = drive == DRIVE_FIXED || drive == DRIVE_REMOVABLE ?
            CreateFileW(path, GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr)
            : INVALID_HANDLE_VALUE;
        if (const windows::Handle file(raw == INVALID_HANDLE_VALUE ? nullptr : raw); file) {
            const auto report = L"\ufeff" + diagnostics();
            const auto bytes = static_cast<DWORD>(report.size() * sizeof(wchar_t));
            DWORD written{};
            if (WriteFile(file.get(), report.data(), bytes, &written, nullptr) && bytes == written) return;
        }
        MessageBoxW(view.window(), es ? L"No se pudo guardar. Elige un archivo nuevo y accesible."
                                     : L"Could not save. Choose a new, writable file.",
                    options.lpstrTitle, MB_OK | MB_ICONWARNING);
    }
    void handle(UiIntent intent) {
        if (stopping) return;
        switch (intent) {
        case UiIntent::close: if (authorize(Intent::close) == Decision::local) close(); break;
        case UiIntent::refresh: if (authorize(Intent::refresh) == Decision::local) revalidate(true); break;
        case UiIntent::safe_mode: if (authorize(Intent::safe_mode) == Decision::local) enter_safe(); break;
        case UiIntent::language:
            if (authorize(Intent::change_language) == Decision::local) { view.switch_language(); render(true); }
            break;
        case UiIntent::view: render(true); break;
        case UiIntent::activities: open_overview(); break;
        case UiIntent::top_bar: show_bar(); break;
        case UiIntent::reserve_bar:
            if (shell.busy()) shell.withdraw();
            else if (bar_monitor(*state.snapshot()) && readable()) {
                bar.close();
                shell.reserve(view.window(), view.spanish());
                if (shell.status() == appbar::Status::starting &&
                    !SetTimer(view.window(), appbar_intent_timer, static_cast<UINT>(appbar::negotiation_window), nullptr))
                    shell.withdraw();
            }
            render();
            break;
        case UiIntent::tray:
            if (!safe && readable()) shell.tray(view.window(), view.spanish());
            render();
            break;
        case UiIntent::export_diagnostics:
            if (authorize(Intent::export_diagnostics) == Decision::local) save_diagnostics();
            break;
        }
    }
    void system(UINT msg, WPARAM w, LPARAM l) {
        if (!initialized) return;
        if (stopping) {
            if (msg == WM_TIMER && w == shutdown_timer) {
                KillTimer(view.window(), shutdown_timer);
                shutdown_wait = true;
                render(true);
            }
            return;
        }
        switch (msg) {
        case appbar::ShellCompanion::changed:
            render();
            break;
        case appbar::ShellCompanion::bar_activities: case appbar::ShellCompanion::bar_inspector: {
            const auto origin = reinterpret_cast<HWND>(l);
            if (shell.admits(origin, w) && readable()) {
                if (msg == appbar::ShellCompanion::bar_activities) {
                    if (state.pending()) reconcile();
                    open_overview(origin);
                } else open_inspector();
            }
            break;
        }
        case appbar::ShellCompanion::tray_action:
            tray_action(static_cast<UINT>(w), l);
            break;
        case WM_APP:
            posted = false;
            if (state.pending()) {
                timer = SetTimer(view.window(), reconcile_timer, 45, nullptr) != 0;
                if (!timer) reconcile();
            }
            break;
        case WM_TIMER:
            if (w == appbar_intent_timer) {
                KillTimer(view.window(), appbar_intent_timer);
                if (shell.status() == appbar::Status::starting) shell.withdraw(appbar::Cause::negotiation);
                break;
            }
            if (w == ui::ApplicationGrid::deadline_timer) { overview.applications().catalog_timer(); break; }
            if (w == ui::ApplicationGrid::launch_timer) { overview.applications().launch_tick(); break; }
#ifdef GWIN_ACTIVATION_TEST
            if (w == check_timer && !check_case.empty()) {
                run_activation_check();
                break;
            }
#endif
            if (w == confirmation_timer && experimental_activation) {
                KillTimer(view.window(), confirmation_timer);
                confirm_activation();
            } else if (w == interaction_timer && experimental_interaction) {
                KillTimer(view.window(), interaction_timer);
                validate_interaction(*state.snapshot(), now(), Origin::expiry_timer);
                // Preserve the existing fail-closed fallback, but distinguish it from observed expiry.
                if (interaction_log.gate.pending()) revoke_interaction(Origin::early_timer, Reason::expired);
                overview.assessment(interaction_log.assessment(view.spanish()));
                render_diagnostics();
            } else if (w == workspace_timer && workspaces.busy() && now() >= physical_deadline) timeout_workspace();
            else if (w == reconcile_timer && timer) {
                KillTimer(view.window(), reconcile_timer);
                timer = false;
                reconcile();
            }
            break;
        case WM_ACTIVATEAPP:
            if (w && !safe) {
                if (!state.readable()) revalidate();
                else admit(this, 0, Kind::app_activation);
            }
            break;
        case WM_SETTINGCHANGE:
            if (w == SPI_SETWORKAREA) topology_changed(false);
            else if (w == SPI_SETLOGICALDPIOVERRIDE) topology_changed();
            break;
        case WM_DPICHANGED: case WM_DISPLAYCHANGE:
            topology_changed();
            break;
        case WM_WTSSESSION_CHANGE: case WM_POWERBROADCAST:
            transition(msg, w, l);
            break;
        }
    }
};
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show) {
    int count{};
    const auto args = CommandLineToArgvW(GetCommandLineW(), &count);
    if (!args) return 1;
    if (count >= 2 && std::wstring_view(args[1]) == L"--recover") {
        bool es = PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_SPANISH;
        bool terminate{}, valid = true;
        for (int i = 2; i < count; ++i) {
            const std::wstring_view option(args[i]);
            if (option == L"--es") es = true;
            else if (option == L"--en") es = false;
            else if (option == L"--terminate-owner") terminate = true;
            else valid = false;
        }
        LocalFree(args);
        return valid ? appbar::recover(es, terminate) : 3;
    }
    if (count >= 2 && std::wstring_view(args[1]) == L"--verify-appbar") {
        wchar_t* end{};
        const auto generation = count == 3 ? wcstoull(args[2], &end, 10) : 0;
        const bool valid = generation && end && !*end;
        LocalFree(args);
        return valid ? appbar::verify_record(generation) : 3;
    }
    if (count == 2 && std::wstring_view(args[1]) == L"--private-pilot-fixtures") {
        LocalFree(args);
        return Pilot::fixture_process(instance);
    }
    bool safe{}, fallback{}, open_at_start{}, previews{}, fixture_previews{}, preview_fault{}, overview_creation_fault{}, interaction{};
    bool activation{};
    windows::LaunchMode launch_mode{};
    windows::CatalogFault catalog_fault{};
#ifdef GWIN_ACTIVATION_TEST
    std::wstring check_case;
    windows::IndexedSearch::TestMode index_mode{};
#endif
    bool spanish = PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_SPANISH;
    windows::WorkspaceFault fault{};
    for (int i = 1; i < count; ++i) {
        const std::wstring_view arg = args[i];
#ifdef GWIN_ACTIVATION_TEST
        if (arg == L"--activation-check" && i + 1 < count) check_case = args[++i];
        if (arg == L"--launch-check-error") launch_mode = windows::LaunchMode::test_error;
        if (arg == L"--launch-check-slow") launch_mode = windows::LaunchMode::test_slow;
        if (arg == L"--launch-check-hold") launch_mode = windows::LaunchMode::test_hold;
        if (arg == L"--launch-check-pilot") launch_mode = windows::LaunchMode::test_pilot;
        if (arg == L"--win32-check") launch_mode = windows::LaunchMode::win32_check;
        if (arg == L"--win32-check-stale") launch_mode = windows::LaunchMode::win32_stale;
        if (arg == L"--win32-check-slow") launch_mode = windows::LaunchMode::win32_slow;
        if (arg == L"--win32-check-pilot") launch_mode = windows::LaunchMode::win32_pilot;
        if (arg == L"--package-check") launch_mode = windows::LaunchMode::package_check;
        if (arg == L"--package-check-stale") launch_mode = windows::LaunchMode::package_stale;
        if (arg == L"--package-check-slow") launch_mode = windows::LaunchMode::package_slow;
        if (arg == L"--package-check-pilot") launch_mode = windows::LaunchMode::package_pilot;
        if (arg == L"--registry-check") launch_mode = windows::LaunchMode::registry_check;
        if (arg == L"--registry-check-pilot") launch_mode = windows::LaunchMode::registry_pilot;
        if (arg == L"--index-check-slow") index_mode = windows::IndexedSearch::TestMode::slow;
        if (arg == L"--index-check-denied") index_mode = windows::IndexedSearch::TestMode::denied;
        if (arg == L"--index-check-unavailable") index_mode = windows::IndexedSearch::TestMode::unavailable;
        if (arg == L"--catalog-check-empty") catalog_fault = windows::CatalogFault::empty;
#else
        if (arg == L"--experimental-controlled-launch") launch_mode = windows::LaunchMode::fixture;
        if (arg == L"--experimental-win32-launch") launch_mode = windows::LaunchMode::win32;
        if (arg == L"--experimental-application-launch") launch_mode = windows::LaunchMode::integrated;
#endif
        if (arg == L"--safe-mode") safe = true;
        if (arg == L"--es") spanish = true;
        if (arg == L"--overview") open_at_start = true;
        if (arg == L"--experimental-dwm-previews") previews = true;
        if (arg == L"--experimental-activation-assessment") interaction = true;
        if (arg == L"--experimental-fixture-activation") activation = true;
        if (arg == L"--overview-fixtures-only") fixture_previews = true;
        if (arg == L"--simulate-dwm-registration-failure") preview_fault = true;
        if (arg == L"--simulate-overview-host-failure") overview_creation_fault = true;
        if (arg == L"--en") spanish = false;
        if (arg == L"--simulate-renderer-failure") fallback = true;
        if (arg == L"--simulate-workspace-unavailable") fault = windows::WorkspaceFault::unavailable;
        if (arg == L"--simulate-workspace-slow") fault = windows::WorkspaceFault::slow;
        if (arg == L"--simulate-catalog-unavailable") catalog_fault = windows::CatalogFault::unavailable;
        if (arg == L"--simulate-catalog-slow") catalog_fault = windows::CatalogFault::slow_once;
    }
    LocalFree(args);
#ifdef GWIN_ACTIVATION_TEST
    if (!check_case.empty()) {
        activation = check_case != L"opt-out";
        spanish = false;
        if (check_case == L"desktop") fault = windows::WorkspaceFault::unavailable;
    }
#endif
    if (safe) activation = false;
    if (activation) fixture_previews = interaction = true;
    App app{safe, spanish, fallback, open_at_start, previews, fixture_previews, preview_fault,
            overview_creation_fault, interaction, activation, fault};
    auto& grid = app.overview.applications();
    auto& catalog = grid.source();
    grid.set_fault(catalog_fault);
#ifdef GWIN_ACTIVATION_TEST
    grid.index_test_mode(index_mode);
#endif
    if (!safe) grid.configure_launch(launch_mode);
    if (!app.view.create(instance, show)) return 2;
    app.view_start = std::chrono::duration_cast<std::chrono::microseconds>(now() - app.started);
    app.start();
#ifdef GWIN_ACTIVATION_TEST
    if (!check_case.empty()) {
        app.check_case = std::move(check_case);
        app.foreign_fixtures.emplace(app.check_case == L"origin");
        app.foreign_fixtures->start();
        if (!SetTimer(app.view.window(), App::check_timer, 65, nullptr)) return 5;
    }
#endif
    for (;;) {
        std::array<HANDLE, 7 + windows::ControlledLaunch::worker_slots> watched{};
        DWORD handles{};
        DWORD workspace_exit = MAXDWORD, workspace_ready = MAXDWORD, catalog_exit = MAXDWORD, catalog_ready = MAXDWORD;
        DWORD shell_exit = MAXDWORD;
        if (const auto thread = app.shell.thread()) {
            shell_exit = handles;
            watched[handles++] = thread;
        }
        if (const auto thread = app.workspaces.thread_handle()) {
            workspace_exit = handles;
            watched[handles++] = thread;
            if (!app.stopping) {
                workspace_ready = handles;
                watched[handles++] = app.workspaces.result_event();
            }
        }
        if (const auto thread = catalog.thread_handle()) {
            catalog_exit = handles;
            watched[handles++] = thread;
            if (!app.stopping && catalog.busy()) {
                catalog_ready = handles;
                watched[handles++] = catalog.result_event();
            }
        }
        std::array<DWORD, windows::ControlledLaunch::worker_slots> launch_ready;
        launch_ready.fill(MAXDWORD);
        if (!app.stopping) for (std::size_t slot = 0; slot < launch_ready.size(); ++slot) {
            if (const auto event = grid.launch_event(slot)) {
                launch_ready[slot] = handles;
                watched[handles++] = event;
            }
        }
        DWORD organization_ready = MAXDWORD;
        if (!app.stopping)
            if (const auto event = grid.organization_event()) {
                organization_ready = handles;
                watched[handles++] = event;
            }
        DWORD index_ready = MAXDWORD;
        if (!app.stopping)
            if (const auto event = grid.index_event()) {
                index_ready = handles;
                watched[handles++] = event;
            }
        const auto signal = MsgWaitForMultipleObjectsEx(handles, watched.data(), INFINITE,
                                                       QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        MSG message{};
        unsigned drained{};
        for (; drained < 64 && PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE); ++drained) {
            if (message.message == WM_QUIT) {
                if (!app.workers_live()) {
#ifdef GWIN_ACTIVATION_TEST
                    if (!app.check_case.empty()) return app.check_result;
#endif
                    return static_cast<int>(message.wParam);
                }
                app.close(); // Maintain the pump while the worker owns STA resources.
                continue;
            }
            if (app.bar.keyboard(message) || app.overview.keyboard(message) || app.view.keyboard(message)) continue;
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
        // Drain admitted native invalidations before considering a result.
        if (signal == shell_exit && shell_exit != MAXDWORD) {
            app.shell.reap();
            if (app.stopping) app.finish_worker_shutdown();
            else app.render();
        } else if (signal == workspace_exit && workspace_exit != MAXDWORD) app.worker_exit();
        else if (signal == workspace_ready && workspace_ready != MAXDWORD && !app.stopping) app.completion();
        else if (signal == catalog_exit && catalog_exit != MAXDWORD) {
            const bool retired = catalog.retiring();
            catalog.reap();
            if (app.stopping) app.finish_worker_shutdown();
            else grid.source_exited(retired);
        } else if (signal == catalog_ready && catalog_ready != MAXDWORD && !app.stopping) {
            if (auto result = catalog.take()) {
                if (grid.watching_catalog() && !app.readable()) app.barrier(Session::blocked);
                else {
                    grid.complete(std::move(*result));
                    app.render_diagnostics();
                }
            }
        } else if (!app.stopping && signal != MAXDWORD && signal == organization_ready) {
            grid.organization_update();
            app.render_diagnostics();
        } else if (!app.stopping && signal != MAXDWORD && signal == index_ready) {
            grid.index_update();
            app.render_diagnostics();
        } else if (!app.stopping && signal != MAXDWORD) {
            const auto found = std::ranges::find(launch_ready, signal);
            if (found != launch_ready.end()) {
                grid.launch_update(static_cast<std::size_t>(found - launch_ready.begin()), drained < 64);
                app.render_diagnostics();
            }
        }
    }
}
