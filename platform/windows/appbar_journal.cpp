#include "appbar_journal.hpp"
#include "platform/windows/observation.hpp"

#include <shlobj.h>
#include <shellscalingapi.h>
#include <sddl.h>
#include <algorithm>
#include <cstring>
#include <tuple>

namespace gwin::appbar {
namespace {

struct PrivateSecurity {
    PSECURITY_DESCRIPTOR descriptor{};
    SECURITY_ATTRIBUTES attributes{sizeof(attributes), nullptr, FALSE};

    PrivateSecurity() {
        if (ConvertStringSecurityDescriptorToSecurityDescriptorW(L"D:P(A;;GA;;;OW)", SDDL_REVISION_1,
                &descriptor, nullptr)) attributes.lpSecurityDescriptor = descriptor;
    }
    ~PrivateSecurity() { if (descriptor) LocalFree(descriptor); }
};

unsigned signature(const Record& record) {
    const auto* bytes = reinterpret_cast<const unsigned char*>(&record);
    unsigned sum = 2166136261u;
    for (std::size_t n = 0; n < offsetof(Record, checksum); ++n) sum = (sum ^ bytes[n]) * 16777619u;
    return sum;
}

bool valid(const Record& record) {
    if (record.magic != Record{}.magic || record.version != 1 || record.reserved ||
        record.checksum != signature(record) || !record.generation || !record.owner || !record.shell ||
        record.owner.pid == record.shell.pid || record.owner.session != record.shell.session ||
        record.stage > Stage::conflict || record.cause > Cause::restore ||
        !record.baseline.count || record.baseline.count > record.baseline.displays.size()) return false;
    const auto& primary = record.baseline.displays.front();
    auto edge = primary.bounds;
    edge.top = primary.work.top;
    if (strip(primary, edge) != record.requested) return false;
    if (record.stage == Stage::applied && !grant_matches(record.granted, record.requested, primary)) return false;
    for (unsigned n = 0; n < record.baseline.count; ++n) {
        const auto& display = record.baseline.displays[n];
        if (!inside(display.work, display.bounds) || !display.dpi || display.dpi > 960 ||
            !display.device.front() || display.device.back()) return false;
    }
    return true;
}

Box box(RECT rect) { return {rect.left, rect.top, rect.right, rect.bottom}; }

struct Collection {
    Snapshot result;
    unsigned primary{};
};

BOOL CALLBACK collect(HMONITOR monitor, HDC, LPRECT, LPARAM context) {
    auto& c = *reinterpret_cast<Collection*>(context);
    MONITORINFOEXW info{};
    info.cbSize = sizeof(info);
    UINT x{}, y{};
    if (c.result.count == c.result.displays.size() || !GetMonitorInfoW(monitor, &info) ||
        FAILED(GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &x, &y)) || !x || x != y) return FALSE;
    auto& next = c.result.displays[c.result.count++];
    next = {box(info.rcMonitor), box(info.rcWork), {}, x};
    std::copy_n(info.szDevice, next.device.size(), next.device.begin());
    if (!inside(next.work, next.bounds)) return FALSE;
    if (info.dwFlags & MONITORINFOF_PRIMARY) {
        ++c.primary;
        std::swap(c.result.displays.front(), next);
    }
    return TRUE;
}

std::wstring image(HANDLE process) {
    std::wstring path(32768, L'\0');
    DWORD length = static_cast<DWORD>(path.size());
    if (!QueryFullProcessImageNameW(process, 0, path.data(), &length)) return {};
    path.resize(length);
    return path;
}

bool same_user(HANDLE target) {
    auto user = [](HANDLE process, auto& buffer) {
        HANDLE token{};
        if (!OpenProcessToken(process, TOKEN_QUERY, &token)) return false;
        Handle handle(token);
        DWORD size{};
        return GetTokenInformation(handle.get(), TokenUser, buffer.data(), static_cast<DWORD>(buffer.size()), &size) != FALSE;
    };
    alignas(TOKEN_USER) std::array<std::byte, sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE> self{}, other{};
    return user(GetCurrentProcess(), self) && user(target, other) &&
        EqualSid(reinterpret_cast<const TOKEN_USER*>(self.data())->User.Sid,
                 reinterpret_cast<const TOKEN_USER*>(other.data())->User.Sid);
}

} // namespace

Journal::Journal(std::wstring path) : path_(std::move(path)) {}

Read Journal::read(Record& record) const {
    record = {};
    if (path_.empty()) return Read::invalid;
    Handle file(CreateFileW(path_.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE, nullptr,
                           OPEN_EXISTING, FILE_FLAG_OPEN_REPARSE_POINT, nullptr));
    if (file.get() == INVALID_HANDLE_VALUE)
        return GetLastError() == ERROR_FILE_NOT_FOUND ? Read::absent : Read::invalid;
    BY_HANDLE_FILE_INFORMATION info{};
    DWORD bytes{};
    if (!GetFileInformationByHandle(file.get(), &info) || info.nFileSizeHigh || info.nFileSizeLow != sizeof(record) ||
        (info.dwFileAttributes & (FILE_ATTRIBUTE_REPARSE_POINT | FILE_ATTRIBUTE_DIRECTORY)) ||
        !ReadFile(file.get(), &record, sizeof(record), &bytes, nullptr) || bytes != sizeof(record) || !valid(record))
        return Read::invalid;
    return Read::valid;
}

bool Journal::save(Record record) const {
    if (path_.empty()) return false;
    record.checksum = signature(record);
    if (!valid(record)) return false;
    const auto temp = path_ + L"." + std::to_wstring(GetCurrentProcessId()) + L"." +
        std::to_wstring(GetTickCount64()) + L".tmp";
    PrivateSecurity security;
    if (!security.descriptor) return false;
    Handle file(CreateFileW(temp.c_str(), GENERIC_WRITE, 0, &security.attributes, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr));
    if (file.get() == INVALID_HANDLE_VALUE) return false;
    DWORD bytes{};
    const bool written = WriteFile(file.get(), &record, sizeof(record), &bytes, nullptr) &&
        bytes == sizeof(record) && FlushFileBuffers(file.get());
    file.reset();
    if (!written || !MoveFileExW(temp.c_str(), path_.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        DeleteFileW(temp.c_str());
        return false;
    }
    Record check{};
    return read(check) == Read::valid && std::memcmp(&record, &check, sizeof(record)) == 0;
}

Handle exclusive_event(const wchar_t* name) {
    PrivateSecurity security;
    if (!security.descriptor) return {};
    Handle event(CreateEventW(&security.attributes, TRUE, FALSE, name));
    if (GetLastError() == ERROR_ALREADY_EXISTS) return {};
    return event;
}

bool recovery_idle() {
    Handle recovery(OpenEventW(SYNCHRONIZE, FALSE, live_channel.recovery));
    return !recovery && GetLastError() == ERROR_FILE_NOT_FOUND;
}

std::wstring journal_path() {
    DWORD session{};
    PWSTR path{};
    if (!ProcessIdToSessionId(GetCurrentProcessId(), &session) ||
        FAILED(SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &path))) return {};
    std::wstring result(path);
    CoTaskMemFree(path);
    return result + L"\\GWinNOME-07.2-" + std::to_wstring(session) + L".bin";
}

std::wstring module_path() {
    std::wstring path(32768, L'\0');
    const DWORD size = GetModuleFileNameW(nullptr, path.data(), static_cast<DWORD>(path.size()));
    if (!size || size == path.size()) return {};
    path.resize(size);
    return path;
}

Identity identity(HANDLE process) {
    Identity id{};
    FILETIME created{}, unused{}, kernel{}, user{};
    id.pid = GetProcessId(process);
    if (!id.pid || !ProcessIdToSessionId(id.pid, &id.session) ||
        !GetProcessTimes(process, &created, &unused, &kernel, &user)) return {};
    id.created = (std::uint64_t(created.dwHighDateTime) << 32) | created.dwLowDateTime;
    return id;
}

Identity explorer_identity() {
    DWORD pid{};
    const auto window = GetShellWindow();
    if (!window || !GetWindowThreadProcessId(window, &pid)) return {};
    Handle process(OpenProcess(SYNCHRONIZE | PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid));
    const auto id = process ? identity(process.get()) : Identity{};
    if (!id || id.session != identity(GetCurrentProcess()).session) return {};
    wchar_t directory[MAX_PATH]{};
    const auto size = GetWindowsDirectoryW(directory, MAX_PATH);
    if (!size || size >= MAX_PATH) return {};
    const auto expected = std::wstring(directory) + L"\\explorer.exe";
    if (_wcsicmp(image(process.get()).c_str(), expected.c_str()) != 0 ||
        WaitForSingleObject(process.get(), 0) != WAIT_TIMEOUT || GetShellWindow() != window) return {};
    return id;
}

bool console_session() {
    DWORD session{};
    return ProcessIdToSessionId(GetCurrentProcessId(), &session) &&
        session == WTSGetActiveConsoleSessionId() && windows::readable_session();
}

Snapshot snapshot() {
    Collection c{};
    if (!EnumDisplayMonitors(nullptr, nullptr, collect, reinterpret_cast<LPARAM>(&c)) || c.primary != 1) return {};
    auto& result = c.result;
    std::sort(result.displays.begin() + 1, result.displays.begin() + result.count, [](const Display& a, const Display& b) {
        return std::tie(a.bounds.left, a.bounds.top, a.device) < std::tie(b.bounds.left, b.bounds.top, b.device);
    });
    return result;
}

bool restored(const Record& record) {
    if (record.owner.session != identity(GetCurrentProcess()).session) return false;
    Stability stable;
    Identity previous{};
    const auto start = GetTickCount64();
    do {
        const auto shell = explorer_identity();
        const bool matches = shell && snapshot() == record.baseline && explorer_identity() == shell;
        if (shell != previous) stable = {};
        if (stable.observe(matches && console_session(), GetTickCount64())) return true;
        previous = shell;
        Sleep(50);
    } while (GetTickCount64() - start < 5000);
    return false;
}

int verify_record(std::uint64_t generation) {
    Record record{};
    const Journal journal(journal_path());
    return journal.read(record) == Read::valid && record.generation == generation &&
        record.stage == Stage::removed && restored(record) ? 0 : 4;
}

bool verify_in_peer(std::uint64_t generation) {
    auto exe = module_path();
    if (exe.empty()) return false;
    auto command = L"\"" + exe + L"\" --verify-appbar " + std::to_wstring(generation);
    STARTUPINFOW start{sizeof(start)};
    PROCESS_INFORMATION info{};
    if (!CreateProcessW(exe.c_str(), command.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW,
                        nullptr, nullptr, &start, &info)) return false;
    Handle process(info.hProcess), thread(info.hThread);
    DWORD code{};
    return WaitForSingleObject(process.get(), 5750) == WAIT_OBJECT_0 &&
        GetExitCodeProcess(process.get(), &code) && code == 0;
}

namespace {

int finalize_recovery(const Journal& journal) {
    Record record{};
    const auto read = journal.read(record);
    if (read == Read::absent) return 2;
    if (read != Read::valid || record.owner.session != identity(GetCurrentProcess()).session) return 3;
    if (record.stage == Stage::verified) return restored(record) ? 0 : 4;
    const bool verified = restored(record);
    record.stage = verified ? Stage::verified : Stage::conflict;
    if (!verified && record.cause == Cause::none) record.cause = Cause::restore;
    return journal.save(record) ? (verified ? 0 : 4) : 3;
}

} // namespace

int recover_journal(const Journal& journal, const Channel& channel, bool spanish, bool allow_termination) {
    auto gate = exclusive_event(channel.recovery);
    if (!gate || !windows::standard_user() || !console_session()) return 3;
    auto slot = exclusive_event(channel.owner);
    if (!slot) {
        Handle request(OpenEventW(EVENT_MODIFY_STATE, FALSE, channel.release));
        Handle ack(OpenEventW(SYNCHRONIZE | EVENT_MODIFY_STATE, FALSE, channel.ack));
        if (!request || !ack || !ResetEvent(ack.get()) || !SetEvent(request.get())) return 3;
        // Acknowledgement follows local withdrawal and excludes new work until the recovery gate closes.
        if (WaitForSingleObject(ack.get(), 6500) == WAIT_OBJECT_0) return finalize_recovery(journal);
        Record record{};
        const auto state = journal.read(record);
        // The owner can exit during the cooperative wait.
        slot = exclusive_event(channel.owner);
        if (!slot) {
            if (!allow_termination || state != Read::valid || record.stage == Stage::verified) return 4;
            Handle target(OpenProcess(SYNCHRONIZE | PROCESS_QUERY_LIMITED_INFORMATION | PROCESS_TERMINATE,
                                      FALSE, record.owner.pid));
            const auto executable = module_path();
            if (!target || executable.empty() || identity(target.get()) != record.owner ||
                record.owner.session != identity(GetCurrentProcess()).session || !same_user(target.get()) ||
                _wcsicmp(executable.c_str(), image(target.get()).c_str()) != 0) return 3;
            const auto prompt = (spanish ? L"¿Terminar esta instancia de gwinnome.exe? PID " :
                L"Terminate this instance of gwinnome.exe? PID ") + std::to_wstring(record.owner.pid);
            if (MessageBoxW(nullptr, prompt.c_str(), L"GWinNOME", MB_YESNO | MB_DEFBUTTON2 | MB_ICONWARNING) != IDYES)
                return 4;
            if (WaitForSingleObject(ack.get(), 0) == WAIT_OBJECT_0) return finalize_recovery(journal);
            Record latest{};
            if (journal.read(latest) != Read::valid || latest.owner != record.owner ||
                latest.generation != record.generation || latest.stage == Stage::verified ||
                identity(target.get()) != record.owner || WaitForSingleObject(target.get(), 0) != WAIT_TIMEOUT ||
                !TerminateProcess(target.get(), 5) || WaitForSingleObject(target.get(), 5000) != WAIT_OBJECT_0) return 4;
            // Our open event handles keep the names alive until released.
            request.reset();
            ack.reset();
            slot = exclusive_event(channel.owner);
            if (!slot) return 3;
        }
    }
    return finalize_recovery(journal);
}

int recover(bool spanish, bool allow_termination) {
    const auto result = recover_journal(Journal(journal_path()), live_channel, spanish, allow_termination);
    const wchar_t* message{};
    switch (result) {
    case 0: message = spanish ? L"Restitución del área útil verificada." : L"Work area restoration verified."; break;
    case 2: message = spanish ? L"No hay un registro de reserva para esta sesión." : L"There is no reservation journal for this session."; break;
    case 3: message = spanish ? L"Recuperación no disponible. Conserve el diagnóstico y el modo seguro." :
                                L"Recovery unavailable. Preserve the diagnostic and use safe mode."; break;
    default: message = spanish ? L"Restitución sin verificar. Detenga las pruebas de reserva." :
                                  L"Restoration unverified. Stop reservation trials."; break;
    }
    MessageBoxW(nullptr, message, L"GWinNOME", MB_OK | (result == 0 || result == 2 ? MB_ICONINFORMATION : MB_ICONWARNING));
    return result;
}

} // namespace gwin::appbar
