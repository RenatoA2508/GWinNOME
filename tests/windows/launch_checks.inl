std::wstring launch_status(HWND grid) {
    return text(GetDlgItem(grid, 319));
}

void launch_filter(HWND grid, const wchar_t* query) {
    CHECK(SendMessageW(GetDlgItem(grid, 312), WM_SETTEXT, 0, reinterpret_cast<LPARAM>(query)));
}

HWND select_launch_fixture(HWND grid) {
    const auto list = GetDlgItem(grid, 313);
    const auto button = GetDlgItem(grid, 318);
    launch_filter(grid, L"gwinnome launch fixture");
    CHECK(wait_for([&] { return SendMessageW(list, LVM_GETITEMCOUNT, 0, 0) == 1; }));
    overview_key(list, VK_RETURN);
    CHECK(wait_for([&] { return IsWindowEnabled(button); }));
    return button;
}

void launch_mouse(HWND button) {
    RECT bounds{};
    CHECK(GetWindowRect(button, &bounds));
    const POINT point{(bounds.left + bounds.right) / 2, (bounds.top + bounds.bottom) / 2};
    INPUT input[2]{};
    POINT previous{};
    CHECK(GetCursorPos(&previous) && SetCursorPos(point.x, point.y));
    input[0].type = input[1].type = INPUT_MOUSE;
    input[0].mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
    input[1].mi.dwFlags = MOUSEEVENTF_LEFTUP;
    const auto sent = SendInput(2, input, sizeof(INPUT));
    Sleep(65);
    SetCursorPos(previous.x, previous.y);
    CHECK(sent == 2);
}

void launch_press(HWND button, WPARAM key = 0) {
    const auto grid = GetParent(button);
    if (GetForegroundWindow() != grid) {
        launch_mouse(GetDlgItem(grid, 312));
        CHECK(wait_for([&] { return GetForegroundWindow() == grid; }));
    }
    CHECK(wait_for([&] { return IsWindowEnabled(button); }));
    if (!key) {
        Sleep(GetDoubleClickTime() + 15);
        launch_mouse(button);
        return;
    }
    INPUT input[2]{};
    // Reach Open through the actual tab order from the selected list.
    overview_key(GetDlgItem(GetParent(button), 313), VK_RETURN);
    overview_key(GetDlgItem(grid, 313), VK_TAB);
    overview_key(GetDlgItem(grid, 314), VK_TAB);
    CHECK(wait_for([&] {
        GUITHREADINFO info{sizeof(info)};
        return GetGUIThreadInfo(GetWindowThreadProcessId(grid, nullptr), &info) && info.hwndFocus == button;
    }));
    input[0].type = input[1].type = INPUT_KEYBOARD;
    input[0].ki.wVk = input[1].ki.wVk = static_cast<WORD>(key);
    input[1].ki.dwFlags = KEYEVENTF_KEYUP;
    CHECK(SendInput(2, input, sizeof(INPUT)) == 2);
}

void launch_no_replay(HWND grid) {
    const auto button = GetDlgItem(grid, 318);
    click_own(grid, 318);
    CHECK(PostMessageW(button, BM_CLICK, 0, 0));
    overview_key(button, VK_RETURN);
    CHECK(PostMessageW(button, WM_KEYUP, VK_RETURN, 0));
}

void launch_gesture(std::wstring_view exe) {
    Child app(exe, L"--launch-check-error --en --simulate-workspace-unavailable");
    app.ready();
    app.click(103);
    auto grid = open_catalog(app, open_overview(app));
    const auto button = GetDlgItem(grid, 318);
    CHECK(IsWindowVisible(button) && !IsWindowEnabled(button) && text(button) == L"Open");
    CHECK(includes(launch_status(grid), L"visible fixture"));
    overview_key(GetDlgItem(grid, 313), VK_RETURN);
    CHECK(!IsWindowEnabled(button));
    select_launch_fixture(grid);
    accessible_button(button, L"Open");
    launch_no_replay(grid);
    CHECK(app.contains(L"gesture=0 report=0 requests=0"));
    launch_filter(grid, L"missing launch fixture");
    CHECK(wait_for([&] { return !IsWindowEnabled(button); }));
    launch_no_replay(grid);
    select_launch_fixture(grid);
    launch_press(button);
    CHECK(wait_for([&] { return includes(launch_status(grid), L"Error"); }));
    CHECK(app.contains(L"gesture=1 report=1 requests=1 returns=0"));
    launch_no_replay(grid);
    CHECK(app.contains(L"gesture=1 report=1 requests=1 returns=0"));
    launch_press(button, VK_SPACE);
    CHECK(app.contains(L"gesture=2 report=2 requests=1 returns=0"));
    launch_press(button, VK_RETURN);
    CHECK(app.contains(L"gesture=3 report=3 requests=1 returns=0"));
    CHECK(!FindWindowW(windows::launch_fixture_class, nullptr));
    app.exit();
    Child safe(exe, L"--launch-check-error --safe-mode --es");
    safe.ready(true);
    CHECK(!IsWindowEnabled(GetDlgItem(open_overview(safe), 237)));
    safe.exit();
}

void launch_revocation(std::wstring_view exe) {
    Child app(exe, L"--launch-check-hold --en --simulate-workspace-unavailable");
    app.ready();
    app.click(103);
    auto host = open_overview(app);
    const auto grid = open_catalog(app, host);
    const auto button = select_launch_fixture(grid);
    launch_press(button);
    CHECK(includes(launch_status(grid), L"Validating"));
    launch_filter(grid, L"not the fixture");
    CHECK(wait_for([&] { return includes(launch_status(grid), L"withdrawn"); }));
    CHECK(app.contains(L"gesture=1 report=1 requests=0"));
    CHECK(!IsWindowEnabled(button));
    select_launch_fixture(grid);
    launch_press(button);
    click_own(grid, 311);
    CHECK(app.contains(L"gesture=2 report=2 requests=0"));
    CHECK(wait_for([&] { return IsWindowEnabled(button); }));
    launch_press(button);
    CHECK(PostMessageW(app.window(), WM_WTSSESSION_CHANGE, WTS_SESSION_LOCK, 0));
    CHECK(wait_for([&] { return !IsWindow(grid) && !app.overview(); }));
    CHECK(app.contains(L"gesture=3 report=3 requests=0"));
    CHECK(!FindWindowW(windows::launch_fixture_class, nullptr));
    app.exit();
}

void launch_target(std::wstring_view exe) {
    Child app(exe, L"--launch-check-error --en --simulate-workspace-unavailable");
    app.ready();
    app.click(103);
    const auto grid = open_catalog(app, open_overview(app));
    const auto button = select_launch_fixture(grid);
    const auto path = std::filesystem::path(exe).parent_path() / L"controlled-launch" / L"gwin-launch-fixture.exe";
    struct Truncate {
        const std::filesystem::path& path;
        LARGE_INTEGER length{};
        bool needed{};
        ~Truncate() { if (needed) restore(); }
        bool restore() {
            const auto raw = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr);
            if (raw == INVALID_HANDLE_VALUE) return false;
            const Handle file(raw);
            if (!SetFilePointerEx(file.get(), length, nullptr, FILE_BEGIN) || !SetEndOfFile(file.get())) return false;
            needed = false;
            return true;
        }
    } bytes{path};
    {
        const auto raw = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr);
        CHECK(raw != INVALID_HANDLE_VALUE);
        const Handle file(raw);
        CHECK(GetFileSizeEx(file.get(), &bytes.length) && SetFilePointerEx(file.get(), {}, nullptr, FILE_END));
        bytes.needed = true;
        DWORD written{};
        CHECK(WriteFile(file.get(), "!", 1, &written, nullptr) && written == 1);
    }
    launch_press(button);
    CHECK(wait_for([&] { return includes(launch_status(grid), L"Target denied"); }));
    CHECK(app.contains(L"gesture=1 report=1 requests=0"));
    CHECK(bytes.restore());

    auto saved = path;
    saved += L".directed-test-original";
    struct Restore {
        std::filesystem::path from, to;
        bool replacement{};
        ~Restore() { if (!from.empty()) restore(); }
        bool restore() {
            if (replacement && !DeleteFileW(to.c_str())) return false;
            replacement = false;
            if (!MoveFileExW(from.c_str(), to.c_str(), MOVEFILE_WRITE_THROUGH)) return false;
            from.clear();
            return true;
        }
    } restore;
    CHECK(MoveFileExW(path.c_str(), saved.c_str(), MOVEFILE_WRITE_THROUGH));
    restore.from = saved;
    restore.to = path;
    launch_press(button);
    CHECK(wait_for([&] { return includes(launch_status(grid), L"Target denied"); }));
    CHECK(app.contains(L"gesture=2 report=2 requests=0"));
    CHECK(CopyFileW(saved.c_str(), path.c_str(), TRUE));
    restore.replacement = true;
    launch_press(button);
    CHECK(app.contains(L"gesture=3 report=3 requests=0"));
    CHECK(includes(launch_status(grid), L"Target denied"));
    CHECK(restore.restore());
    CHECK(!FindWindowW(windows::launch_fixture_class, nullptr));
    app.exit();
}

void launch_slow(std::wstring_view exe) {
    Child app(exe, L"--launch-check-slow --en --simulate-workspace-unavailable");
    app.ready();
    app.click(103);
    const auto host = open_overview(app);
    auto grid = open_catalog(app, host);
    const auto button = select_launch_fixture(grid);
    Sleep(250);
    const auto baseline = sample(app);
    launch_press(button);
    if (!wait_for([&] { return includes(launch_status(grid), L"dispatched"); })) {
        std::wcerr << launch_status(grid) << L'\n' << app.body().substr(0, 500);
        throw std::runtime_error("substituted request dispatched");
    }
    const auto active = sample(app);
    std::cout << "validation_worker_delta_threads=" << active.threads - baseline.threads
              << " delta_handles=" << active.handles - baseline.handles
              << " delta_private_bytes=" << static_cast<long long>(active.bytes) - static_cast<long long>(baseline.bytes) << '\n';
    const auto begin = Clock::now();
    launch_filter(grid, L"no matches");
    CHECK(wait_for([&] { return includes(catalog_status(grid), L"No results"); }, 700ms));
    std::cout << "query_during_slow_ms=" << ms(begin) << '\n';
    CHECK(wait_for([&] { return includes(launch_status(grid), L"Result unknown"); }, 3300ms));
    const auto retreat = Clock::now();
    overview_key(GetDlgItem(grid, 312), VK_ESCAPE);
    CHECK(wait_for([&] { return !IsWindow(grid) && IsWindowEnabled(host); }, 700ms));
    std::cout << "escape_during_launch_ms=" << ms(retreat) << '\n';
    CHECK(app.contains(L"gesture=1 report=1 requests=1 returns=0"));
    app.exit();
    CHECK(ms(retreat) < 3000);
    CHECK(!FindWindowW(windows::launch_fixture_class, nullptr));

    Child recovery(exe, L"--launch-check-slow --en --simulate-workspace-unavailable");
    recovery.ready();
    grid = open_catalog(recovery, open_overview(recovery));
    launch_press(select_launch_fixture(grid));
    CHECK(wait_for([&] { return includes(launch_status(grid), L"dispatched"); }));
    const auto independent = Clock::now();
    recovery.independent_terminate();
    CHECK(!IsWindow(grid) && !FindWindowW(windows::launch_fixture_class, nullptr));
    std::cout << "independent_exit_during_launch_ms=" << ms(independent) << '\n';
}

void launch_pilot(std::wstring_view exe, bool physical) {
    CHECK(!FindWindowW(windows::launch_fixture_class, nullptr));
    const auto explorer = GetShellWindow();
    auto survivor = fixture();
    Child app(exe, physical ? L"--es --experimental-controlled-launch" : L"--en --launch-check-pilot");
    app.ready(physical);
    app.click(103);
    std::cout << "inspector_pid=" << app.pid() << std::endl;
    if (physical) {
        std::cout << "Abre Actividades y Aplicaciones, busca GWinNOME Launch Fixture y pulsa Abrir una vez." << std::endl;
    } else {
        const auto grid = open_catalog(app, open_overview(app));
        launch_press(select_launch_fixture(grid));
    }
    HWND window{};
    CHECK(wait_for([&] {
        window = FindWindowW(windows::launch_fixture_class, windows::launch_fixture_title);
        return window && IsWindowVisible(window) && GetPropW(window, windows::launch_fixture_ready) &&
            includes(app.body(), L"gesture=1 report=1 requests=1 returns=1") && counter(app.body(), L"observation=") > 0;
    }, physical ? 120s : 6s));
    DWORD pid{};
    CHECK(GetWindowThreadProcessId(window, &pid) && pid == counter(app.body(), L"returns=1 pid="));
    const Handle process(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION | SYNCHRONIZE, FALSE, pid));
    wchar_t image[MAX_PATH]{};
    DWORD count = ARRAYSIZE(image);
    CHECK(process && QueryFullProcessImageNameW(process.get(), 0, image, &count));
    CHECK(std::wstring_view(image, count).ends_with(L"\\controlled-launch\\gwin-launch-fixture.exe"));
    HANDLE raw_token{};
    CHECK(OpenProcessToken(process.get(), TOKEN_QUERY, &raw_token));
    const Handle token(raw_token);
    TOKEN_ELEVATION elevation{};
    DWORD obtained{};
    CHECK(GetTokenInformation(token.get(), TokenElevation, &elevation, sizeof(elevation), &obtained) &&
          !elevation.TokenIsElevated);
    const auto counters = app.body();
    for (const auto* field : {L"validation=", L"issue=", L"consume=", L"dispatch=", L"api=", L"observation="})
        std::wcout << field << counter(counters, field) << L" us\n";
    std::cout << "requests=1 returns=1 independent_fixture_window=1 fixture_elevated=0\n";
    CHECK(explorer && GetShellWindow() == explorer && IsWindow(survivor.get()));
    if (physical) std::cout << "Fixture PID " << pid << ". Cierralo con X o Escape." << std::endl;
    else CHECK(PostMessageW(window, WM_CLOSE, 0, 0));
    CHECK(wait_for([&] { return WaitForSingleObject(process.get(), 0) == WAIT_OBJECT_0 && !IsWindow(window); },
                   physical ? 60s : 3500ms));
    app.exit();
    std::cout << "fixture_and_inspector_conventional_exit=1 explorer_and_control_preserved=1\n";
}
