#include "platform/windows/observation.hpp"
#include <ole2.h>
#include <oleauto.h>
#include <psapi.h>
#include <tlhelp32.h>
#include <uiautomation.h>
#include <wrl/client.h>

#include <iostream>
#include <stdexcept>
#include <string_view>

namespace {
using namespace gwin;
using namespace std::chrono_literals;
using windows::Handle;
using Clock = std::chrono::steady_clock;
using Microsoft::WRL::ComPtr;
bool includes(std::wstring_view value, std::wstring_view part) { return value.find(part) != value.npos; }

#define CHECK(condition) do { if (!(condition)) throw std::runtime_error(#condition); } while (false)

struct WindowDeleter { void operator()(HWND hwnd) const { DestroyWindow(hwnd); } };
using Window = std::unique_ptr<std::remove_pointer_t<HWND>, WindowDeleter>;

void pump() {
    MSG msg{};
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
}

bool wait_for(auto&& test, std::chrono::milliseconds timeout = 4500ms) {
    const auto until = Clock::now() + timeout;
    do {
        pump();
        if (test()) return true;
        Sleep(15);
    } while (Clock::now() < until);
    return false;
}

long long ms(Tick start) { return std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now() - start).count(); }

std::wstring text(HWND window) {
    if (!window) return {};
    std::wstring buffer(512 * 1024, L'\0');
    DWORD_PTR copied{};
    if (!SendMessageTimeoutW(window, WM_GETTEXT, buffer.size(),
            reinterpret_cast<LPARAM>(buffer.data()), SMTO_ABORTIFHUNG | SMTO_BLOCK, 750, &copied)) return {};
    buffer.resize(copied);
    return buffer;
}

class Child {
public:
    Child(std::wstring_view exe, std::wstring_view args) {
        STARTUPINFOW si{};
        si.cb = sizeof(si);
        si.dwFlags = STARTF_USESHOWWINDOW;
        si.wShowWindow = SW_SHOWNOACTIVATE;
        PROCESS_INFORMATION pi{};
        std::wstring command = L"\"" + std::wstring(exe) + L"\" " + std::wstring(args);
        CHECK(CreateProcessW(nullptr, command.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi));
        process_.reset(pi.hProcess);
        const Handle thread(pi.hThread);
        pid_ = pi.dwProcessId;
        const bool ready = wait_for([&] {
            EnumWindows(find, reinterpret_cast<LPARAM>(this));
            return window_ && GetDlgItem(window_, 121) && !text(GetDlgItem(window_, 120)).empty();
        });
        if (!ready) TerminateProcess(process_.get(), 91);
        CHECK(ready);
        std::cout << "launch_to_controls_ms=" << ms(start_) << '\n';
    }

    ~Child() {
        if (WaitForSingleObject(process_.get(), 0) != WAIT_OBJECT_0) {
            // Cleanup belongs exclusively to the process launched above.
            TerminateProcess(process_.get(), 91);
            WaitForSingleObject(process_.get(), 2500);
        }
    }

    void click(int id) const {
        const auto button = GetDlgItem(window_, id);
        CHECK(button);
        CHECK(PostMessageW(window_, WM_COMMAND, MAKEWPARAM(id, BN_CLICKED), reinterpret_cast<LPARAM>(button)));
    }

    void key(WPARAM key) const { CHECK(PostMessageW(GetDlgItem(window_, 121), WM_KEYDOWN, key, 1)); }
    std::wstring body() const { return text(GetDlgItem(window_, 121)); }
    std::wstring status() const { return text(GetDlgItem(window_, 120)); }

    bool contains(std::wstring_view fragment) const {
        return wait_for([&] { return includes(body(), fragment); });
    }

    void ready(bool es = false) const {
        if (!wait_for([&] { return includes(status(), es ? L"Inventario Vigente" : L"Inventory Current"); })) {
            click(103);
            wait_for([&] { return includes(body(), L"HRESULT"); }, 1000ms);
            std::wcerr << body();
            throw std::runtime_error("current inventory");
        }
        std::cout << "launch_to_inventory_probe_ms=" << ms(start_) << '\n';
    }

    void exit(bool escape = false) const {
        const auto start = Clock::now();
        if (escape) key(VK_ESCAPE);
        else CHECK(PostMessageW(window_, WM_CLOSE, 0, 0));
        CHECK(WaitForSingleObject(process_.get(), 6500) == WAIT_OBJECT_0);
        DWORD code{};
        CHECK(GetExitCodeProcess(process_.get(), &code) && code == 0);
        std::cout << "conventional_exit_ms=" << ms(start) << " code=" << code << '\n';
    }

    void independent_terminate() const {
        CHECK(TerminateProcess(process_.get(), 91));
        CHECK(WaitForSingleObject(process_.get(), 3000) == WAIT_OBJECT_0);
        DWORD code{};
        CHECK(GetExitCodeProcess(process_.get(), &code) && code == 91);
        std::cout << "owned_process_termination_code=" << code << '\n';
    }

    HANDLE process() const { return process_.get(); }
    DWORD pid() const { return pid_; }
    HWND window() const { return window_; }

private:
    static BOOL CALLBACK find(HWND hwnd, LPARAM arg) {
        auto& child = *reinterpret_cast<Child*>(arg);
        DWORD pid{};
        GetWindowThreadProcessId(hwnd, &pid);
        if (pid != child.pid_) return TRUE;
        wchar_t cls[48]{};
        GetClassNameW(hwnd, cls, static_cast<int>(std::size(cls)));
        if (std::wstring_view(cls) != L"GWinNOME.SessionInspector") return TRUE;
        child.window_ = hwnd;
        return FALSE;
    }

    Tick start_{Clock::now()};
    Handle process_;
    DWORD pid_{};
    HWND window_{};
};

long long counter(const std::wstring& body, std::wstring_view name) {
    const auto begin = body.find(name);
    if (begin == std::wstring::npos) throw std::runtime_error("missing diagnostic counter");
    return std::stoll(body.substr(begin + name.size()));
}

Window fixture(HWND owner = nullptr) {
    WNDCLASSW cls{};
    cls.hInstance = GetModuleHandleW(nullptr);
    cls.lpfnWndProc = DefWindowProcW;
    cls.lpszClassName = windows::workspace_fixture_class;
    CHECK(RegisterClassW(&cls) || GetLastError() == ERROR_CLASS_ALREADY_EXISTS);
    Window window(CreateWindowExW(WS_EX_NOACTIVATE, cls.lpszClassName, L"GWinNOME synthetic fixture",
        WS_OVERLAPPEDWINDOW | WS_VISIBLE, 82, 94, 343, 219, owner, nullptr, GetModuleHandleW(nullptr), nullptr));
    CHECK(window);
    pump();
    return window;
}

void accessible_button(HWND hwnd, std::wstring_view expected) {
    ComPtr<IUIAutomation> automation;
    CHECK(SUCCEEDED(CoCreateInstance(CLSID_CUIAutomation, nullptr, CLSCTX_INPROC_SERVER,
                                    IID_PPV_ARGS(automation.GetAddressOf()))));
    ComPtr<IUIAutomationElement> element;
    CHECK(SUCCEEDED(automation->ElementFromHandle(hwnd, element.GetAddressOf())));
    BSTR value{};
    CHECK(SUCCEEDED(element->get_CurrentName(&value)));
    const std::unique_ptr<wchar_t, decltype(&SysFreeString)> name(value, SysFreeString);
    CHECK(name && includes(std::wstring_view(name.get()), expected));
    BOOL focusable{};
    CHECK(SUCCEEDED(element->get_CurrentIsKeyboardFocusable(&focusable)) && focusable);
}

void integration(std::wstring_view exe) {
    Child app(exe, L"--en");
    app.ready();
    app.click(103);
    CHECK(app.contains(L"Workspace STA  "));
    CHECK(wait_for([&] {
        const auto d = app.body();
        return includes(d, L"Workspace STA  Ready") || includes(d, L"Workspace STA  Partial") ||
               includes(d, L"Workspace STA  Unavailable");
    }));
    const auto published = app.body();
    std::cout << "real_workspace_provider=" << (includes(published, L"Workspace STA  Ready") ? "ready" :
        includes(published, L"Workspace STA  Partial") ? "partial" : "unavailable") << '\n';
    const auto initial = counter(app.body(), L"Inventory revision");
    const auto event_start = Clock::now();
    auto owner = fixture();
    auto dialog = fixture(owner.get());
    EnableWindow(owner.get(), FALSE);
    CHECK(wait_for([&] { return counter(app.body(), L"Inventory revision") > initial; }));
    std::cout << "fixture_to_inventory_ms=" << ms(event_start) << '\n';

    Scan scan{};
    scan.full = scan.topology_read = true;
    const auto observed = windows::InventoryReader{}.read(scan);
    const auto& parent = observed.rows.at(reinterpret_cast<NativeKey>(owner.get()));
    const auto& popup = observed.rows.at(reinterpret_cast<NativeKey>(dialog.get()));
    CHECK(parent.access == Access::known && parent.enabled == false);
    CHECK(popup.owner == reinterpret_cast<NativeKey>(owner.get()) && popup.owner_disabled == true);
    CHECK(!observed.monitors.empty());
    CHECK(observed.monitors.front().dpi.has_value());
    ShowWindow(owner.get(), SW_SHOWMINNOACTIVE);
    CHECK(windows::InventoryReader{}.read(scan).rows.at(reinterpret_cast<NativeKey>(owner.get())).show ==
          Show::minimized);
    app.click(101);
    CHECK(app.contains(L"Topology generation"));
    app.click(102);
    CHECK(app.contains(L"Safety blocked"));
    app.exit();
}

void startup(std::wstring_view exe) {
    Child app(exe, L"--safe-mode --en --simulate-renderer-failure");
    app.ready();
    accessible_button(GetDlgItem(app.window(), 104), L"Refresh");
    app.click(105);
    app.click(103);
    CHECK(app.contains(L"Revisión del inventario"));
    accessible_button(GetDlgItem(app.window(), 104), L"Actualizar");
    CHECK(app.contains(L"Renderer  Win32"));
    const auto before = counter(app.body(), L"Revisión del inventario");
    app.key(VK_F5);
    CHECK(wait_for([&] { return counter(app.body(), L"Revisión del inventario") > before; }));
    app.exit(true);

    Child failing(exe, L"--en --simulate-workspace-unavailable --simulate-renderer-failure");
    failing.ready();
    failing.click(103);
    CHECK(failing.contains(L"Workspace STA  Unavailable"));
    CHECK(includes(failing.body(), L"HRESULT  0x80004005"));
    CHECK(includes(failing.body(), L"Renderer  Win32"));
    failing.click(106);
    CHECK(failing.contains(L"Workspace STA  Disabled"));
    failing.exit();

    Child slow(exe, L"--en --simulate-workspace-slow");
    slow.ready();
    slow.click(103);
    CHECK(slow.contains(L"Workspace STA  Pending"));
    const auto first = counter(slow.body(), L"Inventory revision");
    slow.key(VK_F5);
    CHECK(wait_for([&] { return counter(slow.body(), L"Inventory revision") > first; }));
    CHECK(slow.contains(L"Workspace STA  Quarantined"));
    slow.exit();
}

struct Sample {
    SIZE_T bytes{};
    ULONGLONG cpu{};
    DWORD handles{}, gdi{}, user{}, threads{};
};

Sample sample(const Child& child) {
    PROCESS_MEMORY_COUNTERS_EX memory{};
    CHECK(GetProcessMemoryInfo(child.process(), reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&memory), sizeof(memory)));
    FILETIME start{}, exit{}, kernel{}, user{};
    CHECK(GetProcessTimes(child.process(), &start, &exit, &kernel, &user));
    auto combine = [](FILETIME value) {
        return (static_cast<ULONGLONG>(value.dwHighDateTime) << 32) | value.dwLowDateTime;
    };
    Sample out{memory.PrivateUsage, combine(kernel) + combine(user)};
    CHECK(GetProcessHandleCount(child.process(), &out.handles));
    out.gdi = GetGuiResources(child.process(), GR_GDIOBJECTS);
    out.user = GetGuiResources(child.process(), GR_USEROBJECTS);
    const auto raw = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    CHECK(raw != INVALID_HANDLE_VALUE);
    const Handle snapshot(raw);
    THREADENTRY32 entry{};
    entry.dwSize = sizeof(entry);
    if (Thread32First(snapshot.get(), &entry))
        do { out.threads += entry.th32OwnerProcessID == child.pid(); } while (Thread32Next(snapshot.get(), &entry));
    return out;
}

void quiet(std::wstring_view exe) {
    Child app(exe, L"--en");
    app.ready();
    app.click(103);
    CHECK(app.contains(L"Reconciliation ("));
    Sleep(1800);
    const auto before = app.body();
    const auto first = sample(app);
    const auto start = Clock::now();
    Sleep(12000);
    const auto second = sample(app);
    const auto duration = ms(start);
    const auto after = app.body();
    auto print = [](const char* label, Sample s) {
        std::cout << label << " private_bytes=" << s.bytes << " cpu_100ns=" << s.cpu << " handles=" << s.handles
                  << " gdi=" << s.gdi << " user=" << s.user << " threads=" << s.threads << '\n';
    };
    print("before", first);
    print("after", second);
    std::cout << "idle_ms=" << duration << " logical_cpus=" << GetActiveProcessorCount(ALL_PROCESSOR_GROUPS)
              << " start_ui_us=" << counter(after, L"Start to UI (\u00b5s)")
              << " start_inventory_us=" << counter(after, L"Start to inventory (\u00b5s)")
              << " last_ui_projection_us=" << counter(after, L"Last UI projection (\u00b5s)")
              << " reconciliation_us=" << counter(after, L"Reconciliation (\u00b5s)")
              << " workspace_us=" << counter(after, L"Workspace job (\u00b5s)")
              << " received_delta=" << counter(after, L"Events received") - counter(before, L"Events received")
              << " inventory_delta=" << counter(after, L"Inventory revision") - counter(before, L"Inventory revision")
              << '\n';
    for (auto label : {L"Revision", L"Identity generation", L"Authoritative reads", L"Incremental reads",
                       L"Cancelled jobs", L"Discarded results", L"\r\nforeground", L"\r\nstate",
                       L"\r\nreorder", L"\r\nlocation", L"\r\nunknown key", L"\r\nrestricted",
                       L"\r\nunknown  ", L"\r\nunstable", L"\r\nrenewed or first verified"}) {
        if (includes(before, label) && includes(after, label))
            std::wcout << label << L": " << counter(before, label) << L" -> " << counter(after, label) << L'\n';
    }
    app.exit();
}

void churn(std::wstring_view exe, bool baseline) {
    Child app(exe, L"--en");
    app.ready();
    auto window = fixture();
    app.click(103);
    CHECK(app.contains(L"Reconciliation ("));
    Sleep(1500);
    const auto before = app.body();
    const bool classified = includes(before, L"Primary full-read reasons");
    CHECK(classified != baseline);
    const auto first = sample(app);
    const auto start = Clock::now();
    for (unsigned n = 0; n < 8; ++n) {
        NotifyWinEvent(EVENT_OBJECT_STATECHANGE, window.get(), OBJID_WINDOW, CHILDID_SELF);
        NotifyWinEvent(EVENT_OBJECT_REORDER, window.get(), OBJID_WINDOW, CHILDID_SELF);
        NotifyWinEvent(EVENT_SYSTEM_MOVESIZEEND, window.get(), OBJID_WINDOW, CHILDID_SELF);
        Sleep(180);
    }
    const auto second = sample(app);
    const auto after = app.body();
    std::cout << "controlled_state=8 reorder=8 move_end=8 interval_ms=" << ms(start)
              << " cpu_100ns_delta=" << second.cpu - first.cpu << " private_bytes_before=" << first.bytes
              << " private_bytes_after=" << second.bytes << '\n';
    for (auto label : {L"Revision", L"Inventory revision", L"Identity generation", L"Events received", L"Grouped",
                       L"Authoritative reads", L"Incremental reads", L"Cancelled jobs", L"Discarded results",
                       L"\r\nstate", L"\r\nreorder", L"\r\nmoveEnd", L"\r\nforeground", L"\r\nfocus change",
                       L"\r\nrestricted", L"\r\nunknown  ", L"\r\nnew observed key", L"\r\nrenewed or first verified"}) {
        if (includes(before, label) && includes(after, label))
            std::wcout << label << L": " << counter(before, label) << L" -> " << counter(after, label) << L'\n';
    }
    if (classified) {
        for (auto label : {L"\r\nstate", L"\r\nreorder", L"\r\nmoveEnd"})
            CHECK(counter(after, label) >= counter(before, label) + 8);
        CHECK(counter(after, L"Incremental reads") > counter(before, L"Incremental reads"));
        app.click(100);
        const std::wstring prefix = L"GWinNOME test window #";
        CHECK(app.contains(prefix));
        const auto body = app.body();
        const auto at = body.find(prefix);
        const auto end = body.find(L"  ", at);
        CHECK(end != body.npos);
        const auto tracked = body.substr(at, end - at);
        auto displays = [&](std::wstring_view state) {
            const auto current = app.body();
            const auto position = current.find(tracked + L"  ");
            if (position == current.npos) return false;
            const auto line = current.find(L"\r\n", position);
            return line != current.npos && current.compare(line + 2, state.size(), state) == 0;
        };
        CHECK(displays(L"Normal"));
        ShowWindow(window.get(), SW_SHOWMINNOACTIVE);
        CHECK(wait_for([&] { return displays(L"Minimized"); }));
        ShowWindow(window.get(), SW_SHOWNOACTIVATE);
        CHECK(wait_for([&] { return displays(L"Normal"); }));
        window.reset();
        CHECK(wait_for([&] { return !includes(app.body(), tracked + L"  "); }));
        std::cout << "fixture_label_same_id_normal_minimized_normal_and_removal=PASS\n";
    }
    app.exit();
}

void recovery(std::wstring_view exe) {
    const auto explorer = GetShellWindow();
    CHECK(explorer);
    auto survivor = fixture();
    Child blocked(exe, L"--en --simulate-workspace-slow");
    blocked.ready();
    blocked.click(103);
    CHECK(blocked.contains(L"Workspace STA  Pending"));
    CHECK(PostMessageW(blocked.window(), WM_CLOSE, 0, 0));
    CHECK(blocked.contains(L"If it stays blocked"));
    blocked.independent_terminate();
    CHECK(IsWindow(survivor.get()) && GetShellWindow() == explorer);
    Child safe(exe, L"--safe-mode --en");
    safe.ready();
    CHECK(includes(safe.status(), L"Safe mode"));
    safe.exit();
}
}

int wmain(int argc, wchar_t** argv) {
    if (argc != 3) return 2;
    if (!windows::standard_user() || !windows::readable_session()) {
        std::cout << "SKIP: interactive standard-user session required\n";
        return 77;
    }
    const auto co = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(co)) return 1;
    struct Apartment { ~Apartment() { CoUninitialize(); } } apartment;
    try {
        const std::wstring_view test = argv[1], exe = argv[2];
        if (test == L"integration") integration(exe);
        else if (test == L"startup") startup(exe);
        else if (test == L"quiet") quiet(exe);
        else if (test == L"churn" || test == L"baseline-churn") churn(exe, test == L"baseline-churn");
        else if (test == L"recovery") recovery(exe);
        else return 2;
        std::cout << "PASS\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "FAIL: " << e.what() << '\n';
        return 1;
    }
}
