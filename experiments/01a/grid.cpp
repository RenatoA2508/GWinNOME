#include "native.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <memory>
#include <oleacc.h>
#include <psapi.h>
#include <shellapi.h>
#include <string_view>

using namespace preview;

namespace {
constexpr UINT reconcile = WM_APP + 1;
constexpr UINT cycle_step = WM_APP + 2;
struct Options {
    std::vector<std::pair<DWORD, unsigned long long>> sources;
    std::filesystem::path log;
    unsigned cycles{};
    bool hidden{}, observe_minimized{};
};

bool options(int argc, wchar_t** argv, Options& opt) {
    for (int i = 1; i < argc; ++i) {
        const std::wstring_view arg(argv[i]);
        if (arg == L"--hidden") opt.hidden = true;
        else if (arg == L"--observe-minimized") opt.observe_minimized = true;
        else if (arg == L"--log" && i+1 < argc) opt.log = argv[++i];
        else if (arg == L"--cycles" && i+1 < argc) {
            const std::wstring_view n(argv[++i]);
            if (n == L"30") opt.cycles = 30;
            else if (n == L"100") opt.cycles = 100;
            else if (n == L"1000") opt.cycles = 1000;
            else return false;
            opt.hidden = true;
        } else {
            wchar_t* end{};
            const DWORD pid = std::wcstoul(argv[i], &end, 10);
            if (!pid || *end != L':') return false;
            const auto birth = std::wcstoull(end+1, &end, 10);
            if (!birth || *end || opt.sources.size() == 20) return false;
            for (auto key : opt.sources) if (key.first == pid) return false;
            opt.sources.emplace_back(pid, birth);
        }
    }
    const auto n = opt.sources.size();
    return n == 1 || n == 5 || n == 10 || n == 20;
}

struct Slot {
    explicit Slot(HWND host) : thumbnail(host) {}
    Identity id;
    Session session;
    Thumbnail thumbnail;
    Inspection info;
    Status state{Status::empty};
    Box box;
    bool dead{}, dirty{true};
    DWORD event{};
};

const wchar_t* label(Status state) {
    switch (state) {
    case Status::restricted: return L"Protected / Protegida";
    case Status::unknown_affinity: return L"Unknown affinity / Afinidad desconocida";
    case Status::minimized: return L"Minimized / Minimizada";
    case Status::hidden: return L"Hidden / Oculta";
    case Status::api_error: return L"API error";
    case Status::submitted: return L"DWM";
    default: return L"Unavailable / No disponible";
    }
}

class Grid;
Grid* grid{};
void CALLBACK changed(HWINEVENTHOOK, DWORD, HWND, LONG, LONG, DWORD, DWORD);

class Grid {
public:
    Grid(HWND host, const Options& opt) : host_(host), opt_(opt), enabled_(!opt.hidden) {}
    bool start() {
        constexpr std::pair<DWORD,DWORD> ranges[] = {
            {EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE},
            {EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE},
            {EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND},
            {EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED}
        };
        for (size_t i = 0; i < hooks_.size(); ++i) {
            if (auto e = hooks_[i].install(ranges[i].first, ranges[i].second, changed)) {
                debug_error(e);
                return false;
            }
        }
        if (!opt_.log.empty()) {
            log_.open(opt_.log);
            detail_.open(opt_.log.wstring() + L".sources.csv");
            log_ << "Us,Event,Cycle,Registered,Released,Invalidated,Outstanding,Submitted,PendingRelease,"
                    "FailedRegister,FailedUpdate,FailedRelease,Active,Protected,Unknown,Minimized,Excluded,"
                    "EnumUs,InventoryEligibilityUs,TrackingUs,RegisterUs,PropertyUs,PropertyCalls,"
                    "Handles,GDI,USER,WorkingSetBytes,PrivateBytes\n";
            detail_ << "Us,Slot,WinEvent,Reason,Minimized,Protection,Affinity,AffinityError,State,"
                       "Operation,Error,CleanupError,RegisterUs,PropertyUs,SourceW,SourceH,DestW,DestH,MinimizeProbe\n";
            if (!log_ || !detail_) return false;
        }
        std::vector<Entry> inventory;
        if (auto e = enumerate(inventory, notes_, true)) { debug_error(e); return false; }
        for (auto [pid, birth] : opt_.sources) {
            auto slot = std::make_unique<Slot>(host_);
            for (const auto& entry : inventory) {
                if (entry.id.pid != pid || entry.id.process_start != birth) continue;
                wchar_t cls[128]{};
                if (!GetClassNameW(entry.id.hwnd, cls, 128)) continue;
                if (!std::wcscmp(cls, L"GWinNOME.01A.Counter") || !std::wcscmp(cls, protected_class)) {
                    slot->id = entry.id;
                    break;
                }
            }
            slots_.push_back(std::move(slot));
        }
        return true;
    }
    void event(DWORD event, HWND hwnd) {
        for (auto& slot : slots_) {
            if (slot->id.hwnd != hwnd || slot->dead) continue;
            slot->dead = event == EVENT_OBJECT_DESTROY;
            slot->event = event;
            slot->dirty = true;
            if (!posted_) posted_ = PostMessageW(host_, reconcile, 0, 0) != FALSE;
        }
    }
    void dispatch() { posted_ = false; sync("source", false); }
    void toggle() { enabled_ = !enabled_; sync(enabled_ ? "show" : "hide"); }
    void step() {
        toggle();
        if ((enabled_ ? slots_.size() : 0) != submitted_) failed = true;
        if (!enabled_) ++cycles_;
        if (failed || cycles_ == opt_.cycles) PostMessageW(host_, WM_CLOSE, 0, 0);
        else PostMessageW(host_, cycle_step, 0, 0);
    }
    void sync(const char* event, bool all = true, bool hide = false) {
        RECT client{};
        GetClientRect(host_, &client);
        const int n = static_cast<int>(slots_.size());
        const bool display = enabled_ && !hide && IsWindowVisible(host_) && !IsIconic(host_);
        for (int i = 0; i < n; ++i) {
            auto& s = *slots_[i];
            if (!all && !s.dirty) continue;
            s.dirty = false;
            s.box = grid_cell(i, n, {0, 0, client.right, client.bottom});
            const auto begin = Clock::now();
            s.info = s.id.hwnd && !s.dead ? inspect(s.id.hwnd, true) : Inspection{};
            if (s.dead) s.info.reason = Reason::destroyed;
            if (!(s.info.id == s.id) && s.info.id.hwnd) s.dead = true;
            tracking_us_ += elapsed_us(begin);
            auto wanted = !display ? Status::hidden :
                (s.dead ? Status::unavailable : s.info.status);
            // An operator can test a pre-existing synthetic relationship across minimization.
            // Reinspection above still withdraws protected, unknown or replaced sources.
            if (opt_.observe_minimized && wanted == Status::minimized && s.session.bound())
                wanted = Status::ready;
            auto result = s.session.sync(s.thumbnail, reinterpret_cast<Source>(s.id.hwnd), wanted, s.box);
            s.state = result.status;
            debug_error(result.error);
            debug_error(result.cleanup_error);
            if (result.cleanup_error) { failed = true; PostMessageW(host_, WM_CLOSE, 0, 0); }
            if (detail_.is_open()) {
                auto error = result.error ? result.error : s.info.error;
                auto op = error.operation ? error.operation : L"";
                detail_ << elapsed_us(start_) << ',' << i+1 << ',' << s.event << ','
                        << static_cast<int>(s.info.reason) << ',' << s.info.minimized << ','
                        << static_cast<int>(s.info.protection) << ',' << s.info.affinity << ','
                        << s.info.affinity_error << ',' << static_cast<int>(s.state) << ',';
                for (; *op; ++op) detail_.put(static_cast<char>(*op)); // Fixed ASCII API names
                detail_ << ',' << error.code << ','
                        << result.cleanup_error.code << ',' << s.thumbnail.last_register_us << ','
                        << s.thumbnail.last_update_us << ',' << s.thumbnail.last_source_size.width << ','
                        << s.thumbnail.last_source_size.height << ',' << s.thumbnail.last_destination.width << ','
                        << s.thumbnail.last_destination.height << ',' << opt_.observe_minimized << '\n';
            }
            s.event = 0;
        }
        record(event);
        InvalidateRect(host_, nullptr, TRUE);
    }
    void paint(HDC dc) const {
        for (const auto& slot : slots_) {
            if (slot->state == Status::submitted) continue;
            auto b = slot->box;
            RECT rect{b.x,b.y,b.x+b.width,b.y+b.height};
            DrawTextW(dc, label(slot->state), -1, &rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        }
    }
    bool failed{};
private:
    HWND host_;
    const Options& opt_;
    bool enabled_, posted_{};
    std::vector<std::unique_ptr<Slot>> slots_;
    std::array<EventHook,4> hooks_;
    std::ofstream log_, detail_;
    Clock::time_point start_{Clock::now()};
    InventoryNotes notes_;
    long long tracking_us_{};
    unsigned cycles_{}, submitted_{};

    void record(const char* event) {
        uint64_t reg{}, rel{}, inv{}, fr{}, fu{}, fl{}, calls{};
        long long reg_us{}, prop_us{};
        unsigned active{}, protected_count{}, unknown{}, minimized{}, excluded{}, pending{};
        submitted_ = 0;
        for (const auto& slot : slots_) {
            const auto& s = *slot;
            const auto& t = s.thumbnail;
            reg += t.registrations; rel += t.releases; inv += t.invalidated;
            fr += t.failed_register; fu += t.failed_update; fl += t.failed_release;
            reg_us += t.register_us_total; prop_us += t.update_us_total; calls += t.updates;
            submitted_ += s.state == Status::submitted;
            pending += t.pending_release;
            active += !s.dead && s.info.id.hwnd != nullptr;
            protected_count += s.info.protection == Protection::detected;
            unknown += s.info.id.hwnd && s.info.protection == Protection::unknown;
            minimized += s.info.minimized;
            excluded += s.dead || s.info.status != Status::ready;
        }
        if (!log_.is_open()) return;
        log_ << elapsed_us(start_) << ',' << event << ',' << cycles_ << ',' << reg << ',' << rel << ','
             << inv << ',' << reg-rel-inv << ',' << submitted_ << ',' << pending << ',' << fr << ','
             << fu << ',' << fl << ',' << active << ',' << protected_count << ',' << unknown << ','
             << minimized << ',' << excluded << ',' << notes_.enum_us << ',' << notes_.eligibility_us
             << ',' << tracking_us_ << ',' << reg_us << ',' << prop_us << ',' << calls << ',';
        HANDLE self = GetCurrentProcess();
        DWORD handles{};
        if (GetProcessHandleCount(self, &handles)) log_ << handles;
        for (DWORD kind : {GR_GDIOBJECTS, GR_USEROBJECTS}) {
            SetLastError(0);
            const auto count = GetGuiResources(self, kind);
            log_ << ',';
            if (count || GetLastError() == 0) log_ << count;
        }
        PROCESS_MEMORY_COUNTERS_EX memory{};
        if (GetProcessMemoryInfo(self, reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&memory), sizeof(memory)))
            log_ << ',' << memory.WorkingSetSize << ',' << memory.PrivateUsage;
        else log_ << ",,";
        log_ << std::endl;
        detail_.flush();
        if (!log_ || !detail_) { failed = true; PostMessageW(host_, WM_CLOSE, 0, 0); }
    }
};

void CALLBACK changed(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG object, LONG child, DWORD, DWORD) {
    if (grid && hwnd && object == OBJID_WINDOW && child == CHILDID_SELF) grid->event(event, hwnd);
}

LRESULT CALLBACK proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (grid) {
        switch (msg) {
        case WM_SIZE: grid->sync("resize"); return 0;
        case WM_SHOWWINDOW:
            if (!wp) grid->sync("withdraw", true, true);
            break;
        case WM_KEYDOWN:
            if (wp == VK_SPACE && !(lp & (1L << 30))) grid->toggle();
            if (wp == 'R') grid->sync("retry");
            return 0;
        case WM_DPICHANGED: {
            auto r = reinterpret_cast<const RECT*>(lp);
            SetWindowPos(hwnd,nullptr,r->left,r->top,r->right-r->left,r->bottom-r->top,SWP_NOZORDER|SWP_NOACTIVATE);
            return 0;
        }
        case reconcile: grid->dispatch(); return 0;
        case cycle_step: grid->step(); return 0;
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC dc = BeginPaint(hwnd, &ps);
            grid->paint(dc);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_CLOSE: grid->sync("exit", true, true); DestroyWindow(hwnd); return 0;
        }
    }
    if (msg == WM_DESTROY) { PostQuitMessage(0); return 0; }
    return DefWindowProcW(hwnd,msg,wp,lp);
}
} // namespace

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show) {
    int argc{};
    auto argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    std::unique_ptr<void, decltype(&LocalFree)> args(argv, LocalFree);
    Options opt;
    if (!argv || !options(argc, argv, opt)) return 2;
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    WNDCLASSW wc{};
    wc.lpfnWndProc = proc;
    wc.hInstance = instance;
    wc.lpszClassName = L"GWinNOME.01A.Grid";
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = GetSysColorBrush(COLOR_WINDOW);
    if (!RegisterClassW(&wc)) return 1;
    HWND host = CreateWindowExW(0, wc.lpszClassName, L"GWinNOME A09 | Space: show/hide | R: retry",
        WS_OVERLAPPEDWINDOW, 320, 80, 960, 600, nullptr, nullptr, instance, nullptr);
    if (!host) return 1;
    Grid app(host,opt);
    grid = &app;
    if (!app.start()) { DestroyWindow(host); grid = nullptr; return 1; }
    ShowWindow(host,show);
    app.sync("start");
    if (opt.cycles) PostMessageW(host, cycle_step, 0, 0);
    MSG msg{};
    BOOL rc;
    while ((rc = GetMessageW(&msg,nullptr,0,0)) > 0) { TranslateMessage(&msg); DispatchMessageW(&msg); }
    grid = nullptr;
    return rc == -1 || app.failed ? 1 : 0;
}
