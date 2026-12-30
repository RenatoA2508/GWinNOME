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
    CHECK(WindowFromPoint(point) == button);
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

HWND select_win32(HWND grid, const wchar_t* query, bool eligible) {
    const auto list = GetDlgItem(grid, 313);
    const auto button = GetDlgItem(grid, 318);
    launch_filter(grid, query);
    CHECK(wait_for([&] { return SendMessageW(list, LVM_GETITEMCOUNT, 0, 0) > 0; }));
    overview_key(GetDlgItem(grid, 312), VK_RETURN);
    CHECK(wait_for([&] { return SendMessageW(list, LVM_GETSELECTEDCOUNT, 0, 0) == 1; }));
    if (!wait_for([&] { return static_cast<bool>(IsWindowEnabled(button)) == eligible; })) {
        std::wcerr << L"query=" << query << L" status=" << launch_status(grid) << L'\n';
        throw std::runtime_error("Win32 eligibility");
    }
    return button;
}

void win32_card_gestures(HWND grid, const Child& app) {
    CHECK(GetForegroundWindow() == grid);
    const auto list = GetDlgItem(grid, 313);
    overview_key(GetDlgItem(grid, 312), VK_RETURN);
    CHECK(wait_for([&] {
        GUITHREADINFO info{sizeof(info)};
        return GetGUIThreadInfo(GetWindowThreadProcessId(grid, nullptr), &info) && info.hwndFocus == list;
    }));
    INPUT key[3]{};
    for (auto& input : key) { input.type = INPUT_KEYBOARD; input.ki.wVk = VK_RETURN; }
    key[2].ki.dwFlags = KEYEVENTF_KEYUP;
    CHECK(SendInput(3, key, sizeof(INPUT)) == 3);
    CHECK(app.contains(L"gesture=2 report=2 requests=1 returns=0"));
    CHECK(wait_for([&] { return IsWindowEnabled(GetDlgItem(grid, 318)); }));

    ComPtr<IUIAutomation> automation;
    CHECK(SUCCEEDED(CoCreateInstance(CLSID_CUIAutomation, nullptr, CLSCTX_INPROC_SERVER,
                                     IID_PPV_ARGS(automation.GetAddressOf()))));
    ComPtr<IUIAutomationElement> view, row;
    ComPtr<IUIAutomationTreeWalker> walker;
    CHECK(SUCCEEDED(automation->ElementFromHandle(list, view.GetAddressOf())));
    CHECK(SUCCEEDED(automation->get_ControlViewWalker(walker.GetAddressOf())));
    CHECK(SUCCEEDED(walker->GetFirstChildElement(view.Get(), row.GetAddressOf())) && row);
    RECT bounds{};
    CHECK(SUCCEEDED(row->get_CurrentBoundingRectangle(&bounds)) && bounds.right > bounds.left);
    POINT previous{};
    const POINT point{(bounds.left + bounds.right) / 2, (bounds.top + bounds.bottom) / 2};
    CHECK(WindowFromPoint(point) == list && GetCursorPos(&previous) && SetCursorPos(point.x, point.y));
    INPUT mouse[4]{};
    for (unsigned i = 0; i < ARRAYSIZE(mouse); ++i) {
        mouse[i].type = INPUT_MOUSE;
        mouse[i].mi.dwFlags = i % 2 ? MOUSEEVENTF_LEFTUP : MOUSEEVENTF_LEFTDOWN;
    }
    const auto sent = SendInput(ARRAYSIZE(mouse), mouse, sizeof(INPUT));
    Sleep(75);
    SetCursorPos(previous.x, previous.y);
    CHECK(sent == ARRAYSIZE(mouse));
    CHECK(app.contains(L"gesture=3 report=3 requests=1 returns=0"));
}

void win32_check(std::wstring_view exe, std::wstring_view test) {
    const bool stale = test == L"win32-stale", slow = test == L"win32-slow", pilot = test == L"win32-pilot";
    Child app(exe, pilot ? L"--en --win32-check-pilot" : stale ? L"--en --win32-check-stale" :
        slow ? L"--en --win32-check-slow" : L"--en --win32-check");
    app.ready();
    app.click(103);
    const auto host = open_overview(app);
    const auto grid = open_catalog(app, host);
    if (!wait_for([&] { return includes(app.body(), L"edge_eligible=1"); })) {
        std::wcerr << app.body().substr(0, 1600);
        throw std::runtime_error("Edge descriptor not qualified");
    }
    const auto button = select_win32(grid, L"microsoft edge", true);
    if (!pilot && !stale && !slow) {
        for (auto query : {L"edge", L"me"}) select_win32(grid, query, true);
        for (auto query : {L"visual studio code", L"vsc", L"vscode", L"calculadora"})
            select_win32(grid, query, false);
        launch_no_replay(grid);
        CHECK(app.contains(L"gesture=0 report=0 requests=0"));
        select_win32(grid, L"microsoft edge", true);
        const auto idle_before = sample(app);
        Sleep(750);
        const auto idle_after = sample(app);
        std::cout << "idle_sample_ms=750 cpu_100ns=" << idle_after.cpu - idle_before.cpu
                  << " handles=" << idle_after.handles << " threads=" << idle_after.threads
                  << " private_bytes=" << idle_after.bytes << '\n';
    }
    const auto baseline = sample(app);
    launch_press(button);
    if (slow) {
        CHECK(wait_for([&] { return includes(launch_status(grid), L"dispatched"); }));
        const auto active = sample(app);
        const auto start = Clock::now();
        launch_filter(grid, L"no ground truth");
        CHECK(wait_for([&] { return includes(catalog_status(grid), L"No results"); }, 750ms));
        std::cout << "query_during_slow_ms=" << ms(start) << " worker_threads=" << active.threads - baseline.threads
                  << " additional_handles=" << active.handles - baseline.handles << '\n';
        CHECK(wait_for([&] { return includes(launch_status(grid), L"Result unknown"); }, 3350ms));
        const auto escape = Clock::now();
        overview_key(GetDlgItem(grid, 312), VK_ESCAPE);
        CHECK(wait_for([&] { return !IsWindow(grid) && IsWindowEnabled(host); }, 750ms));
        std::cout << "escape_ms=" << ms(escape) << '\n';
    } else if (stale) {
        CHECK(wait_for([&] { return includes(launch_status(grid), L"Open denied"); }));
        CHECK(app.contains(L"gesture=1 report=1 requests=0 returns=0"));
        CHECK(!IsWindowEnabled(button));
    } else if (pilot) {
        CHECK(app.contains(L"gesture=1 report=1 requests=1 returns=1"));
        CHECK(wait_for([&] { return includes(launch_status(grid), L"unconfirmed") ||
                                   includes(launch_status(grid), L"window observed"); }));
        std::wcout << L"effect_status=" << launch_status(grid) << L'\n';
        std::cout << "requests=1 returns=1\n";
    } else {
        CHECK(wait_for([&] { return includes(launch_status(grid), L"Error"); }));
        CHECK(app.contains(L"gesture=1 report=1 requests=1 returns=0"));
        launch_no_replay(grid);
        CHECK(app.contains(L"gesture=1 report=1 requests=1 returns=0"));
        win32_card_gestures(grid, app);
    }
    const auto d = app.body();
    for (const auto* field : {L"discovery=", L"validation=", L"issue=", L"consume=", L"dispatch=",
                              L"api=", L"observation=", L" code_eligible=", L" new_process="})
        std::wcout << field << counter(d, field) << L'\n';
    app.exit();
}

void launch_walkthrough(std::wstring_view exe, bool packages) {
    Child app(exe, packages ? L"--es --experimental-application-launch" : L"--es --experimental-win32-launch");
    app.ready(true);
    app.click(103);
    std::cout << "inspector_pid=" << app.pid() << std::endl;
    std::cout << (packages ?
        "Abre Actividades y Aplicaciones. Prueba los destinos acreditados y F9 en una tarjeta compatible." :
        "Abre Actividades y Aplicaciones. Prueba Edge, comprueba VS Code y cierra GWinNOME.") << std::endl;
    long long last{};
    CHECK(wait_for([&] {
        const auto body = app.body();
        if (includes(body, L"gesture=") && includes(body, L"edge_eligible=")) {
            const auto request = counter(body, L" report=");
            const auto dispatched = counter(body, L" requests=");
            const auto returned = counter(body, L" returns=");
            const auto error = counter(body, L" error=");
            const auto outcome = static_cast<launch::Stage>(counter(body, L" outcome="));
            const bool complete = outcome == launch::Stage::unknown || outcome == launch::Stage::observed ||
                outcome == launch::Stage::error;
            if (request > last && complete && (returned || error || dispatched)) {
                last = request;
                const auto start = body.find(L"gesture=");
                const auto end = body.find(L'\n', body.find(L"edge_eligible=", start));
                std::wcout << body.substr(start, end - start) << std::endl;
            }
        }
        return WaitForSingleObject(app.process(), 0) == WAIT_OBJECT_0;
    }, 300s));
    DWORD code{};
    CHECK(GetExitCodeProcess(app.process(), &code) && code == 0);
    std::cout << "recorded_requests=" << last << " conventional_exit=1\n";
    CHECK(last > 0);
}

void package_check(std::wstring_view exe, std::wstring_view test) {
    const bool stale = test == L"package-stale", slow = test == L"package-slow";
    const bool pilot = test.starts_with(L"package-pilot-");
    Child app(exe, pilot ? L"--en --package-check-pilot" : stale ? L"--en --package-check-stale" :
        slow ? L"--en --package-check-slow" : L"--en --package-check");
    app.ready();
    app.click(103);
    const auto host = open_overview(app);
    const auto grid = open_catalog(app, host);
    CHECK(wait_for([&] {
        const auto report = app.body();
        return includes(report, L"edge_eligible=1") && (includes(report, L"notepad_eligible=1") ||
            includes(report, L"calculator_eligible=1") || includes(report, L"paint_eligible=1"));
    }));
    const auto discovery = app.body();
    struct Candidate { const wchar_t* name; const wchar_t* query; const wchar_t* eligibility; };
    constexpr Candidate candidates[]{
        {L"notepad", L"notepad", L"notepad_eligible="},
        {L"calculator", L"calc", L"calculator_eligible="},
        {L"paint", L"paint", L"paint_eligible="},
    };
    const Candidate* chosen{};
    for (const auto& candidate : candidates) {
        const auto eligible = counter(discovery, candidate.eligibility);
        std::wcout << candidate.eligibility << eligible << L'\n';
        if (eligible && !chosen && (!pilot || test.substr(14) == candidate.name)) chosen = &candidate;
    }
    CHECK(chosen);
    if (!pilot && !stale && !slow) {
        select_win32(grid, L"microsoft edge", true);
        select_win32(grid, L"vscode", false);
        launch_no_replay(grid);
        CHECK(app.contains(L"gesture=0 report=0 requests=0"));
    }
    const auto button = select_win32(grid, chosen->query, true);
    const auto baseline = sample(app);
    launch_press(button);
    const auto before = Clock::now();
    if (pilot) {
        CHECK(app.contains(L"gesture=1 report=1 requests=1 returns=1"));
        CHECK(wait_for([&] { return includes(launch_status(grid), L"unconfirmed") ||
                                   includes(launch_status(grid), L"window observed"); }));
        CHECK(app.contains(L"activation_returned=1 hresult=0"));
        std::wcout << L"candidate=" << chosen->name << L" effect=" << launch_status(grid) << L'\n';
    } else if (stale) {
        CHECK(wait_for([&] { return includes(launch_status(grid), L"Open denied"); }));
        CHECK(app.contains(L"gesture=1 report=1 requests=0 returns=0"));
        CHECK(!IsWindowEnabled(button));
        click_own(grid, 311);
        CHECK(wait_for([&] { return IsWindowEnabled(button); }));
    } else if (slow) {
        CHECK(wait_for([&] { return includes(launch_status(grid), L"dispatched"); }));
        const auto active = sample(app);
        const auto query = Clock::now();
        launch_filter(grid, L"gwinnome no matching package");
        CHECK(wait_for([&] { return includes(catalog_status(grid), L"No results"); }, 750ms));
        std::cout << "query_during_slow_ms=" << ms(query) << " worker_threads=" << active.threads - baseline.threads
                  << " additional_handles=" << active.handles - baseline.handles << '\n';
        CHECK(wait_for([&] { return includes(launch_status(grid), L"Result unknown"); }, 3350ms));
        const auto escape = Clock::now();
        overview_key(GetDlgItem(grid, 312), VK_ESCAPE);
        CHECK(wait_for([&] { return !IsWindow(grid) && IsWindowEnabled(host); }, 750ms));
        std::cout << "escape_ms=" << ms(escape) << " probe_since_input_ms=" << ms(before) << '\n';
    } else {
        CHECK(wait_for([&] { return includes(launch_status(grid), L"Error"); }));
        CHECK(app.contains(L"gesture=1 report=1 requests=1 returns=0"));
        CHECK(app.contains(L"activation_returned=1 hresult=-2147024891"));
        launch_no_replay(grid);
        CHECK(app.contains(L"gesture=1 report=1 requests=1 returns=0"));
        win32_card_gestures(grid, app);
    }
    const auto d = app.body();
    for (const auto* field : {L"discovery=", L"validation=", L"issue=", L"consume=", L"dispatch=", L"api=",
                             L"observation=", L" requests=", L" returns=", L" pid=", L" hresult=", L" new_process=",
                             L" reused_process="})
        std::wcout << field << counter(d, field) << L'\n';
    app.exit();
}

void review_selection(HWND grid) {
    if (GetForegroundWindow() != grid) {
        launch_mouse(GetDlgItem(grid, 312));
        CHECK(wait_for([&] { return GetForegroundWindow() == grid; }));
    }
    overview_key(GetDlgItem(grid, 312), VK_RETURN);
    CHECK(wait_for([&] {
        GUITHREADINFO info{sizeof(info)};
        return GetGUIThreadInfo(GetWindowThreadProcessId(grid, nullptr), &info) && info.hwndFocus == GetDlgItem(grid, 313);
    }));
    INPUT key[2]{};
    key[0].type = key[1].type = INPUT_KEYBOARD;
    key[0].ki.wVk = key[1].ki.wVk = VK_F9;
    key[1].ki.dwFlags = KEYEVENTF_KEYUP;
    CHECK(GetForegroundWindow() == grid);
    CHECK(SendInput(2, key, sizeof(INPUT)) == 2);
}

void registry_check(std::wstring_view exe, bool pilot) {
    Child app(exe, pilot ? L"--en --registry-check-pilot" : L"--en --registry-check");
    app.ready();
    app.click(103);
    const auto grid = open_catalog(app, open_overview(app));
    CHECK(app.contains(L"edge_eligible=1"));
    if (!pilot) {
        CHECK(app.contains(L"notepad_eligible=0"));
        CHECK(app.contains(L" managed=1 packaged=0"));
        CHECK(app.contains(L"notepad_eligible=1"));
        CHECK(app.contains(L" managed=1 packaged=3"));
    }
    const bool word = app.contains(L"word_compatible=1");
    CHECK(!pilot || word);
    const auto initial = app.body();
    const auto query = pilot || word ? L"word" : L"reloj";
    const auto button = select_win32(grid, query, false);
    CHECK(wait_for([&] { return includes(launch_status(grid), L"Press F9"); }));
    overview_key(GetDlgItem(grid, 313), VK_F9);
    CHECK(PostMessageW(GetDlgItem(grid, 313), WM_KEYUP, VK_F9, 0));
    CHECK(!IsWindowEnabled(button));
    review_selection(grid);
    CHECK(wait_for([&] { return IsWindowEnabled(button); }));
    CHECK(app.contains(L"gesture=0 report=0 requests=0"));
    if (!pilot) {
        review_selection(grid);
        CHECK(wait_for([&] { return !IsWindowEnabled(button); }));
        review_selection(grid);
        CHECK(wait_for([&] { return IsWindowEnabled(button); }));
    }
    launch_press(button);
    if (pilot) {
        CHECK(app.contains(L"gesture=1 report=1 requests=1 returns=1"));
        CHECK(wait_for([&] { return includes(launch_status(grid), L"unconfirmed") ||
                                   includes(launch_status(grid), L"window observed"); }));
        std::wcout << L"effect=" << launch_status(grid) << L'\n';
    } else {
        CHECK(app.contains(L"gesture=1 report=1 requests=1 returns=0"));
        click_own(grid, 311);
        CHECK(wait_for([&] { return !IsWindowEnabled(button) && includes(launch_status(grid), L"Press F9"); }));
        if (word) {
            review_selection(grid);
            CHECK(wait_for([&] { return IsWindowEnabled(button); }));
        }
        select_win32(grid, L"reloj", false);
        CHECK(wait_for([&] { return includes(launch_status(grid), L"Press F9"); }));
        review_selection(grid);
        CHECK(wait_for([&] { return IsWindowEnabled(button); }));
        launch_press(button);
        CHECK(app.contains(L"gesture=2 report=2 requests=1 returns=0"));
        CHECK(app.contains(L"activation_returned=1 hresult=-2147024891"));
    }
    const auto print = [](std::wstring_view label, const std::wstring& body) {
        const auto start = body.find(L"gesture=");
        const auto end = body.find(L'\n', body.find(L" packaged=", start));
        CHECK(start != body.npos);
        std::wcout << label << L'\n' << body.substr(start, end - start) << L'\n';
    };
    print(L"initial_coverage", initial);
    print(L"final_request", app.body());
    app.exit();
}
