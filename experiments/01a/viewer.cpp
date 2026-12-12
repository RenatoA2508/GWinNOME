#include "native.hpp"

#include <algorithm>
#include <array>
#include <optional>
#include <utility>
#include <oleacc.h>

using namespace preview;

namespace {

constexpr UINT lost_message = WM_APP + 1;
constexpr UINT update_message = WM_APP + 2;
enum Control { list_id = 100, refresh_id, toggle_id };

const wchar_t* status_text(Status status) {
    switch (status) {
    case Status::empty: return L"Select a source window.";
    case Status::hidden: return L"Preview hidden.";
    case Status::minimized: return L"Source minimized. Preview suspended.";
    case Status::unavailable: return L"Source or preview area unavailable.";
    case Status::restricted: return L"Capture restriction. Preview withheld.";
    case Status::unknown_affinity: return L"Display affinity unknown. Preview withheld.";
    case Status::ready: return L"Eligible source.";
    case Status::submitted: return L"DWM registered and layout submitted. Check visible content and motion.";
    case Status::api_error: return L"API error.";
    }
    return L"Unknown status.";
}

class Viewer;
Viewer* viewer{}; // The one destination and all WinEvent callbacks share this UI thread.
void CALLBACK source_event(HWINEVENTHOOK, DWORD, HWND, LONG, LONG, DWORD, DWORD);

class Viewer {
public:
    explicit Viewer(HWND host) : host_(host), thumbnail_(host) {}

    bool start(Clock::time_point start_time) {
        list_ = child(L"LISTBOX", L"", WS_TABSTOP | WS_BORDER | WS_VSCROLL |
                      LBS_NOTIFY | LBS_NOINTEGRALHEIGHT, list_id);
        refresh_ = child(L"BUTTON", L"&Refresh list", WS_TABSTOP, refresh_id);
        toggle_ = child(L"BUTTON", L"&Hide preview", WS_TABSTOP, toggle_id);
        status_ = child(L"STATIC", L"", SS_LEFT, 0);
        if (!list_ || !refresh_ || !toggle_ || !status_) {
            MessageBoxW(host_, L"A required native control could not be created.",
                        L"Preview initialization failed", MB_ICONERROR);
            return false;
        }
        if (auto err = destroyed_.install(EVENT_OBJECT_DESTROY, EVENT_OBJECT_DESTROY, source_event)) {
            MessageBoxW(host_, describe(err).c_str(), L"Window lifetime observation failed", MB_ICONERROR);
            return false;
        }
        layout();
        refresh();
        init_us_ = elapsed_us(start_time);
        sync();
        SetFocus(list_);
        return true;
    }

    void layout() {
        if (!status_) return;
        RECT rect{};
        GetClientRect(host_, &rect);
        const int margin = dip(8);
        const int width = std::max(0, static_cast<int>(rect.right) - 2 * margin);
        const int sidebar = std::min(dip(270), width / 2);
        const int button_h = dip(32), status_h = dip(102);
        const int height = std::max(0, static_cast<int>(rect.bottom) - 3 * margin - status_h);
        const int list_h = std::max(0, height - button_h - margin);
        MoveWindow(list_, margin, margin, sidebar, list_h, TRUE);
        const int half = std::max(0, (sidebar - margin) / 2);
        MoveWindow(refresh_, margin, margin * 2 + list_h, half, button_h, TRUE);
        MoveWindow(toggle_, margin * 2 + half, margin * 2 + list_h, half, button_h, TRUE);
        MoveWindow(status_, margin, height + 2 * margin, width, status_h, TRUE);
        area_ = {sidebar + 2 * margin, margin, std::max(0, width - sidebar - margin), height};
    }

    void refresh() {
        // A fresh snapshot never silently binds a recycled handle or the next list item.
        unwatch();
        selected_.reset();
        sync();
        SendMessageW(list_, LB_RESETCONTENT, 0, 0);
        rows_.clear();
        notes_ = {};
        if (auto err = enumerate(rows_, notes_)) {
            show({Status::api_error, err, {}});
            return;
        }
        debug_error(notes_.first_error);
        for (const auto& entry : rows_) {
            const auto index = SendMessageW(list_, LB_ADDSTRING, 0,
                                            reinterpret_cast<LPARAM>(entry.label.c_str()));
            if (index < 0) {
                SendMessageW(list_, LB_RESETCONTENT, 0, 0);
                rows_.clear();
                show({Status::api_error, {L"LB_ADDSTRING", ERROR_OUTOFMEMORY}, {}});
                return;
            }
        }
        sync();
    }

    void select() {
        unwatch();
        selected_.reset();
        sync(); // Release the old relationship even when the next source cannot be observed.
        const auto index = SendMessageW(list_, LB_GETCURSEL, 0, 0);
        if (index < 0 || static_cast<size_t>(index) >= rows_.size()) return;
        if (!rows_[static_cast<size_t>(index)].id.hwnd || closing_) return;
        selected_ = rows_[static_cast<size_t>(index)].id;
        const auto id = *selected_;
        // Observe relevant events on the selected thread; the callback also matches the HWND.
        constexpr std::array<std::pair<DWORD, DWORD>, 4> events{{
            {EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE},
            {EVENT_OBJECT_SHOW, EVENT_OBJECT_HIDE},
            {EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND},
            {EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED}
        }};
        for (size_t i = 0; i < events.size(); ++i) {
            if (auto err = watches_[i].install(events[i].first, events[i].second,
                                               source_event, id.pid, id.tid)) {
                unwatch();
                selected_.reset();
                show({Status::api_error, err, {}});
                return;
            }
        }
        sync();
    }

    void toggle() {
        enabled_ = !enabled_;
        SetWindowTextW(toggle_, enabled_ ? L"&Hide preview" : L"&Show preview");
        sync();
    }

    void sync(bool hiding = false) {
        if (!status_ || closing_) return;
        Status desired = Status::empty;
        Source source{};
        Error inspection_error;
        if (hiding || !enabled_ || IsIconic(host_) || !IsWindowVisible(host_)) {
            desired = Status::hidden;
        } else if (selected_) {
            const auto expected = *selected_;
            const auto info = inspect(expected.hwnd);
            inspection_error = info.error;
            affinity_error_ = info.affinity_error;
            if (selected_ == expected && info.id == expected) {
                desired = info.status;
                source = reinterpret_cast<Source>(info.id.hwnd);
            } else {
                desired = Status::unavailable;
            }
        }
        auto result = session_.sync(thumbnail_, source, desired, area_);
        if (inspection_error && !result.cleanup_error)
            result = {Status::api_error, inspection_error, {}};
        show(result);
        if (result.cleanup_error && !closing_) {
            // Destroying our destination is the last cleanup boundary. Never bind a
            // new source after a failed release or report the handle as released.
            closing_ = true;
            PostMessageW(host_, WM_CLOSE, 0, 0);
        }
    }

    void resized() {
        layout();
        sync();
    }

    void event(DWORD event, HWND hwnd) {
        if (closing_) return;
        if (event == EVENT_OBJECT_DESTROY) {
            const auto row = std::find_if(rows_.begin(), rows_.end(),
                [hwnd](const Entry& entry) { return entry.id.hwnd == hwnd; });
            if (row != rows_.end()) {
                // Mark stale immediately; list controls and DWM calls stay outside the callback.
                row->id.hwnd = nullptr;
                if (selected_ && selected_->hwnd == hwnd) selected_.reset();
                if (!prune_pending_) prune_pending_ = PostMessageW(host_, lost_message, 0, 0) != FALSE;
            }
        } else if (enabled_ && selected_ && selected_->hwnd == hwnd && !update_pending_) {
            update_pending_ = PostMessageW(host_, update_message, 0, 0) != FALSE;
        }
    }

    void prune() {
        prune_pending_ = false;
        for (auto i = rows_.size(); i > 0; --i) {
            if (!rows_[i - 1].id.hwnd) {
                SendMessageW(list_, LB_DELETESTRING, i - 1, 0);
                rows_.erase(rows_.begin() + static_cast<std::ptrdiff_t>(i - 1));
            }
        }
        if (!selected_) {
            unwatch();
            SendMessageW(list_, LB_SETCURSEL, static_cast<WPARAM>(-1), 0);
        }
        sync();
    }

    void update() {
        update_pending_ = false;
        sync();
    }

    void stop() {
        closing_ = true;
        unwatch();
        destroyed_.reset();
        debug_error(thumbnail_.release());
    }

private:
    HWND host_, list_{}, refresh_{}, toggle_{}, status_{};
    Thumbnail thumbnail_;
    Session session_;
    EventHook destroyed_;
    std::array<EventHook, 4> watches_;
    std::vector<Entry> rows_;
    InventoryNotes notes_;
    std::optional<Identity> selected_;
    Box area_;
    DWORD affinity_error_{};
    long long init_us_{};
    bool enabled_{true}, prune_pending_{}, update_pending_{}, closing_{};

    int dip(int value) const { return MulDiv(value, GetDpiForWindow(host_), 96); }

    HWND child(const wchar_t* type, const wchar_t* label, DWORD style, int id) const {
        return CreateWindowExW(0, type, label, WS_VISIBLE | WS_CHILD | style, 0, 0, 0, 0,
            host_, reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), GetModuleHandleW(nullptr), nullptr);
    }

    void unwatch() {
        for (auto& hook : watches_) hook.reset();
    }

    void show(Result result) {
        std::wstring message = status_text(result.status);
        for (auto error : {result.error, result.cleanup_error}) {
            if (error) {
                message += L" " + describe(error);
                debug_error(error);
            }
        }
        message += L"\r\nRegistered " + std::to_wstring(thumbnail_.registrations) +
            L"   Released " + std::to_wstring(thumbnail_.releases) +
            L"   Invalidated " + std::to_wstring(thumbnail_.invalidated) +
            L"   Outstanding " + std::to_wstring(thumbnail_.registrations - thumbnail_.releases - thumbnail_.invalidated) +
            L"\r\nInit " + std::to_wstring(init_us_) + L" us   Last register call " +
            std::to_wstring(thumbnail_.last_register_us) + L" us";
        if (result.status == Status::unknown_affinity)
            message += L" " + describe({L"GetWindowDisplayAffinity", affinity_error_});
        message += L"\r\nFiltered:";
        for (size_t i = 1; i < notes_.reasons.size(); ++i)
            if (auto n = notes_.reasons[i])
                message += L" " + std::wstring(reason_text(static_cast<Reason>(i))) + L"=" + std::to_wstring(n);
        if (notes_.unreadable)
            message += L"\r\nSkipped on inspection error: " + std::to_wstring(notes_.unreadable) +
                L"   First: " + describe(notes_.first_error);
        SetWindowTextW(status_, message.c_str());
    }
};

void CALLBACK source_event(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG object,
                           LONG child, DWORD, DWORD) {
    if (viewer && hwnd && object == OBJID_WINDOW && child == CHILDID_SELF)
        viewer->event(event, hwnd);
}

LRESULT CALLBACK window_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_COMMAND:
        if (!viewer) break;
        if (LOWORD(wp) == IDCANCEL) PostMessageW(hwnd, WM_CLOSE, 0, 0);
        else if (LOWORD(wp) == list_id && HIWORD(wp) == LBN_SELCHANGE) viewer->select();
        else if (LOWORD(wp) == refresh_id) viewer->refresh();
        else if (LOWORD(wp) == toggle_id) viewer->toggle();
        return 0;
    case WM_SIZE:
        if (viewer) viewer->resized();
        return 0;
    case WM_SHOWWINDOW:
        // WM_SHOWWINDOW can arrive before WS_VISIBLE changes.
        if (viewer) {
            if (!wp) viewer->sync(true);
            else PostMessageW(hwnd, update_message, 0, 0);
        }
        break;
    case WM_DPICHANGED: {
        auto rect = reinterpret_cast<const RECT*>(lp);
        SetWindowPos(hwnd, nullptr, rect->left, rect->top, rect->right - rect->left,
                     rect->bottom - rect->top, SWP_NOZORDER | SWP_NOACTIVATE);
        return 0;
    }
    case WM_GETMINMAXINFO: {
        auto bounds = reinterpret_cast<MINMAXINFO*>(lp);
        bounds->ptMinTrackSize = {MulDiv(580, GetDpiForWindow(hwnd), 96),
                                  MulDiv(320, GetDpiForWindow(hwnd), 96)};
        return 0;
    }
    case lost_message:
        if (viewer) viewer->prune();
        return 0;
    case update_message:
        if (viewer) viewer->update();
        return 0;
    case WM_DESTROY:
        if (viewer) viewer->stop();
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

} // namespace

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show) {
    const auto start = Clock::now();
    if (!SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2))
        debug_error(win_error(L"SetProcessDpiAwarenessContext"));
    WNDCLASSW wc{};
    wc.hInstance = instance;
    wc.lpfnWndProc = window_proc;
    wc.lpszClassName = L"GWinNOME.01A.Preview";
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = GetSysColorBrush(COLOR_WINDOW);
    if (!RegisterClassW(&wc)) {
        MessageBoxW(nullptr, describe(win_error(L"RegisterClassW")).c_str(), L"Preview", MB_ICONERROR);
        return 1;
    }
    HWND hwnd = CreateWindowExW(0, wc.lpszClassName, L"GWinNOME | DWM preview experiment",
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, CW_USEDEFAULT, CW_USEDEFAULT, 920, 560,
        nullptr, nullptr, instance, nullptr);
    if (!hwnd) {
        MessageBoxW(nullptr, describe(win_error(L"CreateWindowExW")).c_str(), L"Preview", MB_ICONERROR);
        return 1;
    }
    Viewer app(hwnd);
    viewer = &app;
    if (!app.start(start)) {
        DestroyWindow(hwnd);
        viewer = nullptr;
        return 1;
    }
    ShowWindow(hwnd, show);
    UpdateWindow(hwnd);
    MSG msg{};
    BOOL received;
    while ((received = GetMessageW(&msg, nullptr, 0, 0)) > 0) {
        if (!IsDialogMessageW(hwnd, &msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    if (received == -1) {
        debug_error(win_error(L"GetMessageW"));
        DestroyWindow(hwnd);
    }
    viewer = nullptr;
    return received == -1 ? 1 : static_cast<int>(msg.wParam);
}
