#include "shell_companion.hpp"
#include "platform/windows/observation.hpp"
#include "ui/top_bar.hpp"

#include <shellapi.h>
#include <wtsapi32.h>
#include <utility>

namespace gwin::appbar {
namespace {

constexpr UINT appbar_message = WM_APP + 1, icon_message = WM_APP + 2;
constexpr UINT_PTR restart_timer = 1;
constexpr UINT icon_id = 1;
constexpr wchar_t host_class[] = L"GWinNOME.ShellCompanion";

RECT native(Box box) { return {box.left, box.top, box.right, box.bottom}; }
Box box(RECT rect) { return {rect.left, rect.top, rect.right, rect.bottom}; }
Rect ui_rect(Box box) { return {box.left, box.top, box.right, box.bottom}; }

bool change_in_session(WPARAM change) {
    return change == WTS_SESSION_LOCK || change == WTS_SESSION_LOGOFF || change == WTS_CONSOLE_DISCONNECT ||
           change == WTS_REMOTE_DISCONNECT || change == WTS_REMOTE_CONNECT || change == WTS_SESSION_REMOTE_CONTROL;
}

} // namespace

const wchar_t* label(Status status, bool es) {
    switch (status) {
    case Status::off: return es ? L"Reserva desactivada" : L"Reservation off";
    case Status::starting: return es ? L"Negociando reserva" : L"Negotiating reservation";
    case Status::active: return es ? L"Reserva activa" : L"Reservation active";
    case Status::withdrawing: return es ? L"Retirando reserva" : L"Withdrawing reservation";
    case Status::verified: return es ? L"Restitución verificada" : L"Restoration verified";
    case Status::denied: return es ? L"Reserva no disponible" : L"Reservation unavailable";
    case Status::conflict: return es ? L"Recuperación pendiente (--recover)" : L"Recovery pending (--recover)";
    }
    return L"";
}

class ShellCompanion::Owner {
public:
    explicit Owner(ShellCompanion& control) : control_(control) {}
    void run();

private:
    static LRESULT CALLBACK host_proc(HWND, UINT, WPARAM, LPARAM);
    static void action(void*, ui::BarAction, HWND);
    static void bar_message(void*, UINT, WPARAM, LPARAM);
    void publish(Status);
    void finish(Status);
    bool current(std::uint64_t);
    bool effect() const;
    void reserve(std::uint64_t, std::uint64_t);
    void withdraw(Cause);
    void shell_changed();
    bool bind_shell();
    void icon_update();
    void icon_delete();
    NOTIFYICONDATAW icon() const;

    ShellCompanion& control_;
    ui::TopBar bar_{this, action, bar_message};
    Journal journal_{journal_path()};
    Record record_{};
    HWND host_{};
    Handle slot_, release_, ack_, shell_process_;
    Identity shell_{};
    UINT taskbar_created_{};
    std::uint64_t replacement_until_{};
    bool spanish_{}, touched_{}, work_check_{}, restart_hint_{}, moved_{}, activated_{};
    bool tray_wanted_{}, tray_installed_{}, tray_ready_{}, tray_attempt_{}, dirty_tip_{};
};

void ShellCompanion::Owner::publish(Status status) {
    control_.status_ = status;
    dirty_tip_ = true;
    control_.notify();
}

void ShellCompanion::Owner::finish(Status status) {
    {
        std::lock_guard guard(control_.lock_);
        control_.intent_.wanted = false;
        if (control_.intent_.pending == Command::withdraw) control_.intent_.pending = Command::idle;
        publish(status);
    }
}

bool ShellCompanion::Owner::current(std::uint64_t ticket) {
    std::lock_guard guard(control_.lock_);
    return control_.intent_.current(ticket) && WaitForSingleObject(release_.get(), 0) == WAIT_TIMEOUT;
}

bool ShellCompanion::Owner::bind_shell() {
    const auto shell = explorer_identity();
    if (!shell || (shell_ && shell_ != shell)) return false;
    if (shell_process_) return WaitForSingleObject(shell_process_.get(), 0) == WAIT_TIMEOUT;
    Handle process(OpenProcess(SYNCHRONIZE | PROCESS_QUERY_LIMITED_INFORMATION, FALSE, shell.pid));
    if (!process || identity(process.get()) != shell || WaitForSingleObject(process.get(), 0) != WAIT_TIMEOUT ||
        explorer_identity() != shell) return false;
    shell_ = shell;
    shell_process_ = std::move(process);
    return true;
}

bool ShellCompanion::Owner::effect() const {
    RECT actual{};
    return snapshot() == with_reservation(record_.baseline, record_.granted) &&
        GetWindowRect(bar_.window(), &actual) && box(actual) == record_.granted &&
        GetDpiForWindow(bar_.window()) == record_.baseline.displays.front().dpi;
}

void ShellCompanion::Owner::reserve(std::uint64_t ticket, std::uint64_t deadline) {
    Record old{};
    const auto read = journal_.read(old);
    if (read == Read::invalid || (read == Read::valid && old.stage != Stage::verified)) {
        finish(Status::conflict);
        return;
    }
    if (!current(ticket) || !recovery_idle() || !console_session() || !windows::standard_user() ||
        !ui::TopBar::clear_foreground() || !bind_shell()) {
        finish(Status::denied);
        return;
    }

    const auto initial = snapshot();
    const auto& primary = initial.displays.front();
    auto edge = primary.bounds;
    edge.top = primary.work.top;
    const auto requested = strip(primary, edge);
    if (!initial.count || !requested || !bar_.prepare_reserved(ui_rect(*requested), primary.dpi, spanish_)) {
        finish(Status::denied);
        return;
    }
    const auto still_current = [&] {
        return GetTickCount64() < deadline && current(ticket) && recovery_idle() && console_session() &&
            explorer_identity() == shell_ && ui::TopBar::clear_foreground();
    };
    Sleep(static_cast<DWORD>(verification_interval));
    APPBARDATA auto_hide{sizeof(auto_hide), bar_.window(), 0, ABE_TOP, native(primary.bounds)};
    if (!still_current() || SHAppBarMessage(ABM_GETAUTOHIDEBAREX, &auto_hide) ||
        !still_current() || snapshot() != initial) {
        bar_.close();
        finish(Status::denied);
        return;
    }

    record_ = {};
    record_.generation = old.generation + 1;
    record_.owner = identity(GetCurrentProcess());
    record_.shell = shell_;
    record_.baseline = initial;
    record_.requested = *requested;
    if (!journal_.save(record_)) {
        record_ = {};
        bar_.close();
        finish(Status::conflict);
        return;
    }
    if (!still_current() || snapshot() != initial) {
        withdraw(Cause::cancel);
        return;
    }

    APPBARDATA data{sizeof(data), bar_.window(), appbar_message, ABE_TOP, native(*requested)};
    touched_ = true;
    if (!SHAppBarMessage(ABM_NEW, &data)) { withdraw(Cause::negotiation); return; }
    if (!still_current()) { withdraw(Cause::cancel); return; }
    SHAppBarMessage(ABM_QUERYPOS, &data);
    const auto queried = strip(primary, box(data.rc));
    if (!queried || !still_current() || snapshot() != initial) { withdraw(Cause::negotiation); return; }
    data.rc = native(*queried);
    SHAppBarMessage(ABM_SETPOS, &data);
    record_.granted = box(data.rc);
    if (!still_current() || !grant_matches(record_.granted, *queried, primary) ||
        !bar_.show_reserved(ui_rect(record_.granted)) || !effect()) {
        withdraw(Cause::negotiation);
        return;
    }
    record_.stage = Stage::applied;
    if (!journal_.save(record_) || !still_current()) { withdraw(Cause::storage); return; }
    {
        std::lock_guard guard(control_.lock_);
        if (control_.intent_.current(ticket) && WaitForSingleObject(release_.get(), 0) == WAIT_TIMEOUT) {
            control_.published_bar_ = bar_.window();
            control_.published_generation_ = record_.generation;
            publish(Status::active);
            return;
        }
    }
    withdraw(Cause::cancel);
}

void ShellCompanion::Owner::withdraw(Cause cause) {
    control_.published_bar_ = nullptr;
    if (!record_.generation) { bar_.close(); return; }
    bar_.hide_reserved();
    publish(Status::withdrawing);
    bool removable = !touched_;
    if (touched_ && shell_process_) {
        const auto life = WaitForSingleObject(shell_process_.get(), 0);
        removable = life == WAIT_OBJECT_0;
        if (life == WAIT_TIMEOUT && explorer_identity() == record_.shell) {
            APPBARDATA data{sizeof(data), bar_.window()};
            SHAppBarMessage(ABM_REMOVE, &data);
            removable = true;
        }
    }
    touched_ = false;
    bar_.close();
    record_.cause = cause;
    record_.stage = Stage::removed;
    const bool verified = removable && journal_.save(record_) && verify_in_peer(record_.generation);
    record_.stage = verified ? Stage::verified : Stage::conflict;
    const bool saved = journal_.save(record_);
    record_ = {};
    finish(verified && saved ? Status::verified : Status::conflict);
}

NOTIFYICONDATAW ShellCompanion::Owner::icon() const {
    NOTIFYICONDATAW data{};
    data.cbSize = sizeof(data);
    data.hWnd = host_;
    data.uID = icon_id;
    return data;
}

void ShellCompanion::Owner::icon_delete() {
    if (tray_installed_ && explorer_identity() == shell_) {
        auto data = icon();
        if (Shell_NotifyIconW(NIM_DELETE, &data)) tray_installed_ = false;
    }
    tray_ready_ = false;
}

void ShellCompanion::Owner::icon_update() {
    if (!tray_attempt_ && !dirty_tip_) return;
    const bool attempt = std::exchange(tray_attempt_, false);
    dirty_tip_ = false;
    if (!tray_wanted_) {
        if (attempt) icon_delete();
        control_.tray_status_ = tray_installed_ ? TrayStatus::unavailable : TrayStatus::off;
    } else if (windows::readable_session() && bind_shell()) {
        auto data = icon();
        data.uFlags = NIF_TIP | NIF_SHOWTIP;
        const auto text = std::wstring(L"GWinNOME · ") + label(control_.status_, spanish_);
        wcscpy_s(data.szTip, text.c_str());
        if (tray_ready_) {
            if (!Shell_NotifyIconW(NIM_MODIFY, &data)) tray_ready_ = false;
        } else if (attempt && !tray_installed_) {
            data.uFlags |= NIF_MESSAGE | NIF_ICON;
            data.uCallbackMessage = icon_message;
            data.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
            tray_installed_ = data.hIcon && Shell_NotifyIconW(NIM_ADD, &data);
            if (tray_installed_) {
                auto version = icon();
                version.uVersion = NOTIFYICON_VERSION_4;
                tray_ready_ = Shell_NotifyIconW(NIM_SETVERSION, &version) != FALSE;
                if (!tray_ready_) icon_delete();
            }
        }
        control_.tray_status_ = tray_ready_ ? TrayStatus::on : TrayStatus::unavailable;
    } else {
        control_.tray_status_ = TrayStatus::unavailable;
    }
    control_.notify();
}

void ShellCompanion::Owner::shell_changed() {
    restart_hint_ = false;
    if (shell_process_ && WaitForSingleObject(shell_process_.get(), 0) == WAIT_OBJECT_0) {
        withdraw(Cause::shell);
        tray_ready_ = tray_installed_ = false;
        if (tray_wanted_) control_.tray_status_ = TrayStatus::unavailable;
        control_.notify();
        shell_process_.reset();
        shell_ = {};
        replacement_until_ = tray_wanted_ ? GetTickCount64() + 15000 : 0;
    } else if (shell_ && explorer_identity() != shell_) {
        withdraw(Cause::shell);
        if (tray_wanted_) control_.tray_status_ = TrayStatus::unavailable;
        control_.notify();
    }
    if (!replacement_until_) return;
    if (tray_wanted_ && GetTickCount64() < replacement_until_) {
        if (bind_shell()) tray_attempt_ = true;
        else if (SetTimer(host_, restart_timer, 250, nullptr)) return;
    }
    replacement_until_ = 0;
    KillTimer(host_, restart_timer);
}

void ShellCompanion::Owner::action(void* context, ui::BarAction kind, HWND origin) {
    auto& self = *static_cast<Owner*>(context);
    if (kind == ui::BarAction::close) self.control_.withdraw();
    else if (self.control_.admits(origin, self.record_.generation))
        PostMessageW(self.control_.inspector_, kind == ui::BarAction::activities ? bar_activities : bar_inspector,
            static_cast<WPARAM>(self.record_.generation), reinterpret_cast<LPARAM>(origin));
}

void ShellCompanion::Owner::bar_message(void* context, UINT msg, WPARAM w, LPARAM l) {
    auto& self = *static_cast<Owner*>(context);
    if (!self.touched_) return;
    if (msg == appbar_message) {
        if (w == ABN_FULLSCREENAPP && l) self.control_.withdraw(Cause::fullscreen);
        if (w == ABN_POSCHANGED || w == ABN_STATECHANGE) self.work_check_ = true;
    }
    if (msg == WM_DISPLAYCHANGE || msg == WM_DPICHANGED ||
        (msg == WM_SETTINGCHANGE && w == SPI_SETLOGICALDPIOVERRIDE)) self.control_.withdraw(Cause::display);
    if (msg == WM_SETTINGCHANGE && w == SPI_SETWORKAREA) self.work_check_ = true;
    if (msg == WM_WINDOWPOSCHANGED) self.moved_ = true;
    if (msg == WM_ACTIVATE) self.activated_ = true;
}

LRESULT CALLBACK ShellCompanion::Owner::host_proc(HWND window, UINT msg, WPARAM w, LPARAM l) {
    if (msg == WM_NCCREATE)
        SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(
            reinterpret_cast<const CREATESTRUCTW*>(l)->lpCreateParams));
    auto* self = reinterpret_cast<Owner*>(GetWindowLongPtrW(window, GWLP_USERDATA));
    if (!self) return DefWindowProcW(window, msg, w, l);
    if (msg == self->taskbar_created_ ||
        (msg == WM_TIMER && w == restart_timer)) {
        KillTimer(window, restart_timer);
        self->restart_hint_ = true;
    }
    if ((msg == WM_WTSSESSION_CHANGE && change_in_session(w)) ||
        (msg == WM_POWERBROADCAST && w == PBT_APMSUSPEND) || msg == WM_QUERYENDSESSION)
        self->control_.withdraw();
    if (msg == icon_message && self->tray_ready_ && self->control_.tray_status_ == TrayStatus::on &&
        HIWORD(l) == icon_id) {
        const auto event = LOWORD(l);
        if (event == NIN_SELECT || event == NIN_KEYSELECT || event == WM_CONTEXTMENU)
            PostMessageW(self->control_.inspector_, tray_action, event, w);
    }
    return DefWindowProcW(window, msg, w, l);
}

void ShellCompanion::Owner::run() {
    slot_ = exclusive_event(live_channel.owner);
    if (slot_) release_ = exclusive_event(live_channel.release);
    if (release_) ack_ = exclusive_event(live_channel.ack);
    const auto instance = GetModuleHandleW(nullptr);
    WNDCLASSW cls{};
    cls.lpfnWndProc = host_proc;
    cls.hInstance = instance;
    cls.lpszClassName = host_class;
    taskbar_created_ = RegisterWindowMessageW(L"TaskbarCreated");
    if (ack_ && taskbar_created_ && (RegisterClassW(&cls) || GetLastError() == ERROR_CLASS_ALREADY_EXISTS))
        host_ = CreateWindowExW(WS_EX_TOOLWINDOW, host_class, L"", WS_POPUP, 0, 0, 0, 0,
                               nullptr, nullptr, instance, this);
    const bool subscribed = host_ && WTSRegisterSessionNotification(host_, NOTIFY_FOR_THIS_SESSION);

    while (subscribed) {
        HANDLE waits[]{release_.get(), control_.wake_.get(), shell_process_.get()};
        const DWORD count = shell_process_ ? 3 : 2;
        const auto result = MsgWaitForMultipleObjectsEx(count, waits, INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (result == WAIT_FAILED) break;
        if (count == 3 && result == WAIT_OBJECT_0 + 2) restart_hint_ = true;
        MSG msg{};
        for (unsigned i = 0; i < 32 && PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE); ++i) {
            if (!bar_.keyboard(msg)) {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        }
        const bool rescue = WaitForSingleObject(release_.get(), 0) == WAIT_OBJECT_0;
        if (rescue) control_.withdraw();
        Command command{};
        Cause cause{};
        std::uint64_t ticket{}, deadline{};
        bool focus{}, tray_focus{};
        {
            std::lock_guard guard(control_.lock_);
            command = std::exchange(control_.intent_.pending, Command::idle);
            ticket = control_.intent_.generation;
            deadline = control_.reserve_deadline_;
            cause = control_.cause_;
            tray_wanted_ = control_.tray_wanted_;
            tray_attempt_ |= std::exchange(control_.tray_dirty_, false);
            dirty_tip_ |= std::exchange(control_.language_dirty_, false);
            spanish_ = control_.spanish_;
            focus = std::exchange(control_.focus_, false);
            tray_focus = std::exchange(control_.tray_focus_, false);
        }
        if (rescue || command == Command::withdraw || command == Command::stop) {
            if (record_.generation) withdraw(cause);
            else if (control_.status_ == Status::withdrawing) finish(Status::denied);
            if (rescue) {
                ResetEvent(release_.get());
                SetEvent(ack_.get());
            }
            if (command == Command::stop) break;
        } else if (command == Command::reserve) reserve(ticket, deadline);
        if (restart_hint_) shell_changed();
        if (std::exchange(work_check_, false) && touched_ &&
            (!effect() || explorer_identity() != shell_)) withdraw(Cause::display);
        if (touched_ && current(ticket) && explorer_identity() == shell_) {
            APPBARDATA data{sizeof(data), bar_.window()};
            if (std::exchange(activated_, false)) SHAppBarMessage(ABM_ACTIVATE, &data);
            if (current(ticket) && std::exchange(moved_, false)) SHAppBarMessage(ABM_WINDOWPOSCHANGED, &data);
        }
        bar_.language(spanish_, false);
        if (focus && control_.status_ == Status::active) bar_.focus_reserved();
        if (tray_focus && tray_ready_ && explorer_identity() == shell_) {
            auto data = icon();
            Shell_NotifyIconW(NIM_SETFOCUS, &data);
        }
        // A cancellation arriving during any native call is serviced before optional icon work.
        if (WaitForSingleObject(release_.get(), 0) != WAIT_OBJECT_0) {
            bool urgent{};
            {
                std::lock_guard guard(control_.lock_);
                urgent = control_.intent_.pending == Command::withdraw || control_.intent_.pending == Command::stop;
            }
            if (!urgent) icon_update();
        }
    }
    if (record_.generation) withdraw(Cause::cancel);
    icon_delete();
    if (subscribed) WTSUnRegisterSessionNotification(host_);
    if (host_) DestroyWindow(host_);
    if (control_.status_ == Status::starting || control_.status_ == Status::withdrawing) finish(Status::denied);
    control_.tray_status_ = subscribed && !tray_installed_ ? TrayStatus::off : TrayStatus::unavailable;
    control_.notify();
}

DWORD WINAPI ShellCompanion::worker(void* context) {
    Owner(*static_cast<ShellCompanion*>(context)).run();
    return 0;
}

ShellCompanion::~ShellCompanion() {
    stop();
    if (thread_) WaitForSingleObject(thread_.get(), INFINITE);
}

bool ShellCompanion::start(HWND inspector) {
    if (thread_) return true;
    inspector_ = inspector;
    wake_.reset(CreateEventW(nullptr, FALSE, FALSE, nullptr));
    if (wake_) thread_.reset(CreateThread(nullptr, 0, worker, this, 0, nullptr));
    return static_cast<bool>(thread_);
}

bool ShellCompanion::busy() const {
    const auto state = status();
    return state == Status::starting || state == Status::active || state == Status::withdrawing;
}

void ShellCompanion::reserve(HWND inspector, bool spanish) {
    std::lock_guard guard(lock_);
    if (intent_.stopping || busy()) return;
    if (!start(inspector)) { status_ = Status::denied; return; }
    if (!intent_.submit(Command::reserve)) return;
    spanish_ = spanish;
    status_ = Status::starting;
    reserve_deadline_ = GetTickCount64() + negotiation_window;
    SetEvent(wake_.get());
}

void ShellCompanion::withdraw(Cause cause) {
    std::lock_guard guard(lock_);
    if (!intent_.submit(Command::withdraw)) return;
    cause_ = cause;
    status_ = Status::withdrawing;
    SetEvent(wake_.get());
    notify();
}

void ShellCompanion::tray(HWND inspector, bool spanish) {
    std::lock_guard guard(lock_);
    if (intent_.stopping) return;
    if (!start(inspector)) { tray_status_ = TrayStatus::unavailable; return; }
    if (tray_status_ == TrayStatus::pending) return;
    tray_wanted_ = !tray_wanted_;
    tray_status_ = TrayStatus::pending;
    spanish_ = spanish;
    tray_dirty_ = true;
    SetEvent(wake_.get());
}

bool ShellCompanion::tray_requested() const {
    std::lock_guard guard(lock_);
    return tray_wanted_;
}

void ShellCompanion::remove_tray() {
    std::lock_guard guard(lock_);
    if (!thread_ || (!tray_wanted_ && tray_status_ == TrayStatus::off)) return;
    tray_wanted_ = false;
    tray_dirty_ = true;
    SetEvent(wake_.get());
}

void ShellCompanion::language(bool spanish) {
    std::lock_guard guard(lock_);
    if (!thread_ || spanish_ == spanish) return;
    spanish_ = spanish;
    language_dirty_ = true;
    SetEvent(wake_.get());
}

void ShellCompanion::focus_bar() {
    std::lock_guard guard(lock_);
    if (status_ != Status::active) return;
    focus_ = true;
    SetEvent(wake_.get());
}

void ShellCompanion::return_tray_focus() {
    std::lock_guard guard(lock_);
    if (tray_status_ != TrayStatus::on) return;
    tray_focus_ = true;
    SetEvent(wake_.get());
}

bool ShellCompanion::admits(HWND origin, std::uint64_t generation) const {
    return origin && generation == published_generation_ && origin == published_bar_ &&
        status_ == Status::active && GetForegroundWindow() == origin;
}

void ShellCompanion::stop() {
    std::lock_guard guard(lock_);
    if (thread_ && intent_.submit(Command::stop)) {
        cause_ = Cause::cancel;
        SetEvent(wake_.get());
    }
}

void ShellCompanion::reap() {
    std::lock_guard guard(lock_);
    thread_.reset();
    wake_.reset();
    intent_ = {};
    tray_wanted_ = tray_dirty_ = language_dirty_ = focus_ = tray_focus_ = false;
}

} // namespace gwin::appbar
