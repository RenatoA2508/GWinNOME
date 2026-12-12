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

Inspection inspect(HWND hwnd, bool fixture_inventory) {
    Inspection info;
    if (!IsWindow(hwnd)) { info.reason = Reason::destroyed; return info; }
    if (!IsWindowVisible(hwnd)) { info.reason = Reason::hidden; return info; }
    DWORD pid{};
    const DWORD tid = GetWindowThreadProcessId(hwnd, &pid);
    if (!tid) { info.error = win_error(L"GetWindowThreadProcessId"); return info; }
    if (pid == GetCurrentProcessId()) { info.reason = Reason::own_process; return info; }

    wchar_t name[256]{};
    if (!GetClassNameW(hwnd, name, static_cast<int>(std::size(name)))) {
        info.error = win_error(L"GetClassNameW");
        return info;
    }
    if (!std::wcscmp(name, L"GWinNOME.01A.Grid") || !std::wcscmp(name, L"GWinNOME.01A.Preview")) {
        info.reason = Reason::own_process;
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
    const auto reason = listing({true, GetAncestor(hwnd, GA_ROOT) == hwnd, false, shell, cloak != 0,
                   (style & WS_EX_TOOLWINDOW) != 0, (style & WS_EX_NOACTIVATE) != 0,
                   GetWindow(hwnd, GW_OWNER) != nullptr, (style & WS_EX_APPWINDOW) != 0});
    if (reason != Reason::allowed && !(fixture_inventory &&
        (!std::wcscmp(name, L"GWinNOME.01A.Counter") || !std::wcscmp(name, protected_class)))) {
        info.reason = reason;
        return info;
    }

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
    info.minimized = placement.showCmd == SW_SHOWMINIMIZED || IsIconic(hwnd);
    if (GetWindowDisplayAffinity(hwnd, &info.affinity))
        info.protection = info.affinity == WDA_NONE ? Protection::none_known : Protection::detected;
    else info.affinity_error = GetLastError();
    // A known restricted fixture can only strengthen a denial.
    if (!std::wcscmp(name, protected_class)) info.protection = Protection::detected;
    RECT bounds{};
    const BOOL got_bounds = GetWindowRect(hwnd, &bounds);
    if (!got_bounds) info.error = win_error(L"GetWindowRect");
    const bool sized = got_bounds && bounds.right > bounds.left && bounds.bottom > bounds.top;
    auto decision = evaluate(reason, sized, info.minimized, info.protection);
    info.reason = reason == Reason::allowed && !decision.overview ? Reason::dimensions : reason;
    info.overview = decision.overview;
    info.status = decision.dynamic;
    return info;
}

namespace {
BOOL CALLBACK collect(HWND hwnd, LPARAM param) {
    try {
        reinterpret_cast<std::vector<HWND>*>(param)->push_back(hwnd);
        return TRUE;
    } catch (const std::bad_alloc&) {
        SetLastError(ERROR_OUTOFMEMORY);
        return FALSE;
    }
}
} // namespace

const wchar_t* reason_text(Reason reason) {
    constexpr const wchar_t* names[] = {L"allowed", L"destroyed", L"hidden", L"child",
        L"own process", L"shell", L"cloaked", L"tool", L"no activate", L"owned",
        L"dimensions", L"unreadable"};
    static_assert(std::size(names) == static_cast<size_t>(Reason::count));
    return names[static_cast<size_t>(reason)];
}

Error enumerate(std::vector<Entry>& entries, InventoryNotes& notes, bool fixture_inventory) {
    std::vector<HWND> handles;
    auto start = Clock::now();
    if (!EnumWindows(collect, reinterpret_cast<LPARAM>(&handles))) return win_error(L"EnumWindows");
    notes = {};
    notes.enum_us = elapsed_us(start);
    entries.clear();
    for (HWND hwnd : handles) {
        start = Clock::now();
        auto info = inspect(hwnd, fixture_inventory);
        notes.eligibility_us += elapsed_us(start);
        ++notes.reasons[static_cast<size_t>(info.reason)];
        if (info.error) {
            ++notes.unreadable;
            if (!notes.first_error) notes.first_error = info.error;
        }
        if (!info.id.hwnd) continue;
        wchar_t caption[160]{};
        if (!fixture_inventory) GetWindowTextW(hwnd, caption, static_cast<int>(std::size(caption)));
        entries.push_back({info.id, caption[0] ? caption : L"(untitled window)"});
    }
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
