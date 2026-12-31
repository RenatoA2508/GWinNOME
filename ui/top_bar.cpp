#include "top_bar.hpp"

#include <dwmapi.h>
#include <array>
#include <utility>

namespace gwin::ui {
namespace {
constexpr wchar_t class_name[] = L"GWinNOME.TopBar";
constexpr UINT_PTR clock_timer = 1;

Rect rectangle(const RECT& rect) {
    return {static_cast<int>(rect.left), static_cast<int>(rect.top),
            static_cast<int>(rect.right), static_cast<int>(rect.bottom)};
}

bool foreground_clear(NativeKey only_if_foreground = 0) {
    const auto foreground = GetForegroundWindow();
    const auto shell = GetShellWindow();
    if (!foreground || !shell) return false;
    if (only_if_foreground && reinterpret_cast<NativeKey>(foreground) != only_if_foreground) return true;
    DWORD pid{};
    if (!GetWindowThreadProcessId(foreground, &pid)) return false;
    if (pid == GetCurrentProcessId()) return true;
    if (foreground == shell) return true;
    MONITORINFO info{sizeof(info)};
    const auto monitor = MonitorFromWindow(foreground, MONITOR_DEFAULTTONULL);
    RECT bounds{};
    if (!monitor || !GetMonitorInfoW(monitor, &info) ||
        FAILED(DwmGetWindowAttribute(foreground, DWMWA_EXTENDED_FRAME_BOUNDS, &bounds, sizeof(bounds))) ||
        bounds.right <= bounds.left || bounds.bottom <= bounds.top || GetForegroundWindow() != foreground) return false;
    const auto& screen = info.rcMonitor;
    return bounds.left > screen.left || bounds.top > screen.top || bounds.right < screen.right || bounds.bottom < screen.bottom;
}

bool contrast() {
    HIGHCONTRASTW settings{sizeof(settings)};
    return !SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(settings), &settings, 0) ||
        (settings.dwFlags & HCF_HIGHCONTRASTON);
}
} // namespace

bool TopBar::open(HWND parent, const MonitorView& monitor, bool spanish, bool limited) {
    if (window_ || !monitor.primary || !monitor.dpi || !*monitor.dpi || !foreground_clear()) return false;
    const auto& work = monitor.work;
    const auto dip = [&](int value) { return MulDiv(value, *monitor.dpi, 96); };
    const int margin = dip(8), height = dip(42);
    if (work.right - work.left < dip(760) || work.bottom - work.top < dip(180)) return false;
    if (work.left < monitor.bounds.left || work.top < monitor.bounds.top ||
        work.right > monitor.bounds.right || work.bottom > monitor.bounds.bottom) return false;
    monitor_ = monitor;
    placement_ = {work.left + margin, work.top + margin, work.right - margin, work.top + margin + height};
    spanish_ = spanish;
    limited_ = limited;
    if (!create_window(parent)) return false;
    if (!placement_current() || !foreground_clear() ||
        !SetWindowPos(window_, HWND_TOP, 0, 0, 0, 0,
            SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW) || !clock()) {
        close();
        return false;
    }
    return true;
}

bool TopBar::create_window(HWND parent) {
    const auto instance = GetModuleHandleW(nullptr);
    WNDCLASSW type{};
    type.lpfnWndProc = procedure;
    type.hInstance = instance;
    type.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    type.lpszClassName = class_name;
    if (!RegisterClassW(&type) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) return false;
    const auto& box = placement_;
    return CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_CONTROLPARENT, class_name, L"", WS_POPUP | WS_CLIPCHILDREN,
        box.left, box.top, box.right - box.left, box.bottom - box.top, parent, nullptr, instance, this) != nullptr;
}

bool TopBar::prepare_reserved(Rect placement, unsigned dpi, bool spanish) {
    if (window_ || !native_ || placement.right - placement.left < MulDiv(760, dpi, 96)) return false;
    placement_ = placement;
    spanish_ = spanish;
    if (!create_window(nullptr) || GetDpiForWindow(window_) != dpi) {
        close();
        return false;
    }
    return true;
}

bool TopBar::show_reserved(Rect placement) {
    const auto dpi = window_ ? GetDpiForWindow(window_) : 0;
    if (!dpi || placement.right - placement.left < MulDiv(760, dpi, 96)) return false;
    placement_ = placement;
    layout_controls(dpi);
    return SetWindowPos(window_, HWND_TOPMOST, placement.left, placement.top,
        placement.right - placement.left, placement.bottom - placement.top, SWP_NOACTIVATE | SWP_SHOWWINDOW) && clock();
}

void TopBar::hide_reserved() {
    if (window_) SetWindowPos(window_, HWND_BOTTOM, 0, 0, 0, 0,
        SWP_HIDEWINDOW | SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOSIZE);
}

void TopBar::focus_reserved() {
    if (window_ && IsWindowVisible(window_) && SetForegroundWindow(window_) && GetForegroundWindow() == window_)
        SetFocus(activities_);
}

bool TopBar::clear_foreground(NativeKey key) { return foreground_clear(key); }

bool TopBar::placement_current() const {
    MONITORINFO info{sizeof(info)};
    RECT bounds{};
    const auto native = MonitorFromWindow(window_, MONITOR_DEFAULTTONULL);
    return native && GetMonitorInfoW(native, &info) && (info.dwFlags & MONITORINFOF_PRIMARY) &&
        rectangle(info.rcMonitor) == monitor_.bounds && rectangle(info.rcWork) == monitor_.work &&
        GetDpiForWindow(window_) == monitor_.dpi && GetWindowRect(window_, &bounds) && rectangle(bounds) == placement_;
}

void TopBar::close() {
    if (window_) DestroyWindow(window_);
}

void TopBar::request_close() {
    if (native_) dispatch_(owner_, BarAction::close, window_);
    else close();
}

void TopBar::focus(HWND inspector) {
    if (window_ && GetForegroundWindow() == inspector && foreground_clear() && placement_current()) {
        SetActiveWindow(window_);
        if (GetActiveWindow() == window_) SetFocus(activities_);
    }
}

void TopBar::update(const MonitorView& monitor, bool spanish, bool limited) {
    if (!window_) return;
    if (monitor != monitor_ || !placement_current()) { close(); return; }
    language(spanish, limited);
}

void TopBar::language(bool spanish, bool limited) {
    if (window_ && (spanish != spanish_ || limited != limited_)) {
        const bool language = spanish != spanish_;
        spanish_ = spanish;
        limited_ = limited;
        labels();
        if (language && !clock()) request_close();
    }
}

void TopBar::validate_foreground(NativeKey key) {
    if (window_ && !foreground_clear(key)) close();
}

bool TopBar::create_controls() {
    const auto dpi = GetDpiForWindow(window_);
    if (!dpi) return false;
    NONCLIENTMETRICSW metrics{sizeof(metrics)};
    if (SystemParametersInfoForDpi(SPI_GETNONCLIENTMETRICS, sizeof(metrics), &metrics, 0, dpi))
        font_ = CreateFontIndirectW(&metrics.lfMessageFont);
    background_ = CreateSolidBrush(RGB(24, 35, 46));
    const auto control = [&](const wchar_t* cls, DWORD style, INT_PTR id) {
        const auto child = CreateWindowExW(0, cls, L"", WS_CHILD | WS_VISIBLE | style, 0,
            0, 0, 0, window_, reinterpret_cast<HMENU>(id), GetModuleHandleW(nullptr), nullptr);
        if (child) SendMessageW(child, WM_SETFONT,
            font_ ? reinterpret_cast<WPARAM>(font_) : reinterpret_cast<WPARAM>(GetStockObject(DEFAULT_GUI_FONT)), FALSE);
        return child;
    };
    activities_ = control(L"BUTTON", WS_TABSTOP, 401);
    status_ = control(L"STATIC", SS_NOPREFIX | SS_CENTERIMAGE | SS_ENDELLIPSIS, 402);
    clock_ = control(L"STATIC", SS_NOPREFIX | SS_CENTERIMAGE | SS_CENTER | SS_ENDELLIPSIS, 403);
    inspector_ = control(L"BUTTON", WS_TABSTOP, 404);
    close_ = control(L"BUTTON", WS_TABSTOP, 405);
    if (!activities_ || !status_ || !clock_ || !inspector_ || !close_) return false;
    layout_controls(dpi);
    labels();
    return true;
}

void TopBar::layout_controls(unsigned dpi) {
    const auto px = [dpi](int value) { return MulDiv(value, dpi, 96); };
    const int width = placement_.right - placement_.left;
    const auto move = [&](HWND child, int x, int w) { MoveWindow(child, x, px(6), w, px(30), TRUE); };
    move(activities_, px(8), px(110));
    move(status_, px(130), px(163));
    move(clock_, px(298), width - px(524));
    move(inspector_, width - px(221), px(128));
    move(close_, width - px(86), px(78));
}

void TopBar::labels() {
    SetWindowTextW(window_, spanish_ ? L"GWinNOME · Barra superior" : L"GWinNOME · Top Bar");
    SetWindowTextW(activities_, spanish_ ? L"Actividades" : L"Activities");
    SetWindowTextW(inspector_, spanish_ ? L"Inspector de sesión" : L"Session Inspector");
    SetWindowTextW(close_, spanish_ ? L"Cerrar barra" : L"Close bar");
    SetWindowTextW(status_, native_ ? (spanish_ ? L"Borde reservado" : L"Reserved edge") :
        limited_ ? (spanish_ ? L"Observación limitada" : L"Limited observation") :
        (spanish_ ? L"Observación activa" : L"Observation active"));
}

bool TopBar::clock() {
    KillTimer(window_, clock_timer);
    SYSTEMTIME now{};
    GetLocalTime(&now);
    std::array<wchar_t, 128> date{}, time{};
    const auto locale = spanish_ ? L"es-EC" : L"en-US";
    const bool formatted = GetDateFormatEx(locale, DATE_SHORTDATE, &now, nullptr, date.data(),
        static_cast<int>(date.size()), nullptr) && GetTimeFormatEx(locale, TIME_NOSECONDS, &now, nullptr,
        time.data(), static_cast<int>(time.size()));
    const auto label = formatted ? std::wstring(date.data()) + L"  ·  " + time.data() :
        (spanish_ ? L"Hora no disponible" : L"Time unavailable");
    SetWindowTextW(clock_, label.c_str());
    ++clock_updates_;
    return SetTimer(window_, clock_timer, 60000 - now.wSecond * 1000 - now.wMilliseconds, nullptr) != 0;
}

bool TopBar::keyboard(MSG& msg) {
    if (!window_ || (msg.hwnd != window_ && !IsChild(window_, msg.hwnd))) return false;
    if (msg.message == WM_KEYDOWN && msg.wParam == VK_ESCAPE) { request_close(); return true; }
    if (msg.message == WM_KEYDOWN && msg.wParam == VK_RETURN && !(msg.lParam & (1LL << 30)) &&
        (msg.hwnd == activities_ || msg.hwnd == inspector_ || msg.hwnd == close_)) {
        SendMessageW(msg.hwnd, BM_CLICK, 0, 0);
        return true;
    }
    return IsDialogMessageW(window_, &msg) != FALSE;
}

LRESULT CALLBACK TopBar::procedure(HWND hwnd, UINT msg, WPARAM w, LPARAM l) {
    auto* self = reinterpret_cast<TopBar*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (msg == WM_NCCREATE) {
        self = static_cast<TopBar*>(reinterpret_cast<const CREATESTRUCTW*>(l)->lpCreateParams);
        self->window_ = hwnd;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
    }
    if (msg == WM_NCDESTROY && self) {
        if (self->font_) DeleteObject(std::exchange(self->font_, nullptr));
        if (self->background_) DeleteObject(std::exchange(self->background_, nullptr));
        self->window_ = self->activities_ = self->clock_ = self->status_ = self->inspector_ = self->close_ = nullptr;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
        return DefWindowProcW(hwnd, msg, w, l);
    }
    return self ? self->message(msg, w, l) : DefWindowProcW(hwnd, msg, w, l);
}

LRESULT TopBar::message(UINT msg, WPARAM w, LPARAM l) {
    if (native_) native_(owner_, msg, w, l);
    switch (msg) {
    case WM_CREATE: return create_controls() ? 0 : -1;
    case WM_CLOSE: request_close(); return 0;
    case WM_DPICHANGED: case WM_DISPLAYCHANGE: if (!native_) close(); return 0;
    case WM_SETTINGCHANGE:
        if (w == SPI_SETWORKAREA || w == SPI_SETLOGICALDPIOVERRIDE) { if (!native_) close(); return 0; }
        InvalidateRect(window_, nullptr, TRUE);
        [[fallthrough]];
    case WM_TIMECHANGE:
        if (!clock()) request_close();
        return 0;
    case WM_SYSCOLORCHANGE:
        RedrawWindow(window_, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
        break;
    case WM_TIMER:
        if (w == clock_timer && !clock()) request_close();
        return 0;
    case WM_COMMAND: {
        const auto child = reinterpret_cast<HWND>(l);
        if (!child || HIWORD(w) != BN_CLICKED || GetForegroundWindow() != window_) break;
        if (child == close_) request_close();
        else if (child == activities_) dispatch_(owner_, BarAction::activities, window_);
        else if (child == inspector_) dispatch_(owner_, BarAction::inspector, window_);
        return 0;
    }
    case WM_ERASEBKGND: {
        RECT bounds{};
        GetClientRect(window_, &bounds);
        FillRect(reinterpret_cast<HDC>(w), &bounds, background_ && !contrast() ? background_ : GetSysColorBrush(COLOR_WINDOW));
        return 1;
    }
    case WM_CTLCOLORSTATIC: {
        const auto dc = reinterpret_cast<HDC>(w);
        const bool themed = background_ && !contrast();
        SetBkColor(dc, themed ? RGB(24, 35, 46) : GetSysColor(COLOR_WINDOW));
        SetTextColor(dc, themed ? RGB(234, 241, 247) : GetSysColor(COLOR_WINDOWTEXT));
        return reinterpret_cast<LRESULT>(themed ? background_ : GetSysColorBrush(COLOR_WINDOW));
    }
    }
    return DefWindowProcW(window_, msg, w, l);
}

} // namespace gwin::ui
