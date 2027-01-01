HWND top_bar(const Child& app) {
    HWND candidate{};
    while ((candidate = FindWindowExW(nullptr, candidate, L"GWinNOME.TopBar", nullptr))) {
        DWORD pid{};
        GetWindowThreadProcessId(candidate, &pid);
        if (pid == app.pid() && IsWindowVisible(candidate)) return candidate;
    }
    return nullptr;
}

HWND show_top_bar(const Child& app) {
    CHECK(wait_for([&] { return IsWindowEnabled(GetDlgItem(app.window(), 110)); }));
    app.click(110);
    CHECK(wait_for([&] { return top_bar(app) != nullptr; }));
    return top_bar(app);
}

std::vector<MonitorReading> work_areas() {
    Scan scan;
    scan.topology_read = true;
    const auto result = windows::InventoryReader{}.read(scan);
    CHECK(result.monitors_complete && !result.monitors.empty());
    return result.monitors;
}

void companion_click(HWND expected, POINT point, unsigned count = 1) {
    POINT original{};
    CHECK(GetCursorPos(&original) && SetCursorPos(point.x, point.y));
    struct RestoreCursor { POINT point; ~RestoreCursor() { SetCursorPos(point.x, point.y); } } restore{original};
    const auto target = WindowFromPoint(point);
    CHECK(target == expected || IsChild(expected, target));
    INPUT clicks[4]{};
    for (unsigned i = 0; i < count * 2; ++i) {
        clicks[i].type = INPUT_MOUSE;
        clicks[i].mi.dwFlags = i % 2 ? MOUSEEVENTF_LEFTUP : MOUSEEVENTF_LEFTDOWN;
    }
    CHECK(SendInput(count * 2, clicks, sizeof(INPUT)) == count * 2);
    Sleep(100);
}

void companion_focus(HWND window) {
    if (GetForegroundWindow() == window) return;
    SetForegroundWindow(window);
    if (wait_for([&] { return GetForegroundWindow() == window; }, 150ms)) return;
    // Test fixtures and child surfaces can be raised for the input, preserving native foreground rules.
    constexpr UINT order_only = SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER;
    CHECK(SetWindowPos(window, HWND_TOPMOST, 0, 0, 0, 0, order_only));
    struct RestoreOrder {
        HWND window;
        ~RestoreOrder() { SetWindowPos(window, HWND_NOTOPMOST, 0, 0, 0, 0, order_only); }
    } restore{window};
    RECT bounds{};
    const auto clock = GetDlgItem(window, 403);
    CHECK(GetWindowRect(clock ? clock : window, &bounds));
    const POINT point{(bounds.left + bounds.right) / 2,
        clock ? (bounds.top + bounds.bottom) / 2 : bounds.top + MulDiv(16, GetDpiForWindow(window), 96)};
    companion_click(window, point);
    CHECK(wait_for([&] { return GetForegroundWindow() == window; }, 1500ms));
}

void appbar_off(std::wstring_view exe) {
    const auto baseline = work_areas();
    for (const bool safe : {false, true}) {
        Child app(exe, safe ? L"--en --safe-mode" : L"--en");
        if (!safe) app.ready();
        const auto reserve = GetDlgItem(app.window(), 111);
        const auto tray = GetDlgItem(app.window(), 112);
        const auto status = GetDlgItem(app.window(), 122);
        CHECK(reserve && tray && status && text(status) == L"Reservation off");
        CHECK((IsWindowEnabled(reserve) != FALSE) == !safe && (IsWindowEnabled(tray) != FALSE) == !safe);
        if (!safe) accessible_button(reserve, L"Reserve top edge");
        app.click(105);
        CHECK(wait_for([&] { return text(status) == L"Reserva desactivada"; }));
        CHECK(!top_bar(app) && work_areas() == baseline);
        app.exit();
    }
    std::cout << "startup_opt_out=1 safe_mode=1 translations=2 work_areas_unchanged=1\n";
}

void companion_top_bar(std::wstring_view exe) {
    const auto baseline = work_areas();
    {
        Child app(exe, L"--en --safe-mode");
        CHECK(!top_bar(app));
        app.click(110);
        CHECK(!IsWindowEnabled(GetDlgItem(app.window(), 110)) && !top_bar(app));
        app.exit();
    }
    Child app(exe, L"--en");
    app.ready();
    CHECK(!top_bar(app));
    auto foreground = fixture(nullptr, true);
    companion_focus(foreground.get());
    Sleep(1250);
    const auto idle = sample(app);
    const auto start = Clock::now();
    const auto bar = show_top_bar(app);
    CHECK(GetForegroundWindow() == foreground.get());
    CHECK((GetWindowLongPtrW(bar, GWL_EXSTYLE) & WS_EX_TOPMOST) == 0 && work_areas() == baseline);
    const auto primary = std::ranges::find(baseline, true, &MonitorReading::primary);
    RECT actual{};
    CHECK(primary != baseline.end() && GetWindowRect(bar, &actual) && actual.top > primary->work.top &&
        actual.bottom < primary->work.bottom && actual.left > primary->work.left && actual.right < primary->work.right);
    CHECK(!text(GetDlgItem(bar, 403)).empty());
    accessible_button(GetDlgItem(bar, 401), L"Activities");
    accessible_button(GetDlgItem(bar, 404), L"Session Inspector");
    std::cout << "explicit_bar_ms=" << ms(start) << " foreground_preserved=1 work_areas_unchanged=1\n";
    const auto shown = sample(app);
    Sleep(1100);
    const auto first = sample(app);
    Sleep(850);
    const auto second = sample(app);
    std::cout << "bar_private_delta_bytes=" << static_cast<long long>(shown.bytes) - static_cast<long long>(idle.bytes)
              << " bar_gdi_delta=" << static_cast<long long>(shown.gdi) - idle.gdi
              << " bar_user_delta=" << static_cast<long long>(shown.user) - idle.user
              << " bar_handle_delta=" << static_cast<long long>(shown.handles) - idle.handles
              << " idle_cpu_100ns=" << second.cpu - first.cpu << " idle_sample_ms=850"
              << " threads_before=" << idle.threads << " threads_with_bar=" << second.threads
              << " idle_handle_delta=" << static_cast<long long>(second.handles) - first.handles << '\n';
    app.click(103);
    CHECK(app.contains(L"top_bar_visible=1"));
    const auto before_clock = counter(app.body(), L"clock_updates=");
    CHECK(SendMessageW(bar, WM_TIMECHANGE, 0, 0) == 0);
    app.click(103);
    CHECK(wait_for([&] { return counter(app.body(), L"clock_updates=") > before_clock; }));
    app.click(105);
    CHECK(wait_for([&] { return text(GetDlgItem(bar, 401)) == L"Actividades"; }));
    accessible_button(GetDlgItem(bar, 405), L"Cerrar barra");
    companion_focus(app.window());
    app.click(110);
    CHECK(wait_for([&] { return GetForegroundWindow() == bar; }));
    overview_key(GetDlgItem(bar, 401), VK_TAB);
    CHECK(wait_for([&] {
        GUITHREADINFO input{sizeof(input)};
        return GetGUIThreadInfo(GetWindowThreadProcessId(bar, nullptr), &input) && input.hwndFocus == GetDlgItem(bar, 404);
    }));
    overview_key(GetDlgItem(bar, 404), VK_RETURN);
    CHECK(wait_for([&] { return GetForegroundWindow() == app.window(); }));
    app.click(110);
    CHECK(wait_for([&] { return GetForegroundWindow() == bar; }));
    overview_key(GetDlgItem(bar, 401), VK_RETURN);
    HWND host{};
    CHECK(wait_for([&] {
        host = GetForegroundWindow();
        return host && GetWindow(host, GW_OWNER) == app.window() && GetDlgItem(host, 232);
    }));
    CHECK(MonitorFromWindow(host, MONITOR_DEFAULTTONULL) == MonitorFromWindow(bar, MONITOR_DEFAULTTONULL));
    accessible_button(GetDlgItem(host, 237), L"Aplicaciones");
    overview_key(GetDlgItem(host, 232), VK_ESCAPE);
    CHECK(wait_for([&] { return app.overviews().empty(); }));
    companion_focus(bar);
    overview_key(GetDlgItem(bar, 401), VK_ESCAPE);
    CHECK(wait_for([&] { return !IsWindow(bar); }));
    CHECK(work_areas() == baseline);
    app.exit();
}

void companion_barriers(std::wstring_view exe) {
    const auto baseline = work_areas();
    const auto shell = GetShellWindow();
    CHECK(shell);
    Child app(exe, L"--en");
    app.ready();
    auto window = fixture(nullptr, true);
    companion_focus(window.get());
    auto bar = show_top_bar(app);
    MONITORINFO screen{sizeof(screen)};
    CHECK(GetMonitorInfoW(MonitorFromWindow(window.get(), MONITOR_DEFAULTTONEAREST), &screen));
    SetWindowLongPtrW(window.get(), GWL_STYLE, WS_POPUP | WS_VISIBLE);
    const auto& r = screen.rcMonitor;
    CHECK(SetWindowPos(window.get(), HWND_TOP, r.left, r.top, r.right - r.left, r.bottom - r.top, SWP_FRAMECHANGED));
    CHECK(wait_for([&] { return !IsWindow(bar); }));
    CHECK(GetForegroundWindow() == window.get());
    app.click(110);
    Sleep(150);
    CHECK(!top_bar(app));
    CHECK(SetWindowPos(window.get(), HWND_TOP, r.left + 35, r.top + 35, 360, 230, SWP_FRAMECHANGED));
    Sleep(150);
    CHECK(!top_bar(app));

    bar = show_top_bar(app);
    CHECK(PostMessageW(app.window(), WM_DISPLAYCHANGE, 0, 0));
    CHECK(wait_for([&] { return !IsWindow(bar); }));
    bar = show_top_bar(app);
    CHECK(PostMessageW(app.window(), WM_WTSSESSION_CHANGE, WTS_SESSION_LOCK, 0));
    CHECK(wait_for([&] { return !IsWindow(bar) && !IsWindowEnabled(GetDlgItem(app.window(), 110)); }));
    CHECK(PostMessageW(app.window(), WM_WTSSESSION_CHANGE, WTS_SESSION_UNLOCK, 0));
    bar = show_top_bar(app);
    CHECK(PostMessageW(app.window(), WM_POWERBROADCAST, PBT_APMSUSPEND, 0));
    CHECK(wait_for([&] { return !IsWindow(bar) && !IsWindowEnabled(GetDlgItem(app.window(), 110)); }));
    CHECK(PostMessageW(app.window(), WM_POWERBROADCAST, PBT_APMRESUMEAUTOMATIC, 0));
    bar = show_top_bar(app);
    app.independent_terminate();
    CHECK(!IsWindow(bar) && !IsWindow(app.window()) && GetShellWindow() == shell && work_areas() == baseline);
    std::cout << "fullscreen_native=1 topology_synthetic=1 session_synthetic=1 power_synthetic=1 external_work_areas_equal=1\n";
}

std::filesystem::path companion_organization() {
    PWSTR known{};
    CHECK(SUCCEEDED(SHGetKnownFolderPath(FOLDERID_LocalAppData, KF_FLAG_DEFAULT, nullptr, &known)));
    const std::unique_ptr<wchar_t, decltype(&CoTaskMemFree)> local(known, CoTaskMemFree);
    std::array<wchar_t, 32> key{};
    CHECK(GetEnvironmentVariableW(L"GWIN_ORGANIZATION_TEST", key.data(), static_cast<DWORD>(key.size())));
    const auto dir = std::filesystem::path(local.get()) / L"GWinNOME" / (L"organization-test-" + std::wstring(key.data()));
    CHECK(std::filesystem::create_directories(dir));
    const auto file = dir / L"organization.v1";
    std::ofstream stored(file, std::ios::binary);
    stored << "gwin-organization-1\nF\tA\tMicrosoft.WindowsCalculator_8wekyb3d8bbwe!App\n"
           << "F\tA\tGWinNOME.Test.Missing\nF\tA\tMicrosoft.WindowsNotepad_8wekyb3d8bbwe!App\n";
    CHECK(stored.good());
    return file;
}

void companion_dash(std::wstring_view exe, std::wstring_view mode) {
    const auto file = companion_organization();
    if (mode == L"companion-dash-organization-blocked") {
        std::ofstream future(file, std::ios::binary | std::ios::trunc);
        future << "gwin-organization-999\n";
        CHECK(future.good());
    }
    const auto args = mode == L"companion-dash-unavailable" ? L"--en --simulate-catalog-unavailable" :
        mode == L"companion-dash-stale" ? L"--en --simulate-catalog-slow" :
        mode == L"companion-dash-empty" ? L"--en --catalog-check-empty" : L"--en";
    Child app(exe, args);
    app.ready();
    auto host = open_overview(app);
    auto list = GetDlgItem(host, 241);
    CHECK(list);
    const auto count = [&] { return SendMessageW(list, LVM_GETITEMCOUNT, 0, 0); };
    if (mode == L"companion-dash-unavailable" || mode == L"companion-dash-empty" ||
        mode == L"companion-dash-organization-blocked") {
        const auto status = mode == L"companion-dash-empty" ? L"No apps yet" : L"Unavailable";
        CHECK(wait_for([&] { return includes(text(GetDlgItem(host, 240)), status); }));
        CHECK(count() == 0 && !IsWindowVisible(list));
        open_catalog(app, host);
        app.exit();
        return;
    }
    if (mode == L"companion-dash-stale") {
        CHECK(wait_for([&] { return includes(text(GetDlgItem(host, 240)), L"Loading"); }));
        CHECK(wait_for([&] { return includes(text(GetDlgItem(host, 240)), L"Unavailable"); }));
        CHECK(count() == 0);
        overview_key(GetDlgItem(host, 232), VK_ESCAPE);
        CHECK(wait_for([&] { return app.overviews().empty(); }));
        host = open_overview(app);
        list = GetDlgItem(host, 241);
    }
    CHECK(wait_for([&] { return count() == 2; }, 5500ms));
    RECT dash_status{}, favorites{}, feedback{};
    CHECK(GetWindowRect(GetDlgItem(host, 240), &dash_status) && GetWindowRect(list, &favorites) &&
          GetWindowRect(GetDlgItem(host, 244), &feedback));
    CHECK(dash_status.bottom <= favorites.top && favorites.bottom <= feedback.top);
    for (int id = 200; id < 220; ++id) {
        if (const auto card = GetDlgItem(host, id); IsWindowVisible(card)) {
            RECT bounds{};
            CHECK(GetWindowRect(card, &bounds) && bounds.bottom <= dash_status.top);
        }
    }
    app.click(103);
    CHECK(wait_for([&] {
        return counter(app.body(), L"Application icon cache (bytes)  ") > static_cast<long long>(sizeof(windows::AppIcon) * 2);
    }));
    const auto quiet = sample(app);
    Sleep(650);
    const auto settled = sample(app);
    std::cout << "dash_visible=2 icon_cache_bytes=" << counter(app.body(), L"Application icon cache (bytes)  ")
              << " idle_cpu_100ns=" << settled.cpu - quiet.cpu << " idle_sample_ms=650"
              << " dash_idle_gdi=" << settled.gdi << " dash_idle_user=" << settled.user
              << " dash_idle_threads=" << settled.threads << '\n';
    companion_focus(host);
    overview_key(list, VK_RETURN);
    CHECK(includes(text(GetDlgItem(host, 244)), L"Experimental launch disabled") && IsWindowEnabled(host));
    auto grid = open_catalog(app, host);
    launch_filter(grid, L"calculator");
    CHECK(wait_for([&] { return SendMessageW(GetDlgItem(grid, 313), LVM_GETITEMCOUNT, 0, 0) == 1; }));
    overview_key(GetDlgItem(grid, 312), VK_RETURN);
    CHECK(wait_for([&] { return includes(text(GetDlgItem(grid, 314)), L"Remove favorite"); }));
    CHECK(!IsWindowEnabled(GetDlgItem(grid, 318)));
    click_own(grid, 314);
    CHECK(wait_for([&] {
        std::ifstream saved(file, std::ios::binary);
        std::string header, first;
        return std::getline(saved, header) && std::getline(saved, first) && first == "F\tA\tGWinNOME.Test.Missing";
    }));
    overview_key(GetDlgItem(grid, 313), VK_ESCAPE);
    CHECK(wait_for([&] { return !IsWindow(grid) && count() == 1; }));
    grid = open_catalog(app, host);
    CHECK(!IsWindowEnabled(GetDlgItem(grid, 318)));
    CHECK(includes(text(GetDlgItem(grid, 319)), L"Experimental launch disabled"));
    app.exit();
    std::cout << "independent_grid=1 identity_removed_from_dash=1 launch_disabled=1\n";
}

void companion_dash_lifetime(std::wstring_view exe) {
    const auto file = companion_organization();
    const auto saved_favorites = [&] {
        std::ifstream input(file, std::ios::binary);
        return std::string(std::istreambuf_iterator<char>(input), {});
    };
    const auto original = saved_favorites();
    CHECK(!original.empty());
    Child app(exe, L"--en --simulate-catalog-slow");
    app.ready();

    const auto close_grid = [&](HWND grid) {
        const auto status = GetDlgItem(grid, 317), apps = GetDlgItem(grid, 313), search = GetDlgItem(grid, 312);
        CHECK(status && apps && search);
        overview_key(apps, VK_ESCAPE);
        CHECK(wait_for([&] { return !IsWindow(grid) && !IsWindow(status) && !IsWindow(apps) && !IsWindow(search); }));
    };
    const auto close_overview = [&](HWND host) {
        const auto dash = GetDlgItem(host, 241);
        CHECK(dash);
        overview_key(GetDlgItem(host, 232), VK_ESCAPE);
        CHECK(wait_for([&] { return app.overviews().empty() && !IsWindow(dash); }));
    };
    const auto two_favorites = [](HWND host) {
        const auto list = GetDlgItem(host, 241);
        CHECK(list && wait_for([&] { return SendMessageW(list, LVM_GETITEMCOUNT, 0, 0) == 2; }));
        return list;
    };

    auto host = open_overview(app);
    const auto grid = open_catalog(app, host);
    CHECK(wait_for([&] { return includes(catalog_status(grid), L"Loading applications"); }));
    close_grid(grid);
    CHECK(wait_for([&] { return includes(text(GetDlgItem(host, 240)), L"Unavailable"); }));
    CHECK(!IsWindowVisible(GetDlgItem(host, 241)));
    close_overview(host);

    for (int visit = 0; visit < 3; ++visit) {
        host = open_overview(app);
        const auto dash = two_favorites(host);
        auto current = open_catalog(app, host);
        const auto refresh = GetDlgItem(current, 311);
        CHECK(refresh);
        CHECK(wait_for([&] {
            return !includes(catalog_status(current), L"Loading applications") &&
                SendMessageW(GetDlgItem(current, 313), LVM_GETITEMCOUNT, 0, 0) > 2;
        }));
        CHECK(PostMessageW(current, WM_COMMAND, MAKEWPARAM(311, BN_CLICKED), reinterpret_cast<LPARAM>(refresh)));
        close_grid(current);
        CHECK(two_favorites(host) == dash);

        companion_focus(host);
        overview_key(dash, VK_RETURN);
        CHECK(includes(text(GetDlgItem(host, 244)), L"Experimental launch disabled") && IsWindowEnabled(host));
        current = open_catalog(app, host);
        CHECK(!IsWindowEnabled(GetDlgItem(current, 318)));
        close_grid(current);
        close_overview(host);
        CHECK(saved_favorites() == original);
    }
    app.exit();
    std::cout << "grid_closures=7 overview_closures=4 dash_only_timeout=1 refreshes=3 persisted_favorites_unchanged=1\n";
}

struct DashItem { std::wstring name; POINT point; };

std::vector<DashItem> companion_items(HWND list) {
    ComPtr<IUIAutomation> automation;
    ComPtr<IUIAutomationElement> view, row;
    ComPtr<IUIAutomationTreeWalker> walker;
    CHECK(SUCCEEDED(CoCreateInstance(CLSID_CUIAutomation, nullptr, CLSCTX_INPROC_SERVER,
        IID_PPV_ARGS(automation.GetAddressOf()))));
    CHECK(SUCCEEDED(automation->ElementFromHandle(list, view.GetAddressOf())));
    CHECK(SUCCEEDED(automation->get_ControlViewWalker(walker.GetAddressOf())));
    CHECK(SUCCEEDED(walker->GetFirstChildElement(view.Get(), row.GetAddressOf())));
    std::vector<DashItem> items;
    while (row) {
        CONTROLTYPEID type{};
        CHECK(SUCCEEDED(row->get_CurrentControlType(&type)));
        if (type == UIA_ListItemControlTypeId) {
            BSTR raw{};
            RECT bounds{};
            CHECK(SUCCEEDED(row->get_CurrentName(&raw)));
            const std::unique_ptr<wchar_t, decltype(&SysFreeString)> name(raw, SysFreeString);
            CHECK(name && *name && SUCCEEDED(row->get_CurrentBoundingRectangle(&bounds)) && bounds.right > bounds.left);
            items.push_back({name.get(), {(bounds.left + bounds.right) / 2, (bounds.top + bounds.bottom) / 2}});
        }
        ComPtr<IUIAutomationElement> next;
        CHECK(SUCCEEDED(walker->GetNextSiblingElement(row.Get(), next.GetAddressOf())));
        row = std::move(next);
    }
    return items;
}

void companion_keys(std::initializer_list<WORD> press) {
    std::vector<INPUT> events;
    for (const auto key : press) {
        INPUT event{};
        event.type = INPUT_KEYBOARD;
        event.ki.wVk = key;
        events.push_back(event);
    }
    for (auto key = std::rbegin(press); key != std::rend(press); ++key) {
        INPUT event{};
        event.type = INPUT_KEYBOARD;
        event.ki.wVk = *key;
        event.ki.dwFlags = KEYEVENTF_KEYUP;
        events.push_back(event);
    }
    CHECK(SendInput(static_cast<UINT>(events.size()), events.data(), sizeof(INPUT)) == events.size());
}

void check_dash_center(HWND host, HWND list) {
    RECT content{}, favorites{}, apps{};
    CHECK(GetClientRect(host, &content) && GetWindowRect(list, &favorites) && GetWindowRect(GetDlgItem(host, 237), &apps));
    POINT origin{};
    CHECK(ClientToScreen(host, &origin));
    CHECK(std::abs(favorites.left + apps.right - 2 * origin.x - content.right) <= 2);
    CHECK(favorites.right < apps.left && favorites.right - favorites.left < content.right / 2);
    CHECK(SendMessageW(list, LVM_GETEXTENDEDLISTVIEWSTYLE, 0, 0) & LVS_EX_HIDELABELS);
    CHECK(SendMessageW(list, LVM_GETEXTENDEDLISTVIEWSTYLE, 0, 0) & LVS_EX_INFOTIP);
}

void companion_drag(HWND host, HWND list, POINT from, POINT to, bool cancel, std::optional<POINT> release_at = {}) {
    POINT original{};
    CHECK(GetCursorPos(&original) && WindowFromPoint(from) == list && WindowFromPoint(to) == list);
    struct Restore { POINT point; ~Restore() { SetCursorPos(point.x, point.y); } } restore{original};
    INPUT mouse{};
    mouse.type = INPUT_MOUSE;
    mouse.mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
    CHECK(SetCursorPos(from.x, from.y) && SendInput(1, &mouse, sizeof(mouse)) == 1);
    struct Release { INPUT& event; ~Release() { if (event.mi.dwFlags != MOUSEEVENTF_LEFTUP) {
        event.mi.dwFlags = MOUSEEVENTF_LEFTUP; SendInput(1, &event, sizeof(event));
    } } } release{mouse};
    Sleep(80);
    CHECK(SetCursorPos(to.x, to.y));
    CHECK(wait_for([&] {
        GUITHREADINFO info{sizeof(info)};
        return GetGUIThreadInfo(GetWindowThreadProcessId(host, nullptr), &info) && info.hwndCapture == host &&
            IsWindowVisible(GetDlgItem(host, 245));
    }));
    if (cancel) companion_keys({VK_ESCAPE});
    if (release_at) {
        const auto target = WindowFromPoint(*release_at);
        CHECK(target != list && (target == host || IsChild(host, target)));
        CHECK(SetCursorPos(release_at->x, release_at->y));
    }
    Sleep(100);
    mouse.mi.dwFlags = MOUSEEVENTF_LEFTUP;
    CHECK(SendInput(1, &mouse, sizeof(mouse)) == 1);
}

void companion_dash_edition(std::wstring_view exe) {
    const auto path = companion_organization();
    const auto observed = [&](bool swapped) {
        std::ifstream input(path, std::ios::binary);
        std::string version, first, missing, second;
        return std::getline(input, version) && std::getline(input, first) && std::getline(input, missing) &&
            std::getline(input, second) && missing == "F\tA\tGWinNOME.Test.Missing" &&
            first.starts_with(swapped ? "F\tA\tMicrosoft.WindowsNotepad" : "F\tA\tMicrosoft.WindowsCalculator") &&
            second.starts_with(swapped ? "F\tA\tMicrosoft.WindowsCalculator" : "F\tA\tMicrosoft.WindowsNotepad");
    };
    std::wstring first_name, second_name;
    {
        Child app(exe, L"--en");
        app.ready();
        app.click(103);
        const auto host = open_overview(app), list = GetDlgItem(host, 241);
        CHECK(wait_for([&] { return SendMessageW(list, LVM_GETITEMCOUNT, 0, 0) == 2; }));
        companion_focus(host);
        check_dash_center(host, list);
        auto items = companion_items(list);
        CHECK(items.size() == 2 && items[0].point.x < items[1].point.x && items[0].point.y == items[1].point.y);
        first_name = items[0].name;
        second_name = items[1].name;
        accessible_button(GetDlgItem(host, 237), L"Applications");

        RECT deck{};
        CHECK(GetWindowRect(list, &deck));
        const POINT end{deck.right - 2, items[1].point.y};
        companion_drag(host, list, items[0].point, end, true);
        CHECK(IsWindow(host) && observed(false) && companion_items(list)[0].name == first_name);
        std::cout << "dash_drag_escape=1\n";
        companion_drag(host, list, items[0].point, end, false, POINT{end.x, deck.top - 3});
        CHECK(observed(false) && companion_items(list)[0].name == first_name);
        std::cout << "dash_drop_outside=1\n";
        companion_drag(host, list, items[0].point, end, false);
        CHECK(wait_for([&] { return observed(true); }));
        CHECK(companion_items(list)[0].name == second_name);
        std::cout << "dash_drag_commit=1\n";

        companion_click(list, companion_items(list)[1].point);
        companion_keys({VK_CONTROL, VK_LEFT});
        CHECK(wait_for([&] { return observed(false); }));
        std::cout << "dash_key_left=1\n";
        companion_keys({VK_CONTROL, VK_RIGHT});
        CHECK(wait_for([&] { return observed(true); }));
        CHECK(wait_for([&] { return includes(text(GetDlgItem(host, 244)), L"Experimental launch disabled"); }));

        app.click(105);
        CHECK(wait_for([&] { return text(GetDlgItem(host, 237)) == L"Aplicaciones"; }));
        accessible_button(GetDlgItem(host, 237), L"Aplicaciones");
        app.click(105);
        const auto grid = open_catalog(app, host);
        const auto combo = GetDlgItem(grid, 320);
        CHECK(SendMessageW(combo, CB_GETITEMDATA, 1, 0) == -2);
        CHECK(SendMessageW(combo, CB_SETCURSEL, 1, 0) == 1);
        CHECK(PostMessageW(grid, WM_COMMAND, MAKEWPARAM(320, CBN_SELCHANGE), reinterpret_cast<LPARAM>(combo)));
        const auto tiles = GetDlgItem(grid, 313);
        CHECK(wait_for([&] { return SendMessageW(tiles, LVM_GETITEMCOUNT, 0, 0) == 2; }));
        const auto grid_items = companion_items(tiles);
        CHECK(grid_items.size() == 2 && includes(grid_items[0].name, second_name) && includes(grid_items[1].name, first_name));
        app.exit();
    }
    Child restarted(exe, L"--en");
    restarted.ready();
    const auto host = open_overview(restarted), list = GetDlgItem(host, 241);
    CHECK(wait_for([&] { return SendMessageW(list, LVM_GETITEMCOUNT, 0, 0) == 2; }));
    CHECK(companion_items(list)[0].name == second_name);
    RECT window{};
    CHECK(GetWindowRect(host, &window));
    CHECK(SetWindowPos(host, nullptr, 0, 0, (window.right - window.left) * 3 / 4, window.bottom - window.top,
        SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE));
    check_dash_center(host, list);
    restarted.exit();
    std::cout << "drag_cancel=1 drag_saved=1 keyboard_saved=1 grid_synced=1 restart_order=1 native_labels_hidden=1\n";
}

HWND dash_menu_window(HWND host) {
    const auto tid = GetWindowThreadProcessId(host, nullptr);
    GUITHREADINFO info{sizeof(info)};
    if (!GetGUIThreadInfo(tid, &info) || !(info.flags & GUI_INMENUMODE) || info.hwndMenuOwner != host) return nullptr;
    HWND result{};
    EnumThreadWindows(tid, [](HWND window, LPARAM output) -> BOOL {
        wchar_t name[32]{};
        if (!IsWindowVisible(window) || !GetClassNameW(window, name, ARRAYSIZE(name)) ||
            std::wstring_view(name) != L"#32768") return TRUE;
        *reinterpret_cast<HWND*>(output) = window;
        return FALSE;
    }, reinterpret_cast<LPARAM>(&result));
    return result;
}

bool companion_dash_remove(std::wstring_view exe) {
    const auto file = companion_organization();
    constexpr std::string_view header = "gwin-organization-1\n";
    constexpr std::string_view calculator = "F\tA\tMicrosoft.WindowsCalculator_8wekyb3d8bbwe!App\n";
    constexpr std::string_view notepad = "F\tA\tMicrosoft.WindowsNotepad_8wekyb3d8bbwe!App\n";
    {
        std::ofstream stored(file, std::ios::binary | std::ios::trunc);
        stored << header << calculator << notepad;
        CHECK(stored.good());
    }
    const auto saved = [&] {
        std::ifstream input(file, std::ios::binary);
        return std::string(std::istreambuf_iterator<char>(input), {});
    };
    const auto item_count = [](HWND list) { return SendMessageW(list, LVM_GETITEMCOUNT, 0, 0); };
    ComPtr<IUIAutomation> automation;
    CHECK(SUCCEEDED(CoCreateInstance(CLSID_CUIAutomation, nullptr, CLSCTX_INPROC_SERVER,
        IID_PPV_ARGS(automation.GetAddressOf()))));
    const auto focus_list = [&](HWND host, HWND list) {
        if (GetForegroundWindow() != host) SetForegroundWindow(host);
        ComPtr<IUIAutomationElement> view;
        if (SUCCEEDED(automation->ElementFromHandle(list, view.GetAddressOf()))) view->SetFocus();
        return wait_for([&] { return GetForegroundWindow() == host; }, 800ms);
    };
    const auto open_menu = [&](HWND host, HWND list, const wchar_t* label, bool invoke, std::optional<POINT> icon = {}) {
        const auto position = icon ? MAKELPARAM(icon->x, icon->y) : static_cast<LPARAM>(-1);
        CHECK(PostMessageW(host, WM_CONTEXTMENU, reinterpret_cast<WPARAM>(list), position));
        HWND menu{};
        CHECK(wait_for([&] { menu = dash_menu_window(host); return menu != nullptr; }));
        RECT row{}, popup{};
        CHECK(GetWindowRect(list, &row) && GetWindowRect(menu, &popup));
        const auto allowance = MulDiv(32, GetDpiForWindow(host), 96);
        CHECK(popup.left >= row.left - allowance && popup.left <= row.right + allowance);
        CHECK(popup.top >= row.top - allowance && popup.top <= row.bottom + allowance);
        if (icon) CHECK(std::abs(popup.left - icon->x) <= allowance);
        ComPtr<IUIAutomationElement> root, item;
        CHECK(SUCCEEDED(automation->ElementFromHandle(menu, root.GetAddressOf())));
        VARIANT name{};
        name.vt = VT_BSTR;
        name.bstrVal = SysAllocString(label);
        ComPtr<IUIAutomationCondition> condition;
        const auto created = automation->CreatePropertyCondition(UIA_NamePropertyId, name, condition.GetAddressOf());
        VariantClear(&name);
        CHECK(SUCCEEDED(created));
        CHECK(SUCCEEDED(root->FindFirst(TreeScope_Subtree, condition.Get(), item.GetAddressOf())) && item);
        if (invoke) {
            ComPtr<IUIAutomationInvokePattern> action;
            CHECK(SUCCEEDED(item->GetCurrentPatternAs(UIA_InvokePatternId, IID_PPV_ARGS(action.GetAddressOf()))));
            CHECK(SUCCEEDED(action->Invoke()));
        } else {
            CHECK(PostMessageW(host, WM_CANCELMODE, 0, 0));
        }
        CHECK(wait_for([&] { return !dash_menu_window(host); }));
    };
    {
        Child app(exe, L"--en");
        app.ready();
        const auto host = open_overview(app), list = GetDlgItem(host, 241);
        CHECK(list && !GetDlgItem(host, 246) && wait_for([&] { return item_count(list) == 2; }));
        if (!focus_list(host, list)) {
            std::cout << "SKIP: Windows did not foreground the Dash fixture\n";
            app.exit();
            return false;
        }
        const auto hosts = app.overviews().size();
        check_dash_center(host, list);
        const auto icons = companion_items(list);
        CHECK(icons.size() == 2);
        const auto selected = [&] { return SendMessageW(list, LVM_GETNEXTITEM, static_cast<WPARAM>(-1), LVNI_SELECTED); };
        POINT second = icons[1].point;
        CHECK(ScreenToClient(list, &second));
        const auto position = MAKELPARAM(second.x, second.y);
        CHECK(PostMessageW(list, WM_LBUTTONDOWN, MK_LBUTTON, position));
        CHECK(PostMessageW(list, WM_LBUTTONUP, 0, position));
        CHECK(wait_for([&] { return selected() == 1; }));
        Sleep(GetDoubleClickTime() + 40);
        CHECK(!dash_menu_window(host) && item_count(list) == 2);
        CHECK(PostMessageW(list, WM_LBUTTONDBLCLK, MK_LBUTTON, position));
        CHECK(PostMessageW(list, WM_LBUTTONUP, 0, position));
        overview_key(list, VK_RETURN);
        CHECK(wait_for([&] { return includes(text(GetDlgItem(host, 244)), L"Experimental launch disabled"); }));
        CHECK(!dash_menu_window(host));
        RECT row{};
        CHECK(GetWindowRect(list, &row));
        const auto blank = MAKELPARAM(row.left - 2, row.top);
        DWORD_PTR ignored{};
        CHECK(SendMessageTimeoutW(host, WM_CONTEXTMENU, reinterpret_cast<WPARAM>(list), blank,
                                  SMTO_ABORTIFHUNG | SMTO_BLOCK, 750, &ignored));
        CHECK(selected() == 1 && !dash_menu_window(host));
        open_menu(host, list, L"Remove from favorites", false, icons[0].point);
        CHECK(selected() == 0);
        CHECK(item_count(list) == 2 && saved() == std::string(header) + std::string(calculator) + std::string(notepad));
        open_menu(host, list, L"Remove from favorites", true, icons[0].point);
        CHECK(wait_for([&] { return item_count(list) == 1; }));
        CHECK(wait_for([&] { return saved() == std::string(header) + std::string(notepad); }));
        CHECK(hosts == app.overviews().size() && !GetDlgItem(host, 246));
        check_dash_center(host, list);
        const auto grid = open_catalog(app, host);
        launch_filter(grid, L"calculator");
        CHECK(wait_for([&] { return item_count(GetDlgItem(grid, 313)) == 1; }));
        overview_key(GetDlgItem(grid, 312), VK_RETURN);
        CHECK(wait_for([&] { return text(GetDlgItem(grid, 314)) == L"Add favorite"; }));
        std::cout << "dash_hosts_preserved=" << hosts << " left_selection=1 right_hit=1 blank_ignored=1 "
                     "cancellation_preserved=1 grid_synced=1\n";
        app.exit();
    }
    Child app(exe, L"--en");
    app.ready();
    app.click(105);
    const auto host = open_overview(app), list = GetDlgItem(host, 241);
    CHECK(wait_for([&] { return item_count(list) == 1; }));
    if (!focus_list(host, list)) {
        std::cout << "SKIP: Windows did not foreground the Spanish Dash fixture\n";
        app.exit();
        return false;
    }
    open_menu(host, list, L"Quitar de favoritos", true);
    CHECK(wait_for([&] {
        return item_count(list) == 0 && !IsWindowVisible(list) &&
            includes(text(GetDlgItem(host, 240)), L"Sin aplicaciones") && IsWindowVisible(GetDlgItem(host, 237));
    }));
    CHECK(wait_for([&] { return saved() == header; }));
    app.exit();
    std::cout << "dash_native_menu=1 anchor=1 bilingual=1 restart=1 empty=1 legacy_button=0\n";
    return true;
}

void companion_dash_launch(std::wstring_view exe, bool stale) {
    const auto path = companion_organization();
    {
        std::ofstream store(path, std::ios::binary | std::ios::app);
        store << "F\tA\tMicrosoft.Windows.Explorer\nF\tA\tMicrosoft.WindowsAlarms_8wekyb3d8bbwe!App\n";
        CHECK(store.good());
    }
    Child app(exe, stale ? L"--en --package-check-stale" : L"--en --package-check");
    app.ready();
    app.click(103);
    const auto host = open_overview(app), list = GetDlgItem(host, 241), feedback = GetDlgItem(host, 244);
    CHECK(wait_for([&] { return SendMessageW(list, LVM_GETITEMCOUNT, 0, 0) == 4; }));
    companion_focus(host);
    check_dash_center(host, list);
    const auto items = companion_items(list);
    CHECK(items.size() == 4);
    companion_click(list, items[0].point);
    CHECK(wait_for([&] { return includes(text(feedback), L"Authorized"); }));
    overview_key(list, VK_RETURN);
    CHECK(PostMessageW(list, WM_KEYUP, VK_RETURN, 0));
    CHECK(app.contains(L"gesture=0 report=0 requests=0"));
    companion_keys({VK_RETURN});
    if (stale) {
        CHECK(app.contains(L"gesture=1 report=1 requests=0 returns=0"));
        CHECK(wait_for([&] { return includes(text(feedback), L"Open denied"); }));
    } else {
        CHECK(app.contains(L"gesture=1 report=1 requests=1 returns=0"));
        CHECK(wait_for([&] { return includes(text(feedback), L"Error"); }));
        Sleep(GetDoubleClickTime() + 10);
        companion_click(list, items[1].point, 2);
        CHECK(app.contains(L"gesture=2 report=2 requests=1 returns=0"));
        CHECK(IsWindowEnabled(host));
        companion_click(list, items[2].point);
        CHECK(wait_for([&] { return includes(text(feedback), L"no approved launch target"); }));
        companion_keys({VK_RETURN});
        companion_click(list, items[3].point);
        CHECK(wait_for([&] { return includes(text(feedback), L"Press F9"); }));
        companion_keys({VK_RETURN});
        CHECK(app.contains(L"gesture=2 report=2 requests=1"));
        companion_keys({VK_F9});
        CHECK(wait_for([&] { return includes(text(feedback), L"Authorized"); }));
        const auto grid = open_catalog(app, host);
        overview_key(GetDlgItem(grid, 313), VK_ESCAPE);
        CHECK(wait_for([&] { return !IsWindow(grid) && SendMessageW(list, LVM_GETITEMCOUNT, 0, 0) == 4; }));
        companion_focus(host);
        companion_click(list, companion_items(list)[3].point);
        CHECK(wait_for([&] { return includes(text(feedback), L"Press F9"); }));
        RECT bounds{};
        CHECK(GetWindowRect(host, &bounds));
        CHECK(SetWindowPos(host, nullptr, 0, 0, MulDiv(500, GetDpiForWindow(host), 96), bounds.bottom - bounds.top,
            SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE));
        CHECK(wait_for([&] { return IsWindowVisible(GetDlgItem(host, 243)); }));
        click_own(host, 243);
        CHECK(wait_for([&] { return SendMessageW(list, LVM_GETITEMCOUNT, 0, 0) == 1; }));
        CHECK(companion_items(list)[0].name == items[3].name);
        click_own(host, 242);
        CHECK(wait_for([&] { return SendMessageW(list, LVM_GETITEMCOUNT, 0, 0) == 3; }));
        companion_click(list, companion_items(list)[0].point);
        CHECK(wait_for([&] { return includes(text(feedback), L"Authorized"); }));
        INPUT chord[4]{};
        for (int i = 0; i < 4; ++i) {
            chord[i].type = INPUT_KEYBOARD;
            chord[i].ki.wVk = i < 2 ? VK_RETURN : VK_ESCAPE;
            if (i % 2) chord[i].ki.dwFlags = KEYEVENTF_KEYUP;
        }
        CHECK(SendInput(4, chord, sizeof(INPUT)) == 4);
        CHECK(wait_for([&] { return app.overviews().empty(); }));
        CHECK(app.contains(L"gesture=3 report=3 requests=0 returns=0"));
    }
    if (stale) CHECK(IsWindowEnabled(host));
    app.exit();
    std::cout << "dash_direct=1 stale=" << stale << " native_open_calls=0\n";
}
