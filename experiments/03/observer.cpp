#include "platform.hpp"
#include "../01a/policy.hpp"

#include <dwmapi.h>
#include <shellscalingapi.h>
#include <shobjidl.h>
#include <wtsapi32.h>

#include <cstring>
#include <cwchar>
#include <mutex>
#include <system_error>
#include <utility>

namespace workspace {
namespace {
UniqueHandle process_token(HANDLE process) {
    HANDLE token{};
    OpenProcessToken(process, TOKEN_QUERY, &token);
    return {token, CloseHandle};
}

std::vector<std::byte> token_info(HANDLE token, TOKEN_INFORMATION_CLASS kind) {
    DWORD size{};
    GetTokenInformation(token, kind, nullptr, 0, &size);
    if (!size || size > 65536) return {};
    std::vector<std::byte> buffer(size);
    if (!GetTokenInformation(token, kind, buffer.data(), size, &size)) return {};
    return buffer;
}

std::optional<DWORD> integrity(HANDLE token) {
    const auto data = token_info(token, TokenIntegrityLevel);
    if (data.empty()) return {};
    auto sid = reinterpret_cast<const TOKEN_MANDATORY_LABEL*>(data.data())->Label.Sid;
    if (!IsValidSid(sid) || !*GetSidSubAuthorityCount(sid)) return {};
    return *GetSidSubAuthority(sid, *GetSidSubAuthorityCount(sid) - 1);
}

bool allowed_process(HANDLE process, PSID expected_user, DWORD maximum_integrity) {
    PROCESS_PROTECTION_LEVEL_INFORMATION protection{};
    if (!GetProcessInformation(process, ProcessProtectionLevelInfo, &protection, sizeof(protection)) ||
        protection.ProtectionLevel != PROTECTION_LEVEL_NONE) return false;
    const auto token = process_token(process);
    if (!token) return false;
    const auto user = token_info(token.get(), TokenUser);
    const auto level = integrity(token.get());
    return !user.empty() && level && *level <= maximum_integrity &&
           EqualSid(expected_user, reinterpret_cast<const TOKEN_USER*>(user.data())->User.Sid);
}

bool denied(HRESULT code) {
    return code == E_ACCESSDENIED || code == HRESULT_FROM_WIN32(ERROR_PRIVILEGE_NOT_HELD);
}

Reading read_desktop(IVirtualDesktopManager& provider, HWND window,
                     const std::atomic<std::uint64_t>& wanted, std::uint64_t revision) {
    Reading r;
    GUID id{};
    BOOL current{};
    r.guid_code = provider.GetWindowDesktopId(window, &id);
    if (wanted.load() != revision) return r;
    r.current_code = provider.IsWindowOnCurrentVirtualDesktop(window, &current);
    r.denied = denied(r.guid_code) || denied(r.current_code);
    if (r.guid_code == S_OK && !IsEqualGUID(id, GUID_NULL)) {
        r.guid.emplace();
        static_assert(sizeof(id) == sizeof(NativeDesktopId));
        std::memcpy(r.guid->data(), &id, sizeof(id));
    }
    if (r.current_code == S_OK) r.current = current != FALSE;
    return r;
}

struct Handles {
    std::array<HWND, 2048> items{};
    size_t count{};
};

BOOL CALLBACK collect(HWND window, LPARAM data) noexcept {
    auto& list = *reinterpret_cast<Handles*>(data);
    if (list.count == list.items.size()) return FALSE;
    list.items[list.count++] = window;
    return TRUE;
}

struct MonitorRead {
    Snapshot& snapshot;
    std::map<HMONITOR, unsigned> handles;
    static BOOL CALLBACK collect(HMONITOR monitor, HDC, LPRECT, LPARAM data) noexcept {
        auto& scan = *reinterpret_cast<MonitorRead*>(data);
        try {
            if (scan.snapshot.monitors.size() == 64) return FALSE;
            MONITORINFOEXW info{};
            info.cbSize = sizeof(info);
            if (!GetMonitorInfoW(monitor, &info)) return FALSE;
            UINT x{}, y{};
            std::optional<UINT> dpi;
            if (GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &x, &y) == S_OK && x && x == y) dpi = x;
            scan.snapshot.monitors.push_back({info.szDevice, info.rcMonitor, dpi,
                (info.dwFlags & MONITORINFOF_PRIMARY) != 0});
            scan.handles.emplace(monitor, static_cast<unsigned>(scan.snapshot.monitors.size()));
            return TRUE;
        } catch (...) {
            return FALSE;
        }
    }
};

struct Inspected {
    HWND handle{}, owner{};
    DWORD pid{}, tid{};
    ULONG_PTR atom{};
    UniqueHandle process{nullptr, CloseHandle};
    WindowRow row;
};

bool same_window(const Inspected& w) {
    DWORD pid{}, exit{};
    return GetWindowThreadProcessId(w.handle, &pid) == w.tid && pid == w.pid &&
           GetClassLongPtrW(w.handle, GCW_ATOM) == w.atom &&
           GetExitCodeProcess(w.process.get(), &exit) && exit == STILL_ACTIVE;
}

std::optional<Inspected> inspect(HWND window, Snapshot& snapshot, const MonitorRead& monitors,
                                 PSID user, DWORD level) {
    Inspected w;
    w.handle = window;
    w.tid = GetWindowThreadProcessId(window, &w.pid);
    if (!w.tid) { ++snapshot.vanished; return {}; }
    wchar_t name[256]{};
    if (w.pid == GetCurrentProcessId() || !IsWindowVisible(window) ||
        GetAncestor(window, GA_ROOT) != window) { ++snapshot.skipped; return {}; }
    if (!GetClassNameW(window, name, static_cast<int>(std::size(name)))) {
        ++snapshot.vanished;
        return {};
    }
    const bool shell = window == GetShellWindow() || window == GetDesktopWindow() ||
        !std::wcscmp(name, L"Shell_TrayWnd") || !std::wcscmp(name, L"Shell_SecondaryTrayWnd") ||
        !std::wcscmp(name, L"WorkerW") || !std::wcscmp(name, L"Progman");
    SetLastError(ERROR_SUCCESS);
    const auto style = GetWindowLongPtrW(window, GWL_EXSTYLE);
    if (!style && GetLastError() != ERROR_SUCCESS) { ++snapshot.restricted; return {}; }
    // Apply the 01A top-level filter. Cloak and ownership are observed facts
    // for metadata, so they do not participate in this preview eligibility rule.
    if (!preview::eligible({true, true, false, shell, false, (style & WS_EX_TOOLWINDOW) != 0,
                            (style & WS_EX_NOACTIVATE) != 0, false, false})) {
        ++snapshot.skipped;
        return {};
    }
    w.process.reset(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, w.pid));
    DWORD affinity{};
    if (!w.process || !allowed_process(w.process.get(), user, level) ||
        (GetWindowDisplayAffinity(window, &affinity) && affinity != WDA_NONE)) {
        ++snapshot.restricted;
        return {};
    }
    w.atom = GetClassLongPtrW(window, GCW_ATOM);
    if (!w.atom || !same_window(w)) { ++snapshot.vanished; return {}; }
    DWORD cloak{};
    if (DwmGetWindowAttribute(window, DWMWA_CLOAKED, &cloak, sizeof(cloak)) == S_OK)
        w.row.cloaked = cloak != 0;
    WINDOWPLACEMENT placement{};
    placement.length = sizeof(placement);
    if (GetWindowPlacement(window, &placement)) {
        w.row.show = IsIconic(window) ? Show::minimized
            : IsZoomed(window) ? Show::maximized : Show::normal;
    }
    SetLastError(ERROR_SUCCESS);
    w.owner = GetWindow(window, GW_OWNER);
    if (!w.owner && GetLastError() == ERROR_SUCCESS) w.row.owner = Owner::none;
    if (const auto it = monitors.handles.find(MonitorFromWindow(window, MONITOR_DEFAULTTONULL));
        it != monitors.handles.end()) w.row.monitor = it->second;
    w.row.fixture = std::wcscmp(name, fixture_class) == 0;
    w.row.dialog = std::wcscmp(name, L"#32770") == 0;
    return w;
}
} // namespace

bool standard_user() {
    const auto token = process_token(GetCurrentProcess());
    if (!token) return false;
    const auto level = integrity(token.get());
    TOKEN_ELEVATION elevation{};
    DWORD size{};
    return level && *level < SECURITY_MANDATORY_HIGH_RID &&
           GetTokenInformation(token.get(), TokenElevation, &elevation, sizeof(elevation), &size) &&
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
    return info.Level == 1 && info.Data.WTSInfoExLevel1.SessionState == WTSActive &&
           info.Data.WTSInfoExLevel1.SessionFlags == WTS_SESSIONSTATE_UNLOCK;
}

Snapshot observe(Stamp stamp, HRESULT apartment, const std::atomic<std::uint64_t>& wanted) {
    const auto start = Clock::now();
    Snapshot snapshot;
    snapshot.stamp = stamp;
    const auto cancelled = [&] { return wanted.load() != stamp.revision; };
    if (cancelled() || !readable_session()) { snapshot.partial = true; return snapshot; }
    MonitorRead monitors{snapshot, {}};
    snapshot.monitors_complete = EnumDisplayMonitors(nullptr, nullptr, MonitorRead::collect,
        reinterpret_cast<LPARAM>(&monitors)) && !snapshot.monitors.empty() &&
        std::ranges::all_of(snapshot.monitors, [](const auto& m) { return m.dpi.has_value(); });
    ComPtr<IVirtualDesktopManager> provider;
    snapshot.provider_code = SUCCEEDED(apartment)
        ? CoCreateInstance(CLSID_VirtualDesktopManager, nullptr, CLSCTX_INPROC_SERVER,
                           IID_PPV_ARGS(provider.GetAddressOf()))
        : apartment;
    snapshot.provider = provider ? Capability::available : Capability::unavailable;
    const auto token = process_token(GetCurrentProcess());
    const auto user = token ? token_info(token.get(), TokenUser) : std::vector<std::byte>{};
    const auto level = token ? integrity(token.get()) : std::nullopt;
    if (user.empty() || !level) { snapshot.partial = true; return snapshot; }
    const auto sid = reinterpret_cast<const TOKEN_USER*>(user.data())->User.Sid;
    Handles handles;
    snapshot.partial = !EnumWindows(collect, reinterpret_cast<LPARAM>(&handles));
    std::vector<Inspected> inspected;
    for (size_t i = 0; i < handles.count; ++i) {
        if (cancelled()) return snapshot;
        auto w = inspect(handles.items[i], snapshot, monitors, sid, *level);
        if (!w) continue;
        if (inspected.size() == 256) { snapshot.partial = true; break; }
        if (cancelled()) return snapshot;
        if (provider) w->row.reading = read_desktop(*provider.Get(), w->handle, wanted, stamp.revision);
        if (!same_window(*w)) { ++snapshot.vanished; continue; }
        w->row.id = {stamp.revision, static_cast<unsigned>(inspected.size() + 1)};
        inspected.push_back(std::move(*w));
    }
    if (cancelled() || !readable_session()) {
        Snapshot withheld;
        withheld.stamp = stamp;
        withheld.partial = true;
        return withheld;
    }
    std::map<HWND, WindowInstanceId> identities;
    for (const auto& w : inspected)
        if (same_window(w)) identities.emplace(w.handle, w.row.id);
    for (auto& w : inspected) {
        if (!identities.contains(w.handle)) { ++snapshot.vanished; continue; }
        if (const auto owner = identities.find(w.owner); owner != identities.end() &&
            GetWindow(w.handle, GW_OWNER) == w.owner) {
            w.row.owner = Owner::observed;
            w.row.owner_id = owner->second;
        }
        snapshot.windows.push_back(std::move(w.row));
    }
    check_coherence(snapshot.windows);
    if (provider && !snapshot.windows.empty() &&
        std::ranges::none_of(snapshot.windows, [](const auto& w) {
            return w.reading.guid_code == S_OK || w.reading.current_code == S_OK;
        })) snapshot.provider = Capability::unavailable;
    snapshot.elapsed = std::chrono::duration_cast<std::chrono::microseconds>(Clock::now() - start);
    return snapshot;
}

struct Observer::Mailbox {
    UniqueHandle wake{CreateEventW(nullptr, FALSE, FALSE, nullptr), CloseHandle};
    UniqueHandle ready{CreateEventW(nullptr, TRUE, FALSE, nullptr), CloseHandle};
    std::mutex mutex;
    std::optional<Stamp> request;
    std::optional<Snapshot> result;
    bool stop{};
    std::atomic<std::uint64_t> wanted{};

    void run() {
        const auto apartment = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
        const HANDLE event = wake.get();
        for (;;) {
            const auto wait = MsgWaitForMultipleObjectsEx(1, &event, INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
            if (wait == WAIT_FAILED) break;
            if (wait == WAIT_OBJECT_0 + 1) {
                MSG msg{};
                while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&msg);
                continue;
            }
            std::optional<Stamp> job;
            {
                std::lock_guard lock(mutex);
                if (stop) break;
                job = std::exchange(request, std::nullopt);
            }
            if (!job) continue;
            Snapshot value;
            try {
                value = observe(*job, apartment, wanted);
            } catch (...) {
                value.stamp = *job;
                value.partial = true;
            }
            std::lock_guard lock(mutex);
            if (!stop && wanted.load() == job->revision) {
                result = std::move(value);
                SetEvent(ready.get());
            }
        }
        if (SUCCEEDED(apartment)) CoUninitialize();
    }
};

Observer::Observer() : mailbox_(std::make_shared<Mailbox>()) {
    if (!mailbox_->wake || !mailbox_->ready) return;
    try {
        thread_ = std::thread([mailbox = mailbox_] { mailbox->run(); });
    } catch (const std::system_error&) {
        // The panel can still show a degraded state and run the pure demo.
    }
}

Observer::~Observer() {
    if (!thread_.joinable()) return;
    {
        std::lock_guard lock(mailbox_->mutex);
        mailbox_->stop = true;
        mailbox_->wanted.store(0);
    }
    SetEvent(mailbox_->wake.get());
    // COM has no cancellation contract here. A stuck worker owns only this
    // mailbox and process-local resources, never a window or a UI callback.
    if (WaitForSingleObject(thread_.native_handle(), 150) == WAIT_OBJECT_0) thread_.join();
    else thread_.detach();
}

bool Observer::available() const { return thread_.joinable(); }
HANDLE Observer::ready() const { return available() ? mailbox_->ready.get() : nullptr; }

void Observer::request(Stamp stamp) {
    if (!available()) return;
    std::lock_guard lock(mailbox_->mutex);
    mailbox_->wanted.store(stamp.revision);
    mailbox_->request = stamp;
    SetEvent(mailbox_->wake.get());
}

void Observer::invalidate(Stamp stamp) {
    std::lock_guard lock(mailbox_->mutex);
    mailbox_->wanted.store(stamp.revision);
    mailbox_->request.reset();
    mailbox_->result.reset();
    if (mailbox_->ready) ResetEvent(mailbox_->ready.get());
}

std::optional<Snapshot> Observer::take() {
    std::lock_guard lock(mailbox_->mutex);
    ResetEvent(mailbox_->ready.get());
    return std::exchange(mailbox_->result, std::nullopt);
}
} // namespace workspace
