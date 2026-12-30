#include "organization_store.hpp"

#include <shlobj.h>

#include <algorithm>
#include <array>
#include <mutex>
#include <thread>
#include <utility>

namespace gwin::windows {
namespace {
using catalog::Organization;
using Status = OrganizationStore::Status;
constexpr DWORD size_limit = 8 * 1024 * 1024;

Handle file_handle(const std::wstring& path, DWORD rights, DWORD share, DWORD disposition, DWORD flags) {
    const auto handle = CreateFileW(path.c_str(), rights, share, nullptr, disposition,
        flags | FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
    return Handle(handle == INVALID_HANDLE_VALUE ? nullptr : handle);
}

bool file_type(const Handle& handle, bool directory = false) {
    FILE_ATTRIBUTE_TAG_INFO info{};
    return handle && GetFileInformationByHandleEx(handle.get(), FileAttributeTagInfo, &info, sizeof(info)) &&
        !(info.FileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) &&
        ((info.FileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) == directory && GetFileType(handle.get()) == FILE_TYPE_DISK;
}

struct Directory {
    std::wstring path;
    Handle own, test, lock;
    explicit operator bool() const { return lock != nullptr; }
};

Directory directory() {
    PWSTR known{};
    if (FAILED(SHGetKnownFolderPath(FOLDERID_LocalAppData, KF_FLAG_DEFAULT, nullptr, &known))) return {};
    std::unique_ptr<wchar_t, decltype(&CoTaskMemFree)> local(known, CoTaskMemFree);
    std::wstring path = local.get();
    if (path.size() < 3 || path[1] != L':' || path[2] != L'\\' ||
        GetDriveTypeW(path.substr(0, 3).c_str()) != DRIVE_FIXED) return {};
    path += L"\\GWinNOME";
    CreateDirectoryW(path.c_str(), nullptr);
    auto open_dir = [](const auto& value) {
        return file_handle(value, FILE_READ_ATTRIBUTES, FILE_SHARE_READ | FILE_SHARE_WRITE,
            OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS);
    };
    auto own = open_dir(path);
    if (!file_type(own, true)) return {};
    Handle test;
    std::array<wchar_t, 32> isolation{};
    const auto count = GetEnvironmentVariableW(L"GWIN_ORGANIZATION_TEST", isolation.data(),
        static_cast<DWORD>(isolation.size()));
    if (count) {
        if (count >= isolation.size() ||
            !std::ranges::all_of(std::wstring_view(isolation.data(), count), [](wchar_t c) {
                return c >= L'0' && c <= L'9';
            })) return {};
        path += L"\\organization-test-" + std::wstring(isolation.data(), count);
        CreateDirectoryW(path.c_str(), nullptr);
        test = open_dir(path);
        if (!file_type(test, true)) return {};
    }
    auto lock = file_handle(path + L"\\organization.lock", GENERIC_READ, 0, OPEN_ALWAYS, 0);
    if (!file_type(lock)) return {};
    return {std::move(path), std::move(own), std::move(test), std::move(lock)};
}

struct File {
    enum class Kind { missing, present, inaccessible };
    Kind kind{Kind::inaccessible};
    std::string bytes;
    bool operator==(const File&) const = default;
};

File read(const std::wstring& path) {
    const auto handle = file_handle(path, GENERIC_READ, FILE_SHARE_READ, OPEN_EXISTING, 0);
    if (!handle) return {GetLastError() == ERROR_FILE_NOT_FOUND ? File::Kind::missing : File::Kind::inaccessible, {}};
    LARGE_INTEGER size{};
    if (!file_type(handle) || !GetFileSizeEx(handle.get(), &size) ||
        size.QuadPart < 0 || size.QuadPart > size_limit) return {};
    std::string bytes(static_cast<std::size_t>(size.QuadPart), '\0');
    DWORD count{};
    if (!ReadFile(handle.get(), bytes.data(), static_cast<DWORD>(bytes.size()), &count, nullptr) ||
        count != bytes.size()) return {};
    return {File::Kind::present, std::move(bytes)};
}

Organization::Decode decode(const File& file, Organization& value) {
    if (file.kind != File::Kind::present || file.bytes.empty()) return Organization::Decode::invalid;
    const auto size = static_cast<int>(file.bytes.size());
    if (std::string_view(file.bytes).starts_with("gwin-organization-") &&
        !std::string_view(file.bytes).starts_with("gwin-organization-1\n")) return Organization::Decode::unsupported;
    const auto count = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, file.bytes.data(), size, nullptr, 0);
    if (count <= 0 || static_cast<std::size_t>(count) > catalog::organization_text_limit)
        return Organization::Decode::invalid;
    std::wstring text(static_cast<std::size_t>(count), L'\0');
    if (!MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, file.bytes.data(), size, text.data(), count))
        return Organization::Decode::invalid;
    return Organization::parse(text, value);
}

std::string encode(const Organization& value) {
    const auto text = value.serialize();
    if (text.size() > catalog::organization_text_limit) return {};
    const auto size = static_cast<int>(text.size());
    const auto count = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, text.data(), size, nullptr, 0, nullptr, nullptr);
    if (count <= 0 || static_cast<DWORD>(count) > size_limit) return {};
    std::string bytes(static_cast<std::size_t>(count), '\0');
    if (!WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, text.data(), size, bytes.data(), count, nullptr, nullptr))
        return {};
    return bytes;
}

bool replace(const std::wstring& path, const std::wstring& temp, std::string_view bytes) {
    DeleteFileW(temp.c_str());
    auto staged = file_handle(temp, GENERIC_WRITE, 0, CREATE_NEW, FILE_ATTRIBUTE_NORMAL);
    DWORD written{};
    const auto success = staged && WriteFile(staged.get(), bytes.data(), static_cast<DWORD>(bytes.size()), &written, nullptr) &&
        written == bytes.size() && FlushFileBuffers(staged.get());
    staged.reset();
    if (success && MoveFileExW(temp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
        return true;
    DeleteFileW(temp.c_str());
    return false;
}
}

struct OrganizationStore::State {
    Handle signal{CreateEventW(nullptr, TRUE, FALSE, nullptr)};
    Handle idle{CreateEventW(nullptr, TRUE, TRUE, nullptr)};
    std::mutex mutex;
    bool running{}, queued{}, writable{}, expected_valid{};
    std::optional<Organization> pending;
    std::optional<Result> result;
    File expected, expected_backup;

    Result execute(const std::optional<Organization>& save) {
        const auto dir = directory();
        const auto primary = dir.path + L"\\organization.v1";
        const auto backup = dir.path + L"\\organization.bak";
        const auto temp = dir.path + L"\\organization.tmp";
        using FileKind = File::Kind;
        using Decode = Organization::Decode;
        if (!save) {
            Organization value;
            if (!dir) return {Status::blocked, std::move(value)};
            expected = read(primary);
            expected_backup = read(backup);
            const auto state = decode(expected, value);
            Organization from_backup;
            const auto backup_state = decode(expected_backup, from_backup);
            if (expected.kind == FileKind::inaccessible || expected_backup.kind == FileKind::inaccessible ||
                state == Decode::unsupported || backup_state == Decode::unsupported)
                return {Status::blocked, std::move(value)};
            writable = true;
            expected_valid = state == Decode::valid;
            if (expected_valid) return {Status::ready, std::move(value)};
            if (backup_state == Decode::valid) return {Status::recovered, std::move(from_backup)};
            return {expected.kind == FileKind::missing && expected_backup.kind == FileKind::missing ?
                Status::ready : Status::recovered, std::move(value)};
        }
        if (!dir || !writable || expected != read(primary) || expected_backup != read(backup)) return {Status::failed};
        auto bytes = encode(*save);
        if (bytes.empty()) return {Status::failed};
        if (expected_valid) {
            if (!replace(backup, temp, expected.bytes)) return {Status::failed};
            expected_backup = expected;
        }
        if (!replace(primary, temp, bytes)) return {Status::failed};
        expected = {FileKind::present, std::move(bytes)};
        expected_valid = true;
        return {Status::saved};
    }

    void run() {
        for (;;) {
            std::optional<Organization> work;
            {
                std::lock_guard guard(mutex);
                if (!std::exchange(queued, false)) {
                    running = false;
                    SetEvent(idle.get());
                    return;
                }
                work = std::move(pending);
            }
            const auto start = std::chrono::steady_clock::now();
            Result completion;
            try { completion = execute(work); }
            catch (...) { completion = work ? Result{Status::failed} : Result{Status::blocked, Organization{}}; }
            completion.elapsed_us = std::chrono::duration_cast<std::chrono::microseconds>(
                std::chrono::steady_clock::now() - start).count();
            std::lock_guard guard(mutex);
            if (!queued) {
                result = std::move(completion);
                SetEvent(signal.get());
            }
        }
    }

};

OrganizationStore::~OrganizationStore() {
    if (state_) WaitForSingleObject(state_->idle.get(), 250);
}

bool OrganizationStore::load() {
    if (state_) return true;
    state_ = std::make_shared<State>();
    if (state_->signal && state_->idle && queue({})) return true;
    state_.reset();
    return false;
}

bool OrganizationStore::save(const Organization& value) { return queue(value); }

bool OrganizationStore::queue(std::optional<Organization> value) {
    if (!state_) return false;
    std::lock_guard guard(state_->mutex);
    state_->result.reset();
    ResetEvent(state_->signal.get());
    state_->pending = std::move(value);
    state_->queued = true;
    if (state_->running) return true;
    try {
        state_->running = true;
        ResetEvent(state_->idle.get());
        std::thread([state = state_] { state->run(); }).detach();
        return true;
    } catch (...) {
        state_->running = state_->queued = false;
        SetEvent(state_->idle.get());
        return false;
    }
}

HANDLE OrganizationStore::event() const { return state_ ? state_->signal.get() : nullptr; }

std::optional<OrganizationStore::Result> OrganizationStore::take() {
    if (!state_) return {};
    std::lock_guard guard(state_->mutex);
    ResetEvent(state_->signal.get());
    return std::exchange(state_->result, std::nullopt);
}
} // namespace gwin::windows
