#include <initguid.h>
#include "observation.hpp"
#include "previews/source_resolver.hpp"
#include <dwmapi.h>
#include <wtsapi32.h>
#include <string_view>
#include <cstring>

namespace gwin::windows {
namespace {
Handle token_for(HANDLE process) {
    HANDLE token{};
    return OpenProcessToken(process, TOKEN_QUERY, &token) ? Handle(token) : Handle{};
}

std::vector<std::byte> token_info(HANDLE token, TOKEN_INFORMATION_CLASS kind) {
    DWORD size{};
    GetTokenInformation(token, kind, nullptr, 0, &size);
    if (!size || size > 4096) return {};
    std::vector<std::byte> storage(size);
    if (!GetTokenInformation(token, kind, storage.data(), size, &size)) return {};
    return storage;
}

std::optional<DWORD> integrity(HANDLE token) {
    const auto data = token_info(token, TokenIntegrityLevel);
    if (data.empty()) return {};
    const auto sid = reinterpret_cast<const TOKEN_MANDATORY_LABEL*>(data.data())->Label.Sid;
    if (!IsValidSid(sid) || !*GetSidSubAuthorityCount(sid)) return {};
    return *GetSidSubAuthority(sid, *GetSidSubAuthorityCount(sid) - 1);
}

Fingerprint identify(HWND hwnd, DWORD pid, DWORD tid, HANDLE process) {
    FILETIME created{}, exited{}, kernel{}, user{};
    if (!process || !GetProcessTimes(process, &created, &exited, &kernel, &user)) return {};
    return {pid, tid, (static_cast<Id>(created.dwHighDateTime) << 32) | created.dwLowDateTime,
            GetClassLongPtrW(hwnd, GCW_ATOM)};
}

Rect rectangle(RECT rc) { return {rc.left, rc.top, rc.right, rc.bottom}; }

bool access_allowed(HANDLE process, PSID current_user, DWORD level, DWORD current_session) {
    DWORD session{};
    if (!ProcessIdToSessionId(GetProcessId(process), &session) || session != current_session) return false;
    const auto token = token_for(process);
    if (!token) return false;
    const auto owner = token_info(token.get(), TokenUser);
    const auto rid = integrity(token.get());
    return !owner.empty() && rid && *rid <= level && *rid < SECURITY_MANDATORY_HIGH_RID &&
           EqualSid(current_user, reinterpret_cast<const TOKEN_USER*>(owner.data())->User.Sid);
}

std::wstring monitor_key(HMONITOR h) {
    MONITORINFOEXW info{};
    info.cbSize = sizeof(info);
    if (!h || !GetMonitorInfoW(h, &info)) return {};
    return info.szDevice;
}

std::optional<Facts> inspect(HWND hwnd, PSID user, DWORD level, DWORD session, bool delta) {
    DWORD pid{};
    const auto tid = GetWindowThreadProcessId(hwnd, &pid);
    if (!tid || GetAncestor(hwnd, GA_ROOT) != hwnd) return {};
    Facts facts;
    const Handle process(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid));
    DWORD affinity{};
    if (!process || !access_allowed(process.get(), user, level, session)) {
        facts.access = Access::restricted;
        return facts;
    }
    const bool affinity_read = GetWindowDisplayAffinity(hwnd, &affinity) != FALSE;
    if (affinity_read && affinity != WDA_NONE) {
        facts.access = Access::restricted;
        const auto style = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
        DWORD cloak{};
        facts.protected_preview = pid != GetCurrentProcessId() && IsWindowVisible(hwnd) &&
            !(style & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) &&
            SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloak, sizeof(cloak))) && !cloak;
        return facts;
    }
    const auto identity = identify(hwnd, pid, tid, process.get());
    if (!identity.complete()) return facts;

    facts.own = pid == GetCurrentProcessId();
    facts.visible = IsWindowVisible(hwnd) != FALSE;
    facts.enabled = IsWindowEnabled(hwnd) != FALSE;
    DWORD cloak{};
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloak, sizeof(cloak))))
        facts.cloaked = cloak != 0;
    WINDOWPLACEMENT placement{};
    placement.length = sizeof(placement);
    if (GetWindowPlacement(hwnd, &placement))
        facts.show = IsIconic(hwnd) ? Show::minimized : IsZoomed(hwnd) ? Show::maximized : Show::normal;
    RECT bounds{};
    if (GetWindowRect(hwnd, &bounds)) facts.bounds = rectangle(bounds);
    SetLastError(ERROR_SUCCESS);
    const auto owner = GetWindow(hwnd, GW_OWNER);
    if (owner || !GetLastError()) facts.owner = reinterpret_cast<NativeKey>(owner);

    wchar_t cls[64]{};
    if (GetClassNameW(hwnd, cls, static_cast<int>(std::size(cls)))) {
        facts.dialog_role = std::wstring_view(cls) == L"#32770";
        const std::wstring_view name(cls);
        facts.fixture = name == workspace_fixture_class;
        facts.auxiliary = name == L"Shell_TrayWnd" || name == L"Shell_SecondaryTrayWnd" ||
            name == L"WorkerW" || name == L"Progman";
    }
    SetLastError(ERROR_SUCCESS);
    const auto style = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    const bool style_read = style || !GetLastError();
    facts.auxiliary |= (style & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) != 0;
    // DWM's shell flag alone does not identify a virtual desktop. The Core
    // and Overview still require matching public membership before showing it.
    facts.shell_cloaked = cloak == DWM_CLOAKED_SHELL && facts.cloaked == true &&
        style_read && (affinity_read || !(style & WS_EX_LAYERED));
    facts.monitor_key = monitor_key(MonitorFromWindow(hwnd, MONITOR_DEFAULTTONULL));
    if (const auto dpi = GetDpiForWindow(hwnd)) facts.dpi = dpi;
    DWORD post_pid{};
    const auto post_tid = GetWindowThreadProcessId(hwnd, &post_pid);
    if (pid != post_pid || tid != post_tid || identity.atom != GetClassLongPtrW(hwnd, GCW_ATOM) ||
        (owner && GetWindow(hwnd, GW_OWNER) != owner) ||
        (delta && GetAncestor(hwnd, GA_ROOT) != hwnd)) {
        Facts unstable;
        unstable.access = Access::unstable;
        return unstable;
    }
    facts.fingerprint = identity;
    facts.access = Access::known;
    return facts;
}

struct Windows {
    std::array<HWND, inventory_limit> handles{};
    size_t size{};
    static BOOL CALLBACK collect(HWND hwnd, LPARAM data) {
        auto& self = *reinterpret_cast<Windows*>(data);
        if (self.size == self.handles.size()) {
            SetLastError(ERROR_MORE_DATA);
            return FALSE;
        }
        self.handles[self.size++] = hwnd;
        return TRUE;
    }
};

struct Monitors {
    std::array<HMONITOR, 64> handles{};
    size_t size{};
    static BOOL CALLBACK collect(HMONITOR h, HDC, LPRECT, LPARAM data) {
        auto& self = *reinterpret_cast<Monitors*>(data);
        if (self.size == self.handles.size()) return FALSE;
        self.handles[self.size++] = h;
        return TRUE;
    }
};

void read_topology(Inventory& result) {
    Monitors monitors;
    result.monitors_complete = EnumDisplayMonitors(nullptr, nullptr, Monitors::collect,
        reinterpret_cast<LPARAM>(&monitors)) && monitors.size;
    for (size_t i = 0; i < monitors.size; ++i) {
        MONITORINFOEXW info{};
        info.cbSize = sizeof(info);
        const auto handle = monitors.handles[i];
        if (!GetMonitorInfoW(handle, &info)) {
            result.monitors_complete = false;
            continue;
        }
        std::optional<unsigned> dpi;
        // An invisible per-monitor-aware surface gives the effective DPI without
        // relying on GetDpiForMonitor from a per-monitor-aware thread.
        const std::unique_ptr<std::remove_pointer_t<HWND>, decltype(&DestroyWindow)> probe(
            CreateWindowExW(WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW, L"STATIC", L"", WS_POPUP,
                            info.rcMonitor.left, info.rcMonitor.top, 1, 1, nullptr, nullptr,
                            GetModuleHandleW(nullptr), nullptr), DestroyWindow);
        if (probe && MonitorFromWindow(probe.get(), MONITOR_DEFAULTTONULL) == handle &&
            GetAwarenessFromDpiAwarenessContext(GetWindowDpiAwarenessContext(probe.get())) ==
                DPI_AWARENESS_PER_MONITOR_AWARE) {
            if (const auto value = GetDpiForWindow(probe.get())) dpi = value;
        }
        if (!dpi) result.monitors_complete = false;
        result.monitors.push_back({info.szDevice, rectangle(info.rcMonitor), rectangle(info.rcWork),
                                   dpi, (info.dwFlags & MONITORINFOF_PRIMARY) != 0});
    }
}
}

bool standard_user() {
    const auto token = token_for(GetCurrentProcess());
    if (!token) return false;
    const auto level = integrity(token.get());
    TOKEN_ELEVATION elevation{};
    DWORD bytes{};
    return level && *level < SECURITY_MANDATORY_HIGH_RID &&
        GetTokenInformation(token.get(), TokenElevation, &elevation, sizeof(elevation), &bytes) &&
        !elevation.TokenIsElevated;
}

bool readable_session() {
    LPWSTR raw{};
    DWORD size{};
    if (!WTSQuerySessionInformationW(WTS_CURRENT_SERVER_HANDLE, WTS_CURRENT_SESSION,
            WTSSessionInfoEx, &raw, &size)) return false;
    const std::unique_ptr<void, decltype(&WTSFreeMemory)> data(raw, WTSFreeMemory);
    if (size < sizeof(WTSINFOEXW)) return false;
    const auto& info = *reinterpret_cast<const WTSINFOEXW*>(raw);
    if (info.Level != 1 || info.Data.WTSInfoExLevel1.SessionState != WTSActive ||
        info.Data.WTSInfoExLevel1.SessionFlags != WTS_SESSIONSTATE_UNLOCK) return false;
    const std::unique_ptr<std::remove_pointer_t<HDESK>, decltype(&CloseDesktop)> desktop(
        OpenInputDesktop(0, FALSE, DESKTOP_READOBJECTS), CloseDesktop);
    wchar_t name[32]{};
    return desktop && GetUserObjectInformationW(desktop.get(), UOI_NAME, name, sizeof(name), nullptr) &&
           std::wstring_view(name) == L"Default";
}

namespace {
bool observed_identity(HWND window, const Fingerprint& expected) {
    DWORD pid{};
    const auto tid = GetWindowThreadProcessId(window, &pid);
    if (tid != expected.tid || pid != expected.pid || GetAncestor(window, GA_ROOT) != window) return false;
    const Handle process(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid));
    const auto token = token_for(GetCurrentProcess());
    const auto user = token ? token_info(token.get(), TokenUser) : std::vector<std::byte>{};
    const auto level = token ? integrity(token.get()) : std::nullopt;
    DWORD session{};
    return process && !user.empty() && level && ProcessIdToSessionId(GetCurrentProcessId(), &session) &&
        access_allowed(process.get(), reinterpret_cast<const TOKEN_USER*>(user.data())->User.Sid,
                       *level, session) &&
        identify(window, pid, tid, process.get()) == expected;
}
}

bool workspace_target(HWND window, const Fingerprint& expected) {
    DWORD affinity{};
    return observed_identity(window, expected) &&
        !(GetWindowDisplayAffinity(window, &affinity) && affinity != WDA_NONE);
}

previews::Status PreviewSource::verify(const Observation& source) {
    using previews::Status;
    const auto window = reinterpret_cast<HWND>(source.key);
    if (source.fingerprint.pid == GetCurrentProcessId() || !observed_identity(window, source.fingerprint))
        return Status::stale;
    SetLastError(ERROR_SUCCESS);
    const auto style = GetWindowLongPtrW(window, GWL_EXSTYLE);
    if ((!style && GetLastError() != ERROR_SUCCESS) || !IsWindowVisible(window) ||
        (style & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE))) return Status::unavailable;
    if (IsIconic(window)) return Status::minimized;
    DWORD cloaked{}, affinity{};
    if (FAILED(DwmGetWindowAttribute(window, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) || cloaked)
        return Status::unavailable;
    const bool known = GetWindowDisplayAffinity(window, &affinity) != FALSE;
    return previews::protection(known, affinity);
}

interaction::Reason ActivationObservation::admitted(const State& state, Token token, NativeKey key, Kind kind) {
    using interaction::Reason;
    if (state.queue_.overflow) return Reason::inventory;
    if (kind == Kind::desktop) return Reason::desktop_unknown;
    if (kind == Kind::foreground || kind == Kind::app_activation) return Reason::ready;
    const auto row = state.registry_.find(key);
    if (row == state.registry_.end() || row->second.token != token) return Reason::ready;
    return kind == Kind::create || kind == Kind::destroy ? Reason::replaced : Reason::inventory;
}

interaction::Reason ActivationObservation::continuity(const State& state, Token token) {
    using interaction::Reason;
    if (!state.readable_) return Reason::session;
    if (token.epoch != state.status_.epoch) return Reason::stale_identity;
    if (state.scanning_ || state.queue_.overflow || state.force_) return Reason::inventory;
    const auto row = std::ranges::find_if(state.registry_, [token](const auto& entry) {
        return entry.second.present && entry.second.token == token;
    });
    if (row == state.registry_.end()) return Reason::stale_identity;
    for (const auto& event : state.queue_.events) {
        if (event.kind == Kind::desktop) return Reason::desktop_unknown;
        if (event.key != row->first) continue;
        switch (event.kind) {
        case Kind::create: case Kind::destroy: return Reason::replaced;
        case Kind::foreground: case Kind::app_activation: break;
        default: return Reason::inventory;
        }
    }
    return row->second.facts.fingerprint.complete() ? Reason::ready : Reason::unknown_identity;
}

HWND ActivationObservation::resolve(const State& state, Token token) {
    const auto row = std::ranges::find_if(state.registry_, [token](const auto& entry) {
        return entry.second.present && entry.second.token == token;
    });
    return row == state.registry_.end() ? nullptr : reinterpret_cast<HWND>(row->first);
}

interaction::Reason ActivationObservation::read(const State& state, Token token, Id monitor) {
    using interaction::Reason;
    if (const auto status = continuity(state, token); status != Reason::ready) return status;
    const auto row = std::ranges::find_if(state.registry_, [token](const auto& entry) {
        return entry.second.present && entry.second.token == token;
    });
    const auto hwnd = reinterpret_cast<HWND>(row->first);
    const auto expected = row->second.facts.fingerprint;
    if (!IsWindow(hwnd)) return Reason::replaced;
    DWORD pid{};
    const auto tid = GetWindowThreadProcessId(hwnd, &pid);
    if (pid != expected.pid || tid != expected.tid || GetClassLongPtrW(hwnd, GCW_ATOM) != expected.atom)
        return Reason::replaced;
    if (!observed_identity(hwnd, expected)) return Reason::restricted;
    if (pid == GetCurrentProcessId() || GetAncestor(hwnd, GA_ROOTOWNER) != hwnd) return Reason::modality;

    const Handle process(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid));
    PROCESS_PROTECTION_LEVEL_INFORMATION protection{};
    if (!process || !GetProcessInformation(process.get(), ProcessProtectionLevelInfo, &protection,
                                            sizeof(protection))) return Reason::protection_unknown;
    if (protection.ProtectionLevel != PROTECTION_LEVEL_NONE) return Reason::protected_window;
    if (IsIconic(hwnd)) return Reason::minimized;
    SetLastError(ERROR_SUCCESS);
    const auto style = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if ((!style && GetLastError()) || (style & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) ||
        !IsWindowVisible(hwnd)) return Reason::unavailable;
    DWORD cloak{};
    if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloak, sizeof(cloak))) || cloak)
        return Reason::unavailable;
    const auto popup = GetLastActivePopup(hwnd);
    if (!IsWindowEnabled(hwnd) || !popup || (popup != hwnd && IsWindowVisible(popup))) return Reason::modality;
    if (std::ranges::any_of(state.registry_, [&](const auto& entry) {
        const auto& dependent = entry.second;
        return dependent.present && dependent.facts.owner == row->first && dependent.facts.visible == true;
    })) return Reason::modality;
    const auto display = state.monitor_ids_.find(monitor_key(MonitorFromWindow(hwnd, MONITOR_DEFAULTTONULL)));
    if (display == state.monitor_ids_.end() || display->second != monitor) return Reason::topology;
    DWORD affinity{};
    if (!GetWindowDisplayAffinity(hwnd, &affinity)) return Reason::protection_unknown;
    if (affinity != WDA_NONE) return Reason::protected_window;
    DWORD after_pid{};
    const auto after_tid = GetWindowThreadProcessId(hwnd, &after_pid);
    return pid == after_pid && tid == after_tid && identify(hwnd, pid, tid, process.get()) == expected
        ? Reason::ready : Reason::replaced;
}

Inventory InventoryReader::read(const Scan& scan) const {
    Inventory result;
    const auto token = token_for(GetCurrentProcess());
    const auto user = token ? token_info(token.get(), TokenUser) : std::vector<std::byte>{};
    const auto level = token ? integrity(token.get()) : std::nullopt;
    DWORD session{};
    if (user.empty() || !level || !ProcessIdToSessionId(GetCurrentProcessId(), &session)) {
        result.error = ERROR_ACCESS_DENIED;
        return result;
    }
    const auto sid = reinterpret_cast<const TOKEN_USER*>(user.data())->User.Sid;
    if (scan.topology_read) read_topology(result);
    const auto first_focus = GetForegroundWindow();
    Windows windows;
    if (scan.full) {
        SetLastError(0);
        result.complete = EnumWindows(Windows::collect, reinterpret_cast<LPARAM>(&windows)) != FALSE;
        if (!result.complete) result.error = GetLastError();
    } else {
        for (auto key : scan.keys) windows.handles[windows.size++] = reinterpret_cast<HWND>(key);
        result.complete = true;
    }
    for (size_t i = 0; i < windows.size; ++i) {
        const auto hwnd = windows.handles[i];
        const auto key = reinterpret_cast<NativeKey>(hwnd);
        if (auto value = inspect(hwnd, sid, *level, session, !scan.full))
            result.rows.emplace(key, std::move(*value));
        else result.complete = false;
    }
    for (auto& [key, facts] : result.rows) {
        const auto owner = result.rows.find(facts.owner.value_or(0));
        if (owner != result.rows.end() && owner->second.access == Access::known && owner->second.enabled)
            facts.owner_disabled = !*owner->second.enabled;
    }
    const auto focus = GetForegroundWindow();
    if (focus && focus == first_focus) result.foreground = reinterpret_cast<NativeKey>(focus);
    return result;
}

thread_local EventSource* EventSource::owner_{};

bool EventSource::start(void* consumer, Admit admit) {
    if (owner_) return false;
    owner_ = this;
    consumer_ = consumer;
    admit_ = admit;
    constexpr DWORD ranges[][2]{
        {EVENT_OBJECT_CREATE, EVENT_OBJECT_HIDE}, {EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE},
        {EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED}, {EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND},
        {EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND}, {EVENT_OBJECT_PARENTCHANGE, EVENT_OBJECT_PARENTCHANGE},
        {EVENT_OBJECT_STATECHANGE, EVENT_OBJECT_STATECHANGE}, {EVENT_SYSTEM_DESKTOPSWITCH, EVENT_SYSTEM_DESKTOPSWITCH},
        {EVENT_SYSTEM_MOVESIZEEND, EVENT_SYSTEM_MOVESIZEEND}, {EVENT_OBJECT_REORDER, EVENT_OBJECT_REORDER}
    };
    for (size_t i = 0; i < hooks_.size(); ++i) {
        hooks_[i] = SetWinEventHook(ranges[i][0], ranges[i][1], nullptr, event, 0, 0,
                                   WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
        if (!hooks_[i]) {
            error_ = GetLastError();
            if (!error_) error_ = ERROR_GEN_FAILURE;
            stop();
            return false;
        }
    }
    return true;
}

void EventSource::stop() {
    if (owner_ == this) owner_ = nullptr;
    for (auto& hook : hooks_) if (hook) UnhookWinEvent(std::exchange(hook, nullptr));
}

void CALLBACK EventSource::event(HWINEVENTHOOK, DWORD id, HWND hwnd, LONG object,
                                 LONG child, DWORD, DWORD) {
    if (!owner_ || (id != EVENT_SYSTEM_DESKTOPSWITCH && (!hwnd || object != OBJID_WINDOW || child))) return;
    if (hwnd && id != EVENT_OBJECT_DESTROY && id != EVENT_SYSTEM_DESKTOPSWITCH)
        if (const auto root = GetAncestor(hwnd, GA_ROOT); root && root != hwnd) return;
    Kind kind{};
    switch (id) {
    case EVENT_OBJECT_CREATE: kind = Kind::create; break;
    case EVENT_OBJECT_DESTROY: kind = Kind::destroy; break;
    case EVENT_OBJECT_SHOW: kind = Kind::show; break;
    case EVENT_OBJECT_HIDE: kind = Kind::hide; break;
    case EVENT_OBJECT_LOCATIONCHANGE: kind = Kind::location; break;
    case EVENT_OBJECT_CLOAKED: kind = Kind::cloak; break;
    case EVENT_OBJECT_UNCLOAKED: kind = Kind::uncloak; break;
    case EVENT_SYSTEM_MINIMIZESTART: kind = Kind::minimize; break;
    case EVENT_SYSTEM_MINIMIZEEND: kind = Kind::restore; break;
    case EVENT_OBJECT_PARENTCHANGE: kind = Kind::parent; break;
    case EVENT_OBJECT_STATECHANGE: kind = Kind::state; break;
    case EVENT_OBJECT_REORDER: kind = Kind::reorder; break;
    case EVENT_SYSTEM_MOVESIZEEND: kind = Kind::moveEnd; break;
    case EVENT_SYSTEM_FOREGROUND: kind = Kind::foreground; break;
    case EVENT_SYSTEM_DESKTOPSWITCH: kind = Kind::desktop; break;
    default: return;
    }
    owner_->admit_(owner_->consumer_, reinterpret_cast<NativeKey>(hwnd), kind);
}

bool SessionWatch::start(HWND window) {
    if (WTSRegisterSessionNotification(window, NOTIFY_FOR_THIS_SESSION)) window_ = window;
    else error_ = GetLastError();
    power_ = RegisterPowerSettingNotification(window, &GUID_SESSION_DISPLAY_STATUS, DEVICE_NOTIFY_WINDOW_HANDLE);
    if (!power_ && !error_) error_ = GetLastError();
    return window_ != nullptr;
}

void SessionWatch::stop() {
    if (power_) UnregisterPowerSettingNotification(std::exchange(power_, nullptr));
    if (window_) WTSUnRegisterSessionNotification(std::exchange(window_, nullptr));
}

std::optional<DWORD> session_display_status(LPARAM param) {
    const auto* setting = reinterpret_cast<const POWERBROADCAST_SETTING*>(param);
    if (!setting || !IsEqualGUID(setting->PowerSetting, GUID_SESSION_DISPLAY_STATUS)) return {};
    if (setting->DataLength != sizeof(DWORD)) return MAXDWORD;
    DWORD value{};
    std::memcpy(&value, setting->Data, sizeof(value));
    return value;
}

} // namespace gwin::windows
