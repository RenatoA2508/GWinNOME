    // This bank is compiled only into gwinnome-activation-check. The effect
    // boundary in that binary records a simulated return and has no real call.
    static constexpr UINT_PTR check_timer = 55;
    std::wstring check_case;
    int check_result{1};
    std::optional<Pilot> foreign_fixtures;
    HWND check_target{};
    bool ran_check{}, live_at_barrier{}, off_withdrawn{}, native_change{};

    static void check_log(std::wstring_view value) {
        const int length = static_cast<int>(value.size());
        const int size = WideCharToMultiByte(CP_UTF8, 0, value.data(), length, nullptr, 0, nullptr, nullptr);
        std::string bytes(size, '\0');
        WideCharToMultiByte(CP_UTF8, 0, value.data(), length, bytes.data(), size, nullptr, nullptr);
        const auto output = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD written{};
        if (output && output != INVALID_HANDLE_VALUE)
            WriteFile(output, bytes.data(), static_cast<DWORD>(bytes.size()), &written, nullptr);
    }

    void check_display(DWORD value) {
        const GUID session_display{0x2b84c20e, 0xad23, 0x4ddf, {0x93, 0xdb, 0x05, 0xff, 0xbd, 0x7e, 0xfc, 0xa5}};
        struct DisplayMessage { GUID setting; DWORD length; DWORD data; } payload{session_display, sizeof(DWORD), value};
        transition(WM_POWERBROADCAST, PBT_POWERSETTINGCHANGE, reinterpret_cast<LPARAM>(&payload));
    }

    static void change_after_issue(void* object) {
        auto& app = *static_cast<App*>(object);
        const auto& test = app.check_case;
        app.live_at_barrier = app.pilot.permit_pending() && app.overview.visible();
        if (test == L"off") {
            app.check_display(0);
            app.off_withdrawn = !app.pilot.permit_pending() && !app.overview.visible() &&
                app.state.snapshot()->session == Session::suspended;
        } else if (test == L"lock") {
            app.transition(WM_WTSSESSION_CHANGE, WTS_SESSION_LOCK, 0);
        } else if (test == L"safe") {
            app.enter_safe();
        } else if (test == L"expiry") {
            Sleep(260);
        } else if (test == L"identity") {
            app.state.admit(reinterpret_cast<NativeKey>(app.check_target), Kind::create, now());
        } else if (test == L"destroy" || test == L"minimized" || test == L"modal" || test == L"protected") {
            DWORD_PTR result{};
            const WPARAM command = test == L"minimized" ? 1 : test == L"modal" ? 2 : 3;
            const auto delivered = SendMessageTimeoutW(app.check_target, test == L"destroy" ? WM_CLOSE : WM_APP + 55,
                command, 0, SMTO_ABORTIFHUNG | SMTO_BLOCK, 100, &result);
            app.native_change = delivered && (test == L"destroy" ? !IsWindow(app.check_target) : result != 0);
        }
    }

    void end_activation_check(bool pass) {
        KillTimer(view.window(), check_timer);
        check_log(check_case + (pass ? L" PASS" : L" FAIL") + pilot_report() +
            L"live_at_barrier=" + std::to_wstring(live_at_barrier) +
            L" off_withdrawn=" + std::to_wstring(off_withdrawn) +
            L" native_change=" + std::to_wstring(native_change) +
            L" replay_rejected=" + std::to_wstring(pilot.test_replay_rejected) + L"\r\n");
        check_result = pass ? 0 : 1;
        close();
    }

    void run_activation_check() {
        const auto& test = check_case;
        auto sample = pilot.sample();
        if (ran_check) {
            if (test == L"off") {
                const auto snapshot = state.snapshot();
                if (snapshot->session != Session::active && now() - started < std::chrono::seconds(12)) return;
                end_activation_check(live_at_barrier && off_withdrawn && snapshot->session == Session::active &&
                    interaction_log.power == Power::on && sample.result == Pilot::Result::revoked &&
                    sample.gestures == 1 && sample.issued == 1 && sample.revoked == 1 &&
                    !sample.consumed && !sample.requests && !pilot.permit_pending() &&
                    !pilot.pending_confirmation() && !overview.visible() && !open_at_start);
            } else {
                end_activation_check(test == L"indeterminate" && sample.result == Pilot::Result::indeterminate &&
                    sample.requests == 1 && sample.accepted == 1 && sample.consumed == 1 &&
                    !sample.confirmed && !pilot.permit_pending() && overview.visible());
            }
            return;
        }
        if (test == L"opt-out") {
            pilot.request(state, nullptr, this, pilot_context);
            end_activation_check(pilot.sample().reason == Reason::pilot_disabled && !pilot.sample().requests &&
                                 !pilot.test_fixture_pid());
            return;
        }
        if (now() - started >= std::chrono::seconds(10)) {
            const auto snapshot = state.snapshot();
            check_log(L"setup timeout, publisher/power/fixture pid: " +
                std::to_wstring(static_cast<unsigned>(snapshot->provider)) + L"/" +
                std::to_wstring(static_cast<unsigned>(interaction_log.power)) + L"/" +
                std::to_wstring(pilot.test_fixture_pid()) + L"\r\n");
            end_activation_check(false);
            return;
        }
        const auto snapshot = state.snapshot();
        if (!overview.visible()) {
            if (std::ranges::count_if(snapshot->windows, [](const auto& row) { return row.fixture; }) >= 2)
                open_overview();
            return;
        }
        if (state.pending() || snapshot->provider == Provider::pending ||
            interaction_log.power != Power::on || snapshot->freshness != Freshness::current) return;
        const auto pid = test == L"origin" ? foreign_fixtures->test_fixture_pid() : pilot.test_fixture_pid();
        const auto row = std::ranges::find_if(snapshot->windows, [&](const auto& window) {
            if (!window.fixture || window.show != Show::normal) return false;
            DWORD owner{};
            const auto hwnd = Pilot::test_window(state, window.token);
            GetWindowThreadProcessId(hwnd, &owner);
            return pid && owner == pid;
        });
        if (row == snapshot->windows.end()) return;
        if (test != L"desktop" && test != L"origin" && test != L"scope" && test != L"energy" && test != L"f8" &&
            interaction::fixture_desktop(*snapshot, row->token) != Reason::ready) return;
        check_log(L"provider=" + std::to_wstring(static_cast<unsigned>(snapshot->provider)) +
            L" workspace_freshness=" + std::to_wstring(static_cast<unsigned>(snapshot->workspace_freshness)) +
            L" membership=" + std::to_wstring(static_cast<unsigned>(row->membership)) +
            L" guid=" + std::to_wstring(row->guid_observed) + L" request=" + std::to_wstring(snapshot->request) + L"\r\n");
        check_target = Pilot::test_window(state, row->token);
        HWND host{};
        EnumThreadWindows(GetCurrentThreadId(), [](HWND window, LPARAM parameter) -> BOOL {
            if (!GetDlgItem(window, 236)) return TRUE;
            *reinterpret_cast<HWND*>(parameter) = window;
            return FALSE;
        }, reinterpret_cast<LPARAM>(&host));
        if (!host) return;
        for (int id = 200; id < 200 + static_cast<int>(overview::page_limit) && overview.selection() != row->token; ++id)
            if (const auto button = GetDlgItem(host, id))
                SendMessageW(host, WM_COMMAND, MAKEWPARAM(id, BN_CLICKED), reinterpret_cast<LPARAM>(button));
        if (overview.selection() != row->token) return;

        ran_check = true;
        pilot.test_own_host = true;
        pilot.test_accept = test == L"indeterminate";
        pilot.after_issue = change_after_issue;
        if (test == L"unknown-protection") pilot.test_native_reason = Reason::protection_unknown;
        if (test == L"energy") interaction_log.power = Power::unknown;
        // A command sent to the activation control without a real input message
        // must stay inert even in this test build.
        SendMessageW(host, WM_COMMAND, MAKEWPARAM(236, BN_CLICKED), reinterpret_cast<LPARAM>(GetDlgItem(host, 236)));
        if (pilot.sample().gestures) { end_activation_check(false); return; }
        if (test == L"f8") {
            assess_activation();
            end_activation_check(interaction_log.evaluations == 1 && !pilot.sample().issued && !pilot.sample().requests);
            return;
        }
        activate_fixture(test == L"foreground" ? nullptr : host);
        sample = pilot.sample();
        if (test == L"off") {
            check_display(1);
            return;
        }
        if (test == L"indeterminate") return;
        if (test == L"deny") {
            end_activation_check(sample.result == Pilot::Result::denied && sample.issued == 1 && sample.consumed == 1 &&
                sample.requests == 1 && !sample.accepted && !pilot.permit_pending() && pilot.test_replay_rejected);
            return;
        }
        const bool no_effect = !sample.requests && !sample.consumed && !pilot.permit_pending();
        const auto why = sample.reason;
        bool correct{};
        if (test == L"scope") correct = why == Reason::pilot_scope;
        else if (test == L"energy") correct = why == Reason::power;
        else if (test == L"origin") correct = why == Reason::fixture_origin;
        else if (test == L"foreground") correct = why == Reason::foreground;
        else if (test == L"desktop") correct = why == Reason::desktop_unknown;
        else if (test == L"lock" || test == L"safe")
            correct = live_at_barrier && why == Reason::session && sample.result == Pilot::Result::revoked && !overview.visible();
        else if (test == L"expiry") correct = live_at_barrier && why == Reason::expired;
        else if (test == L"identity") correct = live_at_barrier && why == Reason::replaced;
        else if (test == L"destroy")
            correct = live_at_barrier && native_change && (why == Reason::fixture_origin || why == Reason::replaced);
        else if (test == L"minimized") correct = live_at_barrier && native_change && why == Reason::minimized;
        else if (test == L"modal") correct = live_at_barrier && native_change && why == Reason::modality;
        else if (test == L"protected") correct = live_at_barrier && native_change && why == Reason::protected_window;
        else if (test == L"unknown-protection") correct = live_at_barrier && why == Reason::protection_unknown;
        end_activation_check(no_effect && correct);
    }
