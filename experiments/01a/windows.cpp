#include "native.hpp"

#include <cwchar>
#include <iterator>
#include <memory>
#include <new>

namespace preview {

std::wstring describe(Error error) {
    if (!error) return {};
    wchar_t code[16]{};
    std::swprintf(code, std::size(code), L"0x%08lX", static_cast<unsigned long>(error.code));
    return std::wstring(error.operation) + L" " + code;
}

void debug_error(Error error) {
    if (error) {
        // Fixed metadata only. No source captions, paths or image data.
        wchar_t message[160]{};
        std::swprintf(message, std::size(message), L"GWinNOME 01A %ls 0x%08lX\n",
                      error.operation, static_cast<unsigned long>(error.code));
        OutputDebugStringW(message);
    }
}

Inspection inspect(HWND hwnd) {
    Inspection info;
    if (!IsWindow(hwnd) || !IsWindowVisible(hwnd)) return info;
    DWORD pid{};
    const DWORD tid = GetWindowThreadProcessId(hwnd, &pid);
    if (!tid || pid == GetCurrentProcessId()) return info;

    wchar_t name[256]{};
    if (!GetClassNameW(hwnd, name, static_cast<int>(std::size(name)))) {
        info.error = win_error(L"GetClassNameW");
        return info;
    }
    SetLastError(ERROR_SUCCESS);
    const auto style = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if (!style && GetLastError() != ERROR_SUCCESS) {
        info.error = win_error(L"GetWindowLongPtrW");
        return info;
    }
    DWORD cloak{};
    HRESULT hr = DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloak, sizeof(cloak));
    if (FAILED(hr)) {
        info.error = {L"DwmGetWindowAttribute", static_cast<DWORD>(hr)};
        return info;
    }
    const bool shell = hwnd == GetShellWindow() || hwnd == GetDesktopWindow() ||
        !std::wcscmp(name, L"Shell_TrayWnd") || !std::wcscmp(name, L"Shell_SecondaryTrayWnd") ||
        !std::wcscmp(name, L"WorkerW") || !std::wcscmp(name, L"Progman");
    if (!eligible({true, GetAncestor(hwnd, GA_ROOT) == hwnd, false, shell, cloak != 0,
                   (style & WS_EX_TOOLWINDOW) != 0, (style & WS_EX_NOACTIVATE) != 0,
                   GetWindow(hwnd, GW_OWNER) != nullptr, (style & WS_EX_APPWINDOW) != 0}))
        return info;

    const std::unique_ptr<void, decltype(&CloseHandle)> process(
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid), CloseHandle);
    FILETIME birth{}, exit{}, kernel{}, user{};
    if (!process || !GetProcessTimes(process.get(), &birth, &exit, &kernel, &user)) {
        info.error = win_error(process ? L"GetProcessTimes" : L"OpenProcess");
        return info;
    }
    auto atom = GetClassLongPtrW(hwnd, GCW_ATOM);
    if (!atom) {
        info.error = win_error(L"GetClassLongPtrW");
        return info;
    }
    WINDOWPLACEMENT placement{};
    placement.length = sizeof(placement);
    if (!GetWindowPlacement(hwnd, &placement)) {
        info.error = win_error(L"GetWindowPlacement");
        return info;
    }
    info.id = {hwnd, pid, tid, (static_cast<unsigned long long>(birth.dwHighDateTime) << 32)
                               | birth.dwLowDateTime, atom};
    DWORD affinity{};
    if (!std::wcscmp(name, protected_class) ||
        (GetWindowDisplayAffinity(hwnd, &affinity) && affinity != WDA_NONE))
        info.status = Status::restricted;
    else if (placement.showCmd == SW_SHOWMINIMIZED || IsIconic(hwnd))
        info.status = Status::minimized;
    else
        info.status = Status::ready;
    return info;
}

namespace {
struct Snapshot {
    std::vector<Entry> rows;
    InventoryNotes notes;
};

BOOL CALLBACK collect(HWND hwnd, LPARAM param) {
    auto& snapshot = *reinterpret_cast<Snapshot*>(param);
    auto info = inspect(hwnd);
    if (!info.id.hwnd) {
        if (info.error) {
            ++snapshot.notes.unreadable;
            if (!snapshot.notes.first_error) snapshot.notes.first_error = info.error;
        }
        return TRUE;
    }
    try {
        wchar_t caption[160]{};
        GetWindowTextW(hwnd, caption, static_cast<int>(std::size(caption)));
        snapshot.rows.push_back({info.id, caption[0] ? caption : L"(untitled window)"});
        return TRUE;
    } catch (const std::bad_alloc&) {
        SetLastError(ERROR_OUTOFMEMORY);
        return FALSE;
    }
}
} // namespace

Error enumerate(std::vector<Entry>& entries, InventoryNotes& notes) {
    Snapshot snapshot;
    if (!EnumWindows(collect, reinterpret_cast<LPARAM>(&snapshot)))
        return win_error(L"EnumWindows");
    entries.swap(snapshot.rows);
    notes = snapshot.notes;
    return {};
}

Error EventHook::install(DWORD first, DWORD last, WINEVENTPROC callback, DWORD pid, DWORD tid) {
    reset();
    hook_ = SetWinEventHook(first, last, nullptr, callback, pid, tid,
                            WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
    return hook_ ? Error{} : win_error(L"SetWinEventHook");
}

void EventHook::reset() {
    if (hook_ && !UnhookWinEvent(hook_)) debug_error(win_error(L"UnhookWinEvent"));
    hook_ = nullptr;
}

} // namespace preview
