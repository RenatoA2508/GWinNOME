windows::CatalogResult catalog_read(windows::ApplicationSource& source, windows::CatalogJob job) {
    CHECK(source.submit(std::move(job), windows::CatalogFault::none));
    CHECK(WaitForSingleObject(source.result_event(), 5000) == WAIT_OBJECT_0);
    auto result = source.take();
    CHECK(result && !result->expired);
    return std::move(*result);
}

void search_benchmark(const catalog::Snapshot& snapshot, bool synthetic) {
    using Ns = std::chrono::nanoseconds;
    constexpr std::wstring_view queries[]{L"calc", L"vis stu cod", L"at", L"Á", L"app", L"control",
                                          L"diag mem win", L"ws", L"not present 06 1"};
    auto rows = snapshot.entries;
    if (synthetic) {
        rows.reserve(catalog::entry_limit);
        for (auto i = rows.size(); i < catalog::entry_limit; ++i) {
            const auto number = std::to_wstring(i);
            auto name = L"Application Windows Control Utility " + number;
            rows.push_back({{catalog::IdentityKind::shell_item, number}, name, windows::application_search_key(name), i});
        }
    }
    const auto started = Clock::now();
    const auto prepared = catalog::prepare(1, catalog::Coverage::complete, std::move(rows));
    const auto preprocess_ns = std::chrono::duration_cast<Ns>(Clock::now() - started).count();
    std::vector<long long> total, match, order;
    for (unsigned i = 0; i < 225; ++i) {
        catalog::SearchTiming parts;
        const auto start = Clock::now();
        const auto key = windows::application_search_key(queries[i % std::size(queries)]);
        const auto hits = catalog::filter(*prepared, key, {}, &parts);
        total.push_back(std::chrono::duration_cast<Ns>(Clock::now() - start).count());
        match.push_back(parts.matching.count());
        order.push_back(parts.ordering.count());
        CHECK(hits.size() <= prepared->entries.size());
    }
    for (auto* values : {&total, &match, &order}) std::ranges::sort(*values);
    std::cout << "search_sample=" << (synthetic ? "limit" : "apps_folder")
              << " rows=" << prepared->entries.size() << " prepare_ns=" << preprocess_ns
              << " total_p95_ns=" << total[213] << " match_p95_ns=" << match[213]
              << " sort_p95_ns=" << order[213] << " max_ns=" << total.back() << '\n';
}

void catalog_source() {
    using namespace windows;
    CHECK(application_search_key(L"  ÁLBUM  ") == L"album");
    CHECK(application_search_key(L"A\u0301lBuM") == L"album");
    CHECK(application_search_key(L"Año") == L"ano");
    CHECK(application_search_key(L"МОСКВА 東京") == L"москва 東京");
    CHECK(application_search_key(L"\U0001f3b5") == L"\U0001f3b5");
    CHECK(application_search_key(L" \t ") == L"");
    ApplicationSource source;
    const auto begin = Clock::now();
    auto result = catalog_read(source, {1, 1, begin + 3s, 0, {}});
    CHECK(result.snapshot && result.snapshot->coverage != catalog::Coverage::unavailable);
    const auto& entries = result.snapshot->entries;
    CHECK(!entries.empty());
    std::size_t packaged{}, app_ids{}, shell_ids{}, text_bytes{};
    std::optional<std::size_t> legacy_slot, package_slot;
    for (const auto& entry : entries) {
        text_bytes += sizeof(catalog::Entry) + sizeof(wchar_t) *
            (entry.name.capacity() + entry.search_key.capacity() + entry.identity.value.capacity() + 3);
        (entry.identity.kind == catalog::IdentityKind::app_model ? app_ids : shell_ids)++;
        const auto& id = entry.identity.value;
        if (id == L"Microsoft.Windows.Explorer" || id == L"Microsoft.Windows.CommandPrompt" ||
            id == L"Microsoft.Windows.ControlPanel") legacy_slot = entry.source_slot;
        const auto separator = id.find(L'!');
        if (separator == id.npos) continue;
        const auto family = id.substr(0, separator);
        UINT32 packages{}, chars{};
        if (GetPackagesByPackageFamily(family.c_str(), &packages, nullptr, &chars, nullptr) ==
            ERROR_INSUFFICIENT_BUFFER && packages) {
            ++packaged;
            package_slot = entry.source_slot;
        }
    }
    CHECK(legacy_slot && package_slot);
    std::cout << "first_publication_us=" << result.elapsed.count() << " entries=" << entries.size()
              << " app_model_ids=" << app_ids << " shell_ids=" << shell_ids << " packaged=" << packaged
              << " partial=" << (result.snapshot->coverage == catalog::Coverage::partial)
              << " estimated_snapshot_bytes=" << text_bytes << '\n';
    const auto icons_begin = Clock::now();
    auto icons = catalog_read(source, {2, 1, icons_begin + 3s, 60, {*legacy_slot, *package_slot, catalog::entry_limit}});
    CHECK(icons.icons.size() == 2);
    std::size_t icon_bytes{};
    for (const auto& icon : icons.icons) {
        CHECK(icon.slot != catalog::entry_limit && icon.width > 0 && icon.height > 0 &&
            icon.pixels.size() == static_cast<std::size_t>(icon.width) * icon.height);
        icon_bytes += icon.pixels.size() * sizeof(std::uint32_t);
    }
    std::cout << "icon_batch_us=" << icons.elapsed.count() << " icon_payload_bytes=" << icon_bytes << " missing=1\n";
    const auto calculator = catalog::filter(*result.snapshot, L"calc", {});
    const auto known_calculator = std::ranges::find_if(entries, [](const auto& row) {
        return row.identity.value == L"Microsoft.WindowsCalculator_8wekyb3d8bbwe!App";
    });
    if (known_calculator != entries.end()) {
        const auto index = static_cast<std::size_t>(known_calculator - entries.begin());
        CHECK(std::ranges::find(calculator, index) != calculator.end());
    }
    std::cout << "recognized_alias_rows=" << std::ranges::count_if(entries, [](const auto& row) {
        return !row.search.aliases.empty();
    }) << '\n';
    search_benchmark(*result.snapshot, false);
    search_benchmark(*result.snapshot, true);
    const auto refreshed = catalog_read(source, {3, 2, Clock::now() + 3s, 0, {}});
    CHECK(refreshed.snapshot && refreshed.snapshot->generation == 2 && !refreshed.snapshot->entries.empty());
    const auto stale_icons = catalog_read(source, {4, 1, Clock::now() + 3s, 60, {*legacy_slot}});
    CHECK(stale_icons.icons.empty());
    source.stop();
    CHECK(WaitForSingleObject(source.thread_handle(), 2000) == WAIT_OBJECT_0);
    source.reap();
}

HWND find_catalog(const Child& app, HWND overview) {
    HWND grid{};
    CHECK(wait_for([&] {
        for (auto candidate = FindWindowExW(nullptr, nullptr, L"GWinNOME.ApplicationGrid", nullptr);
             candidate; candidate = FindWindowExW(nullptr, candidate, L"GWinNOME.ApplicationGrid", nullptr)) {
            DWORD pid{};
            GetWindowThreadProcessId(candidate, &pid);
            if (pid == app.pid() && GetWindow(candidate, GW_OWNER) == overview) { grid = candidate; break; }
        }
        return grid && IsWindowVisible(grid) && GetDlgItem(grid, 313);
    }));
    return grid;
}

HWND open_catalog(const Child& app, HWND overview) {
    auto button = GetDlgItem(overview, 237);
    CHECK(button && IsWindowEnabled(button));
    click_own(overview, 237);
    return find_catalog(app, overview);
}

std::wstring catalog_status(HWND grid) {
    return text(GetDlgItem(grid, 317));
}

void edit_chord(HWND grid, HWND field, WORD key, bool shift = false, bool control = true) {
    GUITHREADINFO focus{sizeof(focus)};
    CHECK(GetForegroundWindow() == grid &&
        GetGUIThreadInfo(GetWindowThreadProcessId(grid, nullptr), &focus) && focus.hwndFocus == field);
    std::vector<INPUT> input;
    auto add = [&](WORD value, DWORD flags) {
        INPUT event{};
        event.type = INPUT_KEYBOARD;
        event.ki.wVk = value;
        event.ki.dwFlags = flags;
        input.push_back(event);
    };
    if (control) add(VK_CONTROL, 0);
    if (shift) add(VK_SHIFT, 0);
    add(key, 0);
    add(key, KEYEVENTF_KEYUP);
    if (shift) add(VK_SHIFT, KEYEVENTF_KEYUP);
    if (control) add(VK_CONTROL, KEYEVENTF_KEYUP);
    CHECK(SendInput(static_cast<UINT>(input.size()), input.data(), sizeof(INPUT)) == input.size());
}

void catalog_text(std::wstring_view exe) {
    Child app(exe, L"--en");
    app.ready();
    const auto grid = open_catalog(app, open_overview(app));
    const auto field = GetDlgItem(grid, 312);
    RECT bounds{};
    POINT point{};
    CHECK(wait_for([&] {
        if (!GetWindowRect(field, &bounds)) return false;
        point = {(bounds.left + bounds.right) / 2, (bounds.top + bounds.bottom) / 2};
        return WindowFromPoint(point) == field;
    }, 1500ms));
    POINT previous{};
    CHECK(WindowFromPoint(point) == field && GetCursorPos(&previous));
    CHECK(SetCursorPos(point.x, point.y));
    INPUT click[2]{};
    click[0].type = click[1].type = INPUT_MOUSE;
    click[0].mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
    click[1].mi.dwFlags = MOUSEEVENTF_LEFTUP;
    CHECK(SendInput(2, click, sizeof(INPUT)) == 2);
    CHECK(wait_for([&] { return GetForegroundWindow() == grid; }));
    SetCursorPos(previous.x, previous.y);
    SendMessageW(field, WM_SETTEXT, 0, reinterpret_cast<LPARAM>(L"niño acción"));
    SendMessageW(field, EM_SETSEL, 11, 11);
    edit_chord(grid, field, VK_BACK);
    const auto removed = wait_for([&] { return text(field) == L"niño "; }, 500ms);
    std::cout << "ctrl_backspace_chars=";
    for (const auto c : text(field)) std::cout << static_cast<unsigned>(c) << ' ';
    std::cout << '\n';
    CHECK(removed);
    auto set = [&](const wchar_t* value, DWORD position) {
        SendMessageW(field, WM_SETTEXT, 0, reinterpret_cast<LPARAM>(value));
        SendMessageW(field, EM_SETSEL, position, position);
    };
    set(L"niño acción", 0);
    edit_chord(grid, field, VK_DELETE);
    CHECK(wait_for([&] { const auto value = text(field); return value == L"acción" || value == L" acción"; }));
    const auto after_delete = text(field);
    edit_chord(grid, field, 'Z');
    CHECK(wait_for([&] { return text(field) == L"niño acción"; }));
    edit_chord(grid, field, 'Y');
    CHECK(wait_for([&] { return text(field) == after_delete; }));
    set(L"niño acción", 11);
    edit_chord(grid, field, VK_LEFT);
    CHECK(wait_for([&] { return SendMessageW(field, EM_GETSEL, 0, 0) == MAKELONG(5, 5); }));
    edit_chord(grid, field, VK_RIGHT, true);
    CHECK(wait_for([&] { return SendMessageW(field, EM_GETSEL, 0, 0) == MAKELONG(5, 11); }));
    edit_chord(grid, field, VK_HOME, false, false);
    edit_chord(grid, field, VK_END, true, false);
    CHECK(wait_for([&] { return SendMessageW(field, EM_GETSEL, 0, 0) == MAKELONG(0, 11); }));
    SendMessageW(field, EM_SETSEL, 5, 5);
    edit_chord(grid, field, 'A');
    CHECK(wait_for([&] { return SendMessageW(field, EM_GETSEL, 0, 0) == MAKELONG(0, 11); }));
    edit_chord(grid, field, VK_BACK, false, false);
    CHECK(wait_for([&] { return text(field).empty(); }));
    set(L"acción", 0);
    edit_chord(grid, field, VK_DELETE, false, false);
    CHECK(wait_for([&] { return text(field) == L"cción"; }));
    set(L"", 0);
    GUITHREADINFO input_focus{sizeof(input_focus)};
    CHECK(GetForegroundWindow() == grid &&
        GetGUIThreadInfo(GetWindowThreadProcessId(grid, nullptr), &input_focus) && input_focus.hwndFocus == field);
    std::vector<INPUT> unicode;
    for (const auto character : std::wstring_view(L"ñ Á 東京")) {
        INPUT event{};
        event.type = INPUT_KEYBOARD;
        event.ki.wScan = static_cast<WORD>(character);
        event.ki.dwFlags = KEYEVENTF_UNICODE;
        unicode.push_back(event);
        event.ki.dwFlags |= KEYEVENTF_KEYUP;
        unicode.push_back(event);
    }
    CHECK(SendInput(static_cast<UINT>(unicode.size()), unicode.data(), sizeof(INPUT)) == unicode.size());
    CHECK(wait_for([&] { return text(field) == L"ñ Á 東京"; }));
    std::cout << "unicode_native_input=1\n";
    app.exit();
}

void catalog_organization(std::wstring_view exe) {
    auto click = [](HWND grid, int id) {
        const auto button = GetDlgItem(grid, id);
        CHECK(IsWindowVisible(button) && IsWindowEnabled(button));
        SendMessageW(grid, WM_COMMAND, MAKEWPARAM(id, BN_CLICKED), reinterpret_cast<LPARAM>(button));
    };
    auto view = [](HWND grid, int control, INT_PTR data) {
        const auto combo = GetDlgItem(grid, control);
        const auto count = SendMessageW(combo, CB_GETCOUNT, 0, 0);
        for (LRESULT i = 0; i < count; ++i) {
            if (SendMessageW(combo, CB_GETITEMDATA, i, 0) != data) continue;
            CHECK(SendMessageW(combo, CB_SETCURSEL, i, 0) != CB_ERR);
            SendMessageW(grid, WM_COMMAND, MAKEWPARAM(control, CBN_SELCHANGE), reinterpret_cast<LPARAM>(combo));
            return;
        }
        CHECK(false);
    };
    auto set = [](HWND grid, int field, const wchar_t* value) {
        CHECK(SendMessageW(GetDlgItem(grid, field), WM_SETTEXT, 0, reinterpret_cast<LPARAM>(value)));
    };
    auto items = [](HWND grid) { return SendMessageW(GetDlgItem(grid, 313), LVM_GETITEMCOUNT, 0, 0); };
    auto edit = [&](HWND grid, const wchar_t* value) { set(grid, 312, value); };
    auto select = [&](HWND grid, const wchar_t* value) {
        edit(grid, value);
        CHECK(wait_for([&] { return items(grid) == 1; }));
        overview_key(GetDlgItem(grid, 312), VK_RETURN);
        CHECK(wait_for([&] { return IsWindowEnabled(GetDlgItem(grid, 314)); }));
    };
    auto saved = [&](HWND grid) {
        CHECK(wait_for([&] { return !includes(catalog_status(grid), L"Saving organization"); }));
        CHECK(!includes(catalog_status(grid), L"not saved"));
    };
    auto connect = [](Child& app) {
        app.ready();
        app.click(103);
        const auto grid = open_catalog(app, open_overview(app));
        CHECK(wait_for([&] { return !includes(catalog_status(grid), L"Loading organization"); }));
        return grid;
    };
    {
        Child app(exe, L"--en");
        const auto grid = connect(app);
        select(grid, L"calculator");
        click(grid, 314);
        saved(grid);
        edit(grid, L"");
        CHECK(wait_for([&] { return items(grid) > 1; }));
        select(grid, L"notepad");
        click(grid, 314);
        saved(grid);
        click(grid, 321);
        set(grid, 322, L"Acción");
        click(grid, 323);
        CHECK(wait_for([&] { return items(grid) == 1 && IsWindowEnabled(GetDlgItem(grid, 324)); }));
        set(grid, 322, L"Niñez");
        click(grid, 324);
        saved(grid);
        view(grid, 326, 1);
        click(grid, 327);
        saved(grid);
        CHECK(!IsWindowEnabled(GetDlgItem(grid, 318)));
        edit(grid, L"");
        CHECK(wait_for([&] { return items(grid) == 1; }));
        view(grid, 320, -2);
        CHECK(wait_for([&] { return items(grid) == 2; }));
        overview_key(GetDlgItem(grid, 313), VK_RETURN);
        CHECK(wait_for([&] { return IsWindowEnabled(GetDlgItem(grid, 328)) || IsWindowEnabled(GetDlgItem(grid, 329)); }));
        click(grid, IsWindowEnabled(GetDlgItem(grid, 328)) ? 328 : 329);
        saved(grid);
        CHECK(app.contains(L"organization_save_us="));
        const auto report = app.body();
        std::cout << "organization_load_us=" << counter(report, L"organization_load_us=")
                  << " organization_save_us=" << counter(report, L"organization_save_us=")
                  << " organization_projection_us=" << counter(report, L"organization_projection_us=") << '\n';
        app.exit();
    }
    PWSTR known{};
    CHECK(SUCCEEDED(SHGetKnownFolderPath(FOLDERID_LocalAppData, KF_FLAG_DEFAULT, nullptr, &known)));
    std::unique_ptr<wchar_t, decltype(&CoTaskMemFree)> local(known, CoTaskMemFree);
    std::array<wchar_t, 32> key{};
    CHECK(GetEnvironmentVariableW(L"GWIN_ORGANIZATION_TEST", key.data(), static_cast<DWORD>(key.size())));
    const auto path = std::filesystem::path(local.get()) / L"GWinNOME" /
        (L"organization-test-" + std::wstring(key.data())) / L"organization.v1";
    {
        std::ifstream persisted(path, std::ios::binary);
        std::string header, first, second;
        CHECK(std::getline(persisted, header) && std::getline(persisted, first) && std::getline(persisted, second));
        CHECK(first.starts_with("F\tA\tMicrosoft.WindowsNotepad") &&
            second.starts_with("F\tA\tMicrosoft.WindowsCalculator"));
    }
    {
        Child app(exe, L"--en");
        const auto grid = connect(app);
        view(grid, 320, -2);
        CHECK(wait_for([&] { return items(grid) == 2; }));
        view(grid, 320, 1);
        CHECK(wait_for([&] { return items(grid) == 1; }));
        click(grid, 321);
        CHECK(text(GetDlgItem(grid, 322)) == L"Niñez");
        const auto before = Clock::now();
        click(grid, 325);
        saved(grid);
        CHECK(wait_for([&] { return items(grid) > 1; }));
        select(grid, L"notepad");
        CHECK(!IsWindowEnabled(GetDlgItem(grid, 318)));
        std::cout << "folder_delete_and_save_ms=" << ms(before) << '\n';
        app.exit();
    }
    const auto recover = Clock::now();
    { std::ofstream broken(path, std::ios::binary | std::ios::trunc); broken << "invalid preferences\n"; }
    {
        Child app(exe, L"--en");
        const auto grid = connect(app);
        CHECK(includes(catalog_status(grid), L"loaded backup"));
        view(grid, 320, 1);
        CHECK(wait_for([&] { return items(grid) == 1; }));
        std::cout << "backup_recovery_ms_including_start=" << ms(recover) << '\n';
        app.exit();
    }
    { std::ofstream newer(path, std::ios::binary | std::ios::trunc); newer << "gwin-organization-999\n"; }
    {
        Child app(exe, L"--en");
        const auto grid = connect(app);
        CHECK(includes(catalog_status(grid), L"not saved"));
        select(grid, L"notepad");
        click(grid, 314);
        CHECK(wait_for([&] { return includes(catalog_status(grid), L"not saved"); }));
        app.exit();
    }
    std::ifstream newer(path, std::ios::binary);
    std::string version;
    CHECK(static_cast<bool>(std::getline(newer, version)) && version == "gwin-organization-999");
}

void catalog_ui(std::wstring_view exe) {
    const auto shell = GetShellWindow();
    auto survivor = fixture();
    Child app(exe, L"--en --simulate-workspace-unavailable");
    app.ready();
    auto host = open_overview(app);
    accessible_button(GetDlgItem(host, 237), L"Applications");
    const auto baseline = sample(app);
    const auto start = Clock::now();
    auto grid = open_catalog(app, host);
    const auto search = GetDlgItem(grid, 312), list = GetDlgItem(grid, 313);
    CHECK(IsWindowVisible(GetDlgItem(grid, 318)) && !IsWindowEnabled(GetDlgItem(grid, 318)));
    CHECK(includes(text(GetDlgItem(grid, 319)), L"launch disabled"));
    auto item_count = [&] { return SendMessageW(list, LVM_GETITEMCOUNT, 0, 0); };
    auto selected = [&] { return SendMessageW(list, LVM_GETSELECTEDCOUNT, 0, 0); };
    CHECK(wait_for([&] { return item_count() > 1; }));
    CHECK(!IsWindowEnabled(host) && GetDpiForWindow(grid) == GetDpiForWindow(host));
    CHECK(AreDpiAwarenessContextsEqual(GetWindowDpiAwarenessContext(grid), DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2));
    CHECK(GetNextDlgTabItem(grid, list, TRUE) == search);
    accessible_button(search, L"Search");
    accessible_button(GetDlgItem(grid, 311), L"Refresh");
    std::cout << "grid_first_results_probe_ms=" << ms(start) << " grid_dpi=" << GetDpiForWindow(grid)
              << " items_per_page=" << item_count() << '\n';
    auto focus = [&] {
        GUITHREADINFO info{sizeof(info)};
        return GetGUIThreadInfo(GetWindowThreadProcessId(grid, nullptr), &info) ? info.hwndFocus : nullptr;
    };
    CHECK(focus() == search);
    overview_key(search, VK_TAB);
    CHECK(wait_for([&] { return focus() == list; }));
    const auto before = GetForegroundWindow();
    overview_key(list, VK_RETURN);
    CHECK(wait_for([&] { return selected() == 1 && IsWindowEnabled(GetDlgItem(grid, 314)); }));
    auto focused_item = [&] { return SendMessageW(list, LVM_GETNEXTITEM, static_cast<WPARAM>(-1), LVNI_FOCUSED); };
    const auto first = focused_item();
    overview_key(list, VK_RIGHT);
    CHECK(wait_for([&] { return focused_item() != first; }));
    CHECK(GetForegroundWindow() == before);
    {
        ComPtr<IUIAutomation> automation;
        CHECK(SUCCEEDED(CoCreateInstance(CLSID_CUIAutomation, nullptr, CLSCTX_INPROC_SERVER,
            IID_PPV_ARGS(automation.GetAddressOf()))));
        ComPtr<IUIAutomationElement> grid_element, first_item;
        ComPtr<IUIAutomationTreeWalker> walker;
        CHECK(SUCCEEDED(automation->ElementFromHandle(list, grid_element.GetAddressOf())));
        CHECK(SUCCEEDED(automation->get_ControlViewWalker(walker.GetAddressOf())));
        CHECK(SUCCEEDED(walker->GetFirstChildElement(grid_element.Get(), first_item.GetAddressOf())) && first_item);
        BSTR label{};
        CHECK(SUCCEEDED(first_item->get_CurrentName(&label)));
        const std::unique_ptr<wchar_t, decltype(&SysFreeString)> name(label, SysFreeString);
        CHECK(name && !std::wstring_view(name.get()).empty());
        RECT row{};
        CHECK(SUCCEEDED(first_item->get_CurrentBoundingRectangle(&row)) && row.right > row.left && row.bottom > row.top);
        POINT point{(row.left + row.right) / 2, (row.top + row.bottom) / 2};
        CHECK(ScreenToClient(list, &point));
        const auto click = MAKELPARAM(point.x, point.y);
        CHECK(PostMessageW(list, WM_LBUTTONDOWN, MK_LBUTTON, click));
        CHECK(PostMessageW(list, WM_LBUTTONUP, 0, click));
        CHECK(wait_for([&] { return focused_item() == first; }));
        CHECK(PostMessageW(list, WM_LBUTTONDBLCLK, MK_LBUTTON, click));
        CHECK(PostMessageW(list, WM_LBUTTONUP, 0, click));
    }
    click_own(grid, 314);
    CHECK(wait_for([&] { return text(GetDlgItem(grid, 314)) == L"Remove favorite"; }));
    click_own(grid, 314);
    CHECK(wait_for([&] { return text(GetDlgItem(grid, 314)) == L"Add favorite"; }));
    CHECK(SendMessageW(search, WM_SETTEXT, 0, reinterpret_cast<LPARAM>(L"gwinnome-no-result-06-1")));
    CHECK(wait_for([&] { return !item_count() && includes(catalog_status(grid), L"No results"); }));
    click_own(grid, 311);
    CHECK(wait_for([&] { return includes(catalog_status(grid), L"Loading"); }));
    CHECK(wait_for([&] { return !includes(catalog_status(grid), L"Loading") &&
                                includes(catalog_status(grid), L"No results"); }));
    CHECK(SendMessageW(search, WM_SETTEXT, 0, reinterpret_cast<LPARAM>(L"")));
    CHECK(wait_for([&] { return item_count() > 1; }));
    const auto full_count = item_count();
    const auto alias_begin = Clock::now();
    CHECK(SendMessageW(search, WM_SETTEXT, 0, reinterpret_cast<LPARAM>(L"calc")));
    CHECK(wait_for([&] { return item_count() > 0 && item_count() < full_count; }));
    const auto alias_us = std::chrono::duration_cast<std::chrono::microseconds>(Clock::now() - alias_begin).count();
    std::cout << "grid_query_probe_us=" << alias_us << '\n';
    overview_key(search, VK_RETURN);
    CHECK(wait_for([&] { return selected() == 1 && IsWindowEnabled(GetDlgItem(grid, 314)); }));
    CHECK(GetForegroundWindow() == before);
    CHECK(SendMessageW(search, WM_SETTEXT, 0, reinterpret_cast<LPARAM>(L"")));
    CHECK(wait_for([&] { return item_count() > 1; }));
    const auto next = GetDlgItem(grid, 316);
    if (IsWindowEnabled(next)) {
        click_own(grid, 316);
        CHECK(wait_for([&] { return includes(catalog_status(grid), L"Page 2/"); }));
        click_own(grid, 315);
        CHECK(wait_for([&] { return includes(catalog_status(grid), L"Page 1/"); }));
    }
    Sleep(1000);
    const auto idle_start = sample(app);
    Sleep(1500);
    const auto idle_end = sample(app);
    auto print = [](const char* label, const Sample& v) {
        std::cout << label << " private_bytes=" << v.bytes << " handles=" << v.handles << " threads=" << v.threads
                  << " gdi=" << v.gdi << " user=" << v.user << '\n';
    };
    print("overview", baseline);
    print("grid_loaded", idle_start);
    print("grid_idle_end", idle_end);
    std::cout << "grid_idle_cpu_100ns=" << idle_end.cpu - idle_start.cpu << " interval_ms=1500\n";
    app.click(103);
    long long cache_bytes{};
    CHECK(wait_for([&] {
        if (!includes(app.body(), L"Application icon cache (bytes)")) return false;
        cache_bytes = counter(app.body(), L"Application icon cache (bytes)");
        return cache_bytes > 0;
    }));
    constexpr auto item_bytes = static_cast<long long>(sizeof(windows::AppIcon));
    constexpr auto pixel_bytes = static_cast<long long>(sizeof(std::uint32_t));
    CHECK(cache_bytes > 64 * item_bytes);
    CHECK(cache_bytes <= 64 * (item_bytes + 96 * 96 * pixel_bytes));
    std::cout << "grid_icon_cache_bytes=" << cache_bytes << '\n';
    overview_key(list, VK_ESCAPE);
    CHECK(wait_for([&] { return !IsWindow(grid) && IsWindowEnabled(host); }));
    GUITHREADINFO info{sizeof(info)};
    CHECK(GetGUIThreadInfo(GetWindowThreadProcessId(host, nullptr), &info) && info.hwndFocus == GetDlgItem(host, 237));
    Sleep(500);
    print("grid_closed", sample(app));
    grid = open_catalog(app, host);
    CHECK(PostMessageW(app.window(), WM_WTSSESSION_CHANGE, WTS_SESSION_LOCK, 0));
    CHECK(wait_for([&] { return !IsWindow(grid) && !app.overview(); }));
    CHECK(IsWindow(survivor.get()) && GetShellWindow() == shell);
    app.exit();
}

void catalog_recovery(std::wstring_view exe) {
    {
        Child app(exe, L"--es --simulate-catalog-unavailable --simulate-workspace-unavailable");
        app.ready(true);
        auto host = open_overview(app);
        CHECK(text(GetDlgItem(host, 237)) == L"Aplicaciones");
        const auto grid = open_catalog(app, host);
        CHECK(wait_for([&] { return includes(catalog_status(grid), L"Catálogo no disponible"); }));
        click_own(grid, 310);
        CHECK(wait_for([&] { return !IsWindow(grid) && IsWindowEnabled(host); }));
        app.exit();
    }
    {
        Child app(exe, L"--en --simulate-catalog-slow --simulate-workspace-unavailable");
        app.ready();
        auto host = open_overview(app);
        auto grid = open_catalog(app, host);
        CHECK(includes(catalog_status(grid), L"Loading"));
        const auto retreat = Clock::now();
        overview_key(GetDlgItem(grid, 312), VK_ESCAPE);
        CHECK(wait_for([&] { return !IsWindow(grid) && IsWindowEnabled(host); }, 750ms));
        std::cout << "escape_during_provider_ms=" << ms(retreat) << '\n';
        grid = open_catalog(app, host);
        CHECK(wait_for([&] { return includes(catalog_status(grid), L"Catalog unavailable"); }));
        CHECK(wait_for([&] {
            click_own(grid, 311);
            return SendMessageW(GetDlgItem(grid, 313), LVM_GETITEMCOUNT, 0, 0) > 0;
        }, 6000ms));
        app.exit();
    }
    {
        Child app(exe, L"--en --simulate-catalog-slow --simulate-workspace-unavailable");
        app.ready();
        open_catalog(app, open_overview(app));
        app.click(103);
        CHECK(PostMessageW(app.window(), WM_CLOSE, 0, 0));
        CHECK(app.contains(L"If it stays blocked"));
        app.independent_terminate();
    }
    {
        Child safe(exe, L"--safe-mode --en");
        safe.ready();
        const auto host = open_overview(safe);
        CHECK(!IsWindowEnabled(GetDlgItem(host, 237)));
        safe.exit();
    }
}
