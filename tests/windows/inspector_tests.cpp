#include "platform/windows/observation.hpp"
#include "platform/windows/application_source.hpp"
#include "platform/windows/launch_fixture.hpp"
#include "platform/windows/indexed_search.hpp"
#include "core/launch.hpp"
#include <appmodel.h>
#include <commctrl.h>
#include <ole2.h>
#include <oleauto.h>
#include <psapi.h>
#include <searchapi.h>
#include <shobjidl.h>
#include <shlobj.h>
#include <tlhelp32.h>
#include <uiautomation.h>
#include <wtsapi32.h>
#include <windowsx.h>
#include <wrl/client.h>

#include <iostream>
#include <filesystem>
#include <fstream>
#include <iterator>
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
    std::vector<HWND> overviews() const {
        struct Search { DWORD pid; std::vector<HWND> found; } search{pid_, {}};
        EnumWindows([](HWND hwnd, LPARAM value) -> BOOL {
            auto& candidate = *reinterpret_cast<Search*>(value);
            DWORD pid{};
            GetWindowThreadProcessId(hwnd, &pid);
            if (pid != candidate.pid) return TRUE;
            wchar_t cls[48]{};
            GetClassNameW(hwnd, cls, static_cast<int>(std::size(cls)));
            if (std::wstring_view(cls) != L"GWinNOME.ActivitiesOverview") return TRUE;
            candidate.found.push_back(hwnd);
            return TRUE;
        }, reinterpret_cast<LPARAM>(&search));
        return search.found;
    }

    HWND overview() const {
        const auto windows = overviews();
        const auto monitor = MonitorFromWindow(window_, MONITOR_DEFAULTTONULL);
        const auto entry = std::ranges::find_if(windows, [monitor](HWND hwnd) {
            return MonitorFromWindow(hwnd, MONITOR_DEFAULTTONULL) == monitor;
        });
        if (entry != windows.end()) return *entry;
        return windows.empty() ? nullptr : windows.front();
    }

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

Window fixture(HWND owner = nullptr, bool eligible = false) {
    WNDCLASSW cls{};
    cls.hInstance = GetModuleHandleW(nullptr);
    cls.lpfnWndProc = DefWindowProcW;
    cls.lpszClassName = windows::workspace_fixture_class;
    CHECK(RegisterClassW(&cls) || GetLastError() == ERROR_CLASS_ALREADY_EXISTS);
    Window window(CreateWindowExW(eligible ? 0 : WS_EX_NOACTIVATE, cls.lpszClassName, L"GWinNOME synthetic fixture",
        WS_OVERLAPPEDWINDOW | (eligible ? 0 : WS_VISIBLE),
        82, 94, 343, 219, owner, nullptr, GetModuleHandleW(nullptr), nullptr));
    CHECK(window);
    if (eligible) ShowWindow(window.get(), SW_SHOWNOACTIVATE);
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

void overview_key(HWND target, WPARAM key) {
    CHECK(target && PostMessageW(target, WM_KEYDOWN, key, 1));
}

HWND overview_card(HWND host, std::wstring_view prefix) {
    for (int id = 200; id < 220; ++id) {
        const auto card = GetDlgItem(host, id);
        if (card && includes(text(card), prefix)) return card;
    }
    return nullptr;
}

void click_own(HWND host, int id) {
    const auto button = GetDlgItem(host, id);
    CHECK(button && PostMessageW(host, WM_COMMAND, MAKEWPARAM(id, BN_CLICKED), reinterpret_cast<LPARAM>(button)));
}

HWND open_overview(const Child& app) {
    app.click(109);
    HWND host{};
    CHECK(wait_for([&] { host = app.overview(); return host && IsWindowVisible(host) && GetDlgItem(host, 232); }));
    return host;
}

constexpr int workspace_status_id = 260, first_workspace = 263, workspace_count = 5;

bool overview_workspaces(std::wstring_view exe) {
    const auto shell = GetShellWindow();
    CHECK(shell);
    auto source = fixture(nullptr, true);
    ComPtr<IVirtualDesktopManager> desktops;
    BOOL on_current{};
    HRESULT readback = CoCreateInstance(CLSID_VirtualDesktopManager, nullptr, CLSCTX_INPROC_SERVER,
        IID_PPV_ARGS(desktops.GetAddressOf()));
    const auto read_current = [&] {
        readback = desktops->IsWindowOnCurrentVirtualDesktop(source.get(), &on_current);
        return readback == S_OK && on_current;
    };
    if (!desktops || !wait_for(read_current, 2000ms)) {
        std::cout << "SKIP: current desktop unverified for the fixture, HRESULT="
                  << static_cast<std::int32_t>(readback) << " current=" << on_current << '\n';
        return false;
    }
    RECT before{};
    CHECK(GetWindowRect(source.get(), &before));
    Child app(exe, L"--en --overview-fixtures-only");
    app.ready();
    auto host = open_overview(app);
    const auto active = [](HWND surface, std::wstring_view name) -> HWND {
        for (int id = first_workspace; id < first_workspace + workspace_count; ++id) {
            const auto button = GetDlgItem(surface, id);
            if (IsWindowVisible(button) && includes(text(button), name)) return button;
        }
        return nullptr;
    };
    const auto checked = [](HWND button) {
        DWORD_PTR value{};
        return button && SendMessageTimeoutW(button, BM_GETCHECK, 0, 0, SMTO_ABORTIFHUNG | SMTO_BLOCK, 750, &value)
            && value == BST_CHECKED;
    };
    const auto local = GetDlgItem(host, first_workspace);
    CHECK(checked(local));
    accessible_button(local, L"Overview");
    HWND current{};
    const bool active_visible = wait_for([&] {
        current = active(host, L"Current");
        return current && includes(text(GetDlgItem(host, workspace_status_id)), L"Changes view only");
    });
    if (!active_visible) {
        const auto strip = text(GetDlgItem(host, workspace_status_id));
        std::wcerr << L"Workspace strip: " << strip << L'\n';
        if (includes(strip, L"Provider unavailable") || includes(strip, L"Provider quarantined") ||
            (includes(strip, L"Current desktop unconfirmed") && includes(strip, L"Partial desktop identification"))) {
            click_own(host, 232);
            CHECK(wait_for([&] { return !app.overview(); }));
            app.exit();
            std::cout << "SKIP: no corroborated current group in the product publication\n";
            return false;
        }
    }
    CHECK(active_visible);
    CHECK(checked(local) && !checked(current));
    accessible_button(current, L"Current");
    const auto test_card = [&]() -> HWND {
        for (const auto surface : app.overviews())
            if (const auto card = overview_card(surface, L"Test window")) return card;
        return nullptr;
    };
    CHECK(wait_for([&] { return test_card() != nullptr; }));
    const bool fixture_correlated = includes(text(test_card()), L"\nCurrent desktop");
    // Enter targets the native group without assuming its presentation ordinal.
    overview_key(current, VK_RETURN);
    CHECK(wait_for([&] { return checked(active(host, L"Current")) && !checked(local); }));
    CHECK(wait_for([&] {
        const auto surfaces = app.overviews();
        return !surfaces.empty() && std::ranges::all_of(surfaces, [&](HWND surface) {
            return checked(active(surface, L"Current"));
        });
    }));
    if (fixture_correlated) CHECK(wait_for([&] { return includes(text(test_card()), L"\nCurrent desktop"); }));
    else CHECK(wait_for([&] {
        const auto card = test_card();
        return !card || includes(text(card), L"\nCurrent desktop");
    }));
    std::cout << "fixture_current_in_product_publication=" << fixture_correlated << '\n';
    app.click(105);
    CHECK(wait_for([&] {
        return checked(active(host, L"Escritorio actual")) &&
            includes(text(GetDlgItem(host, workspace_status_id)), L"Solo cambia la vista");
    }));
    accessible_button(active(host, L"Escritorio actual"), L"Escritorio actual");
    click_own(host, first_workspace);
    CHECK(wait_for([&] { return checked(local); }));
    overview_key(active(host, L"Escritorio actual"), VK_RETURN);
    CHECK(wait_for([&] { return checked(active(host, L"Escritorio actual")); }));
    overview_key(active(host, L"Escritorio actual"), VK_HOME);
    CHECK(wait_for([&] { return checked(local); }));
    app.click(103);
    CHECK(app.contains(L"Revisión del inventario"));
    const auto inventory = counter(app.body(), L"Revisión del inventario");
    overview_key(local, VK_F5);
    CHECK(wait_for([&] { return counter(app.body(), L"Revisión del inventario") > inventory; }));
    RECT after{};
    CHECK(read_current());
    CHECK(GetWindowRect(source.get(), &after) && EqualRect(&before, &after));
    overview_key(local, VK_ESCAPE);
    CHECK(wait_for([&] { return !app.overview(); }));
    host = open_overview(app);
    CHECK(checked(GetDlgItem(host, first_workspace)));
    click_own(host, 232);
    CHECK(wait_for([&] { return !app.overview(); }) && GetShellWindow() == shell);
    app.exit();
    return true;
}

void overview_integration(std::wstring_view exe) {
    const auto shell = GetShellWindow();
    CHECK(shell);
    auto owner = fixture(nullptr, true);
    auto owned = fixture(owner.get(), true);
    EnableWindow(owner.get(), FALSE);
    RECT before{};
    CHECK(GetWindowRect(owned.get(), &before));
    Child app(exe, L"--en --simulate-workspace-unavailable");
    app.ready();
    accessible_button(GetDlgItem(app.window(), 109), L"Activities");
    auto host = open_overview(app);
    CHECK(wait_for([&] { return includes(text(GetDlgItem(host, workspace_status_id)), L"Provider unavailable"); }));
    HWND dependent{}, parent{};
    CHECK(wait_for([&] {
        dependent = overview_card(host, L"owner disabled");
        parent = overview_card(host, L"Normal window · Disabled");
        return parent && dependent;
    }));
    accessible_button(dependent, L"Test window");
    accessible_button(GetDlgItem(host, 232), L"Exit Activities");
    const auto label = text(dependent);
    CHECK(includes(label, L"Owned window of #"));
    const auto first_line = label.substr(0, label.find(L'\n'));

    // Mouse messages target the app's own real native button, never the observed fixture.
    RECT button{};
    CHECK(GetClientRect(dependent, &button));
    const auto center = MAKELPARAM(button.right / 2, button.bottom / 2);
    CHECK(PostMessageW(dependent, WM_LBUTTONDOWN, MK_LBUTTON, center));
    CHECK(PostMessageW(dependent, WM_LBUTTONUP, 0, center));
    CHECK(wait_for([&] { return includes(text(dependent), L"(selected)"); }));
    CHECK(includes(text(GetDlgItem(host, 233)), L"Local selection #"));
    const auto next_tab = GetNextDlgTabItem(host, dependent, FALSE);
    CHECK(next_tab && next_tab != dependent && GetNextDlgTabItem(host, next_tab, TRUE) == dependent);
    auto focus = [&] {
        GUITHREADINFO info{};
        info.cbSize = sizeof(info);
        return GetGUIThreadInfo(GetWindowThreadProcessId(host, nullptr), &info) ? info.hwndFocus : nullptr;
    };
    CHECK(focus() == dependent);
    overview_key(dependent, VK_TAB);
    CHECK(wait_for([&] { return focus() == next_tab; }));
    overview_key(parent, VK_RETURN);
    CHECK(wait_for([&] { return includes(text(parent), L"(selected)") && !includes(text(dependent), L"(selected)"); }));
    RECT from{}, to{};
    CHECK(GetWindowRect(parent, &from) && GetWindowRect(dependent, &to));
    const auto dx = to.left + to.right - from.left - from.right;
    const auto dy = to.top + to.bottom - from.top - from.bottom;
    overview_key(parent, std::abs(dx) > std::abs(dy) ? (dx > 0 ? VK_RIGHT : VK_LEFT) :
        (dy > 0 ? VK_DOWN : VK_UP));
    CHECK(wait_for([&] { return !includes(text(parent), L"(selected)"); }));
    RECT after{};
    CHECK(GetWindowRect(owned.get(), &after) && EqualRect(&before, &after) &&
          !IsIconic(owned.get()) && IsWindowEnabled(owned.get()) && !IsWindowEnabled(owner.get()));

    app.click(103);
    CHECK(app.contains(L"Activities renderer  D2D/DirectWrite"));
    const auto inventory = counter(app.body(), L"Inventory revision");
    const auto selection = text(GetDlgItem(host, 233));
    overview_key(dependent, VK_F5);
    CHECK(wait_for([&] { return counter(app.body(), L"Inventory revision") > inventory; }));
    CHECK(text(GetDlgItem(host, 233)) == selection);
    ShowWindow(owned.get(), SW_SHOWMINNOACTIVE);
    CHECK(wait_for([&] {
        const auto card = overview_card(host, first_line);
        return card && includes(text(card), L"Minimized");
    }));
    owned.reset();
    CHECK(wait_for([&] { return !overview_card(host, first_line); }));
    overview_key(host, VK_ESCAPE);
    CHECK(wait_for([&] { return !app.overview(); }) && IsWindow(app.window()));
    host = open_overview(app);
    CHECK(PostMessageW(host, WM_CLOSE, 0, 0));
    CHECK(wait_for([&] { return !app.overview(); }));
    host = open_overview(app);
    click_own(host, 232);
    CHECK(wait_for([&] { return !app.overview(); }));
    CHECK(IsWindow(owner.get()) && GetShellWindow() == shell);
    app.exit();
}

#include "catalog_checks.inl"
#include "launch_checks.inl"
#include "search_checks.inl"
#include "companion_checks.inl"

bool overview_focus(std::wstring_view exe) {
    auto outside = fixture(nullptr, true);
    Child app(exe, L"--en --simulate-workspace-unavailable");
    app.ready();
    auto entry = open_overview(app);
    auto surfaces = app.overviews();
    if (surfaces.size() < 2) {
        std::cout << "SKIP: coordinated focus requires two Windows hosts\n";
        return false;
    }
    const auto other = std::ranges::find_if(surfaces, [entry](HWND hwnd) { return hwnd != entry; });
    CHECK(other != surfaces.end());
    overview_key(*other, VK_ESCAPE);
    CHECK(wait_for([&] { return app.overviews().empty(); }));
    entry = open_overview(app);
    surfaces = app.overviews();
    CHECK(surfaces.size() >= 2);
    std::cout << "coordinated_escape_and_reopen=1\n";
    SetForegroundWindow(entry); // Existing Windows policy still decides for this test child.
    if (!wait_for([&] { return GetForegroundWindow() == entry; }, 1500ms)) {
        std::cout << "SKIP: Windows did not grant focus to the test child\n";
        return false;
    }
    const auto keeps_hosts = [&] {
        const auto current = app.overviews();
        return current.size() == surfaces.size() &&
            std::ranges::all_of(surfaces, [&](HWND hwnd) {
                return IsWindowVisible(hwnd) && std::ranges::find(current, hwnd) != current.end();
            });
    };
    overview_key(GetDlgItem(entry, 232), VK_TAB);
    CHECK(wait_for([&] {
        const auto foreground = GetForegroundWindow();
        return foreground != entry && std::ranges::find(surfaces, foreground) != surfaces.end();
    }));
    CHECK(keeps_hosts());
    const auto secondary = GetForegroundWindow();
    const auto grid = open_catalog(app, secondary);
    CHECK(keeps_hosts());
    overview_key(GetDlgItem(grid, 312), VK_ESCAPE);
    CHECK(wait_for([&] { return !IsWindow(grid) && keeps_hosts(); }));
    SetForegroundWindow(outside.get());
    if (!wait_for([&] { return GetForegroundWindow() == outside.get(); }, 1500ms)) {
        std::cout << "SKIP: Windows did not grant focus to the external test fixture\n";
        return false;
    }
    CHECK(wait_for([&] { return app.overviews().empty(); }));
    const auto reopened = open_overview(app);
    overview_key(reopened, VK_ESCAPE);
    CHECK(wait_for([&] { return app.overviews().empty(); }));
    app.exit();
    return true;
}

void overview_recovery(std::wstring_view exe) {
    auto source = fixture(nullptr, true);
    Child safe(exe, L"--overview --safe-mode --es");
    safe.ready(true);
    CHECK(wait_for([&] { return overview_card(safe.overview(), L"Ventana de prueba"); }));
    auto host = safe.overview();
    accessible_button(GetDlgItem(safe.window(), 109), L"Actividades");
    accessible_button(GetDlgItem(host, 232), L"Salir de actividades");
    safe.click(103);
    CHECK(safe.contains(L"Renderizador de actividades  Win32"));

    CHECK(PostMessageW(safe.window(), WM_WTSSESSION_CHANGE, WTS_SESSION_LOCK, 0));
    CHECK(wait_for([&] { return !safe.overview(); }));
    safe.click(109);
    CHECK(PostMessageW(safe.window(), WM_WTSSESSION_CHANGE, WTS_SESSION_UNLOCK, 0));
    safe.ready(true);
    CHECK(!safe.overview());
    host = open_overview(safe);
    // Replay a power notification on the existing App route without changing system power.
    CHECK(PostMessageW(safe.window(), WM_POWERBROADCAST, PBT_APMSUSPEND, 0));
    CHECK(wait_for([&] { return !safe.overview(); }));
    CHECK(PostMessageW(safe.window(), WM_POWERBROADCAST, PBT_APMRESUMEAUTOMATIC, 0));
    safe.ready(true);
    CHECK(!safe.overview());
    host = open_overview(safe);
    CHECK(PostMessageW(safe.window(), WM_DISPLAYCHANGE, 32, 0));
    CHECK(wait_for([&] { return !safe.overview(); }));
    safe.ready(true);
    CHECK(!safe.overview());
    safe.exit();

    Child slow(exe, L"--overview --en --simulate-workspace-slow --simulate-renderer-failure "
                    L"--experimental-activation-assessment");
    slow.ready();
    slow.click(103);
    CHECK(slow.contains(L"Workspace STA  Pending"));
    CHECK(wait_for([&] { return overview_card(slow.overview(), L"Test window"); }));
    const auto target = overview_card(slow.overview(), L"Test window");
    overview_key(target, VK_RETURN);
    CHECK(wait_for([&] { return includes(text(target), L"(selected)"); }));
    overview_key(target, VK_F8);
    CHECK(slow.contains(L"evaluations=1") && slow.contains(L"Authority blocked · Execution none"));
    CHECK(slow.contains(L"Workspace STA  Pending"));
    const auto started = Clock::now();
    overview_key(slow.overview(), VK_ESCAPE);
    CHECK(wait_for([&] { return !slow.overview(); }, 1000ms) && IsWindow(slow.window()));
    std::cout << "overview_exit_with_STA_pending_ms=" << ms(started) << '\n';
    CHECK(slow.contains(L"Workspace STA  Quarantined"));
    CHECK(slow.contains(L"Activities renderer  Win32"));
    host = open_overview(slow);
    CHECK(includes(text(GetDlgItem(host, workspace_status_id)), L"Provider quarantined"));
    CHECK(overview_card(host, L"Test window"));
    click_own(host, 232);
    CHECK(wait_for([&] { return !slow.overview(); }));
    CHECK(IsWindow(source.get()));
    slow.exit();
}

void overview_metrics(std::wstring_view exe, bool fallback) {
    auto first = fixture(nullptr, true);
    std::cout << "render_profile=" << (fallback ? "forced_win32" : "normal") << '\n';
    Child app(exe, fallback ? L"--en --simulate-workspace-unavailable --simulate-renderer-failure" :
                              L"--en --simulate-workspace-unavailable");
    app.ready();
    app.click(103);
    CHECK(app.contains(L"Workspace STA  Unavailable"));
    auto capture = [&](const char* name) {
        Sleep(300);
        const auto before = sample(app);
        const auto start = Clock::now();
        Sleep(1000);
        const auto after = sample(app);
        std::cout << name << " duration_ms=" << ms(start)
                  << " cpu_100ns_delta=" << after.cpu - before.cpu
                  << " private_bytes=" << after.bytes << " handles=" << after.handles
                  << " USER=" << after.user << " GDI=" << after.gdi << " threads=" << after.threads
                  << " logical_cpus=" << GetActiveProcessorCount(ALL_PROCESSOR_GROUPS) << '\n';
    };
    auto timing = [&](long long cards) {
        const std::wstring_view renderer = fallback ? L"Activities renderer  Win32" :
                                                      L"Activities renderer  D2D/DirectWrite";
        CHECK(wait_for([&] {
            const auto report = app.body();
            return includes(report, L"first card draw") && includes(report, L"first host paint") &&
                includes(report, renderer) && counter(report, L"visible cards") >= cards;
        }));
        const auto data = app.body();
        std::cout << "host_us=" << counter(data, L"  host  ") << " projection_us=" << counter(data, L"  projection  ")
                  << " layout_us=" << counter(data, L"  layout  ") << " first_host_paint_us="
                  << counter(data, L"  first host paint  ") << " first_card_draw_us="
                  << counter(data, L"  first card draw  ") << " ready_us=" << counter(data, L"  ready  ")
                  << " visible_cards=" << counter(data, L"  visible cards  ") << '\n';
    };
    capture("closed");
    auto host = open_overview(app);
    CHECK(wait_for([&] { return overview_card(host, L"Test window"); }));
    capture("open_one_fixture");
    app.click(103);
    const auto one = std::stoll(text(GetDlgItem(host, 233)));
    timing(one);
    click_own(host, 232);
    CHECK(wait_for([&] { return !app.overview(); }));
    std::array<Window, 4> more;
    for (auto& window : more) window = fixture(nullptr, true);
    app.click(100);
    CHECK(wait_for([&] {
        const auto report = app.body();
        constexpr std::wstring_view fixture_label = L"GWinNOME test window #";
        size_t count{};
        auto at = report.find(fixture_label);
        while (at != report.npos) {
            ++count;
            at = report.find(fixture_label, at + fixture_label.size());
        }
        return count >= more.size() + 1;
    }));
    app.click(103);
    host = open_overview(app);
    CHECK(wait_for([&] { return std::stoll(text(GetDlgItem(host, 233))) == one + 4; }));
    capture("open_five_fixtures");
    app.click(103);
    timing(one + 4);
    click_own(host, 232);
    CHECK(wait_for([&] { return !app.overview(); }));
    const auto start = Clock::now();
    for (int i = 0; i < 12; ++i) {
        host = open_overview(app);
        click_own(host, 232);
        CHECK(wait_for([&] { return !app.overview(); }));
    }
    std::cout << "cycles=12 combined_elapsed_ms=" << ms(start) << '\n';
    capture("after_cycles");
    Sleep(1700);
    capture("after_three_seconds_closed");
    app.exit();
}

long long preview_counter(const Child& app, std::wstring_view field) {
    const auto body = app.body();
    return includes(body, L"Experimental DWM previews") ? counter(body, field) : -1;
}

bool preview_count(const Child& app, long long expected) {
    const bool matched = wait_for([&] {
        app.click(103);
        return preview_counter(app, L"DWM active ") == expected;
    }, 2500ms);
    if (!matched) {
        const auto host = app.overview();
        std::cout << "preview_expected=" << expected << " actual=" << preview_counter(app, L"DWM active ")
                  << " errors=" << preview_counter(app, L" errors ")
                  << " foreground=" << (host && GetForegroundWindow() == host) << '\n';
    }
    return matched;
}

HWND open_preview_test(const Child& app) {
    const auto host = open_overview(app);
    // The probe may activate only the Overview belonging to the child it started.
    if (GetForegroundWindow() != host) SetForegroundWindow(host);
    CHECK(wait_for([&] { return GetForegroundWindow() == host; }, 1500ms));
    return host;
}

Window preview_fixture() {
    auto source = fixture(nullptr, true);
    DWORD value{};
    CHECK(SetWindowDisplayAffinity(source.get(), WDA_NONE));
    CHECK(GetWindowDisplayAffinity(source.get(), &value) && value == WDA_NONE);
    return source;
}

int manual_fixture() {
    auto source = preview_fixture();
    const auto hwnd = source.get();
    CHECK(IsWindowVisible(hwnd) && !IsIconic(hwnd) && !IsZoomed(hwnd) && IsWindowEnabled(hwnd));
    CHECK(!GetWindow(hwnd, GW_OWNER) && GetAncestor(hwnd, GA_ROOTOWNER) == hwnd && GetLastActivePopup(hwnd) == hwnd);
    std::cout << "GWinNOME synthetic fixture ready. Close its window to exit." << std::endl;
    MSG message{};
    while (IsWindow(hwnd)) {
        const auto result = GetMessageW(&message, nullptr, 0, 0);
        if (result <= 0) return result < 0 ? 1 : 0;
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    source.release(); // The window closed through its standard caption button.
    return 0;
}

std::wstring causal_record(const Child& app, std::wstring_view origin_action) {
    const auto report = app.body();
    const auto match = report.rfind(origin_action);
    if (match == report.npos) return {};
    const auto start = report.rfind(L"causal_seq=", match);
    const auto after = report.find(L"\r\n  causal_after", match);
    if (start == report.npos || after == report.npos) return {};
    const auto end = report.find(L"\r\n", after + 2);
    return report.substr(start, end == report.npos ? end : end - start);
}

void check_causal_revoke(const Child& app, std::wstring_view origin_action) {
    if (!app.contains(origin_action)) {
        const auto report = app.body();
        const auto history = report.find(L"causal_version=");
        std::wcerr << L"Missing revocation " << origin_action << L'\n';
        if (history != report.npos) std::wcerr << report.substr(history, 6000);
        throw std::runtime_error("missing causal revocation");
    }
    const auto record = causal_record(app, origin_action);
    const auto before = record.find(L"  causal_before");
    const auto after = record.find(L"  causal_after");
    CHECK(before != record.npos && after != record.npos);
    const auto prior = record.substr(before, after - before);
    const auto next = record.substr(after);
    CHECK(includes(record, L"causal_seq=") && includes(record, L"steady_ns=") && includes(record, L"UTC=20"));
    CHECK(includes(record, L"authority=blocked") && includes(prior, L"pending=1") && includes(next, L"pending=0"));
    const auto intent = counter(prior, L"intent=");
    const auto gate = counter(prior, L"gate=");
    CHECK(intent > 0 && counter(next, L"intent=") == 0);
    CHECK(counter(next, L"gate=") == gate + 1);
    const auto report = app.body();
    const auto needle = L" intent=" + std::to_wstring(intent) + L" workspace_request=";
    const auto identity = report.find(needle, report.find(L"causal_seq="));
    CHECK(identity != report.npos);
    const auto creation = report.rfind(L"causal_seq=", identity);
    const auto creation_sample = report.rfind(L"  causal_after", identity);
    CHECK(creation != report.npos && creation_sample != report.npos && creation_sample > creation);
    const auto entry = report.substr(creation, identity - creation);
    CHECK(includes(entry, L"origin=evaluation action=created"));
    CHECK(counter(entry.substr(creation_sample - creation), L"gate=") == gate);
    CHECK(counter(entry, L"causal_seq=") < counter(record, L"causal_seq="));
    CHECK(counter(entry, L"steady_ns=") <= counter(record, L"steady_ns="));
}

void overview_causal_paths(std::wstring_view exe) {
    auto first = preview_fixture();
    auto second = preview_fixture();
    Child app(exe, L"--en --experimental-activation-assessment --overview-fixtures-only --simulate-workspace-unavailable");
    app.ready();
    app.click(103);
    const auto host = open_overview(app);
    const auto first_card = overview_card(host, L"Test window");
    HWND second_card{};
    for (int id = 200; id < 220; ++id) {
        const auto control = GetDlgItem(host, id);
        if (control != first_card && text(control).starts_with(L"Test window")) second_card = control;
    }
    CHECK(first_card && second_card);
    const auto evaluate = [&](HWND card, int count) {
        const auto prior = counter(app.body(), L"Inventory revision");
        overview_key(card, VK_F5);
        CHECK(wait_for([&] {
            const auto report = app.body();
            return counter(report, L"Inventory revision") > prior && counter(report, L"Pending request") == 0;
        }));
        overview_key(card, VK_RETURN);
        CHECK(wait_for([&] { return includes(text(card), L"(selected)"); }));
        overview_key(card, VK_F8);
        CHECK(app.contains(L"evaluations=" + std::to_wstring(count) + L" pending=1"));
    };
    evaluate(first_card, 1);
    overview_key(second_card, VK_RETURN);
    check_causal_revoke(app, L"origin=selection action=revoked");

    evaluate(second_card, 2);
    overview_key(second_card, VK_F8);
    CHECK(app.contains(L"evaluations=3 pending=1"));
    check_causal_revoke(app, L"origin=replacement action=revoked");
    const auto replacement = causal_record(app, L"origin=replacement action=revoked");
    const auto created = causal_record(app, L"origin=evaluation action=created");
    CHECK(counter(created, L"causal_seq=") == counter(replacement, L"causal_seq=") + 1);

    auto unrelated = preview_fixture();
    check_causal_revoke(app, L"origin=snapshot action=revoked");
    evaluate(first_card, 4);
    CHECK(PostMessageW(app.window(), WM_TIMER, 4, 0)); // Existing timer ID, delivered early by the test.
    check_causal_revoke(app, L"origin=early_timer action=revoked");

    CHECK(PostMessageW(app.window(), WM_POWERBROADCAST, PBT_APMSUSPEND, 0));
    CHECK(app.contains(L"origin=power_barrier action=invalidated"));
    const auto empty = causal_record(app, L"origin=power_barrier action=invalidated");
    CHECK(includes(empty, L"pending=0") && !includes(empty, L"pending=1"));
    CHECK(PostMessageW(app.window(), WM_POWERBROADCAST, PBT_APMRESUMEAUTOMATIC, 0));
    app.ready();
    const auto reopened = open_overview(app);
    for (int i = 0; i < 34; ++i) overview_key(reopened, VK_F8);
    CHECK(app.contains(L"evaluations=38 pending=0"));
    const auto wrapped = app.body();
    CHECK(includes(wrapped, L"causal_version=1 retained=64"));
    CHECK(counter(wrapped, L"overwritten=") > 0);
    CHECK(counter(wrapped, L"causal_seq=") == counter(wrapped, L"overwritten=") + 1);
    std::cout << "causal_selection_replacement_snapshot_early_timer_empty_barrier_wrap=PASS\n";
    app.exit();
}

void overview_interaction(std::wstring_view exe) {
    const GUID session_display{0x2b84c20e, 0xad23, 0x4ddf, {0x93, 0xdb, 0x05, 0xff, 0xbd, 0x7e, 0xfc, 0xa5}};
    struct DisplayMessage { GUID setting; DWORD length; DWORD data; } payload{session_display, sizeof(DWORD), 0};
    const auto data = reinterpret_cast<LPARAM>(&payload);
    CHECK(windows::session_display_status(data) == DWORD{0});
    payload.data = 1;
    CHECK(windows::session_display_status(data) == DWORD{1});
    payload.data = 2;
    CHECK(windows::session_display_status(data) == DWORD{2});
    payload.length = 0;
    CHECK(windows::session_display_status(data) == MAXDWORD);
    const auto shell = GetShellWindow();
    auto fixture_window = preview_fixture();
    Child app(exe, L"--en --experimental-activation-assessment --overview-fixtures-only --simulate-workspace-unavailable");
    app.ready();
    app.click(103);
    CHECK(app.contains(L"Session power on"));
    const auto select_current = [&](HWND card) {
        // Settle reconciliation and the desktop request before isolating the next cause.
        const auto prior = counter(app.body(), L"Inventory revision");
        overview_key(card, VK_F5);
        CHECK(wait_for([&] {
            const auto report = app.body();
            return counter(report, L"Inventory revision") > prior && counter(report, L"Pending request") == 0;
        }));
        overview_key(card, VK_RETURN);
        CHECK(wait_for([&] { return includes(text(card), L"(selected)"); }));
    };
    const auto expect_pending = [&](int count) {
        if (app.contains(L"evaluations=" + std::to_wstring(count) + L" pending=1")) return;
        const auto diagnostic = app.body();
        const auto start = diagnostic.find(L"Experimental activation assessment");
        if (start != std::wstring::npos) std::wcout << diagnostic.substr(start, 500) << L'\n';
        throw std::runtime_error("intent pending at assessment " + std::to_string(count));
    };
    auto host = open_overview(app);
    accessible_button(GetDlgItem(host, 234), L"Assess activation (F8)");
    auto card = overview_card(host, L"Test window");
    CHECK(card);
    overview_key(host, VK_F8);
    CHECK(app.contains(L"Candidate no selection") && app.contains(L"evaluations=1 pending=0"));
    CHECK(app.contains(L"origin=evaluation action=rejected detail=0 reason=\"no selection\""));
    const auto started_selection = Clock::now();
    overview_key(card, VK_RETURN);
    CHECK(wait_for([&] { return includes(text(card), L"(selected)"); }));
    std::cout << "selection_probe_ms=" << ms(started_selection) << '\n';
    CHECK(app.contains(L"evaluations=1 pending=0"));
    RECT before{}, after{};
    CHECK(GetWindowRect(fixture_window.get(), &before));
    const auto foreground = GetForegroundWindow();
    const auto enabled = IsWindowEnabled(fixture_window.get());
    const auto native = fixture_window.get();
    std::cout << "fixture_enabled=" << enabled << " root_owner_self=" << (GetAncestor(native, GA_ROOTOWNER) == native)
              << " last_popup_self=" << (GetLastActivePopup(native) == native)
              << " enabled_popup_self=" << (GetWindow(native, GW_ENABLEDPOPUP) == native)
              << " enabled_popup_absent=" << (!GetWindow(native, GW_ENABLEDPOPUP)) << '\n';
    const auto visible = IsWindowVisible(fixture_window.get());
    const auto zoomed = IsZoomed(fixture_window.get());
    CHECK(!IsIconic(fixture_window.get()));
    click_own(host, 234);
    CHECK(app.contains(L"evaluations=2 pending=1"));
    CHECK(app.contains(L"origin=evaluation action=created"));
    CHECK(text(GetDlgItem(host, 235)).starts_with(L"Intent pending"));
    CHECK(app.contains(L"Authority blocked · Execution none"));
    const auto evaluated = app.body();
    const auto candidate = evaluated.find(L"Candidate ");
    CHECK(candidate != std::wstring::npos);
    std::wcout << evaluated.substr(candidate, evaluated.find(L'\r', candidate) - candidate) << L'\n';
    CHECK(includes(evaluated, L"Intent valid") && includes(evaluated, L"Membership desktop membership uncertain"));
    CHECK(includes(evaluated, L"Candidate desktop membership uncertain") ||
          includes(evaluated, L"Candidate unconfirmed protection"));
    CHECK(GetForegroundWindow() == foreground && GetWindowRect(fixture_window.get(), &after) &&
          EqualRect(&before, &after) && IsWindowEnabled(fixture_window.get()) == enabled &&
          IsWindowVisible(fixture_window.get()) == visible && !IsIconic(fixture_window.get()) &&
          IsZoomed(fixture_window.get()) == zoomed);
    const auto report = app.body();
    std::cout << "build_ns=" << counter(report, L"build_ns=") << " evaluate_ns=" << counter(report, L"evaluate_ns=")
              << " revalidate_ns=" << counter(report, L"revalidate_ns=") << '\n';

    fixture_window.reset();
    CHECK(app.contains(L"evaluations=2 pending=0 revoked=1"));
    check_causal_revoke(app, L"origin=native_event action=revoked");
    CHECK(wait_for([&] { return !overview_card(host, L"Test window"); }));
    fixture_window = preview_fixture();
    CHECK(wait_for([&] { card = overview_card(host, L"Test window"); return card; }));
    select_current(card);
    overview_key(card, VK_F8);
    expect_pending(3);
    const auto surfaces = app.overviews().size();
    CHECK(PostMessageW(app.window(), WM_WTSSESSION_CHANGE, WTS_SESSION_LOCK, 0));
    CHECK(wait_for([&] { return app.overviews().empty(); }));
    CHECK(app.contains(L"evaluations=3 pending=0 revoked=2"));
    CHECK(app.contains(L"signal=689/7"));
    const auto locked = app.body();
    const auto transition = locked.substr(locked.find(L"signal=689/7"));
    CHECK(includes(transition, L"pending=1 hosts=" + std::to_wstring(surfaces)) &&
          includes(transition, L"pending=0 hosts=0 dwm_active=0"));
    std::cout << "surfaces=" << surfaces << " logical_ns=" << counter(transition, L"logical_ns=")
              << " receipt_to_revoke_ns=" << counter(transition, L"receipt_to_revoke_ns=")
              << " transition_ns=" << counter(transition, L"transition_ns=")
              << " trace_ns=" << counter(transition, L"trace_ns=") << '\n';
    CHECK(PostMessageW(app.window(), WM_WTSSESSION_CHANGE, WTS_SESSION_UNLOCK, 0));
    app.ready();
    CHECK(app.overviews().empty() && app.contains(L"evaluations=3 pending=0 revoked=2"));
    host = open_overview(app);
    card = overview_card(host, L"Test window");
    select_current(card);
    overview_key(card, VK_F8);
    expect_pending(4);
    CHECK(PostMessageW(app.window(), WM_DISPLAYCHANGE, 0, 0));
    CHECK(wait_for([&] { return app.overviews().empty(); }));
    CHECK(app.contains(L"evaluations=4 pending=0 revoked=3"));
    app.ready();
    host = open_overview(app);
    card = overview_card(host, L"Test window");
    select_current(card);
    overview_key(card, VK_F8);
    expect_pending(5);

    CHECK(PostMessageW(app.window(), WM_POWERBROADCAST, PBT_APMSUSPEND, 0));
    CHECK(wait_for([&] { return app.overviews().empty(); }));
    CHECK(app.contains(L"evaluations=5 pending=0 revoked=4") && app.contains(L"signal=536/4"));
    check_causal_revoke(app, L"origin=power_barrier action=revoked");
    const auto power_record = causal_record(app, L"origin=power_barrier action=revoked");
    const auto power_seq = std::to_wstring(counter(power_record, L"causal_seq="));
    CHECK(app.contains(L"causal_first=" + power_seq + L" causal_last=" + power_seq));
    CHECK(PostMessageW(app.window(), WM_POWERBROADCAST, PBT_APMRESUMEAUTOMATIC, 0));
    app.ready();
    CHECK(app.overviews().empty() && app.contains(L"evaluations=5 pending=0 revoked=4"));
    CHECK(causal_record(app, L"origin=power_barrier action=revoked") == power_record);
    CHECK(app.contains(L"origin=power_resume action=invalidated"));
    std::cout << "causal_creation_native_removal_power_revocation_resume=PASS\n";
    CHECK(app.contains(L"Session power unknown"));
    host = open_overview(app);
    card = overview_card(host, L"Test window");
    overview_key(card, VK_RETURN);
    CHECK(wait_for([&] { return includes(text(card), L"(selected)"); }));
    overview_key(card, VK_F8);
    CHECK(app.contains(L"evaluations=6 pending=0") && app.contains(L"Candidate power barrier"));
    const auto started_escape = Clock::now();
    overview_key(host, VK_ESCAPE);
    CHECK(wait_for([&] { return !app.overview(); }));
    std::cout << "escape_probe_ms=" << ms(started_escape) << '\n';
    app.click(105);
    app.click(106);
    CHECK(app.contains(L"Autoridad bloqueada"));
    CHECK(wait_for([&] { return includes(app.status(), L"Inventario Vigente"); }));
    host = open_overview(app);
    accessible_button(GetDlgItem(host, 234), L"Evaluar activación (F8)");
    card = overview_card(host, L"Ventana de prueba");
    overview_key(card, VK_RETURN);
    CHECK(wait_for([&] { return includes(text(card), L"(selección)"); }));
    overview_key(card, VK_F8);
    CHECK(app.contains(L"evaluations=7 pending=0") && app.contains(L"Candidato sesión incompatible"));
    CHECK(text(GetDlgItem(host, 235)).starts_with(L"Sin intención pendiente"));
    click_own(host, 232);
    CHECK(wait_for([&] { return !app.overview(); }));
    CHECK(GetShellWindow() == shell && IsWindow(fixture_window.get()));
    app.exit();
    overview_causal_paths(exe);
}

void preview_lifecycle(std::wstring_view exe) {
    auto source = preview_fixture();
    Child app(exe, L"--en --experimental-dwm-previews --overview-fixtures-only --simulate-workspace-unavailable "
                   L"--experimental-activation-assessment");
    app.ready();
    auto host = open_preview_test(app);
    CHECK(preview_count(app, 1));
    const auto card = overview_card(host, L"DWM thumbnail linked");
    CHECK(card && includes(text(card), L"Test window"));
    accessible_button(card, L"Test window");
    accessible_button(GetDlgItem(host, 232), L"Exit Activities");
    const auto label = text(card);
    const auto identity = label.substr(0, label.find(L'\n'));
    const auto original_register = preview_counter(app, L" registered ");
    const auto initial_update = preview_counter(app, L" updated ");
    RECT window{}, footer{};
    CHECK(GetWindowRect(host, &window) && GetWindowRect(card, &footer));
    POINT interior{(footer.left + footer.right) / 2, footer.top - 10};
    CHECK(ScreenToClient(host, &interior) && interior.y > 0);
    CHECK(PostMessageW(host, WM_LBUTTONUP, 0, MAKELPARAM(interior.x, interior.y)));
    CHECK(wait_for([&] { return includes(text(card), L"(selected)"); }));
    CHECK(GetForegroundWindow() == host && !IsIconic(source.get()));
    overview_key(card, VK_F8);
    CHECK(app.contains(L"evaluations=1") && app.contains(L"Authority blocked · Execution none"));
    CHECK(preview_counter(app, L"DWM active ") == 1 &&
          preview_counter(app, L" registered ") == original_register && GetForegroundWindow() == host);
    std::cout << "assessment_with_dwm_active=1 registered_unchanged=1 foreground_unchanged=1\n";
    CHECK(SetWindowPos(host, nullptr, 0, 0, window.right - window.left - 96, window.bottom - window.top - 64,
                       SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE));
    CHECK(wait_for([&] {
        app.click(103);
        return preview_counter(app, L" updated ") > initial_update;
    }));
    CHECK(preview_counter(app, L" registered ") == original_register);

    CHECK(SetWindowDisplayAffinity(source.get(), WDA_EXCLUDEFROMCAPTURE));
    CHECK(preview_count(app, 0));
    CHECK(preview_counter(app, L" uncertain ") == 0);
    overview_key(host, VK_F5);
    CHECK(wait_for([&] { return overview_card(host, L"Protected window"); }));
    CHECK(SetWindowDisplayAffinity(source.get(), WDA_NONE));
    overview_key(host, VK_F5);
    CHECK(preview_count(app, 1));
    ShowWindow(source.get(), SW_SHOWMINNOACTIVE);
    CHECK(preview_count(app, 0));
    CHECK(wait_for([&] { return overview_card(host, L"Minimized"); }));
    ShowWindow(source.get(), SW_SHOWNOACTIVATE);
    CHECK(preview_count(app, 1));
    source.reset();
    CHECK(preview_count(app, 0));
    source = preview_fixture();
    CHECK(preview_count(app, 1));
    CHECK(!overview_card(host, identity));

    CHECK(PostMessageW(app.window(), WM_WTSSESSION_CHANGE, WTS_SESSION_LOCK, 0));
    CHECK(wait_for([&] { return !app.overview(); }) && preview_count(app, 0));
    CHECK(PostMessageW(app.window(), WM_WTSSESSION_CHANGE, WTS_SESSION_UNLOCK, 0));
    app.ready();
    CHECK(!app.overview());
    host = open_preview_test(app);
    CHECK(preview_count(app, 1));
    CHECK(PostMessageW(app.window(), WM_POWERBROADCAST, PBT_APMSUSPEND, 0));
    CHECK(wait_for([&] { return !app.overview(); }) && preview_count(app, 0));
    CHECK(PostMessageW(app.window(), WM_POWERBROADCAST, PBT_APMRESUMEAUTOMATIC, 0));
    app.ready();
    CHECK(!app.overview());
    host = open_preview_test(app);
    CHECK(preview_count(app, 1));
    CHECK(PostMessageW(app.window(), WM_DISPLAYCHANGE, 32, 0));
    CHECK(wait_for([&] { return !app.overview(); }) && preview_count(app, 0));
    app.ready();
    host = open_preview_test(app);
    CHECK(preview_count(app, 1));
    CHECK(PostMessageW(host, WM_SYSCOMMAND, SC_MINIMIZE, 0));
    CHECK(wait_for([&] { return IsIconic(host); }) && preview_count(app, 0));
    app.click(109);
    CHECK(wait_for([&] { return !IsIconic(host); }) && preview_count(app, 1));
    overview_key(host, VK_ESCAPE);
    CHECK(wait_for([&] { return !app.overview(); }) && preview_count(app, 0));
    host = open_preview_test(app);
    CHECK(preview_count(app, 1));
    app.click(106);
    CHECK(wait_for([&] { return !app.overview(); }) && preview_count(app, 0));
    const auto final = app.body();
    CHECK(counter(final, L" uncertain ") == 0);
    CHECK(counter(final, L" registered ") ==
          counter(final, L" removed ") + counter(final, L" invalidated "));
    std::cout << "preview_lifecycle registered=" << counter(final, L" registered ")
              << " removed=" << counter(final, L" removed ")
              << " invalidated=" << counter(final, L" invalidated ")
              << " errors=" << counter(final, L" errors ") << '\n';
    app.exit();

    Child safe(exe, L"--en --safe-mode --experimental-dwm-previews --overview-fixtures-only");
    safe.ready();
    host = open_overview(safe);
    CHECK(wait_for([&] { return overview_card(host, L"Test window"); }));
    CHECK(preview_count(safe, 0) && preview_counter(safe, L" registered ") == 0);
    safe.exit();

    Child failed(exe, L"--en --experimental-dwm-previews --overview-fixtures-only --simulate-dwm-registration-failure");
    failed.ready();
    host = open_preview_test(failed);
    CHECK(wait_for([&] { return overview_card(host, L"Thumbnail error"); }));
    CHECK(preview_count(failed, 0) && preview_counter(failed, L" errors ") > 0);
    overview_key(host, VK_ESCAPE);
    CHECK(wait_for([&] { return !failed.overview(); }));
    failed.exit();

    Child fallback(exe, L"--en --experimental-dwm-previews --overview-fixtures-only --simulate-renderer-failure");
    fallback.ready();
    host = open_overview(fallback);
    CHECK(wait_for([&] { return overview_card(host, L"Test window"); }));
    CHECK(preview_count(fallback, 0) && preview_counter(fallback, L" registered ") == 0);
    fallback.exit();
}

void preview_resources(std::wstring_view exe) {
    auto measure = [](const Child& app, const char* stage, size_t fixtures) {
        const auto before = sample(app);
        const auto start = Clock::now();
        Sleep(400);
        const auto after = sample(app);
        std::cout << stage << " fixtures=" << fixtures << " duration_ms=" << ms(start)
                  << " cpu_100ns=" << after.cpu - before.cpu << " private_bytes=" << after.bytes
                  << " handles=" << after.handles << " USER=" << after.user << " GDI=" << after.gdi << '\n';
    };
    for (const bool enabled : {true, false}) {
        std::vector<Window> sources;
        sources.push_back(preview_fixture());
        Child app(exe, enabled ?
            L"--en --experimental-dwm-previews --overview-fixtures-only --simulate-workspace-unavailable" :
            L"--en --overview-fixtures-only --simulate-workspace-unavailable");
        app.ready();
        std::cout << "preview_profile=" << (enabled ? "dwm" : "placeholders") << '\n';
        for (const size_t size : {1, 5, 10, 20}) {
            while (sources.size() < size) sources.push_back(preview_fixture());
            app.click(100);
            CHECK(wait_for([&] {
                const auto report = app.body();
                constexpr std::wstring_view marker = L"GWinNOME test window #";
                size_t count{};
                for (auto at = report.find(marker); at != report.npos; at = report.find(marker, at + marker.size()))
                    ++count;
                return count == size;
            }));
            app.click(103);
            CHECK(app.contains(L"Workspace STA  Unavailable"));
            measure(app, "closed", size);
            const auto baseline = enabled ? app.body() : std::wstring{};
            auto host = enabled ? open_preview_test(app) : open_overview(app);
            size_t visible{};
            CHECK(wait_for([&] {
                visible = 0;
                for (int id = 200; id < 220; ++id)
                    visible += includes(text(GetDlgItem(host, id)), L"Test window");
                return visible != 0;
            }));
            if (enabled) {
                CHECK(preview_count(app, static_cast<long long>(visible)));
                CHECK(preview_counter(app, L" peak ") <= 20);
            } else CHECK(!overview_card(host, L"DWM thumbnail linked"));
            measure(app, enabled ? "dwm" : "placeholders", size);
            if (enabled && size == 20) {
                for (int i = 0; i < 7; ++i) sources.push_back(preview_fixture());
                CHECK(wait_for([&] { return IsWindowEnabled(GetDlgItem(host, 231)); }));
                const auto removed = preview_counter(app, L" removed ");
                click_own(host, 231);
                CHECK(wait_for([&] {
                    app.click(103);
                    return preview_counter(app, L" removed ") > removed &&
                        preview_counter(app, L"DWM active ") > 0;
                }));
                CHECK(preview_counter(app, L" peak ") <= 20);
                std::cout << "after_pagination active=" << preview_counter(app, L"DWM active ")
                          << " peak=" << preview_counter(app, L" peak ") << '\n';
            }
            overview_key(host, VK_ESCAPE);
            CHECK(wait_for([&] { return !app.overview(); }));
            if (enabled) {
                CHECK(preview_count(app, 0) && preview_counter(app, L" uncertain ") == 0);
                const auto end = app.body();
                CHECK(counter(end, L" registered ") == counter(end, L" removed ") + counter(end, L" invalidated "));
                const auto delta = [&](std::wstring_view field) {
                    return counter(end, field) - counter(baseline, field);
                };
                std::cout << "preview fixtures=" << size << " linked_first_page=" << visible
                          << " peak=" << counter(end, L" peak ") << " registered=" << delta(L" registered ")
                          << " updated=" << delta(L" updated ") << " removed=" << delta(L" removed ")
                          << " invalidated=" << delta(L" invalidated ") << " errors=" << delta(L" errors ")
                          << " retries=" << delta(L" retries ") << " register_us=" << delta(L" register_us ")
                          << " update_us=" << delta(L" update_us ") << " remove_us=" << delta(L" remove_us ")
                          << " first_link_us=" << counter(end, L" first_link_us ") << '\n';
            }
            measure(app, "after_close", size);
        }
        app.exit();
    }
}

void overview_rollback(std::wstring_view exe) {
    Child app(exe, L"--en --simulate-overview-host-failure --simulate-workspace-unavailable");
    app.ready();
    app.click(109);
    app.click(103);
    CHECK(app.contains(L"Activities · opening rolled back"));
    CHECK(app.overviews().empty());
    const auto host = open_overview(app);
    CHECK(PostMessageW(host, WM_CLOSE, 0, 0));
    PostMessageW(host, WM_CLOSE, 0, 0); // First close may already have removed the HWND.
    CHECK(wait_for([&] { return app.overviews().empty(); }) && IsWindow(app.window()));
    app.exit();
}

bool overview_displays(std::wstring_view exe) {
    std::vector<HMONITOR> monitors;
    CHECK(EnumDisplayMonitors(nullptr, nullptr, [](HMONITOR monitor, HDC, LPRECT, LPARAM data) -> BOOL {
        reinterpret_cast<std::vector<HMONITOR>*>(data)->push_back(monitor);
        return TRUE;
    }, reinterpret_cast<LPARAM>(&monitors)));
    if (monitors.size() < 2) {
        std::cout << "SKIP: two Windows logical monitors required\n";
        return false;
    }
    auto shell = GetShellWindow();
    CHECK(shell);
    auto first = preview_fixture();
    auto second = preview_fixture();
    auto place = [](HWND window, HMONITOR monitor) {
        MONITORINFO info{sizeof(info)};
        CHECK(GetMonitorInfoW(monitor, &info));
        CHECK(SetWindowPos(window, nullptr, info.rcWork.left + 65, info.rcWork.top + 70, 343, 219,
                           SWP_NOZORDER | SWP_NOACTIVATE));
        CHECK(MonitorFromWindow(window, MONITOR_DEFAULTTONULL) == monitor);
    };
    std::vector<RECT> before(2);
    place(first.get(), monitors[0]);
    place(second.get(), monitors[1]);
    CHECK(GetWindowRect(first.get(), &before[0]) && GetWindowRect(second.get(), &before[1]));
    Child app(exe, L"--en --experimental-dwm-previews --overview-fixtures-only --simulate-workspace-unavailable");
    place(app.window(), monitors[0]);
    app.ready();
    app.click(103);
    CHECK(app.contains(L"Workspace STA  Unavailable"));
    const auto closed = sample(app);
    const auto entry = open_preview_test(app);
    auto hosts = app.overviews();
    CHECK(hosts.size() == monitors.size());
    std::set<HMONITOR> presented;
    HWND other{};
    for (const auto host : hosts) {
        const auto monitor = MonitorFromWindow(host, MONITOR_DEFAULTTONULL);
        CHECK(monitor && presented.insert(monitor).second);
        CHECK(IsWindowVisible(host) && GetWindow(host, GW_OWNER) == app.window());
        CHECK(GetDpiForWindow(host) == GetDpiForWindow(monitor == monitors[0] ? first.get() : second.get()) ||
              (monitor != monitors[0] && monitor != monitors[1]));
        MONITORINFO info{sizeof(info)};
        RECT window{};
        CHECK(GetMonitorInfoW(monitor, &info) && GetWindowRect(host, &window));
        CHECK(window.left >= info.rcWork.left && window.top >= info.rcWork.top &&
              window.right <= info.rcWork.right && window.bottom <= info.rcWork.bottom);
        if (monitor == monitors[1]) other = host;
        if (monitor != monitors[0] && monitor != monitors[1])
            CHECK(includes(text(GetDlgItem(host, 233)), L"No eligible windows on this monitor"));
    }
    CHECK(other && other != entry);
    const auto left_button = overview_card(entry, L"Test window");
    const auto other_button = overview_card(other, L"Test window");
    CHECK(left_button && other_button);
    CHECK(!GetDlgItem(entry, 201) && !GetDlgItem(other, 201));
    CHECK(wait_for([&] { return includes(text(left_button), L"DWM thumbnail linked"); }));
    CHECK(!includes(text(other_button), L"DWM thumbnail linked") && preview_count(app, 1));
    const auto opened = sample(app);
    const auto report = app.body();
    std::cout << "hosts=" << hosts.size() << " entry_dpi=" << GetDpiForWindow(entry)
              << " other_dpi=" << GetDpiForWindow(other)
              << " ready_us=" << counter(report, L"  ready  ")
              << " projection_us=" << counter(report, L"  projection  ") << '\n';
    size_t surface{};
    for (const auto host : hosts) {
        const auto layout_key = L"  surface " + std::to_wstring(++surface) + L" create_us ";
        const auto position = report.find(layout_key);
        CHECK(position != report.npos && IsWindowVisible(host));
        const auto line = report.substr(position, report.find(L'\n', position) - position);
        std::cout << "surface=" << surface << " create_us=" << counter(line, L"create_us ")
                  << " layout_us=" << counter(line, L"layout_us ") << '\n';
    }

    // Footer remains inside the real host client. F5 keeps the shared selection.
    const auto card_geometry = [](HWND host, HWND button) {
        RECT client{}, card{};
        CHECK(GetClientRect(host, &client) && GetWindowRect(button, &card));
        POINT top_left{card.left, card.top}, bottom_right{card.right, card.bottom};
        CHECK(ScreenToClient(host, &top_left) && ScreenToClient(host, &bottom_right));
        CHECK(top_left.x >= 0 && top_left.y >= 0 && bottom_right.x <= client.right &&
              bottom_right.y <= client.bottom && card.right > card.left && card.bottom > card.top);
        return card;
    };
    const auto a = card_geometry(entry, left_button);
    const auto b = card_geometry(other, other_button);
    overview_key(left_button, VK_RETURN);
    CHECK(wait_for([&] { return includes(text(left_button), L"(selected)"); }));
    CHECK(text(GetDlgItem(entry, 233)) == text(GetDlgItem(other, 233)));
    const auto dx = b.left + b.right - a.left - a.right;
    const auto dy = b.top + b.bottom - a.top - a.bottom;
    overview_key(left_button, std::abs(dx) > std::abs(dy) ? (dx > 0 ? VK_RIGHT : VK_LEFT) :
        (dy > 0 ? VK_DOWN : VK_UP));
    CHECK(wait_for([&] { return GetForegroundWindow() == other && includes(text(other_button), L"(selected)"); }));
    CHECK(wait_for([&] { return includes(text(other_button), L"DWM thumbnail linked"); }));
    CHECK(!includes(text(left_button), L"(selected)") && !includes(text(left_button), L"DWM thumbnail linked"));
    CHECK(preview_count(app, 1) && preview_counter(app, L" peak ") == 1 &&
          preview_counter(app, L" removed ") >= 1 && preview_counter(app, L" uncertain ") == 0);
    std::cout << "transfer_us=" << counter(app.body(), L"  transfer_us ")
              << " transferred=" << counter(app.body(), L"  transfers ") << '\n';
    const auto exit = GetDlgItem(other, 232);
    overview_key(exit, VK_TAB);
    if (hosts.size() == 2) CHECK(wait_for([&] { return GetForegroundWindow() == entry; }));
    RECT after{};
    CHECK(GetWindowRect(first.get(), &after) && EqualRect(&before[0], &after));
    CHECK(GetWindowRect(second.get(), &after) && EqualRect(&before[1], &after));

    // The test moves only its fixture through Win32. Core must move the card between hosts.
    place(second.get(), monitors[0]);
    overview_key(entry, VK_F5);
    CHECK(wait_for([&] { return GetDlgItem(entry, 201) && !GetDlgItem(other, 200); }));
    CHECK(includes(text(GetDlgItem(other, 233)), L"No eligible windows on this monitor"));
    CHECK(includes(text(GetDlgItem(other, 233)), L"Local selection #"));
    overview_key(other, VK_ESCAPE);
    CHECK(wait_for([&] { return app.overviews().empty(); }) && preview_count(app, 0));
    CHECK(preview_counter(app, L" uncertain ") == 0 && GetShellWindow() == shell);
    const auto after_close = sample(app);
    std::cout << "close_us=" << counter(app.body(), L"  close_us ") << '\n';
    const auto resources = [](const char* label, const auto& m) {
        std::cout << label << " private_bytes=" << m.bytes << " handles=" << m.handles
                  << " USER=" << m.user << " GDI=" << m.gdi << '\n';
    };
    resources("closed", closed);
    resources("open", opened);
    resources("after_close", after_close);

    open_overview(app);
    CHECK(app.overviews().size() == monitors.size());
    CHECK(PostMessageW(app.window(), WM_DISPLAYCHANGE, 32, 0));
    CHECK(wait_for([&] { return app.overviews().empty(); }) && preview_count(app, 0));
    app.ready();
    CHECK(app.overviews().empty());
    open_overview(app);
    CHECK(app.overviews().size() == monitors.size());
    app.exit();
    CHECK(IsWindow(first.get()) && IsWindow(second.get()) && GetShellWindow() == shell);
    return true;
}
std::vector<DWORD> fixture_children(DWORD parent) {
    const auto raw = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    CHECK(raw != INVALID_HANDLE_VALUE);
    const Handle processes(raw);
    PROCESSENTRY32W entry{};
    entry.dwSize = sizeof(entry);
    std::vector<DWORD> result;
    for (BOOL more = Process32FirstW(processes.get(), &entry); more; more = Process32NextW(processes.get(), &entry))
        if (entry.th32ParentProcessID == parent && std::wstring_view(entry.szExeFile) == L"gwinnome.exe")
            result.push_back(entry.th32ProcessID);
    return result;
}

struct PilotPair { DWORD pid{}; HWND first{}, second{}; };

PilotPair pilot_pair(const Child& app) {
    PilotPair pair;
    CHECK(wait_for([&] {
        const auto pids = fixture_children(app.pid());
        if (pids.size() != 1) return false;
        pair.pid = pids.front();
        return true;
    }));
    CHECK(wait_for([&] {
        pair.first = pair.second = nullptr;
        EnumWindows([](HWND window, LPARAM data) -> BOOL {
            auto& found = *reinterpret_cast<PilotPair*>(data);
            DWORD pid{};
            GetWindowThreadProcessId(window, &pid);
            if (pid != found.pid || !IsWindowVisible(window)) return TRUE;
            wchar_t label[64]{};
            GetWindowTextW(window, label, static_cast<int>(std::size(label)));
            if (std::wstring_view(label) == L"GWinNOME fixture A") found.first = window;
            if (std::wstring_view(label) == L"GWinNOME fixture B") found.second = window;
            return TRUE;
        }, reinterpret_cast<LPARAM>(&pair));
        return pair.first && pair.second;
    }));
    CHECK(!IsIconic(pair.first) && !IsZoomed(pair.first) && !IsIconic(pair.second) && IsZoomed(pair.second));
    return pair;
}

void fixture_recovery(std::wstring_view exe) {
    const auto shell = GetShellWindow();
    for (const auto args : {L"--en", L"--en --safe-mode --experimental-fixture-activation"}) {
        Child app(exe, args);
        CHECK(wait_for([&] { return IsWindowEnabled(GetDlgItem(app.window(), 109)); }));
        const auto host = open_overview(app);
        CHECK(!GetDlgItem(host, 236) && fixture_children(app.pid()).empty());
        app.exit();
    }
    Child app(exe, L"--en --experimental-fixture-activation");
    const auto pair = pilot_pair(app);
    const Handle process(OpenProcess(SYNCHRONIZE, FALSE, pair.pid));
    CHECK(process);
    CHECK(wait_for([&] { return IsWindowEnabled(GetDlgItem(app.window(), 109)); }));
    const auto host = open_overview(app);
    CHECK(text(GetDlgItem(host, 236)) == L"Activate window");
    app.click(103);
    CHECK(app.contains(L"gestures=0"));
    CHECK(PostMessageW(host, WM_COMMAND, MAKEWPARAM(236, BN_CLICKED),
                       reinterpret_cast<LPARAM>(GetDlgItem(host, 236))));
    CHECK(SendMessageTimeoutW(host, WM_NULL, 0, 0, SMTO_ABORTIFHUNG | SMTO_BLOCK, 750, nullptr));
    CHECK(app.contains(L"gestures=0 issued=0 consumed=0 requests=0"));
    const auto start = Clock::now();
    app.independent_terminate();
    CHECK(WaitForSingleObject(process.get(), 2500) == WAIT_OBJECT_0);
    CHECK(wait_for([&] { return !IsWindow(pair.first) && !IsWindow(pair.second) && app.overviews().empty(); }));
    CHECK(shell && GetShellWindow() == shell);
    std::cout << "fixture_A_normal=1 fixture_B_maximized=1 independent_recovery_ms=" << ms(start) << '\n';
}

void physical_fixture_pilot(std::wstring_view exe) {
    Child app(exe, L"--es --experimental-fixture-activation");
    const auto pair = pilot_pair(app);
    const Handle process(OpenProcess(SYNCHRONIZE, FALSE, pair.pid));
    CHECK(process);
    ComPtr<IVirtualDesktopManager> desktops;
    CHECK(SUCCEEDED(CoCreateInstance(CLSID_VirtualDesktopManager, nullptr, CLSCTX_INPROC_SERVER,
                                     IID_PPV_ARGS(desktops.GetAddressOf()))));
    const std::array windows{pair.first, pair.second};
    struct Placement { RECT rect{}; GUID desktop{}; BOOL minimized{}, maximized{}; };
    const auto placement = [&](HWND hwnd) {
        Placement value;
        BOOL current{};
        CHECK(GetWindowRect(hwnd, &value.rect) &&
              desktops->GetWindowDesktopId(hwnd, &value.desktop) == S_OK &&
              !IsEqualGUID(value.desktop, GUID_NULL) &&
              desktops->IsWindowOnCurrentVirtualDesktop(hwnd, &current) == S_OK && current);
        value.minimized = IsIconic(hwnd);
        value.maximized = IsZoomed(hwnd);
        return value;
    };
    const auto shell = GetShellWindow();
    const std::array initial{placement(pair.first), placement(pair.second)};
    app.click(103);
    CHECK(app.contains(L"requests=0"));
    std::cout << "Inspector PID " << app.pid()
              << ". Abre Actividades, selecciona la ventana normal A y pulsa Activar ventana una vez."
              << std::endl;
    for (size_t step = 0; step < windows.size(); ++step) {
        if (step) std::cout << "Vuelve al Inspector, abre Actividades y activa una vez la ventana maximizada B."
                            << std::endl;
        const auto count = static_cast<long long>(step + 1);
        const auto limit = Clock::now() + 90s;
        std::wstring report;
        for (;;) {
            pump();
            report = app.body();
            if (counter(report, L"requests=") >= count && counter(report, L"confirmed=") == count) break;
            if (includes(report, L"Solicitud denegada por Windows") || includes(report, L"Resultado indeterminado") ||
                includes(report, L"Contexto revocado") || includes(report, L"Solicitud omitida") || Clock::now() >= limit) {
                const auto start = report.find(L"05.5-B");
                if (start != report.npos) std::wcout << report.substr(start, 450) << std::endl;
                throw std::runtime_error("physical fixture activation not confirmed");
            }
            Sleep(100);
        }
        CHECK(counter(report, L"gestures=") == count && counter(report, L"issued=") == count &&
              counter(report, L"consumed=") == count && counter(report, L"requests=") == count &&
              counter(report, L"accepted=") == count && counter(report, L"fixture=") == count &&
              counter(report, L"permit_pending=") == 0);
        CHECK(GetForegroundWindow() == windows[step] && app.overviews().empty());
        for (size_t i = 0; i < windows.size(); ++i) {
            const auto observed = placement(windows[i]);
            CHECK(EqualRect(&observed.rect, &initial[i].rect) &&
                IsEqualGUID(observed.desktop, initial[i].desktop) &&
                observed.minimized == initial[i].minimized && observed.maximized == initial[i].maximized);
        }
        Sleep(350); // Observe the full confirmation interval without another gesture.
        CHECK(counter(app.body(), L"requests=") == count && GetForegroundWindow() == windows[step]);
        std::cout << "fixture=" << count << " geometry_desktop_minimize_unchanged=1"
                  << " revalidation_ns=" << counter(report, L"revalidation_ns=")
                  << " issue_ns=" << counter(report, L"issue_ns=") << " consume_ns=" << counter(report, L"consume_ns=")
                  << " request_ns=" << counter(report, L"request_ns=")
                  << " confirmation_ns=" << counter(report, L"confirmation_ns=")
                  << " close_us=" << counter(report, L"close_us=") << std::endl;
    }
    const auto start = Clock::now();
    app.independent_terminate();
    CHECK(WaitForSingleObject(process.get(), 2500) == WAIT_OBJECT_0);
    CHECK(wait_for([&] { return !IsWindow(pair.first) && !IsWindow(pair.second) && app.overviews().empty(); }));
    CHECK(shell && GetShellWindow() == shell);
    std::cout << "independent_recovery_ms=" << ms(start) << std::endl;
}
}

int wmain(int argc, wchar_t** argv) {
    const bool manual = argc == 2 && std::wstring_view(argv[1]) == L"--d44-fixture";
    if (!manual && argc != 3) return 2;
    if (!windows::standard_user() || !windows::readable_session()) {
        std::cout << "SKIP: interactive standard-user session required\n";
        return 77;
    }
    const auto co = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(co)) return 1;
    struct Apartment { ~Apartment() { CoUninitialize(); } } apartment;
    try {
        if (manual) return manual_fixture();
        const std::wstring_view test = argv[1], exe = argv[2];
        if (!test.ends_with(L"physical")) {
            const auto key = std::to_wstring(GetCurrentProcessId()) + std::to_wstring(GetTickCount64());
            CHECK(SetEnvironmentVariableW(L"GWIN_ORGANIZATION_TEST", key.c_str()));
        }
        if (test == L"integration") integration(exe);
        else if (test == L"startup") startup(exe);
        else if (test == L"quiet") quiet(exe);
        else if (test == L"churn" || test == L"baseline-churn") churn(exe, test == L"baseline-churn");
        else if (test == L"recovery") recovery(exe);
        else if (test == L"overview-integration") overview_integration(exe);
        else if (test == L"overview-workspaces") { if (!overview_workspaces(exe)) return 77; }
        else if (test == L"overview-focus") { if (!overview_focus(exe)) return 77; }
        else if (test == L"overview-recovery") overview_recovery(exe);
        else if (test == L"catalog-source") catalog_source();
        else if (test == L"catalog-ui") catalog_ui(exe);
        else if (test == L"catalog-text") catalog_text(exe);
        else if (test == L"catalog-organization") catalog_organization(exe);
        else if (test == L"catalog-search-slow" || test == L"catalog-search-denied" ||
                 test == L"catalog-search-unavailable") catalog_search_ui(exe, test);
        else if (test == L"catalog-search-index") {
            if (!catalog_search_index(exe)) return 77;
        }
        else if (test == L"catalog-organization-drag") catalog_organization_drag(exe);
        else if (test == L"catalog-recovery") catalog_recovery(exe);
        else if (test == L"companion-top-bar") companion_top_bar(exe);
        else if (test == L"companion-top-bar-barriers") companion_barriers(exe);
        else if (test == L"companion-dash-lifetime") companion_dash_lifetime(exe);
        else if (test == L"companion-dash-edit") companion_dash_edition(exe);
        else if (test == L"companion-dash-remove") { if (!companion_dash_remove(exe)) return 77; }
        else if (test == L"companion-dash-launch" || test == L"companion-dash-launch-stale")
            companion_dash_launch(exe, test.ends_with(L"stale"));
        else if (test.starts_with(L"companion-dash")) companion_dash(exe, test);
        else if (test == L"launch-gesture") launch_gesture(exe);
        else if (test == L"launch-revocation") launch_revocation(exe);
        else if (test == L"launch-target") launch_target(exe);
        else if (test == L"launch-slow") launch_slow(exe);
        else if (test == L"launch-pilot-auto") launch_pilot(exe, false);
        else if (test == L"launch-pilot-physical") launch_pilot(exe, true);
        else if (test == L"win32-check" || test == L"win32-stale" ||
                 test == L"win32-slow" || test == L"win32-pilot") win32_check(exe, test);
        else if (test == L"win32-physical" || test == L"package-physical")
            launch_walkthrough(exe, test == L"package-physical");
        else if (test == L"package-check" || test == L"package-stale" || test == L"package-slow" ||
                 test == L"package-pilot-notepad" || test == L"package-pilot-calculator" ||
                 test == L"package-pilot-paint") package_check(exe, test);
        else if (test == L"registry-check" || test == L"registry-pilot") registry_check(exe, test == L"registry-pilot");
        else if (test == L"overview-metrics") {
            overview_metrics(exe, false);
            overview_metrics(exe, true);
        }
        else if (test == L"overview-interaction") overview_interaction(exe);
        else if (test == L"fixture-recovery") fixture_recovery(exe);
        else if (test == L"appbar-off") appbar_off(exe);
        else if (test == L"fixture-pilot") physical_fixture_pilot(exe);
        else if (test == L"overview-preview-lifecycle") preview_lifecycle(exe);
        else if (test == L"overview-preview-resources") preview_resources(exe);
        else if (test == L"overview-rollback") overview_rollback(exe);
        else if (test == L"overview-displays") { if (!overview_displays(exe)) return 77; }
        else return 2;
        std::cout << "PASS\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "FAIL: " << e.what() << '\n';
        return 1;
    }
}
