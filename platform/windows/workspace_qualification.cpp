#include "workspace_qualification.hpp"
#include "workspace_com_acquisition.hpp"
#include "activation_pilot.hpp"
#include "core/workspace_qualification.hpp"
#include "observation.hpp"

#include <dwmapi.h>
#include <psapi.h>
#include <winver.h>
#include <wtsapi32.h>
#include <sstream>
#include <type_traits>

namespace gwin::windows {
namespace {
using namespace qualification;
enum class Result : DWORD { valid, not_qualified = 6, revoked, timeout, invalid, transport, acquisition_failed };
constexpr std::wstring_view worker_option = L"--workspace-topology-worker";
constexpr wchar_t watch_class[] = L"GWinNOME.WorkspaceQualification";
constexpr DWORD query_limit_ms = 2000, reap_limit_ms = 500;

struct Shell {
    Handle process;
    Stamp stamp;
    Build build;
};

struct Reply {
    Stamp stamp;
    Result result{};
    qualification::Snapshot snapshot;
    WorkspaceAcquisition acquisition;
};
static_assert(std::is_trivially_copyable_v<Reply> && sizeof(Reply) <= 2048);

std::uint64_t number(const wchar_t* text) {
    if (!text || !*text || std::wstring_view(text).find_first_not_of(L"0123456789") != std::wstring_view::npos)
        return 0;
    wchar_t* end{};
    return wcstoull(text, &end, 10);
}

std::uint64_t file_version(const wchar_t* path) {
    const auto size = GetFileVersionInfoSizeW(path, nullptr);
    if (!size || size > 1024 * 1024) return 0;
    std::vector<std::byte> bytes(size);
    VS_FIXEDFILEINFO* fixed{};
    void* value{};
    UINT length{};
    if (!GetFileVersionInfoW(path, 0, size, bytes.data()) ||
        !VerQueryValueW(bytes.data(), L"\\", &value, &length) || length < sizeof(*fixed)) return 0;
    fixed = static_cast<VS_FIXEDFILEINFO*>(value);
    if (fixed->dwSignature != VS_FFI_SIGNATURE) return 0;
    return (static_cast<std::uint64_t>(fixed->dwFileVersionMS) << 32) | fixed->dwFileVersionLS;
}

bool composition() {
    BOOL enabled{};
    return SUCCEEDED(DwmIsCompositionEnabled(&enabled)) && enabled;
}

Shell inspect_shell(std::uint64_t request) {
    Shell shell;
    wchar_t windows[MAX_PATH]{}, system[MAX_PATH]{}, live[MAX_PATH]{};
    const auto windows_size = GetWindowsDirectoryW(windows, MAX_PATH);
    const auto system_size = GetSystemDirectoryW(system, MAX_PATH);
    const auto window = GetShellWindow();
    DWORD pid{}, session{}, explorer_session{}, live_size = MAX_PATH;
    if (!windows_size || windows_size >= MAX_PATH || !system_size || system_size >= MAX_PATH || !window ||
        !GetWindowThreadProcessId(window, &pid) || !pid ||
        !ProcessIdToSessionId(GetCurrentProcessId(), &session) || !session ||
        !ProcessIdToSessionId(pid, &explorer_session) || session != explorer_session) return {};
    shell.process.reset(OpenProcess(SYNCHRONIZE | PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid));
    const auto expected = std::wstring(windows) + L"\\explorer.exe";
    FILETIME creation{}, exit{}, kernel{}, user{};
    if (!shell.process || !QueryFullProcessImageNameW(shell.process.get(), 0, live, &live_size) ||
        CompareStringOrdinal(live, -1, expected.c_str(), -1, TRUE) != CSTR_EQUAL ||
        !GetProcessTimes(shell.process.get(), &creation, &exit, &kernel, &user) ||
        WaitForSingleObject(shell.process.get(), 0) != WAIT_TIMEOUT || GetShellWindow() != window) return {};
    shell.stamp = {request, (static_cast<std::uint64_t>(creation.dwHighDateTime) << 32) | creation.dwLowDateTime,
        pid, session};
    constexpr auto key = L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion";
    wchar_t build[16]{};
    DWORD size = sizeof(build);
    if (RegGetValueW(HKEY_LOCAL_MACHINE, key, L"CurrentBuildNumber", RRF_RT_REG_SZ, nullptr, build, &size) == ERROR_SUCCESS)
        shell.build.number = static_cast<DWORD>(number(build));
    size = sizeof(shell.build.update);
    if (RegGetValueW(HKEY_LOCAL_MACHINE, key, L"UBR", RRF_RT_REG_DWORD, nullptr, &shell.build.update, &size) != ERROR_SUCCESS)
        shell.build.update = 0;
    USHORT guest{}, machine{};
    if (IsWow64Process2(GetCurrentProcess(), &guest, &machine) && guest == IMAGE_FILE_MACHINE_UNKNOWN)
        shell.build.architecture = machine;
    shell.build.shell_versions = {file_version(live), file_version((std::wstring(system) + L"\\shell32.dll").c_str()),
        file_version((std::wstring(system) + L"\\twinui.pcshell.dll").c_str())};
    return shell;
}

bool candidate_environment() {
    DWORD edition{};
    return GetProductInfo(10, 0, 0, 0, &edition) && edition == PRODUCT_PROFESSIONAL &&
        qualified_controlled_launch_environment() && composition();
}

bool lab_console(HANDLE shell) {
    struct UserSid {
        alignas(TOKEN_USER) std::array<std::byte, sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE> bytes{};
        PSID read(HANDLE process) {
            HANDLE raw{};
            DWORD used{};
            if (!OpenProcessToken(process, TOKEN_QUERY, &raw)) return nullptr;
            const Handle token(raw);
            if (!GetTokenInformation(raw, TokenUser, bytes.data(), static_cast<DWORD>(bytes.size()), &used))
                return nullptr;
            return reinterpret_cast<const TOKEN_USER*>(bytes.data())->User.Sid;
        }
    } own, desktop;
    const auto user_sid = own.read(GetCurrentProcess());
    const auto shell_sid = desktop.read(shell);
    if (!user_sid || !shell_sid || !EqualSid(user_sid, shell_sid)) return false;
    wchar_t user[64]{}, domain[MAX_COMPUTERNAME_LENGTH + 1]{}, computer[MAX_COMPUTERNAME_LENGTH + 1]{};
    DWORD user_size = ARRAYSIZE(user), domain_size = ARRAYSIZE(domain), computer_size = ARRAYSIZE(computer);
    SID_NAME_USE type{};
    return LookupAccountSidW(nullptr, user_sid, user, &user_size, domain, &domain_size, &type) &&
        GetComputerNameW(computer, &computer_size) && type == SidTypeUser &&
        CompareStringOrdinal(user, -1, L"GWinLab", -1, TRUE) == CSTR_EQUAL &&
        CompareStringOrdinal(domain, -1, computer, -1, TRUE) == CSTR_EQUAL;
}

bool own_supervisor_pipe(HANDLE pipe) {
    ULONG pid{};
    if (!GetNamedPipeServerProcessId(pipe, &pid) || !pid || pid == GetCurrentProcessId()) return false;
    const Handle supervisor(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION | SYNCHRONIZE, FALSE, pid));
    wchar_t own[MAX_PATH]{}, server[MAX_PATH]{};
    const auto length = GetModuleFileNameW(nullptr, own, MAX_PATH);
    DWORD size = MAX_PATH;
    return supervisor && length && length < MAX_PATH &&
        WaitForSingleObject(supervisor.get(), 0) == WAIT_TIMEOUT &&
        QueryFullProcessImageNameW(supervisor.get(), 0, server, &size) &&
        CompareStringOrdinal(own, static_cast<int>(length), server, static_cast<int>(size), TRUE) == CSTR_EQUAL;
}

LRESULT CALLBACK watch_events(HWND window, UINT message, WPARAM w, LPARAM l) {
    if (message == WM_NCCREATE)
        SetWindowLongPtrW(window, GWLP_USERDATA,
            reinterpret_cast<LONG_PTR>(reinterpret_cast<CREATESTRUCTW*>(l)->lpCreateParams));
    auto* revoked = reinterpret_cast<bool*>(GetWindowLongPtrW(window, GWLP_USERDATA));
    if (revoked && message == WM_WTSSESSION_CHANGE) *revoked = true;
    if (revoked && message == WM_POWERBROADCAST) {
        const auto display = w == PBT_POWERSETTINGCHANGE ? session_display_status(l) : std::nullopt;
        if ((display && *display != PowerMonitorOn) || w == PBT_APMSUSPEND ||
            w == PBT_APMRESUMEAUTOMATIC || w == PBT_APMRESUMESUSPEND) *revoked = true;
    }
    return DefWindowProcW(window, message, w, l);
}

int worker(std::span<wchar_t* const> args) {
    if (args.size() != 4 && args.size() != 6) return static_cast<int>(Result::transport);
    BOOL in_job{};
    const auto raw = number(args[1]);
    if (!raw || raw > UINTPTR_MAX || !IsProcessInJob(GetCurrentProcess(), nullptr, &in_job) || !in_job)
        return static_cast<int>(Result::transport);
    const Handle channel(reinterpret_cast<HANDLE>(static_cast<UINT_PTR>(raw)));
    Reply reply{};
    const auto request = number(args[2]);
    if (!request || GetFileType(channel.get()) != FILE_TYPE_PIPE) return static_cast<int>(Result::transport);
    const std::wstring_view mode(args[3]);
    const bool acquisition = mode == L"acquire";
    const bool topology = mode == L"native";
    if ((acquisition || topology) != (args.size() == 6)) return static_cast<int>(Result::transport);
    if (acquisition || topology) {
        if (!own_supervisor_pipe(channel.get())) return static_cast<int>(Result::transport);
        const auto shell = inspect_shell(request);
        reply.stamp = shell.stamp;
        reply.result = Result::revoked;
        const bool qualified = topology ? workspace_topology_contract(shell.build) : workspace_acquisition_build(shell.build);
        if (topology && !qualified) reply.result = Result::not_qualified;
        if (qualified && shell.process && number(args[4]) == shell.stamp.shell_pid &&
            number(args[5]) == shell.stamp.shell_creation && candidate_environment() &&
            (!topology || (lab_console(shell.process.get()) && workspace_topology_proxies()))) {
            inspect_workspace_acquisition_files(reply.acquisition);
            const auto current = inspect_shell(request);
            if (current.stamp == shell.stamp && current.build == shell.build && candidate_environment() &&
                own_supervisor_pipe(channel.get()) && reply.acquisition.registration && reply.acquisition.pinned_files &&
                (!topology || lab_console(current.process.get()))) {
                if (topology) {
                    reply.snapshot.stamp = reply.stamp;
                    const auto read = read_workspace_topology(reply.acquisition, reply.snapshot);
                    reply.result = read ? Result::valid :
                        reply.acquisition.acquired() ? Result::invalid : Result::acquisition_failed;
                } else {
                    acquire_workspace_candidate(reply.acquisition);
                    reply.result = reply.acquisition.acquired() ? Result::valid : Result::acquisition_failed;
                }
            }
        }
    } else
#ifdef GWIN_ACTIVATION_TEST
    if (mode == L"valid" || mode == L"contradictory" || mode == L"stale" || mode == L"timeout") {
        if (mode == L"timeout") Sleep(query_limit_ms + reap_limit_ms + 100);
        reply.stamp = {request, 1, 1, 1};
        reply.result = Result::valid;
        reply.snapshot.stamp = reply.stamp;
        reply.snapshot.order[0] = {1, 0};
        reply.snapshot.order[1] = {2, 0};
        reply.snapshot.current = reply.snapshot.order[1];
        reply.snapshot.count = 2;
        if (mode == L"contradictory") reply.snapshot.order[0] = reply.snapshot.order[1];
        if (mode == L"stale") ++reply.snapshot.stamp.request;
    } else
#endif
    return static_cast<int>(Result::transport);
    DWORD written{};
    return WriteFile(channel.get(), &reply, sizeof(reply), &written, nullptr) && written == sizeof(reply) ?
        0 : static_cast<int>(Result::transport);
}

Handle start_worker(HANDLE job, HANDLE writer, std::uint64_t request, std::wstring_view mode, Stamp shell) {
    wchar_t path[MAX_PATH]{};
    const auto length = GetModuleFileNameW(nullptr, path, MAX_PATH);
    if (!length || length >= MAX_PATH) return {};
    SIZE_T bytes{};
    InitializeProcThreadAttributeList(nullptr, 2, 0, &bytes);
    if (!bytes) return {};
    const std::unique_ptr<void, decltype([](void* p) { HeapFree(GetProcessHeap(), 0, p); })>
        storage(HeapAlloc(GetProcessHeap(), 0, bytes));
    const auto attributes = static_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(storage.get());
    if (!attributes || !InitializeProcThreadAttributeList(attributes, 2, 0, &bytes)) return {};
    STARTUPINFOEXW startup{};
    startup.StartupInfo.cb = sizeof(startup);
    startup.lpAttributeList = attributes;
    PROCESS_INFORMATION child{};
    auto command = std::wstring(L"\"") + path + L"\" " + std::wstring(worker_option) + L" " +
        std::to_wstring(reinterpret_cast<UINT_PTR>(writer)) + L" " + std::to_wstring(request) + L" " + std::wstring(mode);
    if (mode == L"acquire" || mode == L"native")
        command += L" " + std::to_wstring(shell.shell_pid) + L" " + std::to_wstring(shell.shell_creation);
    const auto created = UpdateProcThreadAttribute(attributes, 0, PROC_THREAD_ATTRIBUTE_JOB_LIST,
        &job, sizeof(job), nullptr, nullptr) &&
        UpdateProcThreadAttribute(attributes, 0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST, &writer, sizeof(writer), nullptr, nullptr) &&
        CreateProcessW(path, command.data(), nullptr, nullptr, TRUE, EXTENDED_STARTUPINFO_PRESENT,
                       nullptr, nullptr, &startup.StartupInfo, &child);
    DeleteProcThreadAttributeList(attributes);
    if (!created) return {};
    const Handle thread(child.hThread);
    return Handle(child.hProcess);
}

void report(std::string value) {
    const auto output = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD written{};
    if (output && output != INVALID_HANDLE_VALUE)
        WriteFile(output, value.data(), static_cast<DWORD>(value.size()), &written, nullptr);
}

Result supervise(std::wstring_view mode) {
    const bool acquisition = mode == L"acquire";
    const bool topology = mode == L"native";
    const bool native = topology || acquisition;
    const auto started = GetTickCount64();
    const auto request = started + 1;
    const auto shell = native ? inspect_shell(request) : Shell{};
    if (native) {
        std::ostringstream environment;
        environment << "build=" << shell.build.number << '.' << shell.build.update << " arch=" << std::hex
                    << shell.build.architecture << std::dec << " shell_versions=";
        for (const auto version : shell.build.shell_versions)
            environment << (version >> 48) << '.' << ((version >> 32) & 0xffff) << '.'
                        << ((version >> 16) & 0xffff) << '.' << (version & 0xffff) << ' ';
        const auto bound = candidate_environment();
        const auto lab = topology && shell.process && lab_console(shell.process.get());
        environment << "bound_g16=" << bound << " dwm=" << composition();
        if (topology) environment << " lab=" << lab;
        environment << '\n';
        report(environment.str());
        if (!shell.process || !standard_user() || !readable_session() || !composition()) return Result::revoked;
        if (acquisition && (!bound || !workspace_acquisition_build(shell.build))) return Result::revoked;
        if (topology && !workspace_topology_contract(shell.build)) return Result::not_qualified;
        if (topology && (!bound || !lab)) return Result::revoked;
    }
    bool revoked{};
    const auto instance = GetModuleHandleW(nullptr);
    WNDCLASSW observer{};
    observer.lpfnWndProc = watch_events;
    observer.hInstance = instance;
    observer.lpszClassName = watch_class;
    if (native && !RegisterClassW(&observer)) return Result::transport;
    const std::unique_ptr<std::remove_pointer_t<HWND>, decltype([](HWND w) { DestroyWindow(w); })> window(
        native ? CreateWindowExW(0, watch_class, L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, instance, &revoked) : nullptr);
    SessionWatch watch;
    if (native && (!window || !watch.start(window.get()) || !watch.observes_display())) return Result::revoked;

    const Handle job(CreateJobObjectW(nullptr, nullptr));
    JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits{};
    limits.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
    SECURITY_ATTRIBUTES inherit{sizeof(inherit), nullptr, TRUE};
    HANDLE read{}, write{};
    if (!job || !SetInformationJobObject(job.get(), JobObjectExtendedLimitInformation, &limits, sizeof(limits)) ||
        !CreatePipe(&read, &write, &inherit, 4096)) return Result::transport;
    Handle reader(read), writer(write);
    if (!SetHandleInformation(read, HANDLE_FLAG_INHERIT, 0)) return Result::transport;
    const auto started_worker = GetTickCount64();
    const auto process = start_worker(job.get(), writer.get(), request, mode, shell.stamp);
    writer.reset();
    if (!process) return Result::transport;
    HANDLE handles[]{process.get(), shell.process.get()};
    const DWORD count = native ? 2 : 1;
    const auto deadline = started_worker + query_limit_ms;
    Result outcome = Result::transport;
    for (;;) {
        MSG msg{};
        unsigned drained{};
        for (; drained < 32 && PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE); ++drained)
            DispatchMessageW(&msg);
        if (native && (revoked || !readable_session() || !composition() || WaitForSingleObject(handles[1], 0) != WAIT_TIMEOUT)) {
            outcome = Result::revoked;
            break;
        }
        const auto now = GetTickCount64();
        if (now >= deadline) { outcome = Result::timeout; break; }
        if (WaitForSingleObject(process.get(), 0) == WAIT_OBJECT_0 && drained < 32) {
            DWORD available{}, received{}, code{};
            Reply reply{};
            if (!GetExitCodeProcess(process.get(), &code) || code ||
                !PeekNamedPipe(reader.get(), nullptr, 0, nullptr, &available, nullptr) || available != sizeof(reply) ||
                !ReadFile(reader.get(), &reply, sizeof(reply), &received, nullptr) || received != sizeof(reply)) break;
            const auto expected = native ? shell.stamp : Stamp{request, 1, 1, 1};
            const auto current = native ? inspect_shell(request) : Shell{};
            if (native && (current.stamp != expected || current.build != shell.build)) outcome = Result::revoked;
            else if (reply.stamp != expected) outcome = Result::invalid;
            else if (acquisition) {
                if (GetTickCount64() >= deadline) outcome = Result::timeout;
                else if (!candidate_environment()) outcome = Result::revoked;
                else if (reply.result == Result::revoked || reply.result == Result::acquisition_failed ||
                         (reply.result == Result::valid && reply.acquisition.acquired())) {
                    outcome = reply.result;
                    std::ostringstream observed;
                    report_workspace_acquisition(reply.acquisition, observed);
                    report(observed.str());
                } else outcome = Result::invalid;
            } else if (topology) {
                if (GetTickCount64() >= deadline) outcome = Result::timeout;
                else if (reply.result == Result::valid && reply.acquisition.acquired() &&
                    valid_snapshot(reply.snapshot, expected, GetTickCount64() < deadline)) {
                    auto snapshot = report_workspace_topology(reply.snapshot);
                    const auto context = inspect_shell(request);
                    if (context.stamp != expected || context.build != shell.build ||
                        !candidate_environment() || !lab_console(context.process.get())) outcome = Result::revoked;
                    else if (GetTickCount64() >= deadline) outcome = Result::timeout;
                    else if (snapshot.empty()) outcome = Result::invalid;
                    else {
                        outcome = Result::valid;
                        report(std::move(snapshot));
                    }
                } else if (reply.result == Result::not_qualified || reply.result == Result::revoked ||
                           reply.result == Result::invalid || reply.result == Result::acquisition_failed)
                    outcome = reply.result;
                else outcome = Result::invalid;
            } else if (reply.result == Result::valid)
                outcome = valid_snapshot(reply.snapshot, expected, GetTickCount64() < deadline) ?
                    Result::valid : Result::invalid;
            break;
        }
        if (MsgWaitForMultipleObjectsEx(count, handles, static_cast<DWORD>(deadline - now), QS_ALLINPUT,
                                        MWMO_INPUTAVAILABLE) == WAIT_FAILED) break;
    }
    const auto finished = GetTickCount64();
    const bool forced = WaitForSingleObject(process.get(), 0) == WAIT_TIMEOUT;
    if (forced) TerminateJobObject(job.get(), static_cast<UINT>(outcome));
    const auto reaped = WaitForSingleObject(process.get(), reap_limit_ms) == WAIT_OBJECT_0;
    PROCESS_MEMORY_COUNTERS memory{sizeof(memory)};
    const auto measured = GetProcessMemoryInfo(process.get(), &memory, sizeof(memory)) != FALSE;
    std::ostringstream evidence;
    evidence << "launch_ms=" << started_worker - started << " child_wall_ms=" << finished - started_worker
        << " reap_ms=" << GetTickCount64() - finished << " forced=" << forced << " reaped=" << reaped
        << " peak_working_set_bytes=" << (measured ? std::to_string(memory.PeakWorkingSetSize) : "not_measured")
        << " shell_live=" << (native && WaitForSingleObject(shell.process.get(), 0) == WAIT_TIMEOUT)
        << " dwm=" << composition() << '\n';
    report(evidence.str());
    return reaped ? outcome : Result::transport;
}
} // namespace

std::optional<int> workspace_qualification_command(std::span<wchar_t* const> args) {
    if (args.empty()) return std::nullopt;
    const std::wstring_view option(args.front());
    if (option == worker_option) return worker(args);
    if (option == L"--experimental-workspace-com-acquisition") {
        if (args.size() != 1) return static_cast<int>(Result::transport);
        const auto result = supervise(L"acquire");
        report("acquisition_status=" + std::to_string(static_cast<int>(result)) + "\n");
        return static_cast<int>(result);
    }
    if (option == L"--experimental-workspace-topology") {
        if (args.size() != 1) return static_cast<int>(Result::transport);
        const auto result = supervise(L"native");
        if (result != Result::valid) report("valid=0\n");
        report("topology_status=" + std::to_string(static_cast<int>(result)) + "\n");
        return static_cast<int>(result);
    }
#ifdef GWIN_ACTIVATION_TEST
    if (option == L"--workspace-com-acquisition-check")
        return args.size() == 1 && check_workspace_acquisition_policy() ? 0 : 1;
    if (option == L"--workspace-topology-policy-check")
        return args.size() == 1 && check_workspace_topology_policy() ? 0 : 1;
    if (option == L"--workspace-topology-check") {
        if (args.size() != 2) return 1;
        const std::wstring_view mode(args[1]);
        if (mode != L"valid" && mode != L"timeout" && mode != L"contradictory" && mode != L"stale") return 1;
        const auto expected = mode == L"valid" ? Result::valid : mode == L"timeout" ? Result::timeout : Result::invalid;
        return supervise(mode) == expected ? 0 : 1;
    }
#endif
    return std::nullopt;
}
} // namespace gwin::windows
