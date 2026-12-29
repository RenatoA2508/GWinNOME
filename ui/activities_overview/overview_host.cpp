#include "overview_host.hpp"

#include <cmath>

namespace gwin::ui {
namespace {
using namespace overview;
constexpr wchar_t window_class[] = L"GWinNOME.ActivitiesOverview";
constexpr int first_card = 200, previous_id = 230, next_id = 231, exit_id = 232, status_id = 233;

std::chrono::microseconds elapsed(Tick since) {
    return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - since);
}

std::wstring label(const Card& card, bool es, bool selected) {
    std::wstring value = card.fixture ? (es ? L"Ventana de prueba" : L"Test window") :
        (es ? L"Ventana" : L"Window");
    if (card.token.instance) value += L" #" + std::to_wstring(card.token.instance);
    if (selected) value += es ? L" (selección)" : L" (selected)";
    if (card.visual == Visual::minimized) value += es ? L"\nMinimizada" : L"\nMinimized";
    else if (card.visual == Visual::uncertain) value += es ? L"\nSin verificar" : L"\nUnverified";
    else if (card.show == Show::maximized) value += es ? L"\nMaximizada" : L"\nMaximized";
    else value += es ? L"\nVentana normal" : L"\nNormal window";
    if (card.disabled) value += es ? L" · Inhabilitada" : L" · Disabled";
    if (card.dialog || card.has_owner) {
        value += card.dialog ? (es ? L"\nDiálogo" : L"\nDialog") :
            (es ? L"\nVentana dependiente" : L"\nOwned window");
        if (card.owner) value += (es ? L" de #" : L" of #") + std::to_wstring(*card.owner);
        if (card.owner_disabled) value += es ? L" · propietaria inhabilitada" : L" · owner disabled";
    }
    switch (card.desktop) {
    case Desktop::current: value += es ? L"\nEscritorio actual" : L"\nCurrent desktop"; break;
    case Desktop::other: value += es ? L"\nOtro escritorio" : L"\nOther desktop"; break;
    case Desktop::restricted: value += es ? L"\nEscritorio restringido" : L"\nDesktop restricted"; break;
    case Desktop::inconsistent: value += es ? L"\nEscritorio incongruente" : L"\nDesktop inconsistent"; break;
    case Desktop::stale: value += es ? L"\nEscritorio obsoleto" : L"\nDesktop stale"; break;
    default: value += es ? L"\nEscritorio desconocido" : L"\nDesktop unknown"; break;
    }
    return value;
}

bool dark_background() {
    HIGHCONTRASTW hc{sizeof(hc), 0, nullptr};
    return SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0) &&
        !(hc.dwFlags & HCF_HIGHCONTRASTON);
}

Rect rectangle(RECT r) {
    return {static_cast<int>(r.left), static_cast<int>(r.top), static_cast<int>(r.right), static_cast<int>(r.bottom)};
}

} // namespace

OverviewHost::~OverviewHost() { close(); }

bool OverviewHost::open(HWND inspector, const Snapshot& snapshot, bool spanish) {
    if (visible()) {
        if (IsIconic(host_)) ShowWindow(host_, SW_RESTORE);
        SetActiveWindow(host_);
        return true;
    }
    if (host_) return false;
    const auto monitor = MonitorFromWindow(inspector, MONITOR_DEFAULTTONULL);
    MONITORINFO info{sizeof(info)};
    if (!monitor || !GetMonitorInfoW(monitor, &info)) return false;
    const auto display = std::ranges::find_if(snapshot.displays, [&](const MonitorView& m) {
        return m.bounds == rectangle(info.rcMonitor) && m.work == rectangle(info.rcWork);
    });
    if (display == snapshot.displays.end()) return false;

    started_ = std::chrono::steady_clock::now();
    if (!model_.open(snapshot, display->identity)) return false;
    metrics_ = {};
    metrics_.project = elapsed(started_);
    monitor_ = display->bounds;
    spanish_ = spanish;
    fallback_ = force_fallback_ || snapshot.safe;
    const auto instance = reinterpret_cast<HINSTANCE>(GetWindowLongPtrW(inspector, GWLP_HINSTANCE));
    WNDCLASSW wc{};
    wc.lpfnWndProc = procedure;
    wc.hInstance = instance;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    wc.lpszClassName = window_class;
    if (!RegisterClassW(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        close();
        return false;
    }
    const auto& work = info.rcWork;
    const auto width = (work.right - work.left) * 9 / 10;
    const auto height = (work.bottom - work.top) * 9 / 10;
    const auto created = std::chrono::steady_clock::now();
    const auto window = CreateWindowExW(WS_EX_CONTROLPARENT, window_class,
        spanish_ ? L"Vista de actividades" : L"Activities Overview",
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, work.left + (work.right - work.left - width) / 2,
        work.top + (work.bottom - work.top - height) / 2, width, height, inspector, nullptr, instance, this);
    metrics_.create = elapsed(created);
    if (!window || !model_.show(model_.generation())) {
        close();
        return false;
    }
    ShowWindow(window, SW_SHOWNORMAL);
    if (!visible()) return false;
    // Initial focus goes to a real control, with no implied selection.
    const auto first = std::ranges::find_if(buttons_, [](const Button& b) { return b.window && b.enabled; });
    SetFocus(first == buttons_.end() ? exit_ : first->window);
    metrics_.ready = elapsed(started_);
    UpdateWindow(window);
    return visible();
}

void OverviewHost::update(const Snapshot& snapshot, bool spanish) {
    if (!host_) return;
    const bool changed = model_.update(snapshot);
    if (model_.lifecycle() == Lifecycle::revoking) { destroy(); return; }
    const bool language_changed = spanish != spanish_;
    if (language_changed) {
        spanish_ = spanish;
        labels();
    }
    if (changed || language_changed) layout(page_.number);
}

void OverviewHost::revoke() {
    model_.revoke();
    destroy();
}

void OverviewHost::close() {
    model_.close();
    destroy();
}

void OverviewHost::destroy() {
    if (host_) DestroyWindow(host_);
    model_.finish();
}

HWND OverviewHost::make_control(const wchar_t* type, DWORD style, int id) {
    const auto instance = reinterpret_cast<HINSTANCE>(GetWindowLongPtrW(host_, GWLP_HINSTANCE));
    const auto child = CreateWindowExW(0, type, L"", WS_CHILD | style, 0, 0, 0, 0, host_,
        reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), instance, nullptr);
    if (child && font_) SendMessageW(child, WM_SETFONT, reinterpret_cast<WPARAM>(font_), FALSE);
    return child;
}

bool OverviewHost::controls() {
    background_ = CreateSolidBrush(RGB(33, 43, 51));
    status_ = make_control(L"STATIC", WS_VISIBLE | SS_NOPREFIX, status_id);
    previous_ = make_control(L"BUTTON", WS_TABSTOP, previous_id);
    next_ = make_control(L"BUTTON", WS_TABSTOP, next_id);
    exit_ = make_control(L"BUTTON", WS_VISIBLE | WS_TABSTOP, exit_id);
    if (!status_ || !previous_ || !next_ || !exit_) return false;
    dpi_ = GetDpiForWindow(host_);
    if (!dpi_) dpi_ = 96;
    font();
    labels();
    return true;
}

void OverviewHost::font() {
    NONCLIENTMETRICSW metrics{};
    metrics.cbSize = sizeof(metrics);
    if (!SystemParametersInfoForDpi(SPI_GETNONCLIENTMETRICS, sizeof(metrics), &metrics, 0, dpi_)) return;
    font_ = CreateFontIndirectW(&metrics.lfMessageFont);
    if (!font_) return;
    for (const auto control : {status_, previous_, next_, exit_})
        SendMessageW(control, WM_SETFONT, reinterpret_cast<WPARAM>(font_), FALSE);
}

void OverviewHost::labels() {
    SetWindowTextW(host_, spanish_ ? L"Vista de actividades" : L"Activities Overview");
    SetWindowTextW(previous_, spanish_ ? L"Página anterior" : L"Previous page");
    SetWindowTextW(next_, spanish_ ? L"Página siguiente" : L"Next page");
    SetWindowTextW(exit_, spanish_ ? L"Salir de actividades" : L"Exit Activities");
}

void OverviewHost::layout(size_t number) {
    if (!exit_) return;
    RECT client{};
    GetClientRect(host_, &client);
    const auto dip = [this](LONG pixels) { return pixels * 96.0 / dpi_; };
    const auto pixel = [this](double n) { return static_cast<int>(std::lround(n * dpi_ / 96.0)); };
    const auto start = std::chrono::steady_clock::now();
    const auto& cards = model_.cards();
    page_ = overview::layout(cards, {0, 32, dip(client.right), dip(client.bottom) - 80}, number);
    if (model_.lifecycle() == Lifecycle::opening) metrics_.layout = elapsed(start);
    metrics_.visible = page_.slots.size();

    const auto prior_focus = GetFocus();
    std::optional<Token> focused_card;
    bool restore_focus{};
    bool reorder{};
    for (size_t i = 0; i < buttons_.size(); ++i) {
        auto& button = buttons_[i];
        const auto* slot = i < page_.slots.size() ? &page_.slots[i] : nullptr;
        const auto* card = slot ? &cards[slot->index] : nullptr;
        if (button.window && (!card || button.token != card->token)) {
            if (prior_focus == button.window) {
                focused_card = button.token;
                restore_focus = true;
                SetFocus(exit_);
            }
            DestroyWindow(button.window);
            button = {};
            reorder = true;
        }
        if (!card) continue;
        const auto& a = slot->area;
        const RECT bounds{pixel(a.x), pixel(a.y), pixel(a.x + a.width), pixel(a.y + a.height)};
        const bool selected = model_.selection() == card->token;
        auto text = label(*card, spanish_, selected);
        const bool fresh = !button.window;
        if (fresh) {
            button.window = make_control(L"BUTTON", BS_OWNERDRAW | WS_TABSTOP, first_card + static_cast<int>(i));
            if (!button.window) continue;
            button.token = card->token;
            reorder = true;
        }
        if (button.enabled != card->selectable || fresh) {
            if (!card->selectable && prior_focus == button.window) SetFocus(exit_);
            EnableWindow(button.window, card->selectable);
            button.enabled = card->selectable;
        }
        if (button.label != text) {
            button.label = std::move(text);
            SetWindowTextW(button.window, button.label.c_str());
            InvalidateRect(button.window, nullptr, FALSE);
        }
        if (!EqualRect(&button.bounds, &bounds)) {
            MoveWindow(button.window, bounds.left, bounds.top, bounds.right - bounds.left,
                       bounds.bottom - bounds.top, TRUE);
            button.bounds = bounds;
        }
        if (fresh) ShowWindow(button.window, SW_SHOWNA);
    }

    if (!EqualRect(&client_, &client)) {
        client_ = client;
        const int bottom = std::max(0L, client.bottom - pixel(42));
        const int right = std::max(0L, client.right - pixel(165));
        MoveWindow(status_, pixel(12), pixel(10), std::max(1L, client.right - pixel(24)), pixel(22), TRUE);
        MoveWindow(previous_, pixel(12), bottom, pixel(132), pixel(30), TRUE);
        MoveWindow(next_, pixel(152), bottom, pixel(132), pixel(30), TRUE);
        MoveWindow(exit_, right, bottom, pixel(153), pixel(30), TRUE);
    }
    if (reorder) {
        // Stable native tab order even when an incompatible token replaces one control.
        for (const auto& button : buttons_) if (button.window)
            SetWindowPos(button.window, HWND_BOTTOM, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        for (auto control : {previous_, next_, exit_})
            SetWindowPos(control, HWND_BOTTOM, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
    const bool paged = page_.count > 1;
    if ((prior_focus == previous_ && (!paged || page_.number == 0)) ||
        (prior_focus == next_ && (!paged || page_.number + 1 >= page_.count))) SetFocus(exit_);
    EnableWindow(previous_, paged && page_.number > 0);
    EnableWindow(next_, paged && page_.number + 1 < page_.count);
    if (paged != ((GetWindowLongPtrW(previous_, GWL_STYLE) & WS_VISIBLE) != 0)) {
        ShowWindow(previous_, paged ? SW_SHOWNA : SW_HIDE);
        ShowWindow(next_, paged ? SW_SHOWNA : SW_HIDE);
    }

    std::wstring status;
    if (cards.empty()) status = spanish_ ? L"Sin ventanas elegibles en el inventario vigente" :
        L"No eligible windows in the current inventory";
    else if (page_.slots.empty()) status = spanish_ ? L"Amplía la ventana para ver las tarjetas" :
        L"Resize the window to see the cards";
    else status = std::to_wstring(cards.size()) + (spanish_ ? L" ventanas · Página " : L" windows · Page ") +
        std::to_wstring(page_.number + 1) + L"/" + std::to_wstring(page_.count);
    if (model_.selection()) {
        status += spanish_ ? L" · Selección local #" : L" · Local selection #";
        status += std::to_wstring(model_.selection()->instance);
    }
    if (status != status_text_) {
        status_text_ = std::move(status);
        SetWindowTextW(status_, status_text_.c_str());
    }
    if (restore_focus && focused_card) {
        const auto it = std::ranges::find(buttons_, *focused_card, &Button::token);
        if (it != buttons_.end() && it->window && it->enabled) SetFocus(it->window);
    }

}

void OverviewHost::focus_card(size_t slot) {
    if (slot < buttons_.size() && buttons_[slot].window && buttons_[slot].enabled)
        SetFocus(buttons_[slot].window);
}

void OverviewHost::select(size_t slot) {
    if (slot >= page_.slots.size()) return;
    if (model_.select(buttons_[slot].token, model_.generation())) {
        focus_card(slot);
        layout(page_.number);
    }
}

void OverviewHost::turn_page(bool next) {
    if ((!next && page_.number == 0) || (next && page_.number + 1 >= page_.count)) return;
    layout(next ? page_.number + 1 : page_.number - 1);
}

bool OverviewHost::keyboard(MSG& message) {
    if (!visible() || (message.hwnd != host_ && !IsChild(host_, message.hwnd))) return false;
    if (message.message == WM_KEYDOWN) {
        const auto key = message.wParam;
        const auto it = std::ranges::find(buttons_, message.hwnd, &Button::window);
        const auto slot = static_cast<size_t>(it - buttons_.begin());
        switch (key) {
        case VK_ESCAPE: close(); return true;
        case VK_F5:
            if (!(message.lParam & (1LL << 30))) dispatch_(owner_, OverviewIntent::refresh);
            return true;
        case VK_RETURN:
            if (it != buttons_.end()) { select(slot); return true; }
            if (message.hwnd == exit_) { close(); return true; }
            if (message.hwnd == previous_ || message.hwnd == next_) {
                turn_page(message.hwnd == next_);
                return true;
            }
            break;
        case VK_LEFT: case VK_UP: case VK_RIGHT: case VK_DOWN:
            if (slot < page_.slots.size()) {
                constexpr Direction directions[]{Direction::left, Direction::up, Direction::right, Direction::down};
                const auto target = navigate(page_, model_.cards(), page_.slots[slot].index, directions[key - VK_LEFT]);
                if (target) {
                    const auto found = std::ranges::find(page_.slots, *target, &Placement::index);
                    select(static_cast<size_t>(found - page_.slots.begin()));
                }
                return true;
            }
            break;
        }
    }
    return IsDialogMessageW(host_, &message) != FALSE;
}

LRESULT CALLBACK OverviewHost::procedure(HWND hwnd, UINT message, WPARAM w, LPARAM l) {
    auto self = reinterpret_cast<OverviewHost*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (message == WM_NCCREATE) {
        self = static_cast<OverviewHost*>(reinterpret_cast<CREATESTRUCTW*>(l)->lpCreateParams);
        self->host_ = hwnd;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
    }
    if (message == WM_NCDESTROY && self) {
        self->renderer_.release();
        if (self->font_) DeleteObject(self->font_);
        if (self->background_) DeleteObject(self->background_);
        self->font_ = nullptr;
        self->background_ = nullptr;
        self->host_ = self->status_ = self->previous_ = self->next_ = self->exit_ = nullptr;
        self->buttons_ = {};
        self->page_ = {};
        self->client_ = {};
        self->status_text_.clear();
        self->model_.close();
        self->model_.finish();
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
        return DefWindowProcW(hwnd, message, w, l);
    }
    return self ? self->message(message, w, l) : DefWindowProcW(hwnd, message, w, l);
}

LRESULT OverviewHost::message(UINT msg, WPARAM w, LPARAM l) {
    switch (msg) {
    case WM_CREATE:
        if (!controls()) return -1;
        layout(0);
        return 0;
    case WM_SIZE: layout(page_.number); return 0;
    case WM_GETMINMAXINFO: {
        auto& minimum = reinterpret_cast<MINMAXINFO*>(l)->ptMinTrackSize;
        minimum = {MulDiv(480, dpi_, 96), MulDiv(270, dpi_, 96)};
        return 0;
    }
    case WM_ERASEBKGND: {
        RECT client{};
        GetClientRect(host_, &client);
        const auto brush = dark_background() ? background_ : nullptr;
        FillRect(reinterpret_cast<HDC>(w), &client, brush ? brush : GetSysColorBrush(COLOR_WINDOW));
        return 1;
    }
    case WM_PAINT: {
        PAINTSTRUCT paint{};
        BeginPaint(host_, &paint);
        EndPaint(host_, &paint);
        if (!metrics_.painted) {
            metrics_.first_paint = elapsed(started_);
            metrics_.painted = true;
        }
        return 0;
    }
    case WM_CTLCOLORSTATIC: {
        const auto dc = reinterpret_cast<HDC>(w);
        const bool themed = background_ && dark_background();
        SetBkColor(dc, themed ? RGB(33, 43, 51) : GetSysColor(COLOR_WINDOW));
        SetTextColor(dc, themed ? RGB(240, 245, 249) : GetSysColor(COLOR_WINDOWTEXT));
        return reinterpret_cast<LRESULT>(themed ? background_ : GetSysColorBrush(COLOR_WINDOW));
    }
    case WM_DRAWITEM: {
        const auto& item = *reinterpret_cast<DRAWITEMSTRUCT*>(l);
        if (w < first_card || w >= first_card + buttons_.size()) break;
        const auto& button = buttons_[w - first_card];
        if (item.hwndItem != button.window || !button.window) break;
        SelectObject(item.hDC, font_ ? font_ : GetStockObject(DEFAULT_GUI_FONT));
        if (fallback_) {
            workspace::Cards win32(true, true);
            win32.draw(item, button.label, model_.selection() == button.token, dpi_);
        } else renderer_.draw(item, button.label, model_.selection() == button.token, dpi_);
        if (!metrics_.drew) metrics_.first_draw = elapsed(started_);
        metrics_.drew = true;
        metrics_.accelerated = !fallback_ && renderer_.accelerated();
        return TRUE;
    }
    case WM_COMMAND: {
        if (HIWORD(w) != BN_CLICKED || !l || !visible()) break;
        const auto id = LOWORD(w);
        const auto button = reinterpret_cast<HWND>(l);
        if (id == exit_id && button == exit_) close();
        else if (id == previous_id && button == previous_) turn_page(false);
        else if (id == next_id && button == next_) turn_page(true);
        else if (id >= first_card && id < first_card + buttons_.size() &&
                 button == buttons_[id - first_card].window) select(id - first_card);
        return 0;
    }
    case WM_EXITSIZEMOVE: {
        MONITORINFO info{sizeof(info)};
        const auto monitor = MonitorFromWindow(host_, MONITOR_DEFAULTTONULL);
        if (!monitor || !GetMonitorInfoW(monitor, &info) || rectangle(info.rcMonitor) != monitor_)
            revoke();
        return 0;
    }
    case WM_DPICHANGED:
        if (visible()) {
            revoke();
            dispatch_(owner_, OverviewIntent::topology);
        }
        return 0;
    case WM_SYSCOLORCHANGE: case WM_THEMECHANGED:
        RedrawWindow(host_, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
        break;
    case WM_CLOSE: close(); return 0;
    }
    return DefWindowProcW(host_, msg, w, l);
}

} // namespace gwin::ui
