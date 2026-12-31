#include "inspector.hpp"
#include "platform/windows/shell_companion.hpp"
#include <algorithm>

namespace gwin::ui {
namespace {
constexpr wchar_t window_class[] = L"GWinNOME.SessionInspector";
constexpr int first_button = 100;
}

Inspector::~Inspector() {
    if (font_) DeleteObject(font_);
}

bool Inspector::create(HINSTANCE instance, int show) {
    WNDCLASSW cls{};
    cls.lpfnWndProc = procedure;
    cls.hInstance = instance;
    cls.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    cls.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    cls.hbrBackground = GetSysColorBrush(COLOR_BTNFACE);
    cls.lpszClassName = window_class;
    if (!RegisterClassW(&cls)) return false;
    host_ = CreateWindowExW(WS_EX_CONTROLPARENT, window_class, L"GWinNOME",
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, CW_USEDEFAULT, CW_USEDEFAULT,
        940, 640, nullptr, nullptr, instance, this);
    if (!host_) return false;
    ShowWindow(host_, show);
    UpdateWindow(host_);
    SetFocus(buttons_[0]);
    return true;
}

bool Inspector::controls() {
    const auto font = GetStockObject(DEFAULT_GUI_FONT);
    auto make = [&](LPCWSTR cls, DWORD style, int id, DWORD ex = 0) {
        const auto child = CreateWindowExW(ex, cls, L"", WS_CHILD | WS_VISIBLE | style,
            0, 0, 0, 0, host_, reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
            GetModuleHandleW(nullptr), nullptr);
        if (child) SendMessageW(child, WM_SETFONT, reinterpret_cast<WPARAM>(font), FALSE);
        return child;
    };
    for (size_t i = 0; i < buttons_.size(); ++i) {
        buttons_[i] = make(L"BUTTON", WS_TABSTOP | (i < 4 ? BS_PUSHLIKE | BS_CHECKBOX : BS_PUSHBUTTON),
                           first_button + static_cast<int>(i));
        if (!buttons_[i]) return false;
    }
    summary_ = make(L"STATIC", (safe_ ? SS_LEFT : SS_OWNERDRAW) | SS_NOPREFIX, 120);
    text_ = make(L"EDIT", WS_TABSTOP | WS_VSCROLL | ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL,
                 121, WS_EX_CLIENTEDGE);
    shell_status_ = make(L"STATIC", SS_LEFT | SS_CENTERIMAGE | SS_NOPREFIX, 122);
    labels();
    update_font();
    return summary_ && text_ && shell_status_;
}

void Inspector::update_font() {
    const auto dpi = GetDpiForWindow(host_);
    NONCLIENTMETRICSW metrics{};
    metrics.cbSize = sizeof(metrics);
    if (!SystemParametersInfoForDpi(SPI_GETNONCLIENTMETRICS, sizeof(metrics), &metrics, 0, dpi)) return;
    const auto next = CreateFontIndirectW(&metrics.lfMessageFont);
    if (!next) return;
    const auto font = reinterpret_cast<WPARAM>(next);
    for (const auto button : buttons_) SendMessageW(button, WM_SETFONT, font, TRUE);
    SendMessageW(summary_, WM_SETFONT, font, TRUE);
    SendMessageW(text_, WM_SETFONT, font, TRUE);
    SendMessageW(shell_status_, WM_SETFONT, font, TRUE);
    if (font_) DeleteObject(font_);
    font_ = next;
}

void Inspector::labels() {
    constexpr const wchar_t* en[]{L"&Windows", L"&Monitors", L"&Capabilities", L"&Diagnostics",
        L"&Refresh (F5)", L"&Español", L"&Safe mode", L"E&xport…", L"C&lose", L"&Activities", L"&Top Bar"};
    constexpr const wchar_t* es[]{L"&Ventanas", L"&Monitores", L"&Capacidades", L"&Diagnóstico",
        L"&Actualizar (F5)", L"&English", L"Modo &seguro", L"E&xportar…", L"Sa&lir", L"Acti&vidades", L"&Barra superior"};
    SetWindowTextW(host_, spanish_ ? L"GWinNOME · Inspector de sesión" : L"GWinNOME · Session Inspector");
    for (size_t i = 0; i < std::size(en); ++i) {
        SetWindowTextW(buttons_[i], (spanish_ ? es : en)[i]);
        if (i < 4) SendMessageW(buttons_[i], BM_SETCHECK, i == static_cast<size_t>(view_), 0);
    }
    EnableWindow(buttons_[6], !safe_);
}

void Inspector::layout() {
    if (!text_) return;
    RECT rc{};
    GetClientRect(host_, &rc);
    const auto dpi = GetDpiForWindow(host_);
    auto d = [dpi](int n) { return MulDiv(n, static_cast<int>(dpi), 96); };
    const int pad = d(12), gap = d(6), h = d(30);
    const int width = std::max(1L, rc.right - 2 * pad);
    for (size_t i = 0; i < 11; ++i) {
        const bool top_row = i < 4 || i == 9;
        const int count = top_row ? 5 : 6;
        const int column = static_cast<int>(i == 9 ? 4 : i == 10 ? 5 : top_row ? i : i - 4);
        const int span = (width + gap) / count;
        MoveWindow(buttons_[i], pad + column * span, pad + (top_row ? 0 : h + gap),
                   span - gap, h, TRUE);
    }
    const int shell_row = pad + 2 * (h + gap);
    const int action_width = (width + gap) / 4;
    MoveWindow(buttons_[11], pad, shell_row, action_width - gap, h, TRUE);
    MoveWindow(buttons_[12], pad + action_width, shell_row, action_width - gap, h, TRUE);
    MoveWindow(shell_status_, pad + 2 * action_width, shell_row, width - 2 * action_width, h, TRUE);
    const int top = shell_row + h + gap;
    MoveWindow(summary_, pad, top, width, d(28), TRUE);
    MoveWindow(text_, pad, top + d(31), width, std::max(1L, rc.bottom - top - d(31) - pad), TRUE);
}

void Inspector::switch_language() {
    spanish_ = !spanish_;
    labels();
}

void Inspector::activities_available(bool available) {
    if (available != (IsWindowEnabled(buttons_[9]) != FALSE)) {
        if (!available && GetFocus() == buttons_[9]) SetFocus(buttons_[4]);
        EnableWindow(buttons_[9], available);
    }
}

void Inspector::top_bar_available(bool available) {
    if (!available && GetFocus() == buttons_[10]) SetFocus(buttons_[4]);
    if (available != (IsWindowEnabled(buttons_[10]) != FALSE)) EnableWindow(buttons_[10], available);
}

void Inspector::shell_controls(bool reserve, bool tray, const wchar_t* reserve_action,
                               const wchar_t* tray_action, const wchar_t* status) {
    auto button = [&](HWND child, bool enabled, const wchar_t* text) {
        wchar_t old[96]{};
        GetWindowTextW(child, old, static_cast<int>(std::size(old)));
        if (std::wstring_view(old) != text) SetWindowTextW(child, text);
        if (!enabled && GetFocus() == child) SetFocus(buttons_[4]);
        if (enabled != (IsWindowEnabled(child) != FALSE)) EnableWindow(child, enabled);
    };
    button(buttons_[11], reserve, reserve_action);
    button(buttons_[12], tray, tray_action);
    wchar_t old[96]{};
    GetWindowTextW(shell_status_, old, static_cast<int>(std::size(old)));
    if (std::wstring_view(old) != status) SetWindowTextW(shell_status_, status);
}

void Inspector::safe_mode() {
    safe_ = true;
    cards_.release();
    SetWindowLongPtrW(summary_, GWL_STYLE,
        (GetWindowLongPtrW(summary_, GWL_STYLE) & ~SS_TYPEMASK) | SS_LEFT);
    InvalidateRect(summary_, nullptr, TRUE);
    if (GetFocus() == buttons_[6]) SetFocus(buttons_[4]);
    labels();
}

void Inspector::display(std::wstring summary, std::wstring body, bool purge) {
    if (summary != status_) {
        status_ = std::move(summary);
        SetWindowTextW(summary_, status_.c_str());
        InvalidateRect(summary_, nullptr, TRUE);
    }
    if (body == displayed_ && !purge) return;
    DWORD start{}, end{};
    SendMessageW(text_, EM_GETSEL, reinterpret_cast<WPARAM>(&start), reinterpret_cast<LPARAM>(&end));
    const auto line = SendMessageW(text_, EM_GETFIRSTVISIBLELINE, 0, 0);
    SetWindowTextW(text_, body.c_str());
    SendMessageW(text_, EM_EMPTYUNDOBUFFER, 0, 0);
    if (!purge) {
        SendMessageW(text_, EM_SETSEL, start, end);
        SendMessageW(text_, EM_LINESCROLL, 0, line - SendMessageW(text_, EM_GETFIRSTVISIBLELINE, 0, 0));
    }
    displayed_ = std::move(body);
}

bool Inspector::keyboard(MSG& msg) {
    if (msg.hwnd != host_ && !IsChild(host_, msg.hwnd)) return false;
    if (msg.message == WM_KEYDOWN && (msg.wParam == VK_F5 || msg.wParam == VK_ESCAPE)) {
        if (!(msg.lParam & (1LL << 30))) send(msg.wParam == VK_F5 ? Intent::refresh : Intent::close);
        return true;
    }
    return IsDialogMessageW(host_, &msg) != FALSE;
}

LRESULT CALLBACK Inspector::procedure(HWND hwnd, UINT message, WPARAM w, LPARAM l) {
    auto self = reinterpret_cast<Inspector*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (message == WM_NCCREATE) {
        self = static_cast<Inspector*>(reinterpret_cast<CREATESTRUCTW*>(l)->lpCreateParams);
        self->host_ = hwnd;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
    }
    if (self) return self->message(message, w, l);
    return DefWindowProcW(hwnd, message, w, l);
}

LRESULT Inspector::message(UINT msg, WPARAM w, LPARAM l) {
    switch (msg) {
    case WM_CREATE: return controls() ? 0 : -1;
    case WM_DRAWITEM:
        if (w == 120 && !safe_) {
            auto& item = *reinterpret_cast<DRAWITEMSTRUCT*>(l);
            SelectObject(item.hDC, font_ ? font_ : GetStockObject(DEFAULT_GUI_FONT));
            cards_.draw(item, status_, false, GetDpiForWindow(host_));
            return TRUE;
        }
        break;
    case WM_SIZE: layout(); return 0;
    case WM_GETMINMAXINFO: {
        auto& min = reinterpret_cast<MINMAXINFO*>(l)->ptMinTrackSize;
        const auto dpi = GetDpiForWindow(host_);
        min = {MulDiv(620, dpi, 96), MulDiv(350, dpi, 96)};
        return 0;
    }
    case WM_DPICHANGED: {
        const auto& rc = *reinterpret_cast<const RECT*>(l);
        SetWindowPos(host_, nullptr, rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top,
                     SWP_NOZORDER | SWP_NOACTIVATE);
        update_font();
        layout();
        system_(owner_, msg, w, l);
        return 0;
    }
    case WM_COMMAND: {
        const int index = LOWORD(w) - first_button;
        if (HIWORD(w) || index < 0 || index >= static_cast<int>(buttons_.size())) break;
        if (index < 4) {
            view_ = static_cast<View>(index);
            labels();
            send(Intent::view);
        } else {
            constexpr Intent intents[]{Intent::refresh, Intent::language, Intent::safe_mode,
                                       Intent::export_diagnostics, Intent::close, Intent::activities, Intent::top_bar,
                                       Intent::reserve_bar, Intent::tray};
            send(intents[index - 4]);
        }
        return 0;
    }
    case WM_CLOSE: send(Intent::close); return 0;
    case WM_DESTROY: cards_.release(); PostQuitMessage(0); return 0;
    case WM_WTSSESSION_CHANGE: case WM_POWERBROADCAST: case WM_DISPLAYCHANGE:
    case WM_SETTINGCHANGE: case WM_TIMER: case WM_ACTIVATEAPP: case WM_APP:
    case appbar::ShellCompanion::changed: case appbar::ShellCompanion::bar_activities:
    case appbar::ShellCompanion::bar_inspector: case appbar::ShellCompanion::tray_action:
        system_(owner_, msg, w, l);
        if (msg == WM_POWERBROADCAST) return TRUE;
        break;
    }
    return DefWindowProcW(host_, msg, w, l);
}

} // namespace gwin::ui
