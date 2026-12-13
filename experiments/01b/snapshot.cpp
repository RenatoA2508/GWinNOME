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
    Span scope{Stage::inspect};

    Observation o;
    DWORD pid{};
    const auto begin = stamp();
    count(Stage::threadId);
    auto tid = GetWindowThreadProcessId(w,&pid);
    if (!tid || !pid) { o.error = GetLastError(); return o; }
    o.own = pid == GetCurrentProcessId();
    count(Stage::atom);
    const auto atom = GetClassLongPtrW(w,GCW_ATOM);
    if (!atom) o.error = GetLastError();
    else {
        auto close = [](HANDLE h) noexcept {
            Span elapsed{Stage::close};
            CloseHandle(h);
        };
        auto started = stamp();
        auto raw = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,FALSE,pid);
        auto error = raw ? 0 : GetLastError();
        cost(Stage::open).sample(started,stamp());
        std::unique_ptr<void,decltype(close)> process(raw,close);
        FILETIME birth{}, exit{}, kernel{}, user{};
        bool known = false;
        if (process) {
            Span elapsed{Stage::times};
            known = GetProcessTimes(process.get(),&birth,&exit,&kernel,&user) != FALSE;
            if (!known) error = GetLastError();
        }
        if (known) {
            o.identity = {pid,tid,(Id{birth.dwHighDateTime} << 32) | birth.dwLowDateTime,atom};
            o.access = Access::known;
        } else {
            o.error = error;
            if (error == ERROR_ACCESS_DENIED) {
                count(process ? Stage::timesDenied : Stage::openDenied);
                o.access = Access::denied;
            } else count(Stage::otherDenied);
        }
    }
    cost(Stage::identity).sample(begin,stamp());
    count(Stage::marker);
    o.synthetic = marker(w);
    count(Stage::root);
    if (auto root = GetAncestor(w,GA_ROOT)) o.root = root == w;
    SetLastError(0);
    count(Stage::owner);
    auto owner = GetWindow(w,GW_OWNER);
    if (owner || !GetLastError()) o.owner = key(owner);
    SetLastError(0);
    count(Stage::style);
    auto style = GetWindowLongPtrW(w,GWL_EXSTYLE);
    if (style || !GetLastError()) {
        o.tool = (style & WS_EX_TOOLWINDOW) != 0;
        o.noActivate = (style & WS_EX_NOACTIVATE) != 0;
    }
    count(Stage::visible);
    o.visible = IsWindowVisible(w) != FALSE;
    DWORD cloak{};
    {
        Span elapsed{Stage::dwm};
        if (SUCCEEDED(DwmGetWindowAttribute(w,DWMWA_CLOAKED,&cloak,sizeof(cloak)))) o.cloak = cloak;
    }
    WINDOWPLACEMENT p{};
    p.length = sizeof(p);
    count(Stage::placement);
    if (GetWindowPlacement(w,&p)) {
        count(Stage::iconic);
        count(Stage::zoomed);
        const bool iconic = IsIconic(w) != FALSE, zoomed = IsZoomed(w) != FALSE;
        if (iconic && p.showCmd == SW_SHOWMINIMIZED) o.show = Show::minimized;
        else if (!iconic && zoomed && p.showCmd == SW_SHOWMAXIMIZED) o.show = Show::maximized;
        else if (!iconic && !zoomed && p.showCmd == SW_SHOWNORMAL) o.show = Show::normal;
    }
    RECT r{};
    count(Stage::rect);
    if (GetWindowRect(w,&r)) o.bounds = Rect{r.left,r.top,r.right,r.bottom};
    DWORD endPid{};
    count(Stage::threadId);
    if (GetWindowThreadProcessId(w,&endPid) != tid || endPid != pid ||
        (count(Stage::atom),GetClassLongPtrW(w,GCW_ATOM)) != atom) {
        o = {};
        o.access = Access::unstable;
    }
    return o;
}

// Independent walk, no calls to inspect(), eligibility(), or the reducer.
BOOL CALLBACK compare(HWND w, LPARAM data) noexcept {
    auto& a = *reinterpret_cast<Audit*>(data);
    try {
        if (!a.visited.insert(key(w)).second) { ++a.duplicateKeys; return TRUE; }
    } catch (...) { SetLastError(ERROR_OUTOFMEMORY); return FALSE; }
    ++a.total;
    const auto tag = marker(w);
    if (tag) ++a.synthetic;
    DWORD pid{};
    auto tid = GetWindowThreadProcessId(w,&pid);
    const bool probe = key(w) == a.probe && tid && pid == a.expectedPid;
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
    const auto atom = GetClassLongPtrW(w,GCW_ATOM);
    FILETIME creation{}, exit{}, kernel{}, user{};
    std::unique_ptr<void,decltype(&CloseHandle)> handle(
        pid ? OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,FALSE,pid) : nullptr,CloseHandle);
    DWORD finalPid{};
    const bool identityKnown = tid && atom && handle &&
        GetProcessTimes(handle.get(),&creation,&exit,&kernel,&user) &&
        GetWindowThreadProcessId(w,&finalPid) == tid && finalPid == pid &&
        GetClassLongPtrW(w,GCW_ATOM) == atom && f.access == Access::known;
    const bool identityChanged = identityKnown && f.identity != Fingerprint{
        pid,tid,(Id{creation.dwHighDateTime}<<32)|creation.dwLowDateTime,atom};
    a.identityDiff += identityChanged;
    a.identityUnknown += !identityKnown;
    const auto root = GetAncestor(w,GA_ROOT);
    SetLastError(0);
    const auto style = GetWindowLongPtrW(w,GWL_EXSTYLE);
    const bool gotStyle = style || !GetLastError();
    const bool styleChanged = (root && f.root && *f.root != (root == w)) ||
        (gotStyle && f.tool && *f.tool != !!(style & WS_EX_TOOLWINDOW)) ||
        (gotStyle && f.noActivate && *f.noActivate != !!(style & WS_EX_NOACTIVATE));
    const bool visibleChanged = f.visible && *f.visible != (IsWindowVisible(w) != FALSE);
    const bool rectChanged = gotRect && f.bounds && *f.bounds != Rect{r.left,r.top,r.right,r.bottom};
    const bool cloakChanged = gotCloak && f.cloak && *f.cloak != cloak;
    const bool ownerChanged = gotOwner && f.owner && *f.owner != key(owner);
    const bool showChanged = f.show && *f.show != show;
    a.styleDiff += styleChanged;
    a.visibilityDiff += visibleChanged;
    a.boundsDiff += rectChanged;
    a.cloakDiff += cloakChanged;
    a.ownerDiff += ownerChanged;
    a.showDiff += showChanged;
    const bool diff = identityChanged || styleChanged || visibleChanged || rectChanged ||
        cloakChanged || ownerChanged || showChanged || f.synthetic != tag;
    if (diff) { ++a.different; if (tag || f.synthetic) ++a.syntheticDiff; }
    const bool unknown = !identityKnown || !root || !gotStyle || !gotRect || !gotCloak || !gotOwner || !f.complete();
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
    Span elapsed{Stage::desktop};
    Snapshot s;
    const auto start = stamp();
    s.complete = EnumWindows(collect,reinterpret_cast<LPARAM>(&s)) != FALSE;
    if (!s.complete) s.error = GetLastError();
    cost(Stage::enumerate).sample(start,stamp());
    if (!s.complete) {
        return s;
    }
    for (auto& [id,row] : s.rows) {
        row = inspect(reinterpret_cast<HWND>(id));
        // Enumeration succeeded. A single vanishing HWND does not invalidate
        // fingerprints revalidated on unrelated rows.
        if (row.error == ERROR_INVALID_WINDOW_HANDLE) row.access = Access::unstable;
    }
    count(Stage::foreground);
    if (auto w = GetForegroundWindow()) s.foreground = key(w);
    return s;
}
std::optional<Key> LocalReader::foreground() const {
    count(Stage::foreground);
    if (auto w = GetForegroundWindow()) return key(w);
    return {};
}

Snapshot LocalReader::read(const Selection& selection) const {
    Snapshot s;
    if (selection.membership) {
        // An event alone cannot admit an HWND. Only check the requested keys.
        s.absent = selection.keys;
        Span elapsed{Stage::membership};
        auto visit = [](HWND w,LPARAM data) noexcept -> BOOL {
            reinterpret_cast<Snapshot*>(data)->absent.erase(key(w));
            return TRUE;
        };
        s.complete = EnumWindows(visit,reinterpret_cast<LPARAM>(&s)) != FALSE;
        if (!s.complete) { s.error = GetLastError(); return s; }
    }
    for (auto k : selection.keys)
        if (!s.absent.contains(k)) s.rows.emplace(k,inspect(reinterpret_cast<HWND>(k)));
    s.foreground = foreground();
    return s;
}

void Audit::run() {
    Span elapsed{Stage::audit};
    complete = EnumWindows(compare,reinterpret_cast<LPARAM>(this)) != FALSE;
    if (!complete) return;
    auto foreground = GetForegroundWindow();
    if (!foreground || !registry.foreground) ++unknown;
    else if (*registry.foreground != key(foreground)) {
        ++different;
        ++focusDiff;
        auto prior = registry.rows.find(*registry.foreground);
        if (marker(foreground) || (prior != registry.rows.end() && prior->second.facts.synthetic))
            ++syntheticDiff;
    }
    std::set<Id> tokens, tags;
    for (const auto& [id,row] : registry.rows) {
        auto tag = row.facts.synthetic;
        if (!visited.contains(id)) {
            ++extra;
            if (tag) ++syntheticDiff;
        }
        if (row.token.instance && !tokens.insert(row.token.instance).second) ++duplicateTokens;
        if (tag && !tags.insert(tag).second) { ++duplicateTags; ++syntheticDiff; }
    }
}
}
