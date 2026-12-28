#include "platform.hpp"

#include <iostream>
#include <string_view>

using namespace workspace;

namespace {
int fixture(const wchar_t* event_name) {
    UniqueHandle done(OpenEventW(SYNCHRONIZE, FALSE, event_name), CloseHandle);
    const auto ready_name = std::wstring(event_name) + L".Ready";
    UniqueHandle ready(OpenEventW(EVENT_MODIFY_STATE, FALSE, ready_name.c_str()), CloseHandle);
    if (!done || !ready) return 1;
    WNDCLASSW cls{};
    cls.lpfnWndProc = DefWindowProcW;
    cls.hInstance = GetModuleHandleW(nullptr);
    cls.lpszClassName = fixture_class;
    if (!RegisterClassW(&cls)) return 1;
    const auto root = CreateWindowW(fixture_class, L"Workspace CTest fixture", WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 300, 150, nullptr, nullptr, cls.hInstance, nullptr);
    const auto owned = CreateWindowW(fixture_class, L"Workspace CTest owned fixture", WS_POPUP | WS_CAPTION,
        120, 120, 200, 80, root, nullptr, cls.hInstance, nullptr);
    if (!root || !owned) return 1;
    for (const auto w : {root, owned})
        if (!SetWindowPos(w, nullptr, 0, 0, 0, 0,
                          SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW))
            return 1;
    SetEvent(ready.get());
    const auto event = done.get();
    const auto end = Clock::now() + std::chrono::seconds(12);
    while (Clock::now() < end) {
        const auto result = MsgWaitForMultipleObjectsEx(1, &event, 500, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (result == WAIT_FAILED || result == WAIT_OBJECT_0) break;
        MSG msg{};
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&msg);
    }
    DestroyWindow(root);
    return 0;
}

struct Child {
    UniqueHandle done{nullptr, CloseHandle};
    UniqueHandle process{nullptr, CloseHandle};
    ~Child() {
        if (done) SetEvent(done.get());
        if (process) WaitForSingleObject(process.get(), 1500);
    }
    bool start(const wchar_t* exe) {
        const auto name = L"Local\\GWinNOME.Workspace.CTest." + std::to_wstring(GetCurrentProcessId());
        done.reset(CreateEventW(nullptr, TRUE, FALSE, name.c_str()));
        if (!done || GetLastError() == ERROR_ALREADY_EXISTS) return false;
        const auto ready_name = name + L".Ready";
        UniqueHandle ready(CreateEventW(nullptr, TRUE, FALSE, ready_name.c_str()), CloseHandle);
        if (!ready || GetLastError() == ERROR_ALREADY_EXISTS) return false;
        STARTUPINFOW si{};
        si.cb = sizeof(si);
        PROCESS_INFORMATION pi{};
        auto cmd = L"\"" + std::wstring(exe) + L"\" --fixture " + name;
        if (!CreateProcessW(exe, cmd.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) return false;
        CloseHandle(pi.hThread);
        process.reset(pi.hProcess);
        const HANDLE events[]{ready.get(), process.get()};
        return WaitForMultipleObjects(2, events, FALSE, 3500) == WAIT_OBJECT_0;
    }
};
}

int wmain(int argc, wchar_t** argv) {
    if (argc == 3 && std::wstring_view(argv[1]) == L"--fixture") return fixture(argv[2]);
    if (!standard_user() || !readable_session()) {
        std::cout << "Requires an unlocked interactive standard-user session.\n";
        return 77;
    }
    Child child;
    if (!child.start(argv[0])) return 1;
    const auto apartment = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    const std::atomic<std::uint64_t> wanted{1};
    const Stamp stamp{1, 1, 1};
    const auto failure = observe(stamp, E_FAIL, wanted);
    if (failure.provider != Capability::unavailable || failure.provider_code != E_FAIL ||
        std::ranges::any_of(failure.windows, [](const auto& row) { return row.reading.guid.has_value(); })) {
        if (SUCCEEDED(apartment)) CoUninitialize();
        return 2;
    }
    const auto sample = observe(stamp, apartment, wanted);
    if (SUCCEEDED(apartment)) CoUninitialize();
    const auto owned = std::ranges::find_if(sample.windows, [](const auto& row) {
        return row.fixture && row.owner == Owner::observed && row.owner_id.has_value();
    });
    const auto root = owned == sample.windows.end() ? sample.windows.end()
        : std::ranges::find(sample.windows, *owned->owner_id, &WindowRow::id);
    for (const auto& row : sample.windows) if (row.fixture)
        std::cout << "fixture owner=" << static_cast<int>(row.owner)
                  << " has_guid=" << row.reading.guid.has_value()
                  << " membership=" << static_cast<int>(row.reading.membership())
                  << " codes=" << std::hex << row.reading.guid_code << ',' << row.reading.current_code
                  << std::dec << '\n';
    std::cout << "provider=" << static_cast<int>(sample.provider) << " fixture-owner-pair="
              << (root != sample.windows.end()) << " monitors=" << sample.monitors.size()
              << " reconcile_us=" << sample.elapsed.count() << '\n';
    if (sample.provider != Capability::available || root == sample.windows.end() ||
        !root->fixture || root->reading.membership() != Membership::current ||
        !sample.monitors_complete || !root->monitor) return 3;
    Observer worker;
    if (!worker.available()) return 4;
    worker.request(stamp);
    const Stamp replacement{2, 1, 2};
    worker.invalidate(replacement);
    worker.request(replacement);
    if (WaitForSingleObject(worker.ready(), 4000) != WAIT_OBJECT_0) return 5;
    const auto latest = worker.take();
    if (!latest || latest->stamp != replacement || !latest->monitors_complete ||
        latest->provider != Capability::available) return 6;
    return 0;
}
