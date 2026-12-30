std::wstring listbox_first(HWND window) {
    constexpr auto first = 0;
    const auto size = SendMessageW(window, LB_GETTEXTLEN, first, 0);
    if (size < 0 || size > 4096) return {};
    std::wstring result(static_cast<std::size_t>(size) + 1, L'\0');
    if (SendMessageW(window, LB_GETTEXT, first, reinterpret_cast<LPARAM>(result.data())) < 0) return {};
    result.resize(static_cast<std::size_t>(size));
    return result;
}

void catalog_search_ui(std::wstring_view exe, std::wstring_view mode) {
    const bool slow = mode == L"catalog-search-slow";
    const bool denied = mode == L"catalog-search-denied";
    Child app(exe, slow ? L"--en --index-check-slow" : denied ? L"--en --index-check-denied" :
        L"--en --index-check-unavailable");
    app.ready();
    app.click(103);
    const auto host = open_overview(app);
    const auto field = GetDlgItem(host, 238);
    CHECK(IsWindowVisible(field) && IsWindowEnabled(field));
    const auto baseline = sample(app);
    const auto start = Clock::now();
    launch_mouse(field);
    if (slow) {
        edit_chord(host, field, VK_TAB, true, false);
        const auto button = GetDlgItem(host, 237);
        CHECK(wait_for([&] {
            GUITHREADINFO focus{sizeof(focus)};
            return GetGUIThreadInfo(GetWindowThreadProcessId(host, nullptr), &focus) && focus.hwndFocus == button;
        }));
        CHECK(PostMessageW(button, WM_CHAR, L'c', 1));
    } else CHECK(SendMessageW(field, WM_SETTEXT, 0, reinterpret_cast<LPARAM>(L"calc")));
    const auto grid = find_catalog(app, host);
    CHECK(includes(text(grid), L"Activities Search"));
    const auto files = GetDlgItem(grid, 344), editor = GetDlgItem(grid, 312), list = GetDlgItem(grid, 313);
    CHECK(IsWindowVisible(files) && !IsWindowEnabled(GetDlgItem(grid, 318)));
    if (slow) {
        CHECK(text(editor) == L"c");
        CHECK(SendMessageW(editor, WM_SETTEXT, 0, reinterpret_cast<LPARAM>(L"calc")));
    }
    CHECK(wait_for([&] { return SendMessageW(list, LVM_GETITEMCOUNT, 0, 0) > 0 &&
        !includes(catalog_status(grid), L"Loading applications"); }));
    const auto ready = ms(start);
    if (slow) {
        CHECK(listbox_first(files) == L"Searching the index…");
        Sleep(200);
        CHECK(SendMessageW(editor, WM_SETTEXT, 0, reinterpret_cast<LPARAM>(L"sound")));
        CHECK(wait_for([&] { return listbox_first(GetDlgItem(grid, 346)) == L"Sound"; }));
        CHECK(wait_for([&] { return listbox_first(files) == L"No indexed files"; }, 3500ms));
        CHECK(app.contains(L"index_submitted=2 index_received=1 index_withdrawn=1"));
        const auto quiet_start = sample(app);
        Sleep(600);
        const auto quiet_end = sample(app);
        std::cout << "search_idle_sample_ms=600 cpu_100ns_delta=" << quiet_end.cpu - quiet_start.cpu
                  << " thread_delta=" << quiet_end.threads - quiet_start.threads << '\n';
        CHECK(SendMessageW(editor, WM_SETTEXT, 0, reinterpret_cast<LPARAM>(L"calc")));
        CHECK(wait_for([&] { return listbox_first(files) == L"Searching the index…"; }));
        Sleep(190);
    } else {
        CHECK(wait_for([&] { return listbox_first(files) == (denied ? L"Index access denied" : L"Index unavailable"); }));
        CHECK(SendMessageW(editor, WM_SETTEXT, 0, reinterpret_cast<LPARAM>(L"")));
        CHECK(wait_for([&] { return !IsWindow(grid) && IsWindow(host); }));
    }
    const auto active = sample(app);
    const auto report = app.body();
    const auto leave = Clock::now();
    if (slow) {
        overview_key(editor, VK_ESCAPE);
        CHECK(wait_for([&] { return !IsWindow(grid) && IsWindow(host); }, 750ms));
    }
    std::cout << "app_results_ms=" << ready << " escape_ms=" << ms(leave)
              << " index_submitted=" << counter(report, L"index_submitted=")
              << " index_received=" << counter(report, L"index_received=")
              << " index_withdrawn=" << counter(report, L"index_withdrawn=")
              << " index_complete_us=" << counter(report, L"index_complete_us=")
              << " private_before=" << baseline.bytes << " private_during=" << active.bytes
              << " handles_before=" << baseline.handles << " handles_during=" << active.handles
              << " gdi_before=" << baseline.gdi << " gdi_during=" << active.gdi << '\n';
    app.exit();
}

bool catalog_search_index(std::wstring_view exe) {
    PWSTR raw{};
    if (FAILED(SHGetKnownFolderPath(FOLDERID_Profile, KF_FLAG_DONT_VERIFY, nullptr, &raw))) return false;
    const std::unique_ptr<wchar_t, decltype(&CoTaskMemFree)> profile(raw, CoTaskMemFree);
    ComPtr<ISearchManager> manager;
    ComPtr<ISearchCatalogManager> catalog;
    ComPtr<ISearchCrawlScopeManager> crawl;
    if (SUCCEEDED(CoCreateInstance(__uuidof(CSearchManager), nullptr, CLSCTX_LOCAL_SERVER | CLSCTX_INPROC_SERVER,
        IID_PPV_ARGS(manager.GetAddressOf()))) &&
        SUCCEEDED(manager->GetCatalog(L"SystemIndex", catalog.GetAddressOf())))
        catalog->GetCrawlScopeManager(crawl.GetAddressOf());
    std::wstring directory;
    int known_scope{};
    const std::array candidates{L"Documents", L"Pictures", L"Music", L"Downloads"};
    for (std::size_t i = 0; i < candidates.size(); ++i) {
        const auto value = std::wstring(profile.get()) + L"\\" + candidates[i];
        const auto attributes = GetFileAttributesW(value.c_str());
        if (attributes == INVALID_FILE_ATTRIBUTES || (attributes & FILE_ATTRIBUTE_REPARSE_POINT) ||
            !(attributes & FILE_ATTRIBUTE_DIRECTORY)) continue;
        if (directory.empty()) directory = value;
        BOOL indexed{};
        auto url = L"file:///" + value;
        std::replace(url.begin(), url.end(), L'\\', L'/');
        if (crawl && SUCCEEDED(crawl->IncludedInCrawlScope(url.c_str(), &indexed)) && indexed) {
            directory = value;
            known_scope = static_cast<int>(i + 1);
            break;
        }
    }
    if (directory.empty()) return false;
    std::cout << "included_fixture_directory_class=" << known_scope << '\n';
    const auto token = L"gwinindexprobe" + std::to_wstring(GetTickCount64());
    auto path = directory + L"\\" + token + L".txt";
    const auto file = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return false;
    CloseHandle(file);
    struct Fixture {
        const std::wstring& path;
        ~Fixture() { DeleteFileW(path.c_str()); }
    } fixture{path};
    windows::IndexedSearch worker;
    windows::IndexedSearch::Result last;
    for (std::uint64_t attempt = 1; attempt <= 10; ++attempt) {
        CHECK(worker.request(attempt, token));
        CHECK(WaitForSingleObject(worker.event(), 2000) == WAIT_OBJECT_0);
        auto result = worker.take();
        CHECK(result && result->generation == attempt);
        last = std::move(*result);
        for (const auto& item : last.files) {
            if (_wcsicmp(item.path.c_str(), path.c_str()) != 0) continue;
            CHECK(item.label == token + L".txt");
            std::cout << "fixture_found=1 attempts=" << attempt << " first_row_us=" << last.first_us
                      << " complete_us=" << last.complete_us << '\n';
            Child app(exe, L"--en");
            app.ready();
            app.click(103);
            const auto host = open_overview(app);
            const auto field = GetDlgItem(host, 238);
            launch_mouse(field);
            const auto ui_start = Clock::now();
            CHECK(SendMessageW(field, WM_SETTEXT, 0, reinterpret_cast<LPARAM>(token.c_str())));
            const auto grid = find_catalog(app, host);
            CHECK(wait_for([&] { return listbox_first(GetDlgItem(grid, 344)) == token + L".txt"; }));
            const auto publication = ms(ui_start);
            CHECK(!IsWindowEnabled(GetDlgItem(grid, 318)));
            overview_key(GetDlgItem(grid, 344), VK_RETURN);
            CHECK(IsWindow(grid) && !IsWindowEnabled(GetDlgItem(grid, 318)));
            std::cout << "fixture_visible_in_overview_search=1 ui_publication_ms=" << publication << '\n';
            app.exit();
            return true;
        }
        if (last.status != windows::IndexedSearch::Status::ready) break;
        Sleep(900);
    }
    std::cout << "fixture_found=0 provider_status=" << static_cast<int>(last.status)
              << " provider_rows=" << last.provider_rows
              << " provider_hresult=" << last.provider_result << " complete_us=" << last.complete_us << '\n';
    return false;
}

POINT catalog_tile_point(HWND list, std::wstring_view expected, std::wstring_view alternate = {}) {
    ComPtr<IUIAutomation> automation;
    CHECK(SUCCEEDED(CoCreateInstance(CLSID_CUIAutomation, nullptr, CLSCTX_INPROC_SERVER,
        IID_PPV_ARGS(automation.GetAddressOf()))));
    ComPtr<IUIAutomationElement> root, child;
    ComPtr<IUIAutomationTreeWalker> walker;
    CHECK(SUCCEEDED(automation->ElementFromHandle(list, root.GetAddressOf())));
    CHECK(SUCCEEDED(automation->get_ControlViewWalker(walker.GetAddressOf())));
    CHECK(SUCCEEDED(walker->GetFirstChildElement(root.Get(), child.GetAddressOf())));
    while (child) {
        BSTR raw{};
        if (SUCCEEDED(child->get_CurrentName(&raw)) && raw) {
            const std::unique_ptr<wchar_t, decltype(&SysFreeString)> name(raw, SysFreeString);
            if (includes(std::wstring_view(name.get()), expected) ||
                (!alternate.empty() && includes(std::wstring_view(name.get()), alternate))) {
                RECT bounds{};
                CHECK(SUCCEEDED(child->get_CurrentBoundingRectangle(&bounds)) && bounds.right > bounds.left);
                return {(bounds.left + bounds.right) / 2, bounds.top + (bounds.bottom - bounds.top) / 3};
            }
        }
        ComPtr<IUIAutomationElement> next;
        CHECK(SUCCEEDED(walker->GetNextSiblingElement(child.Get(), next.GetAddressOf())));
        child = std::move(next);
    }
    throw std::runtime_error("catalog tile not found");
}

void catalog_drag(HWND grid, HWND list, POINT start, POINT end, WPARAM cancel_key = 0) {
    struct Mouse {
        POINT original{};
        bool pressed{};
        static void button(DWORD direction) {
            INPUT event{};
            event.type = INPUT_MOUSE;
            event.mi.dwFlags = direction;
            SendInput(1, &event, sizeof(event));
        }
        ~Mouse() {
            if (pressed) button(MOUSEEVENTF_LEFTUP);
            SetCursorPos(original.x, original.y);
        }
    } mouse;
    Sleep(GetDoubleClickTime() + 25);
    CHECK(GetCursorPos(&mouse.original) && WindowFromPoint(start) == list &&
        SetCursorPos(start.x, start.y));
    Mouse::button(MOUSEEVENTF_LEFTDOWN);
    mouse.pressed = true;
    Sleep(45);
    CHECK(SetCursorPos(end.x, end.y));
    CHECK(wait_for([&] {
        GUITHREADINFO focus{sizeof(focus)};
        return GetGUIThreadInfo(GetWindowThreadProcessId(grid, nullptr), &focus) && focus.hwndCapture == grid;
    }));
    if (cancel_key) {
        overview_key(list, cancel_key);
        CHECK(wait_for([&] {
            GUITHREADINFO focus{sizeof(focus)};
            return GetGUIThreadInfo(GetWindowThreadProcessId(grid, nullptr), &focus) && focus.hwndCapture != grid;
        }));
    } else {
        Mouse::button(MOUSEEVENTF_LEFTUP);
        mouse.pressed = false;
    }
}

void catalog_organization_drag(std::wstring_view exe) {
    auto click = [](HWND grid, int id) {
        const auto button = GetDlgItem(grid, id);
        CHECK(IsWindowEnabled(button));
        SendMessageW(grid, WM_COMMAND, MAKEWPARAM(id, BN_CLICKED), reinterpret_cast<LPARAM>(button));
    };
    auto set = [](HWND grid, int id, const wchar_t* value) {
        CHECK(SendMessageW(GetDlgItem(grid, id), WM_SETTEXT, 0, reinterpret_cast<LPARAM>(value)));
    };
    auto browse = [](HWND grid, WPARAM row) {
        const auto combo = GetDlgItem(grid, 320);
        CHECK(SendMessageW(combo, CB_SETCURSEL, row, 0) != CB_ERR);
        SendMessageW(grid, WM_COMMAND, MAKEWPARAM(320, CBN_SELCHANGE), reinterpret_cast<LPARAM>(combo));
    };
    auto connect = [&](Child& app) {
        app.ready();
        app.click(103);
        const auto grid = open_catalog(app, open_overview(app));
        CHECK(wait_for([&] { return !includes(catalog_status(grid), L"Loading"); }));
        return grid;
    };
    {
        Child app(exe, L"--en --registry-check");
        const auto grid = connect(app);
        const auto list = GetDlgItem(grid, 313);
        for (const auto* query : {L"calculator", L"notepad"}) {
            set(grid, 312, query);
            CHECK(wait_for([&] { return SendMessageW(list, LVM_GETITEMCOUNT, 0, 0) == 1; }));
            overview_key(GetDlgItem(grid, 312), VK_RETURN);
            CHECK(wait_for([&] { return IsWindowEnabled(GetDlgItem(grid, 314)); }));
            click(grid, 314);
            set(grid, 312, L"");
            CHECK(wait_for([&] { return SendMessageW(list, LVM_GETITEMCOUNT, 0, 0) > 1; }));
        }
        browse(grid, 1);
        const auto calculator = catalog_tile_point(list, L"Calcul"), notepad = catalog_tile_point(list, L"notas", L"Notepad");
        catalog_drag(grid, list, calculator, notepad, VK_ESCAPE);
        std::cout << "drag_escape_capture=1\n";
        catalog_drag(grid, list, calculator, notepad, VK_F5);
        CHECK(wait_for([&] { return !includes(catalog_status(grid), L"Loading"); }));
        catalog_drag(grid, list, calculator, notepad);
        std::cout << "drag_favorites_capture=1\n";
        CHECK(wait_for([&] { return catalog_tile_point(list, L"notas", L"Notepad").x == calculator.x; }));
        click(grid, 321);
        set(grid, 322, L"GWinNOME drag fixture");
        click(grid, 323);
        browse(grid, 0);
        catalog_drag(grid, list, catalog_tile_point(list, L"notas", L"Notepad"), catalog_tile_point(list, L"GWinNOME drag fixture"));
        std::cout << "drag_folder_capture=1\n";
        CHECK(wait_for([&] { return !includes(catalog_status(grid), L"Saving"); }));
        CHECK(app.contains(L"gesture=0 report=0 requests=0"));
        CHECK(app.contains(L"drag_commits=2 drag_cancellations=2"));
        std::cout << "drag_update_us=" << counter(app.body(), L"drag_update_us=") << '\n';
        app.exit();
    }
    {
        Child app(exe, L"--en");
        const auto grid = connect(app);
        const auto list = GetDlgItem(grid, 313);
        const auto point = catalog_tile_point(list, L"GWinNOME drag fixture");
        CHECK(WindowFromPoint(point) == list && SetCursorPos(point.x, point.y));
        INPUT events[2]{};
        events[0].type = events[1].type = INPUT_MOUSE;
        events[0].mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
        events[1].mi.dwFlags = MOUSEEVENTF_LEFTUP;
        CHECK(SendInput(2, events, sizeof(INPUT)) == 2);
        CHECK(wait_for([&] { return SendMessageW(list, LVM_GETSELECTEDCOUNT, 0, 0) == 1; }));
        overview_key(list, VK_RETURN);
        CHECK(wait_for([&] { return includes(text(grid), L"GWinNOME drag fixture") &&
            SendMessageW(list, LVM_GETITEMCOUNT, 0, 0) == 1; }));
        catalog_tile_point(list, L"notas", L"Notepad");
        RECT back{};
        CHECK(GetWindowRect(GetDlgItem(grid, 310), &back));
        catalog_drag(grid, list, catalog_tile_point(list, L"notas", L"Notepad"),
            {(back.left + back.right) / 2, (back.top + back.bottom) / 2});
        CHECK(wait_for([&] { return SendMessageW(list, LVM_GETITEMCOUNT, 0, 0) == 0; }));
        overview_key(list, VK_ESCAPE);
        CHECK(wait_for([&] { return IsWindow(grid) && !includes(text(grid), L"GWinNOME drag fixture"); }));
        catalog_tile_point(list, L"notas", L"Notepad");
        app.exit();
    }
}
