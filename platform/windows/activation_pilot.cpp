#include "activation_pilot.hpp"

#include <dwmapi.h>
#include <bcrypt.h>
#include <cstring>
#include <string_view>

namespace gwin::windows {
namespace {
using interaction::Reason;
using Clock = std::chrono::steady_clock;
constexpr auto fixture_property = L"GWinNOME.PilotFixture.Slot";
constexpr auto bios = L"HARDWARE\\DESCRIPTION\\System\\BIOS";
constexpr auto windows_version = L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion";

long long elapsed(Tick since) {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(Clock::now() - since).count();
}

bool registry_matches(const wchar_t* key, const wchar_t* field, std::wstring_view expected) {
    wchar_t value[128]{};
    DWORD size = sizeof(value);
    return RegGetValueW(HKEY_LOCAL_MACHINE, key, field, RRF_RT_REG_SZ, nullptr, value, &size) == ERROR_SUCCESS &&
        std::wstring_view(value) == expected;
}

bool qualified_unit() {
    constexpr std::string_view expected = GWIN_PILOT_DEVICE_DIGEST;
    if (expected.empty()) return false;
    constexpr DWORD provider = 'RSMB';
    constexpr size_t header_size = 8; // RawSMBIOSData header.
    const auto size = GetSystemFirmwareTable(provider, 0, nullptr, 0);
    if (size < header_size || size > 128 * 1024) return false;
    std::vector<unsigned char> table(size);
    if (GetSystemFirmwareTable(provider, 0, table.data(), size) != size) return false;
    DWORD length{};
    std::memcpy(&length, table.data() + 4, sizeof(length));
    if (length != size - header_size || table[1] < 2 || (table[1] == 2 && table[2] < 6)) return false;
    for (size_t offset = header_size; offset + 4 <= size;) {
        const auto type = table[offset];
        const auto formatted = table[offset + 1];
        if (formatted < 4 || formatted > size - offset || type == 127) return false;
        if (type == 1) {
            constexpr size_t uuid_offset = 8, uuid_size = 16;
            if (formatted < uuid_offset + uuid_size) return false;
            auto* uuid = table.data() + offset + uuid_offset;
            const auto id = std::span(uuid, uuid_size);
            if (std::ranges::all_of(id, [](auto v) { return v == 0; }) ||
                std::ranges::all_of(id, [](auto v) { return v == 0xff; })) return false;
            std::array<unsigned char, 32> digest{};
            if (BCryptHash(BCRYPT_SHA256_ALG_HANDLE, nullptr, 0, uuid, uuid_size,
                           digest.data(), static_cast<ULONG>(digest.size())) != 0) return false;
            constexpr std::string_view hex = "0123456789ABCDEF";
            std::array<char, 64> encoded{};
            for (size_t i = 0; i < digest.size(); ++i) {
                encoded[2 * i] = hex[digest[i] >> 4];
                encoded[2 * i + 1] = hex[digest[i] & 15];
            }
            return expected == std::string_view(encoded.data(), encoded.size());
        }
        offset += formatted;
        while (offset + 1 < size && (table[offset] || table[offset + 1])) ++offset;
        offset += 2;
    }
    return false;
}

bool qualified_machine() {
    SYSTEM_INFO system{};
    GetNativeSystemInfo(&system);
    OSVERSIONINFOEXW version{};
    version.dwOSVersionInfoSize = sizeof(version);
    version.dwMajorVersion = 10;
    version.dwMinorVersion = 0;
    version.dwBuildNumber = 26300;
    version.wProductType = VER_NT_WORKSTATION;
    constexpr DWORD fields = VER_MAJORVERSION | VER_MINORVERSION | VER_BUILDNUMBER | VER_PRODUCT_TYPE;
    ULONGLONG mask{};
    VER_SET_CONDITION(mask, VER_MAJORVERSION, VER_EQUAL);
    VER_SET_CONDITION(mask, VER_MINORVERSION, VER_EQUAL);
    VER_SET_CONDITION(mask, VER_BUILDNUMBER, VER_EQUAL);
    VER_SET_CONDITION(mask, VER_PRODUCT_TYPE, VER_EQUAL);
    DWORD ubr{}, size = sizeof(ubr);
    return sizeof(void*) == 8 && system.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_AMD64 &&
        VerifyVersionInfoW(&version, fields, mask) &&
        RegGetValueW(HKEY_LOCAL_MACHINE, windows_version, L"UBR", RRF_RT_REG_DWORD, nullptr, &ubr, &size) ==
            ERROR_SUCCESS && ubr == 10251 &&
        registry_matches(bios, L"SystemManufacturer", L"ASUSTeK COMPUTER INC.") &&
        registry_matches(bios, L"SystemProductName", L"ROG Strix G16 G614PM_G614PM") && qualified_unit();
}

bool local_console() {
    DWORD session{};
    return !GetSystemMetrics(SM_REMOTESESSION) && !GetSystemMetrics(SM_REMOTECONTROL) &&
        ProcessIdToSessionId(GetCurrentProcessId(), &session) && session != 0 &&
        session == WTSGetActiveConsoleSessionId() && standard_user() && readable_session();
}

bool explorer_present() {
    DWORD pid{};
    const auto shell = GetShellWindow();
    if (!shell || !GetWindowThreadProcessId(shell, &pid) || !pid) return false;
    const Handle process(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid));
    wchar_t image[MAX_PATH]{}, directory[MAX_PATH]{};
    DWORD size = MAX_PATH;
    const auto length = GetWindowsDirectoryW(directory, MAX_PATH);
    return process && length && length < MAX_PATH && QueryFullProcessImageNameW(process.get(), 0, image, &size) &&
        CompareStringOrdinal(image, static_cast<int>(size), (std::wstring(directory) + L"\\explorer.exe").c_str(),
                             -1, TRUE) == CSTR_EQUAL &&
        GetShellWindow() == shell;
}

bool explorer_and_dwm() {
    BOOL composition{};
    return explorer_present() && DwmIsCompositionEnabled(&composition) == S_OK && composition;
}

bool ac_power() {
    SYSTEM_POWER_STATUS power{};
    return GetSystemPowerStatus(&power) && power.ACLineStatus == 1;
}

bool host_foreground(HWND host) {
    GUITHREADINFO info{};
    info.cbSize = sizeof(info);
    return host && GetWindowThreadProcessId(host, nullptr) == GetCurrentThreadId() &&
        IsWindowVisible(host) && IsWindowEnabled(host) && GetForegroundWindow() == host &&
        GetGUIThreadInfo(GetCurrentThreadId(), &info) && info.hwndActive == host &&
        !(info.flags & (GUI_INMOVESIZE | GUI_INMENUMODE | GUI_SYSTEMMENUMODE | GUI_POPUPMENUMODE));
}

LRESULT CALLBACK fixture_window(HWND hwnd, UINT msg, WPARAM w, LPARAM l) {
    switch (msg) {
    case WM_CREATE:
        return SetPropW(hwnd, fixture_property, static_cast<CREATESTRUCTW*>(reinterpret_cast<void*>(l))->lpCreateParams)
            ? 0 : -1;
    case WM_PAINT: {
        PAINTSTRUCT paint{};
        const auto dc = BeginPaint(hwnd, &paint);
        RECT area{};
        GetClientRect(hwnd, &area);
        DrawTextW(dc, GetPropW(hwnd, fixture_property) == reinterpret_cast<HANDLE>(1) ?
            L"GWinNOME fixture A" : L"GWinNOME fixture B", -1, &area, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        EndPaint(hwnd, &paint);
        return 0;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
#ifdef GWIN_ACTIVATION_TEST
    case WM_APP + 55:
        switch (w) {
        case 1: ShowWindow(hwnd, SW_SHOWMINNOACTIVE); break;
        case 2: EnableWindow(hwnd, FALSE); break;
        case 3: return SetWindowDisplayAffinity(hwnd, WDA_EXCLUDEFROMCAPTURE);
        }
        return 1;
#endif
    case WM_NCDESTROY:
        RemovePropW(hwnd, fixture_property);
        break;
    }
    return DefWindowProcW(hwnd, msg, w, l);
}
} // namespace

bool qualified_controlled_launch_environment() {
    return local_console() && qualified_machine() && explorer_present();
}

int FixtureActivation::fixture_process(HINSTANCE instance) {
    WNDCLASSW cls{};
    cls.hInstance = instance;
    cls.lpfnWndProc = fixture_window;
    cls.lpszClassName = workspace_fixture_class;
    cls.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    cls.hbrBackground = GetSysColorBrush(COLOR_WINDOW);
    if (!RegisterClassW(&cls)) return 2;
    const auto first = CreateWindowExW(0, cls.lpszClassName, L"GWinNOME fixture A",
        WS_OVERLAPPEDWINDOW, 60, 100, 480, 310, nullptr, nullptr, instance, reinterpret_cast<void*>(1));
    const auto second = CreateWindowExW(0, cls.lpszClassName, L"GWinNOME fixture B",
        WS_OVERLAPPEDWINDOW | WS_MAXIMIZE, 580, 100, 480, 310, nullptr, nullptr, instance,
        reinterpret_cast<void*>(2));
    if (!first || !second) return 3;
    ShowWindow(first, SW_SHOWNOACTIVATE);
    ShowWindow(second, SW_SHOWNA);
    MSG msg{};
    BOOL status{};
    while ((status = GetMessageW(&msg, nullptr, 0, 0)) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return status < 0 ? 4 : 0;
}

void FixtureActivation::start() {
    if (!enabled_ || job_ || !qualified_machine() || !local_console() || !ac_power() || !explorer_and_dwm())
        return;
    wchar_t path[MAX_PATH]{};
    const auto length = GetModuleFileNameW(nullptr, path, MAX_PATH);
    if (!length || length >= MAX_PATH) return;
    Handle job(CreateJobObjectW(nullptr, nullptr));
    JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits{};
    limits.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
    if (!job || !SetInformationJobObject(job.get(), JobObjectExtendedLimitInformation, &limits, sizeof(limits)))
        return;
    SIZE_T size{};
    InitializeProcThreadAttributeList(nullptr, 1, 0, &size);
    if (!size) return;
    const std::unique_ptr<void, decltype([](void* p) { HeapFree(GetProcessHeap(), 0, p); })>
        storage(HeapAlloc(GetProcessHeap(), 0, size));
    if (!storage) return;
    const auto list = static_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(storage.get());
    if (!InitializeProcThreadAttributeList(list, 1, 0, &size)) return;
    HANDLE jobs[]{job.get()};
    STARTUPINFOEXW startup{};
    startup.StartupInfo.cb = sizeof(startup);
    startup.lpAttributeList = list;
    PROCESS_INFORMATION child{};
    auto command = std::wstring(L"\"") + path + L"\" --private-pilot-fixtures";
    const auto created = UpdateProcThreadAttribute(list, 0, PROC_THREAD_ATTRIBUTE_JOB_LIST,
        jobs, sizeof(jobs), nullptr, nullptr) &&
        CreateProcessW(path, command.data(), nullptr, nullptr, FALSE, EXTENDED_STARTUPINFO_PRESENT,
                       nullptr, nullptr, &startup.StartupInfo, &child);
    DeleteProcThreadAttributeList(list);
    if (!created) return;
    job_ = std::move(job);
    process_.reset(child.hProcess);
    thread_.reset(child.hThread);
}

void FixtureActivation::stop() {
    revoke(Reason::context_changed);
    job_.reset();
    thread_.reset();
    process_.reset();
}

FixtureActivation::Target FixtureActivation::provenance(HWND window) const {
    if (!window || !process_ || !thread_) return {};
    DWORD pid{};
    const auto tid = GetWindowThreadProcessId(window, &pid);
    BOOL member{};
    if (!tid || tid != GetThreadId(thread_.get()) || !pid || pid != GetProcessId(process_.get()) ||
        WaitForSingleObject(process_.get(), 0) != WAIT_TIMEOUT ||
        WaitForSingleObject(thread_.get(), 0) != WAIT_TIMEOUT ||
        !IsProcessInJob(process_.get(), job_.get(), &member) || !member) return {};
    const auto slot = reinterpret_cast<UINT_PTR>(GetPropW(window, fixture_property));
    return slot == 1 || slot == 2 ? Target{window, static_cast<unsigned>(slot)} : Target{};
}

std::array<Token, 2> FixtureActivation::workspace_priority(const State& state) const {
    std::array<Token, 2> priority{};
    if (!process_) return priority;
    for (const auto& window : state.snapshot()->windows) {
        if (!window.fixture) continue;
        const auto target = provenance(ActivationObservation::resolve(state, window.token));
        if (target.fixture) priority[target.fixture - 1] = window.token;
    }
    return priority;
}

bool FixtureActivation::foreground_host(HWND host) const {
#ifdef GWIN_ACTIVATION_TEST
    if (test_own_host && host) return GetWindowThreadProcessId(host, nullptr) == GetCurrentThreadId();
#endif
    return host_foreground(host);
}

Reason FixtureActivation::verify(const State& state, const Snapshot& snapshot, const GestureContext& context,
                                 HWND host, Target& target) const {
    if (!enabled_) return Reason::pilot_disabled;
    if (!context.placeholders) return Reason::pilot_scope;
    if (const auto result = interaction::observed_candidate(snapshot, context.observation, context.selection);
        result != Reason::ready) return result;
    const auto token = *context.selection;
    if (const auto result = ActivationObservation::continuity(state, token); result != Reason::ready) return result;
    target = provenance(ActivationObservation::resolve(state, token));
    if (!target.window) return Reason::fixture_origin;
    if (const auto result = interaction::fixture_desktop(snapshot, context.selection);
        result != Reason::ready) return result;
    if (!local_console()) return Reason::session;
    if (!ac_power()) return Reason::power;
    if (!qualified_machine() || !explorer_and_dwm()) return Reason::pilot_scope;
    if (!foreground_host(host)) return Reason::foreground;
    const auto row = std::ranges::find(snapshot.windows, token, &WindowView::token);
    return ActivationObservation::read(state, token, *row->monitor);
}

void FixtureActivation::request(const State& state, HWND host, void* consumer, ReadContext read_context) {
    if (running_ || confirmation_) return;
    running_ = true;
    struct Reset { bool& running; ~Reset() { running = false; } } reset{running_};
    const auto started = Clock::now();
    ++sample_.gestures;
    sample_.result = Result::omitted;
    sample_.fixture = 0;
    sample_.revalidation_ns = sample_.issue_ns = sample_.consume_ns = sample_.request_ns = sample_.confirmation_ns = 0;
    const auto initial = state.snapshot();
    const auto context = read_context(consumer, *initial);
    Target first;
    sample_.reason = verify(state, *initial, context, host, first);
    if (sample_.reason != Reason::ready) {
        sample_.revalidation_ns = elapsed(started);
        return;
    }
    if (Clock::now() >= started + interaction::activation_limit) {
        sample_.reason = Reason::expired;
        return;
    }
    sample_.fixture = first.fixture;
    const auto issuing = Clock::now();
    const auto intent = gate_.record(*initial, context.observation, context.selection, started, &sample_.reason,
                                     interaction::activation_limit);
    sample_.issue_ns = elapsed(issuing);
    if (!intent) return;
    const Permit permit(*intent, first);
    ++sample_.issued;
#ifdef GWIN_ACTIVATION_TEST
    if (after_issue) after_issue(consumer);
#endif
    const auto current = state.snapshot();
    const auto current_context = read_context(consumer, *current);
    Target second;
    auto reason = gate_.validity(*intent, *current, current_context.observation, current_context.selection, Clock::now());
    if (reason == Reason::ready && intent->stamp != current_context.observation.stamp) reason = Reason::context_changed;
    if (reason == Reason::ready) reason = verify(state, *current, current_context, host, second);
#ifdef GWIN_ACTIVATION_TEST
    if (reason == Reason::ready && test_native_reason) reason = *test_native_reason;
#endif
    if (reason == Reason::ready && (second.window != permit.target.window || second.fixture != permit.target.fixture ||
        !provenance(second.window).window)) reason = Reason::replaced;
    if (reason == Reason::ready && !foreground_host(host)) reason = Reason::foreground;
    if (reason == Reason::ready && !ac_power()) reason = Reason::power;
    // Recheck publication and generations after native readback and before consumption.
    const auto final = state.snapshot();
    const auto final_context = read_context(consumer, *final);
    if (reason == Reason::ready && (final_context.observation.stamp != intent->stamp ||
        !final_context.placeholders)) reason = Reason::context_changed;
    if (reason == Reason::ready) reason = ActivationObservation::continuity(state, intent->target);
    sample_.revalidation_ns = elapsed(started) - sample_.issue_ns;
    if (reason == Reason::ready)
        reason = gate_.validity(*intent, *final, final_context.observation, final_context.selection, Clock::now());
    if (reason != Reason::ready) {
        if (sample_.result != Result::revoked) {
            gate_.revoke();
            sample_.reason = reason;
        }
        return;
    }
    if (execute(permit, *final, final_context)) read_foreground(state, false);
}

bool FixtureActivation::execute(const Permit& permit, const Snapshot& snapshot, const GestureContext& context) {
    const auto& intent = permit.intent;
    const auto consuming = Clock::now();
    if (!gate_.consume(intent, snapshot, context.observation, context.selection, consuming)) {
        gate_.revoke();
        sample_.reason = Reason::expired;
        return false;
    }
    ++sample_.consumed;
    sample_.consume_ns = elapsed(consuming);
#ifdef GWIN_ACTIVATION_TEST
    test_replay_rejected = !gate_.consume(intent, snapshot, context.observation, context.selection, Clock::now());
#endif
    const auto requested = Clock::now();
    if (requested >= intent.until) {
        sample_.reason = Reason::expired;
        return false;
    }
    ++sample_.requests;
    sample_.result = Result::awaiting;
#ifdef GWIN_ACTIVATION_TEST
    const bool allowed = test_accept;
#else
    const bool allowed = SetForegroundWindow(permit.target.window) != FALSE;
#endif
    sample_.request_ns = elapsed(requested);
    if (allowed) ++sample_.accepted;
    // A native call can dispatch sent messages. A barrier wins over its return.
    if (gate_.generation() != intent.revocation) {
        sample_.result = Result::revoked;
        return false;
    }
    if (!allowed) {
        sample_.result = Result::denied;
        return false;
    }
    confirmation_ = Confirmation{permit.target, intent.target, intent.stamp, requested,
                                 requested + interaction::activation_limit};
    return true;
}

void FixtureActivation::revoke(Reason reason) {
    const bool pending = gate_.revoke();
    if (pending || confirmation_ || (running_ && sample_.result == Result::awaiting)) {
        ++sample_.revoked;
        sample_.result = Result::revoked;
        sample_.reason = reason;
        if (confirmation_) sample_.confirmation_ns = elapsed(confirmation_->requested);
    }
    confirmation_.reset();
}

void FixtureActivation::admitted(const State& state, NativeKey key, Kind kind) {
    const auto token = gate_.pending() ? std::optional(gate_.pending()->target) :
        confirmation_ ? std::optional(confirmation_->token) : std::nullopt;
    if (!token) return;
    if (const auto reason = ActivationObservation::admitted(state, *token, key, kind); reason != Reason::ready)
        revoke(reason);
}

void FixtureActivation::confirm(const State& state, void* consumer, ReadContext read_context,
                                std::optional<NativeKey> foreground_event) {
    if (!confirmation_ || (foreground_event &&
        *foreground_event != reinterpret_cast<NativeKey>(confirmation_->target.window))) return;
    const auto snapshot = state.snapshot();
    const auto context = read_context(consumer, *snapshot);
    if (context.observation.stamp != confirmation_->stamp || context.selection != confirmation_->token ||
        !context.placeholders || interaction::surface_context(*snapshot, context.observation) != Reason::ready) {
        revoke(Reason::context_changed);
        return;
    }
    read_foreground(state, true);
}

void FixtureActivation::read_foreground(const State& state, bool last) {
    const auto check = *confirmation_;
    const bool in_time = Clock::now() < check.until;
    if (in_time) {
        const auto foreground = GetForegroundWindow();
        if (foreground == check.target.window) {
            const auto snapshot = state.snapshot();
            const auto row = std::ranges::find(snapshot->windows, check.token, &WindowView::token);
            const auto target = provenance(foreground);
            const auto reason = target.fixture == check.target.fixture && row != snapshot->windows.end() &&
                row->monitor && ActivationObservation::resolve(state, check.token) == foreground
                ? ActivationObservation::read(state, check.token, *row->monitor) : Reason::replaced;
            if (reason != Reason::ready) {
                revoke(reason);
                return;
            }
            if (confirmation_ && local_console() && ac_power() && Clock::now() < check.until &&
                GetForegroundWindow() == foreground) {
                sample_.confirmation_ns = elapsed(check.requested);
                sample_.result = Result::confirmed;
                ++sample_.confirmed;
                confirmation_.reset();
                return;
            }
        }
    }
    if (confirmation_ && (last || Clock::now() >= check.until)) {
        sample_.reason = Reason::unavailable;
        sample_.confirmation_ns = elapsed(check.requested);
        sample_.result = Result::indeterminate;
        confirmation_.reset();
    }
}

} // namespace gwin::windows
