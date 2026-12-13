#include "snapshot.hpp"

namespace observation {
namespace {
BOOL CALLBACK collect(HWND w, LPARAM param) noexcept {
    try {
        auto& rows = reinterpret_cast<Snapshot*>(param)->rows;
        if (rows.try_emplace(key(w)).second) return TRUE;
        SetLastError(ERROR_RETRY);
    } catch (...) { SetLastError(ERROR_OUTOFMEMORY); }
    return FALSE;
}

Observation inspect(HWND w) {
    Observation o;
    DWORD pid{};
    auto tid = GetWindowThreadProcessId(w,&pid);
    if (!tid || !pid) { o.error = GetLastError(); return o; }
    o.own = pid == GetCurrentProcessId();
    const auto atom = GetClassLongPtrW(w,GCW_ATOM);
    if (!atom) o.error = GetLastError();
    else {
        std::unique_ptr<void,decltype(&CloseHandle)> process(
            OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,FALSE,pid),CloseHandle);
        FILETIME birth{}, exit{}, kernel{}, user{};
        if (process && GetProcessTimes(process.get(),&birth,&exit,&kernel,&user)) {
            o.identity = {pid,tid,(Id{birth.dwHighDateTime} << 32) | birth.dwLowDateTime,atom};
            o.access = Access::known;
        } else {
            o.error = GetLastError();
            if (o.error == ERROR_ACCESS_DENIED) o.access = Access::denied;
        }
    }
    o.synthetic = marker(w);
    if (auto root = GetAncestor(w,GA_ROOT)) o.root = root == w;
    SetLastError(0);
    auto owner = GetWindow(w,GW_OWNER);
    if (owner || !GetLastError()) o.owner = key(owner);
    SetLastError(0);
    auto style = GetWindowLongPtrW(w,GWL_EXSTYLE);
    if (style || !GetLastError()) {
        o.tool = (style & WS_EX_TOOLWINDOW) != 0;
        o.noActivate = (style & WS_EX_NOACTIVATE) != 0;
    }
    o.visible = IsWindowVisible(w) != FALSE;
    DWORD cloak{};
    if (SUCCEEDED(DwmGetWindowAttribute(w,DWMWA_CLOAKED,&cloak,sizeof(cloak)))) o.cloak = cloak;
    WINDOWPLACEMENT p{};
    p.length = sizeof(p);
    if (GetWindowPlacement(w,&p)) {
        const bool iconic = IsIconic(w) != FALSE, zoomed = IsZoomed(w) != FALSE;
        if (iconic && p.showCmd == SW_SHOWMINIMIZED) o.show = Show::minimized;
        else if (!iconic && zoomed && p.showCmd == SW_SHOWMAXIMIZED) o.show = Show::maximized;
        else if (!iconic && !zoomed && p.showCmd == SW_SHOWNORMAL) o.show = Show::normal;
    }
    RECT r{};
    if (GetWindowRect(w,&r)) o.bounds = Rect{r.left,r.top,r.right,r.bottom};
    DWORD endPid{};
    if (GetWindowThreadProcessId(w,&endPid) != tid || endPid != pid ||
        GetClassLongPtrW(w,GCW_ATOM) != atom) {
        o = {};
        o.access = Access::unstable;
    }
    return o;
}

// Independent walk, no calls to inspect(), eligibility(), or the reducer.
BOOL CALLBACK compare(HWND w, LPARAM data) noexcept {
    auto& a = *reinterpret_cast<Audit*>(data);
    ++a.total;
    const auto tag = marker(w);
    if (tag) ++a.synthetic;
    DWORD pid{};
    const bool probe = key(w) == a.probe && GetWindowThreadProcessId(w,&pid) && pid == a.expectedPid;
    auto i = a.registry.rows.find(key(w));
    if (i == a.registry.rows.end()) {
        if (probe) a.match = Audit::Match::different;
        ++a.missing;
        if (tag) ++a.syntheticDiff;
        return TRUE;
    }
    const auto& f = i->second.facts;
    RECT r{};
    DWORD cloak{};
    const bool gotRect = GetWindowRect(w,&r) != FALSE;
    const bool gotCloak = SUCCEEDED(DwmGetWindowAttribute(w,DWMWA_CLOAKED,&cloak,sizeof(cloak)));
    const Show show = IsIconic(w) ? Show::minimized : IsZoomed(w) ? Show::maximized : Show::normal;
    SetLastError(0);
    const auto owner = GetWindow(w,GW_OWNER);
    const bool gotOwner = owner || !GetLastError();
    const bool diff = (f.visible && *f.visible != (IsWindowVisible(w) != FALSE)) ||
        (gotRect && f.bounds && *f.bounds != Rect{r.left,r.top,r.right,r.bottom}) ||
        (gotCloak && f.cloak && *f.cloak != cloak) || (gotOwner && f.owner && *f.owner != key(owner)) ||
        (f.show && *f.show != show) || f.synthetic != tag;
    if (diff) { ++a.different; if (tag) ++a.syntheticDiff; }
    const bool unknown = !gotRect || !gotCloak || !gotOwner || !f.complete();
    if (probe) {
        a.match = diff ? Audit::Match::different : unknown ? Audit::Match::unknown :
                  f.identity.pid == pid ? Audit::Match::equal : Audit::Match::different;
    }
    if (unknown) {
        ++a.unknown;
        if (tag) ++a.syntheticUnknown;
    }
    return TRUE;
}
}

Snapshot inspectDesktop() {
    Snapshot s;
    if (!EnumWindows(collect,reinterpret_cast<LPARAM>(&s))) {
        s.complete = false;
        s.error = GetLastError();
        return s;
    }
    for (auto& [id,row] : s.rows) {
        row = inspect(reinterpret_cast<HWND>(id));
        // Enumeration succeeded. A single vanishing HWND does not invalidate
        // fingerprints revalidated on unrelated rows.
        if (row.error == ERROR_INVALID_WINDOW_HANDLE) row.access = Access::unstable;
    }
    if (auto w = GetForegroundWindow()) s.foreground = key(w);
    return s;
}
void Audit::run() {
    complete = EnumWindows(compare,reinterpret_cast<LPARAM>(this)) != FALSE;
    if (!complete) return;
    auto foreground = GetForegroundWindow();
    if (!foreground || !registry.foreground) ++unknown;
    else different += *registry.foreground != key(foreground);
    for (const auto& [id,row] : registry.rows) {
        if (!row.facts.synthetic) continue;
        if (marker(reinterpret_cast<HWND>(id)) != row.facts.synthetic) ++syntheticDiff;
    }
}
}
