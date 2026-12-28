#include "access.hpp"
#include "capture.hpp"
#include <psapi.h>
#include <shellapi.h>
#include <shellscalingapi.h>
#include <tlhelp32.h>
#include <wtsapi32.h>
#include <cstring>
#include <cwchar>
#include <string>

namespace render {
namespace {
constexpr wchar_t panel_class[] = L"GWinNOME Render Lab";
constexpr wchar_t scene_class[] = L"GWinNOME Render Scene";
constexpr UINT_PTR animation_timer = 1, probe_timer = 2;
constexpr UINT hide_minimized_scene = WM_APP+2;
constexpr GUID session_display_status{0x2b84c20e, 0xad23, 0x4ddf, {0x93,0xdb,0x05,0xff,0xbd,0x7e,0xfc,0xa5}};
enum Id {
    backend = 101, cardinality, source, visibility, animate, cancel, alpha, clipping, background,
    layering, move, start, stop, resize_fixture, min_fixture, close_fixture, protect_fixture,
    fault, inject, language, exit_lab
};
struct Options {
    int probe{-1};
    unsigned count{5}, cycles{1}, idle_ms{};
    unsigned explicit_wgc{};
    Failure failure{Failure::none};
    bool spanish{}, hang{}, crash{}, baseline{}, no_provider{}, lifecycle{}, dpi_travel{}, reduced_motion{};
    bool memory_release{}, require_60{};
    bool g12_display{}, g12_probe{};
};
struct FileCloser { void operator()(FILE* file) const { std::fclose(file); } };
struct PowerNotificationCloser {
    void operator()(HPOWERNOTIFY handle) const { UnregisterPowerSettingNotification(handle); }
};

bool active_session() {
    LPWSTR data{};
    DWORD bytes{};
    if (!WTSQuerySessionInformation(WTS_CURRENT_SERVER_HANDLE, WTS_CURRENT_SESSION,
                                   WTSSessionInfoEx, &data, &bytes)) return false;
    const auto* info = reinterpret_cast<WTSINFOEX*>(data);
    const bool interactive = bytes >= sizeof(WTSINFOEX) && info->Level == 1
        && info->Data.WTSInfoExLevel1.SessionState == WTSActive
        && info->Data.WTSInfoExLevel1.SessionFlags == WTS_SESSIONSTATE_UNLOCK;
    WTSFreeMemory(data);
    if (!interactive) return false;
    HDESK desktop = OpenInputDesktop(0, FALSE, DESKTOP_READOBJECTS);
    if (!desktop) return false;
    wchar_t name[48]{};
    const BOOL read = GetUserObjectInformation(desktop, UOI_NAME, name, sizeof name, nullptr);
    CloseDesktop(desktop);
    return read && CompareStringOrdinal(name, -1, L"Default", -1, TRUE) == CSTR_EQUAL;
}

class Lab {
public:
    Lab(Options options, FILE* log)
        : opt_(options), log_(log), wake_(CreateEvent(nullptr, FALSE, FALSE, nullptr), CloseHandleDeleter{}),
          capture_{Capture(wake_), Capture(wake_)} {}
    ~Lab() { teardown(); }
    int run(int show);
private:
    struct Paint {
        HWND hwnd;
        PAINTSTRUCT ps{};
        HDC dc;
        explicit Paint(HWND window) : hwnd(window), dc(BeginPaint(hwnd, &ps)) {}
        ~Paint() { EndPaint(hwnd, &ps); }
    };
    static LRESULT CALLBACK dispatch(HWND, UINT, WPARAM, LPARAM);
    LRESULT panel(UINT, WPARAM, LPARAM);
    LRESULT scene(UINT, WPARAM, LPARAM);
    void setup();
    HWND control(int id) const { return GetDlgItem(panel_.get(), id); }
    void labels(bool refresh_lists = false);
    void controls_layout();
    void command(int id);
    void open();
    void teardown() noexcept;
    void stop_capture();
    void render_scene(bool geometry);
    void change_motion(bool reverse);
    void recover(HRESULT code) noexcept;
    void capture_step();
    void session_barrier();
    void display_state(const BYTE* data, DWORD length);
    void trace_session(const char* event, long long value) const;
    void run_g12_probe();
    void begin_capture(unsigned index);
    void finish_fixture(unsigned index, UINT generation);
    void status();
    void manifest();
    void sample(const char* phase);
    void run_probe();
    Resources resources() const;
    void log(const char* event, long long value) const;

    Options opt_;
    FILE* log_;
    std::shared_ptr<void> wake_;
    std::array<Capture, max_captures> capture_;
    Counters counts_;
    Window panel_, stage_;
    std::unique_ptr<std::remove_pointer_t<HPOWERNOTIFY>, PowerNotificationCloser> display_notification_;
    std::unique_ptr<Fixtures> fixtures_;
    std::unique_ptr<Graphics> graphics_;
    winrt::com_ptr<IDXGIAdapter3> observed_adapter_;
    Thumbnails thumbnails_;
    Scene model_;
    Motion motion_;
    Generation device_, session_, topology_;
    Variant variant_{Variant::a};
    Failure fault_{Failure::none};
    bool wts_{}, fallback_{}, rebuilding_{}, initializing_{}, closing_{}, layering_{};
    bool dirty_{}, capture_denied_{};
    HRESULT error_{S_OK}, release_error_{S_OK};
    unsigned probe_stage_{}, completed_{}, result_{};
    unsigned rest_checkpoint_{};
    unsigned long long initial_pool_{};
    DWORD session_display_{MAXDWORD};
    double probe_time_{};
};

// The primary monitor is also the placement target for the timed 60 Hz run.
unsigned configured_refresh(HWND window) {
    MONITORINFOEX monitor{};
    monitor.cbSize = sizeof monitor;
    if (!GetMonitorInfo(MonitorFromWindow(window, MONITOR_DEFAULTTOPRIMARY), &monitor) ||
        !(monitor.dwFlags & MONITORINFOF_PRIMARY)) return 0;
    DEVMODE mode{};
    mode.dmSize = sizeof mode;
    if (!EnumDisplaySettings(monitor.szDevice, ENUM_CURRENT_SETTINGS, &mode)) return 0;
    return mode.dmDisplayFrequency;
}

void Lab::log(const char* event, long long value) const {
    if (log_) {
        std::fprintf(log_, "t=%.6f %s=%lld\n", seconds(), event, value);
        std::fflush(log_);
    }
}
void Lab::trace_session(const char* event, long long value) const {
    if (!opt_.g12_display || !log_) return;
    const double time = seconds();
    FILETIME utc{};
    GetSystemTimePreciseAsFileTime(&utc);
    const auto ticks = (static_cast<unsigned long long>(utc.dwHighDateTime) << 32) | utc.dwLowDateTime;
    const auto r = resources();
    std::fprintf(log_, "g12 t=%.6f utc_filetime=%llu %s=%lld gen=%llu scene=%d hwnd=%d shown=%d "
        "wgc=%u pool=%llu dwm=%u animations=%u frames=%llu release_hr=%08lx\n",
        time, ticks, event, value, session_.value, model_.visible, stage_ != nullptr,
        stage_ && IsWindowVisible(stage_.get()), r.captures, r.pool, r.thumbnails, r.animations,
        counts_.frames, static_cast<unsigned long>(release_error_));
    std::fflush(log_);
}
Resources Lab::resources() const {
    Resources result{thumbnails_.count(), 0, motion_.active ? 1u : 0u, 0};
    for (const auto& slot : capture_) {
        if (slot.active()) ++result.captures;
        result.pool += slot.bytes();
    }
    return result;
}
void Lab::status() {
    const auto r = resources();
    wchar_t text[300]{};
    swprintf_s(text, L"%c  ·  DWM %u  ·  WGC %u / 2  ·  %llu B  ·  draw %llu  ·  Present %llu  ·  Commit %llu\r\n"
        L"gen %llu/%llu/%llu/%llu  ·  %ls  ·  HRESULT %08lX  ·  DWM %08lX",
        L'A'+static_cast<int>(variant_), r.thumbnails, r.captures, r.pool, counts_.draws, counts_.presents,
        counts_.commits, model_.generation.value, device_.value, session_.value, topology_.value,
        fallback_ ? L"Win32 fallback" : capture_denied_ ? (opt_.spanish ? L"Captura denegada" : L"Capture denied")
                                                      : L"Win32 / Direct2D",
        static_cast<unsigned long>(error_), static_cast<unsigned long>(thumbnails_.last_error()));
    if (panel_) SetWindowText(control(190), text);
}
void Lab::manifest() {
    if (!log_) return;
    LARGE_INTEGER frequency{};
    QueryPerformanceFrequency(&frequency);
    SYSTEM_INFO system{};
    GetNativeSystemInfo(&system);
    MEMORYSTATUSEX ram{};
    ram.dwLength = sizeof ram;
    GlobalMemoryStatusEx(&ram);
    DWORD session{};
    ProcessIdToSessionId(GetCurrentProcessId(), &session);
    DWORD integrity = 0;
    HANDLE token{};
    if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        const Handle owned(token);
        alignas(TOKEN_MANDATORY_LABEL) std::array<BYTE, 256> label{};
        DWORD used{};
        if (GetTokenInformation(token, TokenIntegrityLevel, label.data(), static_cast<DWORD>(label.size()), &used)) {
            const auto* value = reinterpret_cast<const TOKEN_MANDATORY_LABEL*>(label.data());
            const auto authority_count = *GetSidSubAuthorityCount(value->Label.Sid);
            if (authority_count) integrity = *GetSidSubAuthority(value->Label.Sid, authority_count-1);
        }
    }
    std::fprintf(log_, "environment qpc_hz=%lld logical_cpu=%lu ram_bytes=%llu session=%lu integrity_rid=%lu dpi_v2=%d\n",
        frequency.QuadPart, system.dwNumberOfProcessors, ram.ullTotalPhys, session, integrity,
        AreDpiAwarenessContextsEqual(GetThreadDpiAwarenessContext(), DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2));
    winrt::com_ptr<IDXGIFactory1> factory;
    if (SUCCEEDED(CreateDXGIFactory1(__uuidof(IDXGIFactory1), factory.put_void()))) {
        for (UINT i = 0; i < 16; ++i) {
            winrt::com_ptr<IDXGIAdapter1> adapter;
            if (FAILED(factory->EnumAdapters1(i, adapter.put()))) break;
            DXGI_ADAPTER_DESC1 desc{};
            if (FAILED(adapter->GetDesc1(&desc))) continue;
            std::fprintf(log_, "adapter index=%u vendor=%04x device=%04x luid=%08lx:%08lx dedicated_bytes=%zu shared_bytes=%zu\n",
                i, desc.VendorId, desc.DeviceId, static_cast<unsigned long>(desc.AdapterLuid.HighPart),
                desc.AdapterLuid.LowPart, desc.DedicatedVideoMemory, desc.SharedSystemMemory);
            for (UINT j = 0; j < 16; ++j) {
                winrt::com_ptr<IDXGIOutput> output;
                if (FAILED(adapter->EnumOutputs(j, output.put()))) break;
                DXGI_OUTPUT_DESC display{};
                if (FAILED(output->GetDesc(&display))) continue;
                const auto& r = display.DesktopCoordinates;
                const auto extended = output.try_as<IDXGIOutput6>();
                DXGI_OUTPUT_DESC1 ext{};
                UINT x{}, y{};
                const bool dpi = SUCCEEDED(GetDpiForMonitor(display.Monitor, MDT_EFFECTIVE_DPI, &x, &y));
                DEVMODE mode{};
                mode.dmSize = sizeof mode;
                const BOOL refresh = EnumDisplaySettings(display.DeviceName, ENUM_CURRENT_SETTINGS, &mode);
                std::fprintf(log_, "output adapter=%u index=%u rect=%ld,%ld,%ld,%ld", i, j, r.left, r.top, r.right, r.bottom);
                if (dpi) std::fprintf(log_, " dpi=%u,%u", x, y);
                if (refresh && mode.dmDisplayFrequency > 1) std::fprintf(log_, " configured_hz=%lu", mode.dmDisplayFrequency);
                if (extended && SUCCEEDED(extended->GetDesc1(&ext)))
                    std::fprintf(log_, " bits_per_color=%u color_space=%u", ext.BitsPerColor, static_cast<unsigned>(ext.ColorSpace));
                std::fputc('\n', log_);
            }
        }
    }
}
void Lab::sample(const char* phase) {
    if (!log_) return;
    const auto r = resources();
    const auto current = GetCurrentProcess();
    PROCESS_MEMORY_COUNTERS_EX2 mem{};
    FILETIME created{}, exited{}, kernel{}, user{};
    const auto ticks = [](FILETIME f) {
        return (static_cast<unsigned long long>(f.dwHighDateTime)<<32) | f.dwLowDateTime;
    };
    std::fprintf(log_, "sample phase=%s t=%.6f dwm=%u wgc=%u pool_nominal_bytes=%llu animations=%u "
        "draws=%llu presents=%llu commits=%llu frames=%llu failures=%llu rebuilds=%llu draw_ms=%.3f "
        "present_ms=%.3f commit_ms=%.3f fixture_paint_ms=%.3f",
        phase, seconds(), r.thumbnails, r.captures, r.pool, r.animations, counts_.draws, counts_.presents,
        counts_.commits, counts_.frames, counts_.failures, counts_.rebuilds, counts_.draw_ms,
        counts_.present_ms, counts_.commit_ms, counts_.fixture_ms);
    if (GetProcessTimes(current, &created, &exited, &kernel, &user))
        std::fprintf(log_, " cpu_100ns=%llu", ticks(kernel)+ticks(user));
    if (GetProcessMemoryInfo(current, reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&mem), sizeof mem))
        std::fprintf(log_, " ws_bytes=%zu private_bytes=%zu private_ws_bytes=%zu",
            mem.WorkingSetSize, mem.PrivateUsage, mem.PrivateWorkingSetSize);
    DWORD handles{};
    if (GetProcessHandleCount(current, &handles)) std::fprintf(log_, " handles=%lu", handles);
    std::fprintf(log_, " user=%lu gdi=%lu\n", GetGuiResources(current, GR_USEROBJECTS), GetGuiResources(current, GR_GDIOBJECTS));
    const HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (snapshot != INVALID_HANDLE_VALUE) {
        const Handle owned(snapshot);
        THREADENTRY32 entry{};
        entry.dwSize = sizeof entry;
        unsigned threads{};
        if (Thread32First(snapshot, &entry)) {
            do {
                if (entry.th32OwnerProcessID == GetCurrentProcessId()) ++threads;
                entry.dwSize = sizeof entry;
            } while (Thread32Next(snapshot, &entry));
            std::fprintf(log_, "threads phase=%s count=%u\n", phase, threads);
        }
    }
    if (graphics_) graphics_->budgets(log_);
    else Graphics::budgets(log_, observed_adapter_.get());
    std::fflush(log_);
}

void Lab::setup() {
    HINSTANCE module = GetModuleHandle(nullptr);
    WNDCLASS klass{};
    klass.lpfnWndProc = dispatch;
    klass.hInstance = module;
    klass.hCursor = LoadCursor(nullptr, IDC_ARROW);
    klass.hbrBackground = GetSysColorBrush(COLOR_BTNFACE);
    klass.lpszClassName = panel_class;
    if (!RegisterClass(&klass)) check(HRESULT_FROM_WIN32(GetLastError()));
    klass.hbrBackground = nullptr;
    klass.lpszClassName = scene_class;
    if (!RegisterClass(&klass)) check(HRESULT_FROM_WIN32(GetLastError()));
    panel_.reset(CreateWindowEx(WS_EX_CONTROLPARENT, panel_class, L"GWinNOME · Render Lab 02",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, CW_USEDEFAULT, CW_USEDEFAULT,
        620, 440, nullptr, nullptr, module, this));
    if (!panel_) check(HRESULT_FROM_WIN32(GetLastError()));
    const auto dpi = GetDpiForWindow(panel_.get());
    SetWindowPos(panel_.get(), nullptr, 0, 0, MulDiv(620, dpi, 96), MulDiv(440, dpi, 96),
        SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    fixtures_ = std::make_unique<Fixtures>(panel_.get(), counts_);
    wts_ = WTSRegisterSessionNotification(panel_.get(), NOTIFY_FOR_THIS_SESSION) != FALSE;
    log("wts_registered", wts_);
    const auto label = [&](int id) {
        const HWND child = CreateWindowEx(0, L"STATIC", L"", WS_CHILD | WS_VISIBLE | SS_LEFT,
            0, 0, 0, 0, panel_.get(), reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), module, nullptr);
        if (!child) check(HRESULT_FROM_WIN32(GetLastError()));
        SendMessage(child, WM_SETFONT, reinterpret_cast<WPARAM>(GetStockObject(DEFAULT_GUI_FONT)), TRUE);
    };
    for (int id = backend; id <= exit_lab; ++id) {
        const bool combo = id == backend || id == cardinality || id == source || id == fault;
        if (combo) label(id == fault ? 194 : 191+id-backend);
        const HWND child = CreateWindowEx(0, combo ? L"COMBOBOX" : L"BUTTON", L"",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | (combo ? CBS_DROPDOWNLIST | WS_VSCROLL : BS_PUSHBUTTON),
            0, 0, 0, 0, panel_.get(), reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), module, nullptr);
        if (!child) check(HRESULT_FROM_WIN32(GetLastError()));
        SendMessage(child, WM_SETFONT, reinterpret_cast<WPARAM>(GetStockObject(DEFAULT_GUI_FONT)), TRUE);
        if (!combo && !expose_action(child)) log("uia_provider_unavailable", id);
    }
    label(190);
    if (opt_.g12_display) {
        variant_ = Variant::d;
        model_.count = 1;
        display_notification_.reset(RegisterPowerSettingNotification(
            panel_.get(), &session_display_status, DEVICE_NOTIFY_WINDOW_HANDLE));
        const DWORD registration_error = display_notification_ ? ERROR_SUCCESS : GetLastError();
        trace_session("display_registration_error", registration_error);
    }
    labels(true);
    if (opt_.g12_display) {
        SendMessage(control(backend), CB_SETCURSEL, 3, 0);
        EnableWindow(control(backend), FALSE);
        EnableWindow(control(cardinality), FALSE);
        EnableWindow(control(source), FALSE);
    }
    controls_layout();
    status();
}
void Lab::labels(bool refresh_lists) {
    const auto list = [&](int id, const auto& values) {
        LRESULT select = SendMessage(control(id), CB_GETCURSEL, 0, 0);
        SendMessage(control(id), CB_RESETCONTENT, 0, 0);
        for (const auto* value : values) SendMessage(control(id), CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(value));
        SendMessage(control(id), CB_SETCURSEL, select == CB_ERR ? 0 : select, 0);
    };
    if (refresh_lists) {
        list(backend, std::array{L"A · Direct2D HWND", L"B · DirectComposition", L"C · DWM", L"D · WGC"});
        list(cardinality, std::array{L"1", L"2", L"5", L"10", L"20"});
        constexpr std::array choices{1u,2u,5u,10u,20u};
        const auto selected = std::find(choices.begin(), choices.end(), model_.count);
        if (selected != choices.end())
            SendMessage(control(cardinality), CB_SETCURSEL, static_cast<WPARAM>(selected-choices.begin()), 0);
        list(source, opt_.spanish ? std::array{L"Fuente propia 1", L"Fuente propia 2"}
                                  : std::array{L"Own source 1", L"Own source 2"});
        list(fault, opt_.spanish ? std::array{L"Inicialización", L"Superficie", L"Asignación", L"Present",
            L"Recrear D2D", L"Device removed", L"Device reset", L"Reconstrucción fallida"} :
            std::array{L"Initialization", L"Surface", L"Allocation", L"Present", L"D2D recreate",
            L"Device removed", L"Device reset", L"Rebuild failure"});
    }
    const auto caption = [&](int id, const wchar_t* es, const wchar_t* en) {
        caption_action(control(id), opt_.spanish ? es : en);
    };
    caption(191,L"Backend",L"Backend");
    caption(192,L"Elementos",L"Elements");
    caption(193,L"Selección para WGC",L"Selection for WGC");
    caption(194,L"Fallo controlado",L"Controlled failure");
    if (model_.visible) caption(visibility,L"Ocultar escena",L"Hide scene");
    else caption(visibility,L"Mostrar escena",L"Show scene");
    caption(animate,L"Animar / invertir",L"Animate / reverse");
    caption(cancel,L"Interrumpir",L"Interrupt");
    caption(alpha,L"Alternar alfa",L"Toggle alpha");
    caption(clipping,L"Alternar recorte",L"Toggle clipping");
    caption(background,L"Claro / oscuro",L"Light / dark");
    caption(layering,L"Probar texto encima",L"Test text overlay");
    caption(move,L"Mover tarjetas",L"Move cards");
    caption(start,L"Iniciar captura propia",L"Start own capture");
    caption(stop,L"Detener captura",L"Stop capture");
    caption(resize_fixture,L"Tamaño fuente 1",L"Resize source 1");
    caption(min_fixture,L"Minimizar/restaurar",L"Minimize/restore");
    caption(close_fixture,L"Cerrar fuente 1",L"Close source 1");
    caption(protect_fixture,L"Proteger fuente 1",L"Protect source 1");
    caption(inject,L"Inyectar fallo",L"Inject failure");
    caption(language,L"English",L"Español");
    caption(exit_lab,L"Salir (Esc)",L"Exit (Esc)");
}
void Lab::controls_layout() {
    const auto dpi = static_cast<int>(GetDpiForWindow(panel_.get()));
    const auto place = [&](int id, int x, int y, int w, int h) {
        MoveWindow(control(id), MulDiv(x, dpi, 96), MulDiv(y, dpi, 96),
            MulDiv(w, dpi, 96), MulDiv(h, dpi, 96), TRUE);
    };
    place(191,12,8,152,20); place(192,174,8,130,20); place(193,336,8,150,20);
    place(backend,12,29,152,160); place(cardinality,174,29,150,160); place(source,336,29,150,160);
    constexpr std::array buttons{visibility, animate, cancel, alpha, clipping, background, layering,
        move, start, stop, resize_fixture, min_fixture, close_fixture, protect_fixture, inject, language, exit_lab};
    for (int row = 0; row < static_cast<int>(buttons.size()); ++row)
        place(buttons[static_cast<std::size_t>(row)], 12+row%3*162, 64+row/3*33, 152, 28);
    place(194,12,272,150,20); place(fault,174,268,150,220); place(190,12,309,570,56);
}

void Lab::open() {
    if (model_.visible || closing_) return;
    fallback_ = false;
    error_ = S_OK;
    initializing_ = true;
    model_.generation.advance();
    model_.visible = true;
    const DWORD extra = (variant_ == Variant::b || variant_ == Variant::d) ? WS_EX_NOREDIRECTIONBITMAP : 0;
    const auto dpi = GetDpiForWindow(panel_.get());
    RECT panel{};
    GetWindowRect(panel_.get(), &panel);
    stage_.reset(CreateWindowEx(extra, scene_class, L"GWinNOME · Synthetic Scene",
        WS_OVERLAPPEDWINDOW, panel.left+32, panel.top+60, MulDiv(850, dpi, 96), MulDiv(570, dpi, 96),
        nullptr, nullptr, GetModuleHandle(nullptr), this));
    if (!stage_) check(HRESULT_FROM_WIN32(GetLastError()));
    const auto injected = fault_;
    if (injected == Failure::initialization || injected == Failure::close_init) fault_ = Failure::none;
    graphics_ = std::make_unique<Graphics>(stage_.get(), variant_, counts_, injected);
    if (injected == Failure::close_init) { teardown(); return; }
    if (closing_) { teardown(); return; }
    if (variant_ == Variant::c || variant_ == Variant::d)
        fixtures_->configure(variant_ == Variant::c || opt_.g12_display ? model_.count : max_captures,
                             variant_ == Variant::d, variant_ == Variant::c && opt_.lifecycle);
    initializing_ = false;
    ShowWindow(stage_.get(), SW_SHOWNOACTIVATE);
    SetWindowPos(stage_.get(), HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    render_scene(true);
    labels();
}
void Lab::teardown() noexcept {
    model_.visible = false;
    initializing_ = false;
    dirty_ = false;
    motion_.settle(0);
    if (panel_) KillTimer(panel_.get(), animation_timer);
    model_.generation.advance();
    for (auto& slot : capture_) {
        slot.stop();
        if (FAILED(slot.stop_error())) {
            release_error_ = slot.stop_error();
            log("capture_release_error", release_error_);
        }
    }
    const HRESULT released = thumbnails_.clear();
    if (FAILED(released)) {
        release_error_ = released;
        log("thumbnail_release_error", released);
        if (stage_) ShowWindow(stage_.get(), SW_HIDE);
    }
    graphics_.reset();
    stage_.reset();
    if (fixtures_) fixtures_->clear();
}
void Lab::stop_capture() {
    if (variant_ != Variant::d || !model_.visible) return;
    const auto saved = motion_.at(seconds());
    for (auto& slot : capture_) slot.stop();
    for (const auto& slot : capture_) {
        if (FAILED(slot.stop_error())) {
            release_error_ = slot.stop_error();
            check(release_error_);
        }
    }
    graphics_.reset(); // Also retire both swap-chain buffers that may contain a frame.
    device_.advance();
    graphics_ = std::make_unique<Graphics>(stage_.get(), variant_, counts_, Failure::none);
    motion_.settle(saved);
    KillTimer(panel_.get(), animation_timer);
    render_scene(true);
    graphics_->animate(motion_, GetDpiForWindow(stage_.get()));
}
void Lab::render_scene(bool geometry) {
    if (!model_.visible || !stage_ || !graphics_ || initializing_ || IsIconic(stage_.get())) return;
    RECT rect{};
    GetClientRect(stage_.get(), &rect);
    if (rect.right <= 0 || rect.bottom <= 0) return;
    const auto dpi = GetDpiForWindow(stage_.get());
    const float width = static_cast<float>(rect.right)/scale(dpi);
    const float height = static_cast<float>(rect.bottom)/scale(dpi);
    const Failure failure = fault_;
    fault_ = Failure::none;
    if (failure == Failure::rebuild) {
        fault_ = Failure::rebuild;
        check(DXGI_ERROR_DEVICE_REMOVED);
    }
    graphics_->resize(static_cast<UINT>(rect.right), static_cast<UINT>(rect.bottom), dpi, failure);
    if (geometry) {
        model_.layout(width, height, variant_ == Variant::c ? Content::thumbnail :
            variant_ == Variant::d ? Content::capture : Content::own);
        for (const auto& slot : capture_) {
            if (slot.active() && !model_.cards[slot.index()].visible) {
                stop_capture();
                return;
            }
        }
        log("model_ready", static_cast<long long>(model_.generation.value));
    }
    const DrawState state{model_, width, height, opt_.spanish, layering_,
        {capture_[0].image(), capture_[1].image()}};
    graphics_->draw(state, motion_, failure);
    if (geometry && variant_ == Variant::c && !opt_.no_provider)
        thumbnails_.update(stage_.get(), *fixtures_, model_, dpi, model_.clip);
    if (geometry) status();
}
void Lab::change_motion(bool reverse) {
    if (!model_.visible || !graphics_) return;
    if (reverse) {
        BOOL enabled = TRUE;
        SystemParametersInfo(SPI_GETCLIENTAREAANIMATION, 0, &enabled, 0);
        motion_.reverse(seconds(), opt_.reduced_motion || !enabled);
    } else motion_.settle(motion_.at(seconds()));
    KillTimer(panel_.get(), animation_timer);
    if (variant_ == Variant::a) {
        render_scene(false);
        if (motion_.active) SetTimer(panel_.get(), animation_timer, 16, nullptr);
    } else {
        graphics_->animate(motion_, GetDpiForWindow(stage_.get()));
        if (motion_.active) SetTimer(panel_.get(), animation_timer, 400, nullptr);
    }
    status();
}
void Lab::recover(HRESULT code) noexcept {
    error_ = code;
    ++counts_.failures;
    log("graphics_error", code);
    const bool simulate_rebuild_failure = fault_ == Failure::rebuild;
    fault_ = Failure::none;
    const bool wanted = model_.visible && !initializing_ && !closing_ && !rebuilding_;
    device_.advance();
    teardown();
    if (wanted && SUCCEEDED(release_error_)) {
        rebuilding_ = true;
        ++counts_.rebuilds;
        try {
            if (simulate_rebuild_failure) check(E_FAIL);
            open();
            error_ = code;
            rebuilding_ = false;
            status();
            return;
        } catch (...) {
            log("rebuild_error", winrt::to_hresult());
            teardown();
        }
        rebuilding_ = false;
    }
    fallback_ = true;
    labels();
    status();
}
void Lab::begin_capture(unsigned index) {
    capture_denied_ = false;
    if (variant_ != Variant::d || !model_.visible || !graphics_ || !stage_ || IsIconic(stage_.get()) ||
        FAILED(release_error_) || !wts_ || !active_session() ||
        (opt_.g12_display && (!display_notification_ || session_display_ != PowerMonitorOn || index != 0)) ||
        index >= capture_.size() || !model_.cards[index].visible ||
        !fixtures_->eligible(index)) {
        capture_denied_ = true;
        error_ = E_ACCESSDENIED;
        log("capture_denied", index);
        status();
        return;
    }
    try {
        if (!capture_[index].active()) capture_[index].start(index, *fixtures_, *graphics_, session_.value);
        log("capture_started", index);
        trace_session("capture_started", index);
    } catch (...) {
        error_ = winrt::to_hresult();
        capture_denied_ = true;
        log(capture_[index].operation(), error_);
    }
    status();
}
void Lab::capture_step() {
    if (!stage_ || !model_.visible || !graphics_ || resources().captures == 0) return;
    if (!active_session() || IsIconic(stage_.get())) { session_barrier(); return; }
    bool update = false;
    const auto before = resources().captures;
    for (auto& slot : capture_)
        update |= slot.consume(*fixtures_, *graphics_, session_.value, counts_);
    if (resources().captures < before) {
        // Retire previously presented images, including the other feed if it was active.
        stop_capture();
        status();
    } else if (update) render_scene(false);
}
void Lab::session_barrier() {
    trace_session("barrier_before", 1);
    session_.advance();
    if (opt_.g12_display && stage_) ShowWindow(stage_.get(), SW_HIDE);
    teardown();
    log("session_barrier", static_cast<long long>(session_.value));
    trace_session("barrier_after", 1);
    labels();
    status();
}
void Lab::display_state(const BYTE* data, DWORD length) {
    session_display_ = MAXDWORD;
    if (length == sizeof session_display_)
        std::memcpy(&session_display_, data, sizeof session_display_);
    trace_session("display_state", session_display_);
    if (session_display_ != PowerMonitorOn && (stage_ || model_.visible)) session_barrier();
}
void Lab::finish_fixture(unsigned index, UINT generation) {
    if (!model_.visible || index >= max_cards || fixtures_->generation(index) != generation) return;
    if (resources().captures && index < capture_.size() && capture_[index].active()) {
        log("source_close_stopping_capture", index);
        stop_capture();
        log("source_close_capture_stopped", index);
    }
    fixtures_->close(index, generation);
    render_scene(true);
}

void Lab::command(int id) {
    if (opt_.g12_display && (id == backend || id == cardinality || id == source)) return;
    log("command", id);
    switch (id) {
    case backend:
        teardown();
        variant_ = static_cast<Variant>(SendMessage(control(backend), CB_GETCURSEL, 0, 0));
        error_ = S_OK;
        fallback_ = false;
        break;
    case cardinality: {
        constexpr std::array choices{1u,2u,5u,10u,20u};
        const auto selection = SendMessage(control(id), CB_GETCURSEL, 0, 0);
        if (selection >= 0 && static_cast<std::size_t>(selection) < choices.size()) {
            model_.count = choices[static_cast<std::size_t>(selection)];
            if (model_.visible && variant_ == Variant::c) fixtures_->configure(model_.count);
            render_scene(true);
        }
        break;
    }
    case visibility: if (model_.visible) teardown(); else open(); break;
    case animate: change_motion(true); break;
    case cancel: change_motion(false); break;
    case alpha: model_.alpha = !model_.alpha; render_scene(true); break;
    case clipping: model_.clip = !model_.clip; render_scene(true); break;
    case background: model_.dark = !model_.dark; render_scene(true); break;
    case layering: layering_ = !layering_; render_scene(true); break;
    case move: model_.moved = !model_.moved; render_scene(true); break;
    case start: begin_capture(static_cast<unsigned>(SendMessage(control(source), CB_GETCURSEL, 0, 0))); break;
    case stop: stop_capture(); break;
    case resize_fixture: fixtures_->resize_first(); break;
    case min_fixture: fixtures_->minimize_first(); break;
    case close_fixture: finish_fixture(0, fixtures_->generation(0)); break;
    case protect_fixture: {
        if (resources().captures) stop_capture();
        log("fixture_protection_applied", fixtures_->protect_first());
        render_scene(true);
        break;
    }
    case inject:
        fault_ = static_cast<Failure>(1+SendMessage(control(fault), CB_GETCURSEL, 0, 0));
        if (fault_ == Failure::initialization) teardown();
        if (!model_.visible) open(); else render_scene(true);
        break;
    case language: opt_.spanish = !opt_.spanish; labels(true); render_scene(true); break;
    case exit_lab:
        closing_ = true;
        teardown();
        sample("exit");
        trace_session("exit", 1);
        PostQuitMessage(FAILED(release_error_) ? 3 : static_cast<int>(result_));
        return;
    default: return;
    }
    labels();
    status();
}

void Lab::run_g12_probe() {
    const auto finish = [this](bool verified) {
        trace_session("probe_verified", verified);
        result_ = verified ? 0u : 4u;
        command(exit_lab);
    };
    if (seconds()-probe_time_ > 6.) { finish(false); return; }
    if (probe_stage_ == 0 && session_display_ == PowerMonitorOn) {
        open();
        begin_capture(0);
        probe_stage_ = 1;
    } else if (probe_stage_ == 1 && counts_.frames > 0) {
        const auto inject = [this](DWORD state) {
            trace_session("probe_injected_display", state);
            display_state(reinterpret_cast<const BYTE*>(&state), state == MAXDWORD ? 0 : sizeof state);
        };
        const auto generation = session_.value;
        inject(PowerMonitorOff);
        const bool retired = !stage_ && !model_.visible && resources().quiescent() &&
            session_.value > generation && SUCCEEDED(release_error_);
        open();
        begin_capture(0);
        const bool off_denied = capture_denied_ && resources().captures == 0;
        inject(MAXDWORD);
        const bool invalid_retired = !stage_ && !model_.visible && resources().quiescent();
        inject(PowerMonitorOn);
        finish(retired && off_denied && invalid_retired && !stage_ && !model_.visible &&
            resources().quiescent() && SUCCEEDED(release_error_));
    }
}

void Lab::run_probe() {
    constexpr std::array rest_ms{15000u, 60000u, 120000u};
    if (probe_stage_ == 0) {
        variant_ = static_cast<Variant>(opt_.probe);
        model_.count = opt_.count;
        log("variant", opt_.probe);
        if (opt_.require_60 && configured_refresh(panel_.get()) != 60) {
            log("configured_preflight_hz", configured_refresh(panel_.get()));
            result_ = 15;
            probe_stage_ = 3;
            return;
        }
        if (opt_.memory_release && completed_ == 0) sample("before_cycles");
        if (opt_.baseline) {
            sample("stabilizing");
            probe_time_ = seconds();
            probe_stage_ = 1;
            if (!SetTimer(panel_.get(), probe_timer, 120000, nullptr)) check(E_FAIL);
            return;
        }
        if (opt_.hang || opt_.crash) {
            open();
            sample("before_interrupt");
            if (opt_.crash) std::_Exit(73);
            const Handle gate(CreateEvent(nullptr, TRUE, FALSE, nullptr));
            if (!gate) check(HRESULT_FROM_WIN32(GetLastError()));
            log("intentional_block", 1);
            WaitForSingleObject(gate.get(), INFINITE);
            return;
        }
        fault_ = opt_.failure;
        try { open(); } catch (...) { recover(winrt::to_hresult()); }
        if (opt_.failure == Failure::close_init) {
            const bool cancelled = !model_.visible && !stage_ && !graphics_ &&
                resources().quiescent() && counts_.draws == 0 && counts_.failures == 0;
            log("initialization_cancelled", cancelled);
            result_ = cancelled ? 0u : 4u;
            probe_stage_ = 3;
            return;
        }
        if (opt_.failure != Failure::none) {
            const bool expect_fallback = opt_.failure == Failure::initialization || opt_.failure == Failure::rebuild;
            const bool verified = fallback_ == expect_fallback && counts_.failures == 1
                && counts_.rebuilds == (opt_.failure == Failure::initialization ? 0u : 1u)
                && (expect_fallback ? resources().quiescent() : graphics_ != nullptr && model_.visible);
            log("recovery_verified", verified);
            result_ = verified ? 0u : 4u;
            probe_stage_ = 3;
            return;
        }
        if (!graphics_) {
            result_ = 5;
            probe_stage_ = 3;
            return;
        }
        if (opt_.dpi_travel) {
            const auto first = MonitorFromWindow(stage_.get(), MONITOR_DEFAULTTONULL);
            struct Target { HMONITOR first, other{}; RECT rect{}; } target{first};
            EnumDisplayMonitors(nullptr, nullptr, [](HMONITOR monitor, HDC, LPRECT rect, LPARAM context) -> BOOL {
                auto& target = *reinterpret_cast<Target*>(context);
                if (monitor == target.first) return TRUE;
                target.other = monitor;
                target.rect = *rect;
                return FALSE;
            }, reinterpret_cast<LPARAM>(&target));
            const auto before = GetDpiForWindow(stage_.get());
            if (target.other) {
                SetWindowPos(stage_.get(), nullptr, target.rect.left+32, target.rect.top+80, 720, 500,
                             SWP_NOACTIVATE | SWP_NOZORDER);
                render_scene(true);
            }
            const auto after = GetDpiForWindow(stage_.get());
            const bool travel = target.other && MonitorFromWindow(stage_.get(), MONITOR_DEFAULTTONULL) == target.other
                && before != after && graphics_ && model_.visible;
            log("dpi_before", before);
            log("dpi_after", after);
            log("target_origin_x", target.rect.left);
            log("target_origin_y", target.rect.top);
            log("mixed_dpi_travel_verified", travel);
            result_ = travel ? 0u : 12u;
            probe_stage_ = 3;
            return;
        }
        if (variant_ == Variant::d) {
            begin_capture(max_captures); // Controlled invalid identity, never calls WGC.
            if (!capture_denied_ || resources().captures != 0) result_ = 6;
            for (unsigned index = 0; index < opt_.explicit_wgc; ++index) begin_capture(index);
        }
        if (opt_.lifecycle) {
            if (variant_ == Variant::c) {
                const bool minimized = resources().thumbnails == model_.count-1;
                log("initial_minimized_excluded", minimized);
                if (!minimized) result_ = 11;
                fixtures_->minimize_first();
            }
            probe_time_ = seconds();
            probe_stage_ = 5;
            return;
        }
        probe_time_ = seconds();
        probe_stage_ = 1;
        if (opt_.idle_ms) {
            sample("stabilizing");
            if (!SetTimer(panel_.get(), probe_timer, 120000, nullptr)) check(E_FAIL);
        }
        else {
            sample("visible");
            change_motion(true);
            if (opt_.reduced_motion) {
                const bool immediate = !motion_.active && motion_.to == 1.f;
                log("reduced_motion_verified", immediate);
                if (!immediate) result_ = 14;
            }
        }
    } else if (probe_stage_ == 1) {
        if (opt_.idle_ms) {
            const double remaining = 120.-(seconds()-probe_time_);
            if (remaining > 0) {
                if (!SetTimer(panel_.get(), probe_timer, 1+static_cast<UINT>(remaining*1000.), nullptr)) check(E_FAIL);
                return;
            }
            if (opt_.require_60) {
                const auto rate = configured_refresh(stage_ ? stage_.get() : panel_.get());
                log("configured_start_hz", rate);
                if (rate != 60) { result_ = 15; probe_stage_ = 3; return; }
            }
            sample(opt_.baseline ? "baseline_start" : "idle_start");
            probe_time_ = seconds();
            probe_stage_ = 4;
            if (!SetTimer(panel_.get(), probe_timer, opt_.idle_ms, nullptr)) check(E_FAIL);
            return;
        }
        if (seconds()-probe_time_ < .12) return;
        change_motion(true);
        probe_stage_ = 2;
        probe_time_ = seconds();
    } else if (probe_stage_ == 2 && seconds()-probe_time_ >= .40) {
        sample("active");
        if (variant_ == Variant::c && !opt_.no_provider && resources().thumbnails != model_.count) result_ = 7;
        if (variant_ == Variant::d && opt_.explicit_wgc) {
            for (unsigned index = 0; index < opt_.explicit_wgc; ++index) {
                const auto& slot = capture_[index];
                log(index == 0 ? "source_1_frames" : "source_2_frames", slot.frames());
                if (!slot.active() || !slot.frames()) result_ = 8;
            }
        }
        if (opt_.memory_release && graphics_ && !observed_adapter_) observed_adapter_ = graphics_->budget_adapter();
        teardown();
        const bool clean = resources().quiescent() && !stage_ && !graphics_ && SUCCEEDED(release_error_);
        sample("hidden");
        log("hidden_verified", clean);
        if (!clean) result_ = 9;
        ++completed_;
        probe_stage_ = completed_ < opt_.cycles && !result_ ? 0u : 3u;
        if (probe_stage_ == 3 && opt_.memory_release && !result_) {
            probe_time_ = seconds();
            probe_stage_ = 8;
            if (!SetTimer(panel_.get(), probe_timer, rest_ms.front(), nullptr)) check(E_FAIL);
        }
    } else if (probe_stage_ == 4) {
        const double remaining = opt_.idle_ms-(seconds()-probe_time_)*1000.;
        if (remaining > 0) {
            if (!SetTimer(panel_.get(), probe_timer, 1+static_cast<UINT>(remaining), nullptr)) check(E_FAIL);
            return;
        }
        if (!opt_.baseline && (!model_.visible || counts_.failures ||
            (variant_ == Variant::c && !opt_.no_provider && resources().thumbnails != model_.count) ||
            (variant_ == Variant::d && resources().captures != opt_.explicit_wgc))) result_ = 13;
        if (variant_ == Variant::d) {
            for (unsigned i = 0; i < opt_.explicit_wgc; ++i) {
                log(i == 0 ? "source_1_frames" : "source_2_frames", capture_[i].frames());
                if (!capture_[i].frames()) result_ = 8;
            }
        }
        if (opt_.require_60) {
            const auto rate = configured_refresh(stage_ ? stage_.get() : panel_.get());
            log("configured_end_hz", rate);
            if (rate != 60) result_ = 15;
        }
        sample(opt_.baseline ? "baseline_end" : "idle_end");
        probe_stage_ = 3;
    } else if (probe_stage_ == 8) {
        const auto remaining = rest_ms[rest_checkpoint_]-(seconds()-probe_time_)*1000.;
        if (remaining > 0) {
            if (!SetTimer(panel_.get(), probe_timer, 1+static_cast<UINT>(remaining), nullptr)) check(E_FAIL);
            return;
        }
        constexpr std::array phases{"rest_15", "rest_60", "rest_120"};
        sample(phases[rest_checkpoint_++]);
        if (rest_checkpoint_ == rest_ms.size()) probe_stage_ = 3;
        else {
            const auto until_next = rest_ms[rest_checkpoint_]-(seconds()-probe_time_)*1000.;
            if (!SetTimer(panel_.get(), probe_timer, 1+static_cast<UINT>(std::max(0., until_next)), nullptr))
                check(E_FAIL);
        }
    } else if (probe_stage_ == 5 && seconds()-probe_time_ >= .55) {
        if (variant_ == Variant::c) {
            const bool restored = resources().thumbnails == model_.count;
            log("restored_attached", restored);
            if (!restored) result_ = 11;
            fixtures_->resize_first();
            model_.moved = !model_.moved;
            render_scene(true);
            fixtures_->minimize_first();
        } else {
            const bool live = capture_[0].active() && capture_[0].frames();
            log("initial_capture_live", live);
            if (!live) result_ = 8;
            initial_pool_ = resources().pool;
            fixtures_->resize_first();
        }
        probe_time_ = seconds();
        probe_stage_ = 6;
    } else if (probe_stage_ == 6 && seconds()-probe_time_ >= .65) {
        if (variant_ == Variant::c) {
            const bool minimized = resources().thumbnails == model_.count-1;
            log("later_minimized_excluded", minimized);
            if (!minimized) result_ = 11;
            fixtures_->minimize_first();
        } else {
            const bool resized = capture_[0].active() && capture_[0].image() && resources().pool != initial_pool_;
            log("pool_resized_with_image", resized);
            if (!resized) result_ = 8;
            finish_fixture(0, fixtures_->generation(0));
        }
        probe_time_ = seconds();
        probe_stage_ = 7;
    } else if (probe_stage_ == 7 && seconds()-probe_time_ >= .4) {
        if (variant_ == Variant::c) {
            const bool restored = resources().thumbnails == model_.count;
            log("second_restore_attached", restored);
            if (!restored) result_ = 11;
        } else {
            const bool closed = resources().captures == 0;
            log("source_close_released", closed);
            if (!closed) result_ = 8;
            fixtures_->configure(max_captures, true);
            const bool applied = fixtures_->protect_first();
            begin_capture(0);
            const bool denied = capture_denied_ && resources().captures == 0;
            log("fixture_protection_applied", applied);
            log("protected_fixture_denied", denied);
            if (!applied || !denied) result_ = 8;
        }
        probe_stage_ = 3;
    }
    if (probe_stage_ == 3) {
        teardown();
        const bool clean = resources().quiescent() && SUCCEEDED(release_error_);
        sample("shutdown");
        log("shutdown_verified", clean);
        if (!clean) result_ = 9;
        PostQuitMessage(static_cast<int>(result_));
    }
}

LRESULT CALLBACK Lab::dispatch(HWND hwnd, UINT msg, WPARAM w, LPARAM l) {
    if (msg == WM_NCCREATE) {
        const auto* creation = reinterpret_cast<const CREATESTRUCT*>(l);
        SetWindowLongPtr(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(creation->lpCreateParams));
        return TRUE;
    }
    if (msg == WM_NCDESTROY) {
        SetWindowLongPtr(hwnd, GWLP_USERDATA, 0);
        return DefWindowProc(hwnd, msg, w, l);
    }
    auto* lab = reinterpret_cast<Lab*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
    if (!lab) return DefWindowProc(hwnd, msg, w, l);
    try {
        if (hwnd == lab->panel_.get()) return lab->panel(msg, w, l);
        if (hwnd == lab->stage_.get()) return lab->scene(msg, w, l);
    } catch (...) {
        lab->recover(winrt::to_hresult());
        return 0;
    }
    return DefWindowProc(hwnd, msg, w, l);
}
LRESULT Lab::panel(UINT msg, WPARAM w, LPARAM l) {
    switch (msg) {
    case WM_CLOSE: command(exit_lab); return 0;
    case WM_COMMAND:
        if ((HIWORD(w) == BN_CLICKED || HIWORD(w) == CBN_SELCHANGE) && l &&
            reinterpret_cast<HWND>(l) == control(LOWORD(w))) command(LOWORD(w));
        return 0;
    case WM_TIMER:
        if (w == animation_timer) {
            if (seconds()-motion_.start >= Motion::duration) {
                motion_.settle(motion_.to);
                KillTimer(panel_.get(), animation_timer);
                status();
            }
            if (variant_ == Variant::a) render_scene(false);
        } else if (w == probe_timer) {
            if (opt_.g12_probe) run_g12_probe();
            else run_probe();
        }
        return 0;
    case WM_WTSSESSION_CHANGE:
        trace_session("wts_event", w);
        if (w == WTS_SESSION_LOCK || w == WTS_SESSION_LOGOFF || w == WTS_CONSOLE_DISCONNECT ||
            w == WTS_REMOTE_DISCONNECT || w == WTS_SESSION_REMOTE_CONTROL) session_barrier();
        return 0;
    case WM_POWERBROADCAST:
        trace_session("power_event", w);
        if (opt_.g12_display && w == PBT_POWERSETTINGCHANGE && l) {
            const auto& setting = *reinterpret_cast<const POWERBROADCAST_SETTING*>(l);
            if (IsEqualGUID(setting.PowerSetting, session_display_status))
                display_state(setting.Data, setting.DataLength);
        }
        if (w == PBT_APMSUSPEND || w == PBT_APMRESUMEAUTOMATIC) session_barrier();
        return TRUE;
    case WM_DISPLAYCHANGE:
        topology_.advance();
        if (model_.visible) session_barrier();
        return 0;
    case WM_DPICHANGED: {
        const auto* r = reinterpret_cast<const RECT*>(l);
        SetWindowPos(panel_.get(), nullptr, r->left, r->top, r->right-r->left, r->bottom-r->top,
                     SWP_NOZORDER | SWP_NOACTIVATE);
        controls_layout();
        return 0;
    }
    case Fixtures::changed:
        if (model_.visible && variant_ == Variant::d) {
            for (const auto& slot : capture_) {
                if (slot.active() && !slot.eligible(*fixtures_)) { stop_capture(); break; }
            }
        } else if (model_.visible && variant_ == Variant::c) dirty_ = true;
        return 0;
    case Fixtures::close_requested:
        finish_fixture(static_cast<unsigned>(w), static_cast<UINT>(l));
        return 0;
    case hide_minimized_scene:
        if (stage_ && IsIconic(stage_.get())) session_barrier();
        return 0;
    }
    return DefWindowProc(panel_.get(), msg, w, l);
}
LRESULT Lab::scene(UINT msg, WPARAM w, LPARAM l) {
    switch (msg) {
    case WM_CLOSE: command(visibility); return 0;
    case WM_ERASEBKGND: return 1;
    case WM_PAINT: {
        const Paint paint(stage_.get());
        if (variant_ == Variant::a) dirty_ = true;
        return 0;
    }
    case WM_SIZE:
        if (w == SIZE_MINIMIZED && !initializing_) {
            PostMessage(panel_.get(), hide_minimized_scene, 0, 0);
        } else if (!initializing_) dirty_ = true;
        return 0;
    case WM_DPICHANGED: {
        const auto* r = reinterpret_cast<const RECT*>(l);
        SetWindowPos(stage_.get(), nullptr, r->left, r->top, r->right-r->left, r->bottom-r->top,
                     SWP_NOZORDER | SWP_NOACTIVATE);
        change_motion(false);
        dirty_ = true;
        return 0;
    }
    }
    return DefWindowProc(stage_.get(), msg, w, l);
}
int Lab::run(int show) {
    if (!wake_) check(HRESULT_FROM_WIN32(GetLastError()));
    setup();
    manifest();
    if (!opt_.baseline) ShowWindow(panel_.get(), show);
    if (opt_.g12_probe) probe_time_ = seconds();
    if ((opt_.probe >= 0 || opt_.g12_probe) && !SetTimer(panel_.get(), probe_timer, 50, nullptr)) check(E_FAIL);
    const HANDLE wake = wake_.get();
    for (;;) {
        const DWORD event = MsgWaitForMultipleObjectsEx(1, &wake, INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (event == WAIT_FAILED) check(HRESULT_FROM_WIN32(GetLastError()));
        MSG msg{};
        for (unsigned i = 0; i < 32 && PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE); ++i) {
            if (msg.message == WM_QUIT) {
                if (wts_) WTSUnRegisterSessionNotification(panel_.get());
                return static_cast<int>(msg.wParam);
            }
            if (msg.message == WM_KEYDOWN && msg.wParam == VK_ESCAPE && (msg.hwnd == stage_.get() ||
                ((msg.hwnd == panel_.get() || IsChild(panel_.get(), msg.hwnd)) &&
                 SendMessage(msg.hwnd, CB_GETDROPPEDSTATE, 0, 0) == FALSE))) {
                command(exit_lab);
            } else if (!IsDialogMessage(panel_.get(), &msg)) {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
        }
        try {
            if (event == WAIT_OBJECT_0) capture_step();
            if (dirty_) { dirty_ = false; render_scene(true); }
        } catch (...) { recover(winrt::to_hresult()); }
    }
}
} // namespace
} // namespace render

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int show) {
    using namespace render;
    std::unique_ptr<FILE, FileCloser> trace;
    try {
        SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
        if (!AreDpiAwarenessContextsEqual(GetThreadDpiAwarenessContext(),
                                         DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2)) check(E_FAIL);
        winrt::init_apartment(winrt::apartment_type::single_threaded);
        struct Apartment { ~Apartment() { winrt::uninit_apartment(); } } apartment;
        int argc{};
        const auto args = CommandLineToArgvW(GetCommandLine(), &argc);
        if (!args) check(E_OUTOFMEMORY);
        const std::unique_ptr<void, decltype(&LocalFree)> argv(args, &LocalFree);
        Options options;
        bool pixel = false;
        const auto numerical = [&](int& i, unsigned maximum) {
            if (++i >= argc) check(E_INVALIDARG);
            wchar_t* end{};
            const auto result = std::wcstoul(args[i], &end, 10);
            if (end == args[i] || *end || result > maximum) check(E_INVALIDARG);
            return static_cast<unsigned>(result);
        };
        for (int i = 1; i < argc; ++i) {
            const std::wstring_view arg(args[i]);
            if (arg == L"--es") options.spanish = true;
            else if (arg == L"--g12-display") options.g12_display = true;
            else if (arg == L"--g12-display-probe") options.g12_display = options.g12_probe = true;
            else if (arg == L"--pixel") pixel = true;
            else if (arg == L"--baseline") { options.baseline = true; options.probe = 0; }
            else if (arg == L"--hang") options.hang = true;
            else if (arg == L"--crash") options.crash = true;
            else if (arg == L"--fixtures-only") options.no_provider = true;
            else if (arg == L"--lifecycle") options.lifecycle = true;
            else if (arg == L"--dpi-travel") options.dpi_travel = true;
            else if (arg == L"--reduced-motion") options.reduced_motion = true;
            else if (arg == L"--memory-release") options.memory_release = true;
            else if (arg == L"--require-60") options.require_60 = true;
            else if (arg == L"--count") options.count = numerical(i, max_cards);
            else if (arg == L"--cycles") options.cycles = numerical(i, 100);
            else if (arg == L"--idle-ms") options.idle_ms = numerical(i, 1'800'000);
            else if (arg == L"--wgc-own") options.explicit_wgc = numerical(i, max_captures);
            else if (arg == L"--fault") options.failure = static_cast<Failure>(numerical(i, 9));
            else if (arg == L"--probe" && ++i < argc && wcslen(args[i]) == 1 && args[i][0] >= L'A' && args[i][0] <= L'D')
                options.probe = args[i][0]-L'A';
            else if (arg == L"--log" && ++i < argc) {
                FILE* file{};
                if (_wfopen_s(&file, args[i], L"wx") || !file) check(E_ACCESSDENIED);
                trace.reset(file);
            } else check(E_INVALIDARG);
        }
        if (!options.count || !options.cycles ||
            (options.g12_display && (!trace || options.probe >= 0 || options.baseline || pixel)) ||
            (options.explicit_wgc && (options.probe != 3 || options.count < options.explicit_wgc)) ||
            ((options.hang || options.crash) && (!trace || options.probe < 0 || options.baseline)) ||
            (options.baseline && !options.idle_ms) ||
            (options.require_60 && !options.idle_ms) ||
            (options.memory_release && ((options.probe != 1 && options.probe != 2) || options.idle_ms ||
                options.lifecycle || options.dpi_travel || options.failure != Failure::none || !trace)) ||
            (options.lifecycle && (options.probe != 2 && (options.probe != 3 || options.explicit_wgc != 1))))
            check(E_INVALIDARG);
        if (pixel) {
            const bool verified = Graphics::pixel_probe();
            if (trace) std::fprintf(trace.get(), "synthetic_pixel_verified=%d tolerance=2 format=PBGRA8\n", verified);
            return verified ? 0 : 10;
        }
        return Lab(options, trace.get()).run(show);
    } catch (...) {
        if (trace) std::fprintf(trace.get(), "fatal_hresult=%08lx\n", static_cast<unsigned long>(winrt::to_hresult()));
        if (!trace) MessageBox(nullptr, L"Unable to start Render Lab 02.", L"GWinNOME", MB_ICONERROR);
        return 2;
    }
}
