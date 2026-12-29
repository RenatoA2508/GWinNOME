#include "overview_host.hpp"

#include <cmath>
#include <windowsx.h>

namespace gwin::ui {
namespace {
using namespace overview;
constexpr wchar_t window_class[] = L"GWinNOME.ActivitiesOverview";
constexpr int first_card = 200, previous_id = 230, next_id = 231, exit_id = 232, status_id = 233;
constexpr UINT_PTR preview_timer = 1;
constexpr UINT preview_refresh = WM_APP + 1;
constexpr auto preview_lease = std::chrono::seconds(60);

const wchar_t* preview_label(previews::Status status, bool spanish) {
    using previews::Status;
    switch (status) {
    case Status::minimized: return spanish ? L"Minimizada" : L"Minimized";
    case Status::restricted: return spanish ? L"Vista restringida" : L"Preview restricted";
    case Status::protection_unknown: return spanish ? L"Protección desconocida" : L"Protection unknown";
    case Status::identity: return spanish ? L"Identidad insuficiente" : L"Identity unverified";
    case Status::stale: return spanish ? L"Fuente obsoleta" : L"Source stale";
    case Status::error: return spanish ? L"Error de miniatura" : L"Thumbnail error";
    case Status::limit: return spanish ? L"Límite de miniaturas" : L"Preview limit";
    case Status::disabled: return spanish ? L"Vista previa inactiva" : L"Preview inactive";
    case Status::linked: return spanish ? L"Miniatura DWM vinculada" : L"DWM thumbnail linked";
    default: return spanish ? L"Vista no disponible" : L"Preview unavailable";
    }
}

std::chrono::microseconds elapsed(Tick since) {
    return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - since);
}

std::wstring label(const Card& card, bool es, bool selected) {
    if (card.visual == Visual::protected_window) return es ? L"Ventana protegida" : L"Protected window";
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
    if (!model_.open(snapshot, display->identity, experimental_previews_ && !snapshot.safe, fixtures_only_))
        return false;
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
    if (experimental_previews_ && !fallback_ && dark_background() &&
        previews_.begin(host_, {snapshot.epoch, snapshot.topology, model_.generation()})) {
        preview_layout_ = true;
        preview_deadline_ = std::chrono::steady_clock::now() + preview_lease;
        layout(page_.number);
        if (!visible()) return false;
    }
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
    if (destroying_) return;
    destroying_ = true;
    if (host_) {
        if (preview_layout_) {
            KillTimer(host_, preview_timer);
            ShowWindow(host_, SW_HIDE);
            previews_.clear();
        }
        DestroyWindow(host_);
    }
    model_.finish();
    destroying_ = false;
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
        RECT bounds{pixel(a.x), pixel(a.y), pixel(a.x + a.width), pixel(a.y + a.height)};
        button.content = {};
        if (preview_layout_ && a.width >= 105 && a.height >= 74) {
            const auto footer = pixel(30);
            const auto edge = pixel(5);
            button.content = {static_cast<int>(bounds.left + edge), static_cast<int>(bounds.top + edge),
                static_cast<int>(bounds.right - edge), static_cast<int>(bounds.bottom - footer - edge)};
            bounds.top = bounds.bottom - footer;
        }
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
            if (!preview_layout_) SetWindowTextW(button.window, button.label.c_str());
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
    if (preview_layout_) {
        InvalidateRect(host_, nullptr, TRUE);
        sync_previews();
    }
}

void OverviewHost::clear_previews() {
    if (!preview_layout_ || destroying_) return;
    KillTimer(host_, preview_timer);
    checking_ = false;
    if (!previews_.clear()) { revoke(); return; }
    preview_status_.fill(previews::Status::disabled);
    announce_previews();
    InvalidateRect(host_, nullptr, FALSE);
}

void OverviewHost::sync_previews(bool allow_new) {
    if (!preview_layout_ || !visible() || destroying_) return;
    if (IsIconic(host_) || !IsWindowVisible(host_) || GetForegroundWindow() != host_ ||
        std::chrono::steady_clock::now() >= preview_deadline_ || !dark_background()) {
        clear_previews();
        return;
    }
    std::array<previews::Request, overview::page_limit> requests{};
    for (size_t i = 0; i < page_.slots.size(); ++i)
        if (buttons_[i].window) requests[i] = {buttons_[i].token, buttons_[i].content};
    windows::DwmPreviews::Statuses next{};
    if (!previews_.update(state_, model_.generation(), std::span(requests).first(page_.slots.size()), next, allow_new)) {
        revoke();
        return;
    }
    for (size_t i = 0; i < page_.slots.size(); ++i)
        if (model_.cards()[page_.slots[i].index].visual == Visual::protected_window)
            next[i] = previews::Status::restricted;
    if (next != preview_status_) {
        preview_status_ = next;
        InvalidateRect(host_, nullptr, FALSE);
    }
    announce_previews();
    const bool active = previews_.metrics().active != 0;
    if (active && !checking_) {
        checking_ = SetTimer(host_, preview_timer, 350, nullptr) != 0;
        if (!checking_) clear_previews();
    } else if (!active && checking_) {
        KillTimer(host_, preview_timer);
        checking_ = false;
    }
}

void OverviewHost::announce_previews() {
    for (size_t i = 0; i < page_.slots.size(); ++i) {
        auto& button = buttons_[i];
        if (!button.window) continue;
        auto label = button.label;
        if (button.content.right > button.content.left) {
            label += L'\n';
            label += preview_label(preview_status_[i], spanish_);
        }
        if (label != button.accessible) {
            button.accessible = std::move(label);
            SetWindowTextW(button.window, button.accessible.c_str());
        }
    }
}

void OverviewHost::paint_content(HDC dc) {
    if (!preview_layout_) return;
    const auto saved = SaveDC(dc);
    if (!saved) return;
    SelectObject(dc, font_ ? font_ : GetStockObject(DEFAULT_GUI_FONT));
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, GetSysColor(COLOR_BTNTEXT));
    for (size_t i = 0; i < page_.slots.size(); ++i) {
        const auto& button = buttons_[i];
        const auto& box = button.content;
        if (!button.window || box.right <= box.left) continue;
        RECT interior{box.left, box.top, box.right, box.bottom};
        const bool selected = model_.selection() == button.token;
        const int edge = MulDiv(5, dpi_, 96);
        RECT frame = interior;
        InflateRect(&frame, edge, edge);
        FillRect(dc, &frame, GetSysColorBrush(selected ? COLOR_HIGHLIGHT : COLOR_BTNFACE));
        FillRect(dc, &interior, GetSysColorBrush(COLOR_BTNFACE));
        if (preview_status_[i] != previews::Status::linked)
            DrawTextW(dc, preview_label(preview_status_[i], spanish_), -1, &interior,
                      DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    }
    RestoreDC(dc, saved);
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
        if (self->preview_layout_) self->previews_.destination_destroyed();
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
        self->preview_status_.fill(previews::Status::disabled);
        self->preview_layout_ = self->checking_ = false;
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
    case WM_SIZE:
        if (w == SIZE_MINIMIZED) clear_previews();
        else layout(page_.number);
        return 0;
    case WM_ACTIVATE:
        if (LOWORD(w) == WA_INACTIVE) clear_previews();
        else if (preview_layout_) PostMessageW(host_, preview_refresh, 0, 0);
        return 0;
    case preview_refresh: sync_previews(); return 0;
    case WM_TIMER:
        if (w == preview_timer && checking_) sync_previews(false);
        return 0;
    case WM_SHOWWINDOW:
        if (!w) clear_previews();
        return 0;
    case WM_LBUTTONUP: {
        const auto x = GET_X_LPARAM(l), y = GET_Y_LPARAM(l);
        const int edge = MulDiv(5, dpi_, 96);
        for (size_t i = 0; i < page_.slots.size(); ++i) {
            const auto& box = buttons_[i].content;
            if (box.right > box.left && x >= box.left - edge && x < box.right + edge &&
                y >= box.top - edge && y < box.bottom + edge) {
                select(i);
                return 0;
            }
        }
        break;
    }
    case WM_DESTROY:
        if (preview_layout_) previews_.clear();
        return 0;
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
        paint_content(BeginPaint(host_, &paint));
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
        auto label = std::wstring_view(button.label);
        if (button.content.right > button.content.left) {
            label = label.substr(0, label.find(L'\n'));
            if (model_.selection() == button.token) label = label.substr(0, label.rfind(L" ("));
        }
        if (fallback_) {
            workspace::Cards win32(true, true);
            win32.draw(item, label, model_.selection() == button.token, dpi_);
        } else renderer_.draw(item, label, model_.selection() == button.token, dpi_);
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
        if (preview_layout_ && !dark_background()) clear_previews();
        if (!host_) return 0;
        RedrawWindow(host_, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
        break;
    case WM_CLOSE: close(); return 0;
    }
    return DefWindowProcW(host_, msg, w, l);
}

} // namespace gwin::ui
