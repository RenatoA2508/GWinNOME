windows::CatalogResult catalog_read(windows::ApplicationSource& source, windows::CatalogJob job) {
    CHECK(source.submit(std::move(job), windows::CatalogFault::none));
    CHECK(WaitForSingleObject(source.result_event(), 5000) == WAIT_OBJECT_0);
    auto result = source.take();
    CHECK(result && !result->expired);
    return std::move(*result);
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
    std::vector<long long> filtering;
    for (unsigned i = 0; i < 101; ++i) {
        const auto start = Clock::now();
        const auto key = application_search_key(i % 2 ? L"Á" : L"Control");
        const auto matches = catalog::filter(*result.snapshot, key, {});
        CHECK(matches.size() <= entries.size());
        filtering.push_back(std::chrono::duration_cast<std::chrono::microseconds>(Clock::now() - start).count());
    }
    std::ranges::sort(filtering);
    std::cout << "filter_p95_us=" << filtering[95] << " filter_max_us=" << filtering.back() << '\n';
    const auto refreshed = catalog_read(source, {3, 2, Clock::now() + 3s, 0, {}});
    CHECK(refreshed.snapshot && refreshed.snapshot->generation == 2 && !refreshed.snapshot->entries.empty());
    const auto stale_icons = catalog_read(source, {4, 1, Clock::now() + 3s, 60, {*legacy_slot}});
    CHECK(stale_icons.icons.empty());
    source.stop();
    CHECK(WaitForSingleObject(source.thread_handle(), 2000) == WAIT_OBJECT_0);
    source.reap();
}

HWND open_catalog(const Child& app, HWND overview) {
    auto button = GetDlgItem(overview, 237);
    CHECK(button && IsWindowEnabled(button));
    click_own(overview, 237);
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

std::wstring catalog_status(HWND grid) {
    return text(GetDlgItem(grid, 317));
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
    CHECK(wait_for([&] { return !includes(catalog_status(grid), L"Loading") &&
                                includes(catalog_status(grid), L"No results"); }));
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
