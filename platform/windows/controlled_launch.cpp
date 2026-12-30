#include "controlled_launch.hpp"

#ifdef GWIN_CONTROLLED_LAUNCH
#include "activation_pilot.hpp"
#include "launch_fixture.hpp"
#include "launch_fixture_pin.hpp"

#include <bcrypt.h>
#include <objbase.h>
#include <aclapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <softpub.h>
#include <wintrust.h>
#include <xmllite.h>
#include <wrl/client.h>
#include <appmodel.h>
#include <roapi.h>
#include <shobjidl.h>
#include <winrt/Windows.ApplicationModel.h>
#include <winrt/Windows.Management.Deployment.h>
#include <shellapi.h>
#include <chrono>
#include <cstring>
#include <filesystem>
#include <mutex>
#include <thread>

namespace gwin::windows {
namespace {
using namespace std::chrono_literals;
using Clock = launch::Clock;
using Update = LaunchReport::Update;
enum class Handoff { waiting, approved, revoked, dispatched };

long long micros(Clock::time_point start) {
    return std::chrono::duration_cast<std::chrono::microseconds>(Clock::now() - start).count();
}

bool same_path(std::wstring_view a, std::wstring_view b) {
    return CompareStringOrdinal(a.data(), static_cast<int>(a.size()), b.data(), static_cast<int>(b.size()), TRUE)
        == CSTR_EQUAL;
}

bool same_file(const FILE_ID_INFO& a, const FILE_ID_INFO& b) {
    return a.VolumeSerialNumber == b.VolumeSerialNumber && !std::memcmp(&a.FileId, &b.FileId, sizeof(a.FileId));
}

Handle open_target(const std::wstring& path, bool directory, FILE_ID_INFO& id) {
    constexpr std::wstring_view prefix = L"\\\\?\\";
    const auto raw = CreateFileW(path.c_str(), directory ? FILE_READ_ATTRIBUTES | READ_CONTROL : GENERIC_READ,
                           directory ? FILE_SHARE_READ | FILE_SHARE_WRITE : FILE_SHARE_READ,
                           nullptr, OPEN_EXISTING, FILE_FLAG_OPEN_REPARSE_POINT |
                           (directory ? FILE_FLAG_BACKUP_SEMANTICS : 0), nullptr);
    if (raw == INVALID_HANDLE_VALUE) return {};
    Handle file(raw);
    wchar_t final_path[MAX_PATH + 4]{};
    const auto count = GetFinalPathNameByHandleW(file.get(), final_path, ARRAYSIZE(final_path), FILE_NAME_NORMALIZED);
    FILE_ATTRIBUTE_TAG_INFO attributes{};
    if (count <= prefix.size() || count >= ARRAYSIZE(final_path) ||
        !same_path(std::wstring_view(final_path, prefix.size()), prefix) ||
        !same_path(std::wstring_view(final_path + prefix.size(), count - prefix.size()), path) ||
        !GetFileInformationByHandleEx(file.get(), FileAttributeTagInfo, &attributes, sizeof(attributes)) ||
        (attributes.FileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) ||
        static_cast<bool>(attributes.FileAttributes & FILE_ATTRIBUTE_DIRECTORY) != directory ||
        !GetFileInformationByHandleEx(file.get(), FileIdInfo, &id, sizeof(id))) return {};
    return file;
}

bool fixture_bytes(HANDLE file, const std::wstring& path) {
    LARGE_INTEGER size{};
    if (!GetFileSizeEx(file, &size) || size.QuadPart <= 0 || size.QuadPart > 2 * 1024 * 1024) return false;
    WIN32_FIND_STREAM_DATA stream{};
    const auto streams = FindFirstStreamW(path.c_str(), FindStreamInfoStandard, &stream, 0);
    if (streams == INVALID_HANDLE_VALUE) return false;
    const bool unnamed = std::wstring_view(stream.cStreamName) == L"::$DATA";
    const bool only_unnamed = unnamed && !FindNextStreamW(streams, &stream) && GetLastError() == ERROR_HANDLE_EOF;
    FindClose(streams);
    if (!only_unnamed) return false;

    std::vector<UCHAR> bytes(static_cast<std::size_t>(size.QuadPart));
    DWORD read{};
    std::array<UCHAR, 32> digest{};
    if (!ReadFile(file, bytes.data(), static_cast<DWORD>(bytes.size()), &read, nullptr) || read != bytes.size() ||
        BCryptHash(BCRYPT_SHA256_ALG_HANDLE, nullptr, 0, bytes.data(), read, digest.data(),
                   static_cast<ULONG>(digest.size())) != 0) return false;
    constexpr std::string_view expected = GWIN_LAUNCH_FIXTURE_SHA;
    constexpr std::string_view hex = "0123456789abcdef";
    for (std::size_t i = 0; i < digest.size(); ++i)
        if (hex[digest[i] >> 4] != expected[2 * i] || hex[digest[i] & 15] != expected[2 * i + 1]) return false;
    return true;
}

bool absent(LSTATUS error) { return error == ERROR_FILE_NOT_FOUND || error == ERROR_PATH_NOT_FOUND; }

bool key_absent(HKEY hive, const wchar_t* path) {
    HKEY key{};
    const auto result = RegOpenKeyExW(hive, path, 0, KEY_READ, &key);
    if (result == ERROR_SUCCESS) RegCloseKey(key);
    return absent(result);
}

bool registry_value(HKEY hive, const wchar_t* path, const wchar_t* name, std::wstring_view expected) {
    wchar_t data[128]{};
    DWORD size = sizeof(data);
    return RegGetValueW(hive, path, name, RRF_RT_REG_SZ, nullptr, data, &size) == ERROR_SUCCESS &&
        std::wstring_view(data) == expected;
}

bool value_absent(HKEY hive, const wchar_t* path, const wchar_t* name) {
    DWORD size{};
    return absent(RegGetValueW(hive, path, name, RRF_RT_ANY, nullptr, nullptr, &size));
}

bool direct_executable(const std::wstring& path) {
    constexpr auto verb = L"exefile\\shell\\open";
    constexpr auto command = L"exefile\\shell\\open\\command";
    constexpr auto layers = L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\AppCompatFlags\\Layers";
    SetLastError(ERROR_SUCCESS);
    wchar_t compatibility[2]{};
    const auto inherited = GetEnvironmentVariableW(L"__COMPAT_LAYER", compatibility, ARRAYSIZE(compatibility));
    const bool unlayered = !inherited && GetLastError() == ERROR_ENVVAR_NOT_FOUND;
    const auto filename = std::filesystem::path(path).filename().native();
    const auto image_options =
        L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\Image File Execution Options\\" + filename;
    return unlayered &&
        registry_value(HKEY_CLASSES_ROOT, L".exe", nullptr, L"exefile") &&
        registry_value(HKEY_CLASSES_ROOT, command, nullptr, L"\"%1\" %*") &&
        (value_absent(HKEY_CLASSES_ROOT, command, L"IsolatedCommand") ||
         registry_value(HKEY_CLASSES_ROOT, command, L"IsolatedCommand", L"\"%1\" %*")) &&
        value_absent(HKEY_CLASSES_ROOT, command, L"DelegateExecute") &&
        value_absent(HKEY_CLASSES_ROOT, verb, L"ExplorerCommandHandler") &&
        key_absent(HKEY_CLASSES_ROOT, L"exefile\\shell\\open\\ddeexec") &&
        key_absent(HKEY_CLASSES_ROOT, L"exefile\\shell\\open\\DropTarget") &&
        key_absent(HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\FileExts\\.exe\\UserChoice") &&
        key_absent(HKEY_LOCAL_MACHINE, image_options.c_str()) &&
        value_absent(HKEY_CURRENT_USER, layers, path.c_str()) &&
        value_absent(HKEY_LOCAL_MACHINE, layers, path.c_str());
}

#include "win32_launch_policy.inl"
#include "packaged_launch_policy.inl"

void pump() {
    MSG msg{};
    for (unsigned n = 0; n < 32 && PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE); ++n)
        DispatchMessageW(&msg);
}

bool effect_visible(DWORD pid, bool fixture) {
    struct Search { DWORD pid; bool fixture; bool visible; } search{pid, fixture, false};
    EnumWindows([](HWND window, LPARAM parameter) -> BOOL {
        auto& observed = *reinterpret_cast<Search*>(parameter);
        DWORD owner{};
        wchar_t name[96]{};
        if (!GetWindowThreadProcessId(window, &owner) || owner != observed.pid || !IsWindowVisible(window))
            return TRUE;
        if (!observed.fixture ? !GetWindow(window, GW_OWNER) :
            GetClassNameW(window, name, ARRAYSIZE(name)) && std::wstring_view(name) == launch_fixture_class &&
            GetPropW(window, launch_fixture_ready) == reinterpret_cast<HANDLE>(1)) {
            observed.visible = true;
            return FALSE;
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&search));
    return search.visible;
}

bool new_process(HANDLE process, const std::wstring& path, FILETIME requested) {
    wchar_t image[MAX_PATH]{};
    DWORD length = ARRAYSIZE(image);
    FILETIME created{}, exited{}, kernel{}, user{};
    return GetProcessTimes(process, &created, &exited, &kernel, &user) &&
        CompareFileTime(&created, &requested) >= 0 &&
        QueryFullProcessImageNameW(process, 0, image, &length) &&
        same_path(std::wstring_view(image, length), path);
}

bool observe(HANDLE process, DWORD pid, bool fixture) {
    const std::unique_ptr<std::remove_pointer_t<HWINEVENTHOOK>, decltype(&UnhookWinEvent)> hook(
        SetWinEventHook(EVENT_OBJECT_SHOW, EVENT_OBJECT_SHOW, nullptr,
            [](HWINEVENTHOOK, DWORD, HWND, LONG, LONG, DWORD, DWORD) {}, pid, 0, WINEVENT_OUTOFCONTEXT),
        UnhookWinEvent);
    const auto until = Clock::now() + 2200ms;
    do {
        if (effect_visible(pid, fixture)) return true;
        if (!hook || !readable_session()) break;
        const auto remaining = std::chrono::ceil<std::chrono::milliseconds>(until - Clock::now()).count();
        if (remaining <= 0) break;
        if (MsgWaitForMultipleObjectsEx(1, &process, static_cast<DWORD>(remaining), QS_ALLINPUT,
                                       MWMO_INPUTAVAILABLE) != WAIT_OBJECT_0 + 1) break;
        pump();
    } while (Clock::now() < until);
    return false;
}
}

struct ControlledLaunch::Target {
    launch::Target kind{};
    std::wstring file, directory;
    FILE_ID_INFO file_id{}, directory_id{};
    const Win32Profile* profile{};
    LARGE_INTEGER change{};
    std::optional<PackagedDestination> package;
};

struct ControlledLaunch::Job {
    std::shared_ptr<const Target> target;
    Handle ready{CreateEventW(nullptr, FALSE, FALSE, nullptr)}, wake{CreateEventW(nullptr, TRUE, FALSE, nullptr)};
    HWND surface{};
    DWORD session{};
    LaunchMode mode{};
    Clock::time_point start, deadline;
    std::mutex mutex;
    Handoff handoff{Handoff::waiting};
    LaunchReport visible, result;
    std::uint64_t discovery{};
    std::array<std::shared_ptr<const Target>, launch::target_slots> found;

    void publish(Update update, bool finished = false) {
        const std::scoped_lock lock(mutex);
        result.update = update;
        result.finished = finished;
        visible = result;
        SetEvent(ready.get());
    }
};

bool ControlledLaunch::configure(LaunchMode mode) {
    if (mode == LaunchMode::disabled || !qualified_controlled_launch_environment()) return false;
    if (mode == LaunchMode::win32 || uses_packages(mode)
#ifdef GWIN_ACTIVATION_TEST
        || mode == LaunchMode::win32_check || mode == LaunchMode::win32_stale ||
           mode == LaunchMode::win32_slow || mode == LaunchMode::win32_pilot
#endif
        ) {
        mode_ = mode;
        return true;
    }
    std::filesystem::path path(GWIN_LAUNCH_FIXTURE_PATH);
    path.make_preferred();
    wchar_t module[MAX_PATH]{};
    const auto length = GetModuleFileNameW(nullptr, module, ARRAYSIZE(module));
    if (!length || length >= ARRAYSIZE(module) || path.native().size() >= MAX_PATH ||
        !path.is_absolute() || path.native().size() < 4 || path.native()[1] != L':' ||
        path.native().find(L':', 2) != std::wstring::npos || GetDriveTypeW(path.root_path().c_str()) != DRIVE_FIXED ||
        !same_path((std::filesystem::path(module).parent_path() / L"controlled-launch" / L"gwin-launch-fixture.exe").native(),
                   path.native())) return false;

    auto target = std::make_shared<Target>();
    target->kind = launch::Target::fixture;
    target->file = path.native();
    target->directory = path.parent_path().native();
    const auto directory = open_target(target->directory, true, target->directory_id);
    const auto file = open_target(target->file, false, target->file_id);
    if (!directory || !file) return false;
    target_ = std::move(target);
    mode_ = mode;
    return true;
}

bool ControlledLaunch::commercial() const { return enabled() && !fixture_enabled(); }

void ControlledLaunch::discover(std::uint64_t generation) {
    if (!commercial() || !generation || generation == discovered_ || job_) return;
    discovered_ = generation;
    installed_ = {};
    discovery_us_ = 0;
    try {
        auto job = std::make_shared<Job>();
        job->discovery = generation;
        job->mode = mode_;
        submit(job);
    } catch (const std::exception&) {}
}

bool ControlledLaunch::eligible(launch::Target kind, std::uint64_t generation) const {
    if (kind == launch::Target::fixture) return fixture_enabled();
    if (!commercial() || !generation || generation != discovered_) return false;
    const auto slot = static_cast<std::size_t>(kind);
    return slot < installed_.size() && static_cast<bool>(installed_[slot]);
}

bool ControlledLaunch::injected_input() const {
#ifdef GWIN_ACTIVATION_TEST
    return enabled() && mode_ != LaunchMode::fixture && mode_ != LaunchMode::win32 && mode_ != LaunchMode::integrated;
#else
    return false;
#endif
}

HANDLE ControlledLaunch::event() const { return job_ ? job_->ready.get() : nullptr; }

bool ControlledLaunch::start(launch::Target kind, std::uint64_t generation, std::uint64_t gesture,
                             HWND surface, DWORD session, Clock::time_point deadline) {
    if (job_ || !eligible(kind, generation)) return false;
    try {
        auto job = std::make_shared<Job>();
        job->target = kind == launch::Target::fixture ? target_ : installed_[static_cast<std::size_t>(kind)];
#ifdef GWIN_ACTIVATION_TEST
        if (mode_ == LaunchMode::win32_stale || (mode_ == LaunchMode::package_stale && job->target->package)) {
            auto stale = std::make_shared<Target>(*job->target);
            if (stale->package) stale->package->full_name.clear();
            else --stale->change.QuadPart;
            job->target = std::move(stale);
        }
#endif
        job->surface = surface;
        job->session = session;
        job->mode = mode_;
        job->start = Clock::now();
        job->deadline = deadline;
        job->visible.gesture = job->result.gesture = gesture;
        job->visible.target = job->result.target = kind;
        return submit(job);
    } catch (const std::exception&) {
        return false;
    }
}

bool ControlledLaunch::submit(const std::shared_ptr<Job>& job) {
    if (!job->ready || !job->wake) return false;
    std::thread worker([job] {
        run(job);
        job->publish(job->result.update, true);
    });
    worker.detach(); // Owns only Job. Closing App never joins a possibly blocked Shell call.
    job_ = job;
    return true;
}

bool ControlledLaunch::approve() {
    if (!job_ || job_->discovery) return false;
    const std::scoped_lock lock(job_->mutex);
    if (job_->handoff != Handoff::waiting || Clock::now() >= job_->deadline) return false;
    job_->handoff = Handoff::approved;
    SetEvent(job_->wake.get());
    return true;
}

bool ControlledLaunch::revoke() {
    if (!job_ || job_->discovery) return false;
    const std::scoped_lock lock(job_->mutex);
    if (job_->handoff == Handoff::dispatched) return false;
    job_->handoff = Handoff::revoked;
    SetEvent(job_->wake.get());
    return true;
}

LaunchReport ControlledLaunch::report() {
    if (!job_) return {};
    LaunchReport report;
    {
        const std::scoped_lock lock(job_->mutex);
        report = job_->visible;
        if (report.finished && job_->discovery && job_->handoff != Handoff::revoked) {
            installed_ = std::move(job_->found);
            discovery_us_ = report.validation_us;
        }
        if (report.finished && report.update == Update::denied && job_->target)
            installed_[static_cast<std::size_t>(job_->target->kind)].reset();
    }
    if (report.finished) job_.reset();
    return report;
}

void ControlledLaunch::run(const std::shared_ptr<Job>& job) {
    auto finish = [&](Update update) { job->result.update = update; };
    try {
        const auto co = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
        if (FAILED(co)) { job->result.error = static_cast<DWORD>(co); finish(Update::error); return; }
        struct Apartment { ~Apartment() { CoUninitialize(); } } apartment;
        struct Runtime {
            bool initialized{};
            ~Runtime() { if (initialized) RoUninitialize(); }
        } runtime;
        if ((job->discovery && uses_packages(job->mode)) || (job->target && job->target->package))
            runtime.initialized = SUCCEEDED(RoInitialize(RO_INIT_SINGLETHREADED));
        const auto validation_start = Clock::now();
        if (job->discovery) {
            if (runtime.initialized && activation_manager()) {
                for (const auto& profile : packaged_profiles) {
                    auto package = resolve_package(profile);
                    if (!package) continue;
                    auto target = std::make_shared<Target>();
                    target->kind = profile.kind;
                    target->package = std::move(package);
                    job->found[static_cast<std::size_t>(target->kind)] = std::move(target);
                }
            }
            for (std::size_t i = 0; i < profiles.size() && WaitForSingleObject(job->wake.get(), 0) == WAIT_TIMEOUT; ++i) {
                auto target = std::make_shared<Target>();
                target->profile = &profiles[i];
                target->kind = target->profile->kind;
                const auto path = installed_path(*target->profile);
                if (!path) continue;
                target->file = path->native();
                target->directory = path->parent_path().native();
                const auto directory = open_target(target->directory, true, target->directory_id);
                const auto file = open_target(target->file, false, target->file_id);
                FILE_BASIC_INFO info{};
                if (directory && file && GetFileInformationByHandleEx(file.get(), FileBasicInfo, &info, sizeof(info)) &&
                    validate_win32(*target->profile, target->file, file.get(), directory.get(), true)) {
                    target->change = info.ChangeTime;
                    job->found[static_cast<std::size_t>(target->kind)] = std::move(target);
                }
            }
            job->result.validation_us = micros(validation_start);
            return;
        }
        const auto& target = *job->target;
        FILE_ID_INFO file_id{}, directory_id{};
        std::vector<Handle> ancestors;
        Handle directory, file;
        ComPtr<IApplicationActivationManager> activation;
        bool validated{};
        if (target.package) {
            if (runtime.initialized) activation = activation_manager();
            validated = activation && current_package(*target.package);
        } else {
            for (auto path = std::filesystem::path(target.directory).parent_path(); path != path.root_path();
                 path = path.parent_path()) {
                auto ancestor = open_target(path.native(), true, directory_id);
                if (!ancestor) { finish(Update::denied); return; }
                ancestors.push_back(std::move(ancestor));
            }
            directory = open_target(target.directory, true, directory_id);
            file = open_target(target.file, false, file_id);
            FILE_BASIC_INFO info{};
            validated = directory && file && same_file(directory_id, target.directory_id) &&
                same_file(file_id, target.file_id) && (target.profile ?
                    GetFileInformationByHandleEx(file.get(), FileBasicInfo, &info, sizeof(info)) &&
                    info.ChangeTime.QuadPart == target.change.QuadPart &&
                    validate_win32(*target.profile, target.file, file.get(), directory.get(), true) :
                    fixture_bytes(file.get(), target.file));
        }
        job->result.validation_us = micros(validation_start);
        if (!validated) { finish(Update::denied); return; }

#ifdef GWIN_ACTIVATION_TEST
        if (job->mode == LaunchMode::test_hold && WaitForSingleObject(job->wake.get(), 700) == WAIT_OBJECT_0) {
            finish(Update::revoked);
            return;
        }
#endif
        job->publish(Update::ready);
        const auto wake = job->wake.get();
        for (;;) {
            const auto remaining = std::chrono::ceil<std::chrono::milliseconds>(job->deadline - Clock::now()).count();
            if (remaining <= 0) { finish(Update::revoked); return; }
            const auto wait = MsgWaitForMultipleObjectsEx(1, &wake, static_cast<DWORD>(remaining),
                                                          QS_ALLINPUT, MWMO_INPUTAVAILABLE);
            if (wait == WAIT_OBJECT_0) break;
            if (wait != WAIT_OBJECT_0 + 1) { finish(Update::revoked); return; }
            pump();
        }
        DWORD session{};
        FILE_ID_INFO current_file{}, current_directory{};
        const auto final_dir = target.package ? Handle{} : open_target(target.directory, true, current_directory);
        const auto final_file = target.package ? Handle{} : open_target(target.file, false, current_file);
        const bool still_current = target.package ? current_package(*target.package) :
            final_dir && final_file && same_file(current_directory, directory_id) &&
            same_file(current_file, file_id) && direct_executable(target.file) &&
            (!target.profile || validate_win32(*target.profile, target.file, final_file.get(), final_dir.get(), false));
        const bool context = qualified_controlled_launch_environment() &&
            ProcessIdToSessionId(GetCurrentProcessId(), &session) && session == job->session &&
            GetForegroundWindow() == job->surface && IsWindowVisible(job->surface);
        if (!still_current) { finish(Update::denied); return; }
        bool committed{};
        {
            const std::scoped_lock lock(job->mutex);
            committed = context && job->handoff == Handoff::approved && Clock::now() < job->deadline;
            if (committed) job->handoff = Handoff::dispatched;
        }
        if (!committed) { finish(Update::revoked); return; }

        ++job->result.dispatches;
        job->result.dispatch_us = micros(job->start);
        const auto dispatched = Clock::now();
        job->result.dispatched_at = dispatched;
        job->publish(Update::dispatched);
#ifdef GWIN_ACTIVATION_TEST
        if (job->mode == LaunchMode::test_error || job->mode == LaunchMode::test_slow ||
            job->mode == LaunchMode::test_hold || job->mode == LaunchMode::win32_check || job->mode == LaunchMode::win32_stale ||
            job->mode == LaunchMode::win32_slow || job->mode == LaunchMode::package_check ||
            job->mode == LaunchMode::package_stale || job->mode == LaunchMode::package_slow) {
            const bool slow = job->mode == LaunchMode::test_slow || job->mode == LaunchMode::win32_slow ||
                job->mode == LaunchMode::package_slow;
            if (slow) Sleep(3700);
            job->result.api_us = micros(dispatched);
            if (target.package) {
                job->result.activation_returned = true;
                job->result.activation_hr = E_ACCESSDENIED;
            } else job->result.error = ERROR_ACCESS_DENIED;
            finish(slow ? Update::unknown : Update::error);
            return;
        }
#endif
        FILETIME requested{};
        GetSystemTimePreciseAsFileTime(&requested);
        if (target.package) {
            job->result.activation_hr = activation->ActivateApplication(target.package->profile->aumid, L"", AO_NONE,
                                                                        &job->result.pid);
            job->result.activation_returned = true;
            job->result.api_us = micros(dispatched);
            const bool ok = SUCCEEDED(job->result.activation_hr);
            job->result.returns = ok ? 1u : 0u;
            if (Clock::now() >= dispatched + 3s) { finish(Update::unknown); return; }
            if (!ok) { finish(Update::error); return; }
            const Handle process(job->result.pid ?
                OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION | SYNCHRONIZE, FALSE, job->result.pid) : nullptr);
            const auto instance = process ? correlate_package_process(process.get(), *target.package, requested) :
                PackageProcess::unknown;
            job->result.new_process = instance == PackageProcess::created;
            job->result.reused_process = instance == PackageProcess::existing;
            job->publish(Update::returned);
            if (job->result.new_process && observe(process.get(), job->result.pid, false) &&
                Clock::now() < dispatched + 3s) {
                job->result.observation_us = micros(dispatched);
                finish(Update::observed);
            } else finish(Update::unknown);
            return;
        }
        SHELLEXECUTEINFOW request{};
        request.cbSize = sizeof(request);
        request.fMask = SEE_MASK_NOASYNC | SEE_MASK_FLAG_NO_UI | SEE_MASK_NOCLOSEPROCESS;
        request.lpVerb = L"open";
        request.lpFile = target.file.c_str();
        request.lpParameters = L"";
        request.lpDirectory = target.directory.c_str();
        request.nShow = SW_SHOWNORMAL;
        const auto ok = ShellExecuteExW(&request);
        const auto error = ok ? ERROR_SUCCESS : GetLastError();
        const Handle process(request.hProcess);
        job->result.api_us = micros(dispatched);
        job->result.error = error;
        job->result.pid = process ? GetProcessId(process.get()) : 0;
        job->result.returns = ok ? 1u : 0u;
        if (Clock::now() >= dispatched + 3s) { finish(Update::unknown); return; }
        if (!ok) { finish(Update::error); return; }
        job->result.new_process = process && new_process(process.get(), target.file, requested);
        job->publish(Update::returned);
        if (job->result.new_process && job->result.pid && observe(process.get(), job->result.pid, !target.profile) &&
            Clock::now() < dispatched + 3s) {
            job->result.observation_us = micros(dispatched);
            finish(Update::observed);
        } else finish(Update::unknown);
    } catch (const std::exception&) {
        job->result.error = ERROR_GEN_FAILURE;
        finish(job->result.returns ? Update::unknown : Update::error);
    }
}
}
#else
namespace gwin::windows {
bool ControlledLaunch::configure(LaunchMode) { return false; }
bool ControlledLaunch::commercial() const { return false; }
void ControlledLaunch::discover(std::uint64_t) {}
bool ControlledLaunch::eligible(launch::Target, std::uint64_t) const { return false; }
bool ControlledLaunch::injected_input() const { return false; }
HANDLE ControlledLaunch::event() const { return nullptr; }
bool ControlledLaunch::start(launch::Target, std::uint64_t, std::uint64_t, HWND, DWORD, launch::Clock::time_point) { return false; }
bool ControlledLaunch::approve() { return false; }
bool ControlledLaunch::revoke() { return false; }
LaunchReport ControlledLaunch::report() { return {}; }
}
#endif
