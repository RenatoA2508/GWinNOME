#include "overview_controller.hpp"
#include "edit_field.hpp"
#include "platform/windows/observation.hpp"

#include <cmath>
#include <windowsx.h>

namespace gwin::ui {
namespace {
using namespace overview;
constexpr wchar_t window_class[] = L"GWinNOME.ActivitiesOverview";
constexpr int first_card = 200, previous_id = 230, next_id = 231, exit_id = 232, status_id = 233,
    evaluate_id = 234, assessment_id = 235, activate_id = 236, applications_id = 237, search_id = 238;
// FavoritesDash shares this HWND and owns control IDs 240–245.
constexpr int workspace_status_id = 260, workspace_previous_id = 261, workspace_next_id = 262,
    first_workspace = 263, empty_view_id = 268, workspace_strip_height = 56;
constexpr UINT show_search = WM_APP + 19;
constexpr UINT dash_capture = WM_APP + 20;
constexpr UINT_PTR preview_timer = 1;
constexpr UINT preview_refresh = WM_APP + 1;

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
    if (card.desktop == Desktop::other) {
        value += es ? L"\nOtro escritorio · Tarjeta estática" : L"\nOther desktop · Static card";
        if (card.visual == Visual::minimized) value += es ? L"\nMinimizada" : L"\nMinimized";
        return value;
    }
    if (card.visual == Visual::minimized) value += es ? L"\nMinimizada" : L"\nMinimized";
    else if (card.visual == Visual::uncertain) value += es ? L"\nSin verificar" : L"\nUnverified";
    else if (card.show == Show::maximized) value += es ? L"\nMaximizada" : L"\nMaximized";
    else value += es ? L"\nVentana normal" : L"\nNormal window";
    if (card.disabled) value += es ? L" · Inhabilitada" : L" · Disabled";
    if (!card.monitor) value += es ? L"\nMonitor desconocido" : L"\nUnknown monitor";
    if (card.dialog || card.has_owner) {
        value += card.dialog ? (es ? L"\nDiálogo" : L"\nDialog") :
            (es ? L"\nVentana dependiente" : L"\nOwned window");
        if (card.owner) value += (es ? L" de #" : L" of #") + std::to_wstring(*card.owner);
        if (card.owner_disabled) value += es ? L" · propietaria inhabilitada" : L" · owner disabled";
    }
    switch (card.desktop) {
    case Desktop::current: value += es ? L"\nEscritorio actual" : L"\nCurrent desktop"; break;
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

OverviewHost::~OverviewHost() { destroy(); }

bool OverviewHost::create(HWND inspector) {
    preview_layout_ &= dark_background();
    preview_status_.fill(previews::Status::disabled);
    const auto instance = reinterpret_cast<HINSTANCE>(GetWindowLongPtrW(inspector, GWLP_HINSTANCE));
    WNDCLASSW wc{};
    wc.lpfnWndProc = procedure;
    wc.hInstance = instance;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    wc.lpszClassName = window_class;
    if (!RegisterClassW(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) return false;
    const auto& work = display_.work;
    const auto width = MulDiv(work.right - work.left, 9, 10);
    const auto height = MulDiv(work.bottom - work.top, 9, 10);
    const auto created = std::chrono::steady_clock::now();
    const auto window = CreateWindowExW(WS_EX_CONTROLPARENT, window_class,
        spanish_ ? L"Vista de actividades" : L"Activities Overview",
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, work.left + (work.right - work.left - width) / 2,
        work.top + (work.bottom - work.top - height) / 2, width, height, inspector, nullptr, instance, this);
    metrics_.create = elapsed(created);
    return window && placement_current();
}

bool OverviewHost::placement_current() const {
    const auto monitor = MonitorFromWindow(host_, MONITOR_DEFAULTTONULL);
    MONITORINFO info{sizeof(info)};
    return monitor && GetMonitorInfoW(monitor, &info) && rectangle(info.rcMonitor) == display_.bounds &&
        rectangle(info.rcWork) == display_.work && GetDpiForWindow(host_) == dpi_ && dpi_ == display_.dpi &&
        ((info.dwFlags & MONITORINFOF_PRIMARY) != 0) == display_.primary;
}

bool OverviewHost::visible() const { return host_ && !destroying_ && owner_.visible(); }
bool OverviewHost::available() const { return visible() && IsWindowVisible(host_) && !IsIconic(host_); }

void OverviewHost::destroy() {
    if (!host_ || destroying_) return;
    destroying_ = true;
    if (checking_) KillTimer(host_, preview_timer);
    ShowWindow(host_, SW_HIDE);
    DestroyWindow(host_);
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
    applications_ = make_control(L"BUTTON", WS_VISIBLE | WS_TABSTOP, applications_id);
    search_label_ = make_control(L"STATIC", WS_VISIBLE | SS_NOPREFIX, 0);
    search_ = make_control(edit_field_class(), WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL, search_id);
    workspace_status_ = make_control(L"STATIC", WS_VISIBLE | SS_NOPREFIX | SS_ENDELLIPSIS, workspace_status_id);
    workspace_previous_ = make_control(L"BUTTON", WS_TABSTOP | BS_MULTILINE, workspace_previous_id);
    workspace_next_ = make_control(L"BUTTON", WS_TABSTOP | BS_MULTILINE, workspace_next_id);
    empty_view_ = make_control(L"STATIC", SS_CENTER | SS_NOPREFIX, empty_view_id);
    if (!workspace_status_ || !workspace_previous_ || !workspace_next_ || !empty_view_) return false;
    for (size_t i = 0; i < workspaces_.size(); ++i) {
        workspaces_[i].window = make_control(L"BUTTON",
            WS_TABSTOP | BS_RADIOBUTTON | BS_PUSHLIKE | BS_MULTILINE, first_workspace + static_cast<int>(i));
        if (!workspaces_[i].window) return false;
    }
    if (owner_.interaction_) {
        evaluate_ = make_control(L"BUTTON", WS_VISIBLE | WS_TABSTOP, evaluate_id);
        if (!evaluate_) return false;
    }
    if (owner_.pilot_) {
        activate_ = make_control(L"BUTTON", WS_VISIBLE | WS_TABSTOP, activate_id);
        if (!activate_) return false;
    }
    if (evaluate_ || activate_) {
        assessment_ = make_control(L"STATIC", WS_VISIBLE | SS_NOPREFIX, assessment_id);
        if (!assessment_) return false;
    }
    if (!status_ || !previous_ || !next_ || !exit_ || !applications_ || !search_ || !search_label_) return false;
    if (dash_ && !dash_->create(host_, applications_)) return false;
    initialize_edit_field(search_, catalog::query_limit);
    if (!SetWindowSubclass(search_, search_control, 1, reinterpret_cast<DWORD_PTR>(this))) return false;
    const bool enabled = !owner_.state_.snapshot()->safe;
    EnableWindow(applications_, enabled);
    EnableWindow(search_, enabled);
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
    for (const auto control : {status_, previous_, next_, evaluate_, assessment_, activate_, applications_, exit_, search_label_, search_})
        if (control) SendMessageW(control, WM_SETFONT, reinterpret_cast<WPARAM>(font_), FALSE);
    for (const auto control : {workspace_status_, workspace_previous_, workspace_next_, empty_view_})
        SendMessageW(control, WM_SETFONT, reinterpret_cast<WPARAM>(font_), FALSE);
    for (const auto& button : workspaces_) SendMessageW(button.window, WM_SETFONT, reinterpret_cast<WPARAM>(font_), FALSE);
    if (dash_) dash_->font(font_);
}

void OverviewHost::labels() {
    SetWindowTextW(host_, spanish_ ? L"Vista de actividades" : L"Activities Overview");
    SetWindowTextW(previous_, spanish_ ? L"Página anterior" : L"Previous page");
    SetWindowTextW(next_, spanish_ ? L"Página siguiente" : L"Next page");
    if (evaluate_) SetWindowTextW(evaluate_, spanish_ ? L"Evaluar activación (F8)" : L"Assess activation (F8)");
    if (activate_) SetWindowTextW(activate_, spanish_ ? L"Activar ventana" : L"Activate window");
    SetWindowTextW(exit_, spanish_ ? L"Salir de actividades" : L"Exit Activities");
    SetWindowTextW(applications_, spanish_ ? L"Aplicaciones" : L"Applications");
    SetWindowTextW(search_label_, spanish_ ? L"Buscar" : L"Search");
    SetWindowTextW(workspace_previous_, spanish_ ? L"Grupo anterior" : L"Previous group");
    SetWindowTextW(workspace_next_, spanish_ ? L"Grupo siguiente" : L"Next group");
    SetWindowTextW(empty_view_, spanish_ ? L"No se observaron tarjetas elegibles para esta vista en este monitor." :
        L"No eligible cards were observed for this view on this monitor.");
    if (dash_ && visible()) owner_.sync_dash();
}

void OverviewHost::layout_workspaces(RECT client) {
    const auto groups = owner_.model_.groups();
    const auto selected = owner_.model_.selected_group();
    const auto selection = std::ranges::find(groups, selected, &Group::key);
    if (selection == groups.end()) return;
    const auto selected_index = static_cast<size_t>(selection - groups.begin());
    const auto px = [this](int value) { return MulDiv(value, dpi_, 96); };
    const int width = client.right - px(24);
    const int navigation = groups.size() > 1 ? px(72) : 0;
    const int gap = px(6);
    const int strip = std::max(1, width - (navigation ? 2 * (navigation + gap) : 0));
    const auto capacity = static_cast<size_t>(std::max(1, (strip + gap) / (px(150) + gap)));
    const auto count = std::min({capacity, workspaces_.size(), groups.size()});
    const auto first = std::min(selected_index - selected_index % count, groups.size() - count);
    const auto gap_count = static_cast<int>(count - 1);
    const int button_width = std::max(1, (strip - gap_count * gap) / static_cast<int>(count));
    const int x = px(12) + (navigation ? navigation + gap : 0);
    const int y = px(51);
    const int height = px(34);
    const auto prior_focus = GetFocus();
    bool restore_focus = (prior_focus == workspace_previous_ && !selected_index) ||
        (prior_focus == workspace_next_ && selected_index + 1 == groups.size());

    const bool geometry_changed = client.right != client_.right;
    if (geometry_changed) MoveWindow(workspace_status_, px(12), px(32), std::max(1, width), px(19), TRUE);
    if (navigation && (geometry_changed || !(GetWindowLongPtrW(workspace_previous_, GWL_STYLE) & WS_VISIBLE))) {
        MoveWindow(workspace_previous_, px(12), y, navigation, height, TRUE);
        MoveWindow(workspace_next_, client.right - px(12) - navigation, y, navigation, height, TRUE);
    }
    if (static_cast<bool>(navigation) != ((GetWindowLongPtrW(workspace_previous_, GWL_STYLE) & WS_VISIBLE) != 0)) {
        ShowWindow(workspace_previous_, navigation ? SW_SHOWNA : SW_HIDE);
        ShowWindow(workspace_next_, navigation ? SW_SHOWNA : SW_HIDE);
    }
    EnableWindow(workspace_previous_, selected_index != 0);
    EnableWindow(workspace_next_, selected_index + 1 < groups.size());

    for (size_t i = 0; i < workspaces_.size(); ++i) {
        auto& button = workspaces_[i];
        if (i >= count) {
            if (button.key) {
                restore_focus |= prior_focus == button.window;
                ShowWindow(button.window, SW_HIDE);
                button.key.reset();
            }
            continue;
        }
        const auto& group = groups[first + i];
        const bool was_visible = button.key.has_value();
        restore_focus |= prior_focus == button.window && button.key != group.key;
        button.key = group.key;
        std::wstring caption;
        if (group.key.kind == GroupKind::local) caption = spanish_ ? L"Vista general" : L"Overview";
        else if (group.key.kind == GroupKind::current_without_id)
            caption = spanish_ ? L"Escritorio actual\nSin identificador" : L"Current desktop\nID unavailable";
        else if (group.active) caption = spanish_ ? L"Escritorio actual" : L"Current desktop";
        else caption = (spanish_ ? L"Otro escritorio\nobservado #" : L"Other observed\ndesktop #") +
            std::to_wstring(group.key.id);
        if (caption != button.label) {
            button.label = std::move(caption);
            SetWindowTextW(button.window, button.label.c_str());
        }
        const bool checked = group.key == selected;
        if (button.checked != checked) {
            button.checked = checked;
            SendMessageW(button.window, BM_SETCHECK, checked ? BST_CHECKED : BST_UNCHECKED, 0);
        }
        const int left = x + static_cast<int>(i) * (button_width + gap);
        const RECT bounds{left, y, left + button_width, y + height};
        if (!EqualRect(&bounds, &button.bounds)) {
            button.bounds = bounds;
            MoveWindow(button.window, left, y, button_width, height, TRUE);
        }
        if (!was_visible) ShowWindow(button.window, SW_SHOWNA);
    }
    std::wstring status = spanish_ ? L"Solo cambia la vista" : L"Changes view only";
    if (owner_.model_.workspace_freshness() == Freshness::degraded)
        status += spanish_ ? L" · Identificación parcial de escritorios" : L" · Partial desktop identification";
    const auto active = std::ranges::find(groups, true, &Group::active);
    if (active == groups.end()) status += spanish_ ? L" · Actual sin confirmar" : L" · Current desktop unconfirmed";
    switch (owner_.model_.workspace_provider()) {
    case Provider::pending: status += spanish_ ? L" · Consultando…" : L" · Reading…"; break;
    case Provider::unavailable: status += spanish_ ? L" · Proveedor no disponible" : L" · Provider unavailable"; break;
    case Provider::quarantined: status += spanish_ ? L" · Proveedor en cuarentena" : L" · Provider quarantined"; break;
    case Provider::disabled: status += spanish_ ? L" · Proveedor desactivado" : L" · Provider disabled"; break;
    default:
        switch (owner_.model_.workspace_freshness()) {
        case Freshness::current: status += spanish_ ? L" · Topología sin enumerar" : L" · Topology unenumerated"; break;
        case Freshness::degraded: break;
        case Freshness::stale: case Freshness::withheld:
            status += spanish_ ? L" · Lectura obsoleta" : L" · Reading stale"; break;
        default: status += spanish_ ? L" · Pertenencia desconocida" : L" · Membership unknown"; break;
        }
    }
    if (status != workspace_status_text_) {
        workspace_status_text_ = std::move(status);
        SetWindowTextW(workspace_status_, workspace_status_text_.c_str());
    }
    if (restore_focus && GetActiveWindow() == host_) focus_workspace();
}

bool OverviewHost::layout(size_t number) {
    if (!exit_) return false;
    RECT client{};
    GetClientRect(host_, &client);
    const auto dip = [this](LONG pixels) { return pixels * 96.0 / dpi_; };
    const auto pixel = [this](double n) { return static_cast<int>(std::lround(n * dpi_ / 96.0)); };
    const auto start = std::chrono::steady_clock::now();
    const auto cards = owner_.model_.cards(display_.identity);
    const int reserved = (activate_ ? 114 : 80) + (dash_ ? FavoritesDash::height : 0);
    const int cards_bottom = std::max(0, static_cast<int>(client.bottom) - pixel(reserved));
    const int cards_top = 32 + workspace_strip_height;
    page_ = overview::layout(cards, {0, static_cast<double>(cards_top), dip(client.right),
                                    dip(cards_bottom) - cards_top}, number);
    layout_workspaces(client);
    if (owner_.model_.lifecycle() == Lifecycle::opening) metrics_.layout = elapsed(start);
    metrics_.visible = page_.slots.size();

    const auto prior_focus = GetFocus();
    std::optional<Token> focused_card;
    bool restore_focus{};
    bool reorder = client_.right == 0;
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
        button.card = bounds;
        button.content = {};
        if (preview_layout_ && card->desktop != Desktop::other && a.width >= 105 && a.height >= 74) {
            const auto footer = pixel(30);
            const auto edge = pixel(5);
            button.content = {static_cast<int>(bounds.left + edge), static_cast<int>(bounds.top + edge),
                static_cast<int>(bounds.right - edge), static_cast<int>(bounds.bottom - footer - edge)};
            bounds.top = bounds.bottom - footer;
        }
        const bool selected = owner_.model_.selection() == card->token;
        auto text = label(*card, spanish_, selected);
        const bool fresh = !button.window;
        if (fresh) {
            button.window = make_control(L"BUTTON", BS_OWNERDRAW | WS_TABSTOP, first_card + static_cast<int>(i));
            if (!button.window) return false;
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
        const auto search_width = std::clamp(client.right / 4, static_cast<LONG>(pixel(95)), static_cast<LONG>(pixel(300)));
        const auto search_left = std::max(0L, client.right - pixel(144) - search_width);
        MoveWindow(status_, pixel(12), pixel(10), std::max(1L, search_left - pixel(80)), pixel(22), TRUE);
        MoveWindow(search_label_, std::max(0L, search_left - pixel(59)), pixel(10), pixel(54), pixel(22), TRUE);
        MoveWindow(search_, search_left, pixel(5), search_width, pixel(26), TRUE);
        const int empty_top = pixel(cards_top + 12);
        MoveWindow(empty_view_, pixel(12), empty_top,
                   std::max(1L, client.right - pixel(24)), std::clamp(cards_bottom - empty_top, 0, pixel(42)), TRUE);
        if (dash_) {
            owner_.grid_.dash_selection_changed();
            dash_->layout(client.right, cards_bottom, dpi_);
            if (visible()) owner_.sync_dash();
        } else MoveWindow(applications_, std::max(0L, client.right - pixel(134)), pixel(5), pixel(122), pixel(30), TRUE);
        MoveWindow(previous_, pixel(12), bottom, pixel(132), pixel(30), TRUE);
        MoveWindow(next_, pixel(152), bottom, pixel(132), pixel(30), TRUE);
        MoveWindow(exit_, right, bottom, pixel(153), pixel(30), TRUE);
        if (assessment_) {
            const int row = std::max(0L, client.bottom - pixel(activate_ ? 111 : 77));
            if (evaluate_) MoveWindow(evaluate_, pixel(12), row, pixel(178), pixel(29), TRUE);
            if (activate_) MoveWindow(activate_, pixel(evaluate_ ? 200 : 12), row, pixel(178), pixel(29), TRUE);
            const int left = pixel(activate_ ? 12 : 200);
            MoveWindow(assessment_, left, row + pixel(activate_ ? 34 : 0),
                       std::max(1L, client.right - left - pixel(12)), pixel(33), TRUE);
        }
    }
    if (reorder) {
        // Stable native tab order even when an incompatible token replaces one control.
        for (const auto& button : buttons_) if (button.window)
            SetWindowPos(button.window, HWND_BOTTOM, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        SetWindowPos(workspace_previous_, HWND_BOTTOM, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        for (const auto& button : workspaces_)
            SetWindowPos(button.window, HWND_BOTTOM, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        SetWindowPos(workspace_next_, HWND_BOTTOM, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        for (auto control : {previous_, next_, evaluate_, activate_, applications_, search_label_, search_})
            if (control) SetWindowPos(control, HWND_BOTTOM, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        if (dash_) dash_->tab_order();
        SetWindowPos(exit_, HWND_BOTTOM, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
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
    if (cards.empty()) status = spanish_ ? L"Sin ventanas elegibles en este monitor" :
        L"No eligible windows on this monitor";
    else if (page_.slots.empty()) status = spanish_ ? L"Amplía la ventana para ver las tarjetas" :
        L"Resize the window to see the cards";
    else status = std::to_wstring(cards.size()) + (spanish_ ? L" ventanas · Página " : L" windows · Page ") +
        std::to_wstring(page_.number + 1) + L"/" + std::to_wstring(page_.count);
    if (owner_.model_.selection()) {
        status += spanish_ ? L" · Selección local #" : L" · Local selection #";
        status += std::to_wstring(owner_.model_.selection()->instance);
    }
    if (status != status_text_) {
        status_text_ = std::move(status);
        SetWindowTextW(status_, status_text_.c_str());
    }
    if (cards.empty() != ((GetWindowLongPtrW(empty_view_, GWL_STYLE) & WS_VISIBLE) != 0))
        ShowWindow(empty_view_, cards.empty() ? SW_SHOWNA : SW_HIDE);
    if (restore_focus && focused_card) {
        const auto it = std::ranges::find(buttons_, *focused_card, &Button::token);
        if (it != buttons_.end() && it->window && it->enabled) SetFocus(it->window);
    }
    if (preview_layout_) {
        InvalidateRect(host_, nullptr, TRUE);
        announce_previews();
    }
    return true;
}

bool OverviewHost::relayout(size_t number) {
    if (!layout(number)) { owner_.revoke(); return false; }
    sync_previews();
    return visible();
}

void OverviewHost::clear_previews() {
    if (!preview_layout_ || destroying_ || owner_.retiring_) return;
    if (checking_) KillTimer(host_, preview_timer);
    checking_ = false;
    if (!owner_.unbind_previews(*this)) { owner_.revoke(); return; }
    if (std::ranges::none_of(preview_status_, [](auto status) { return status != previews::Status::disabled; })) return;
    preview_status_.fill(previews::Status::disabled);
    announce_previews();
    InvalidateRect(host_, nullptr, FALSE);
}

void OverviewHost::sync_previews(bool allow_new) {
    if (!preview_layout_ || !visible() || destroying_) return;
    const auto selected = owner_.model_.selected_group();
    const auto groups = owner_.model_.groups();
    const auto group = std::ranges::find(groups, selected, &Group::key);
    const bool other = selected.kind == GroupKind::observed && (group == groups.end() || !group->active);
    if (other || !available() || GetForegroundWindow() != host_ || !dark_background()) {
        clear_previews();
        return;
    }
    if (!placement_current()) {
        owner_.topology_changed();
        return;
    }
    if (!owner_.bind_previews(*this)) {
        if (!visible()) return;
        clear_previews();
        return;
    }
    std::array<previews::Request, overview::page_limit> requests{};
    const auto cards = owner_.model_.cards(display_.identity);
    for (size_t i = 0; i < page_.slots.size(); ++i) {
        const auto& card = cards[page_.slots[i].index];
        if (buttons_[i].window && card.monitor && card.desktop != Desktop::other)
            requests[i] = {buttons_[i].token, buttons_[i].content};
    }
    windows::DwmPreviews::Statuses next{};
    if (!owner_.updating_previews(*this, std::span(requests).first(page_.slots.size()), next, allow_new)) {
        owner_.revoke();
        return;
    }
    for (size_t i = 0; i < page_.slots.size(); ++i)
        if (cards[page_.slots[i].index].visual == Visual::protected_window)
            next[i] = previews::Status::restricted;
    if (next != preview_status_) {
        preview_status_ = next;
        InvalidateRect(host_, nullptr, FALSE);
    }
    announce_previews();
    const bool active = owner_.previews_.metrics().active != 0;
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
        const bool selected = owner_.model_.selection() == button.token;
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
    if (navigable(slot)) SetFocus(buttons_[slot].window);
}

void OverviewHost::focus_edge(bool backwards) {
    if (const auto control = tab_edge(backwards)) SetFocus(control);
}

HWND OverviewHost::tab_edge(bool backwards) const {
    // The always-enabled Exit button is last in the native tab order.
    return backwards ? exit_ : GetNextDlgTabItem(host_, exit_, FALSE);
}

bool OverviewHost::navigable(size_t slot) const {
    return slot < page_.slots.size() && buttons_[slot].window && buttons_[slot].enabled;
}

std::optional<Point> OverviewHost::center(HWND control) const {
    const auto card = std::ranges::find(buttons_, control, &Button::window);
    if (card != buttons_.end()) {
        POINT origin{};
        if (!ClientToScreen(host_, &origin)) return {};
        return Point{origin.x + (static_cast<double>(card->card.left) + card->card.right) / 2,
                     origin.y + (static_cast<double>(card->card.top) + card->card.bottom) / 2};
    }
    RECT rect{};
    if (!GetWindowRect(control, &rect)) return {};
    return Point{(static_cast<double>(rect.left) + rect.right) / 2,
                 (static_cast<double>(rect.top) + rect.bottom) / 2};
}

void OverviewHost::turn_page(bool next) {
    if ((!next && page_.number == 0) || (next && page_.number + 1 >= page_.count)) return;
    relayout(next ? page_.number + 1 : page_.number - 1);
}

void OverviewHost::focus_workspace() {
    const auto selected = owner_.model_.selected_group();
    const auto button = std::ranges::find(workspaces_, std::optional{selected}, &WorkspaceButton::key);
    if (button != workspaces_.end()) SetFocus(button->window);
}

void OverviewHost::step_workspace(WPARAM key, std::optional<GroupKey> from) {
    const auto groups = owner_.model_.groups();
    auto group = std::ranges::find(groups, from.value_or(owner_.model_.selected_group()), &Group::key);
    if (group == groups.end()) return;
    if (key == VK_HOME) group = groups.begin();
    else if (key == VK_END) group = groups.end() - 1;
    else if (key == VK_LEFT && group != groups.begin()) --group;
    else if (key == VK_RIGHT && group + 1 != groups.end()) ++group;
    if (group->key == owner_.model_.selected_group()) focus_workspace();
    else owner_.select_workspace(*this, group->key);
}

void OverviewHost::dash_context(FavoritesDash::Removal target) {
    auto& owner = owner_;
    const auto window = host_;
    const auto generation = owner.model_.generation();
    RECT anchor{};
    if (owner.dash_menu_ || owner.grid_host_ || !available() || GetForegroundWindow() != window ||
        !windows::readable_session() || !dash_->focused() || dash_->removal(owner.library_) != target ||
        !dash_->removal_anchor(anchor)) return;
    const auto menu = CreatePopupMenu();
    if (!menu) return;
    constexpr UINT remove_favorite = 1;
    if (!AppendMenuW(menu, MF_STRING, remove_favorite, spanish_ ? L"Quitar de favoritos" : L"Remove from favorites")) {
        DestroyMenu(menu);
        return;
    }
    owner.grid_.dash_selection_changed();
    owner.dash_menu_ = window;
    TPMPARAMS placement{sizeof(placement), anchor};
    const auto command = TrackPopupMenuEx(menu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_WORKAREA,
                                          anchor.left, anchor.bottom, window, &placement);
    DestroyMenu(menu);
    owner.dash_menu_ = nullptr;
    if (owner.visible() && owner.model_.generation() == generation && command == remove_favorite)
        owner.grid_.remove_dash_favorite(target.generation, target.identity);
    owner.foreground_changed();
}

bool OverviewHost::keyboard(MSG& message) {
    if (!visible() || (message.hwnd != host_ && !IsChild(host_, message.hwnd))) return false;
    if (dash_ && !owner_.grid_host_) {
        const auto key_down = message.message == WM_KEYDOWN || message.message == WM_SYSKEYDOWN;
        if (key_down && message.wParam == VK_ESCAPE && dash_->cancel_context()) return true;
        if (key_down || message.message == WM_LBUTTONDOWN || message.message == WM_LBUTTONDBLCLK)
            dash_->cancel_context();
        if (dash_->dragging() && message.message == WM_KEYDOWN && message.wParam == VK_ESCAPE) {
            dash_->cancel_drag();
            return true;
        }
        if (dash_->keyboard_target(message.hwnd)) {
            if (message.message == WM_LBUTTONDOWN) dash_double_ = false;
            if (message.message == WM_LBUTTONDBLCLK && dash_->recent_drag()) {
                dash_double_ = false;
                auto down = message;
                down.message = WM_LBUTTONDOWN;
                DispatchMessageW(&down);
                return true;
            }
            if (message.message == WM_LBUTTONDBLCLK) dash_double_ = true;
            if (key_down && (message.wParam == VK_APPS ||
                (message.wParam == VK_F10 && GetKeyState(VK_SHIFT) < 0))) {
                if (!(message.lParam & (1LL << 30)))
                    if (const auto target = dash_->removal(owner_.library_)) dash_context(*target);
                return true;
            }
            if (message.message == WM_KEYDOWN && GetKeyState(VK_CONTROL) < 0 &&
                (message.wParam == VK_LEFT || message.wParam == VK_RIGHT)) {
                if (const auto move = dash_->key_move(owner_.library_, message.wParam == VK_LEFT ? -1 : 1))
                    owner_.grid_.move_favorite(move->generation, move->from, move->to);
                return true;
            }
        }
        if (owner_.grid_.dash_input(message)) return true;
    }
    if (message.message == WM_CHAR && message.hwnd != search_ && message.wParam > 32 && message.wParam < 0xd800 &&
        message.wParam != 127 && IsWindowEnabled(search_) && GetForegroundWindow() == host_ &&
        GetKeyState(VK_CONTROL) >= 0 && GetKeyState(VK_MENU) >= 0) {
        SetFocus(search_);
        SendMessageW(search_, WM_CHAR, message.wParam, message.lParam);
        return true;
    }
    if (activate_ && message.hwnd == activate_) {
        const bool mouse = message.message == WM_LBUTTONUP;
        const bool space = message.message == WM_KEYUP && message.wParam == VK_SPACE && GetFocus() == activate_;
        if (mouse || space) {
            INPUT_MESSAGE_SOURCE source{};
            activation_input_ = GetCurrentInputMessageSource(&source) && source.originId == IMO_HARDWARE &&
                (space ? source.deviceType == IMDT_KEYBOARD :
                 source.deviceType == IMDT_MOUSE || source.deviceType == IMDT_TOUCH || source.deviceType == IMDT_TOUCHPAD);
            DispatchMessageW(&message);
            activation_input_ = false;
            return true;
        }
    }
    if (message.message == WM_KEYDOWN) {
        const auto key = message.wParam;
        const auto it = std::ranges::find(buttons_, message.hwnd, &Button::window);
        const auto slot = static_cast<size_t>(it - buttons_.begin());
        const auto workspace = std::ranges::find(workspaces_, message.hwnd, &WorkspaceButton::window);
        if (workspace != workspaces_.end() && workspace->key) {
            if (key == VK_RETURN) {
                owner_.select_workspace(*this, *workspace->key);
                return true;
            }
            if (key == VK_LEFT || key == VK_RIGHT || key == VK_HOME || key == VK_END) {
                step_workspace(key, workspace->key);
                return true;
            }
        }
        switch (key) {
        case VK_ESCAPE:
            if (message.hwnd == search_ && composing_) return false;
            owner_.close();
            return true;
        case VK_F5:
            if (!(message.lParam & (1LL << 30))) owner_.notify(OverviewIntent::refresh);
            return true;
        case VK_F8:
            if (!evaluate_) break;
            if (!(message.lParam & (1LL << 30))) owner_.notify(OverviewIntent::evaluate);
            return true;
        case VK_TAB:
            if (owner_.tab(*this, message.hwnd, GetKeyState(VK_SHIFT) < 0)) return true;
            if (message.hwnd == search_) {
                if (const auto next = GetNextDlgTabItem(host_, search_, GetKeyState(VK_SHIFT) < 0)) SetFocus(next);
                return true;
            }
            break;
        case VK_RETURN:
            if (it != buttons_.end()) { owner_.select(*this, slot); return true; }
            if (message.hwnd == applications_) {
                if (!(message.lParam & (1LL << 30))) owner_.open_applications(*this);
                return true;
            }
            if (activate_ && message.hwnd == activate_) return true;
            if (evaluate_ && message.hwnd == evaluate_) {
                if (!(message.lParam & (1LL << 30))) owner_.notify(OverviewIntent::evaluate);
                return true;
            }
            if (message.hwnd == exit_) { owner_.close(); return true; }
            if (message.hwnd == previous_ || message.hwnd == next_) {
                turn_page(message.hwnd == next_);
                return true;
            }
            if (message.hwnd == workspace_previous_ || message.hwnd == workspace_next_) {
                step_workspace(message.hwnd == workspace_next_ ? VK_RIGHT : VK_LEFT);
                return true;
            }
            break;
        case VK_LEFT: case VK_UP: case VK_RIGHT: case VK_DOWN:
            if (navigable(slot) || (page_.slots.empty() && (message.hwnd == exit_ || message.hwnd == host_))) {
                constexpr Direction directions[]{Direction::left, Direction::up, Direction::right, Direction::down};
                owner_.navigate(*this, message.hwnd, directions[key - VK_LEFT]);
                return true;
            }
            break;
        }
    }
    return IsDialogMessageW(host_, &message) != FALSE;
}

LRESULT CALLBACK OverviewHost::search_control(HWND hwnd, UINT message, WPARAM w, LPARAM l, UINT_PTR, DWORD_PTR ref) {
    auto& self = *reinterpret_cast<OverviewHost*>(ref);
    if (message == WM_IME_STARTCOMPOSITION) self.composing_ = true;
    const auto value = DefSubclassProc(hwnd, message, w, l);
    if (message == WM_IME_ENDCOMPOSITION) {
        self.composing_ = false;
        if (!self.search_posted_) self.search_posted_ = PostMessageW(self.host_, show_search, 0, 0) != FALSE;
    }
    return value;
}

LRESULT CALLBACK OverviewHost::procedure(HWND hwnd, UINT message, WPARAM w, LPARAM l) {
    auto self = reinterpret_cast<OverviewHost*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (message == WM_NCCREATE) {
        self = static_cast<OverviewHost*>(reinterpret_cast<CREATESTRUCTW*>(l)->lpCreateParams);
        self->host_ = hwnd;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
    }
    if (message == WM_NCDESTROY && self) {
        self->dash_.reset();
        self->renderer_.release();
        if (self->font_) DeleteObject(self->font_);
        if (self->background_) DeleteObject(self->background_);
        self->font_ = nullptr;
        self->background_ = nullptr;
        self->host_ = self->status_ = self->previous_ = self->next_ = self->exit_ = nullptr;
        self->evaluate_ = self->assessment_ = self->activate_ = nullptr;
        self->applications_ = self->search_label_ = self->search_ = nullptr;
        self->workspace_status_ = self->workspace_previous_ = self->workspace_next_ = nullptr;
        self->empty_view_ = nullptr;
        self->workspaces_ = {};
        self->workspace_status_text_.clear();
        self->buttons_ = {};
        self->page_ = {};
        self->client_ = {};
        self->status_text_.clear();
        self->assessment_text_.clear();
        self->preview_status_.fill(previews::Status::disabled);
        self->preview_layout_ = self->checking_ = false;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
        self->owner_.surface_lost();
        return DefWindowProcW(hwnd, message, w, l);
    }
    return self ? self->message(message, w, l) : DefWindowProcW(hwnd, message, w, l);
}

LRESULT OverviewHost::message(UINT msg, WPARAM w, LPARAM l) {
    switch (msg) {
    case WM_DESTROY:
        destroying_ = true;
        if (dash_) { owner_.grid_.leave_dash(); dash_->detach(); }
        dash_.reset();
        return 0;
    case WM_CREATE:
        if (!controls()) return -1;
        return layout(0) && !creation_fault_ ? 0 : -1;
    case WM_SIZE:
        if (w == SIZE_MINIMIZED) clear_previews();
        else if (visible()) relayout(page_.number);
        return 0;
    case WM_ACTIVATE:
        if (LOWORD(w) == WA_INACTIVE) {
            if (dash_) {
                dash_->cancel_context();
                dash_->cancel_drag();
                owner_.grid_.dash_selection_changed();
            }
            clear_previews();
        }
        else if (preview_layout_) PostMessageW(host_, preview_refresh, 0, 0);
        owner_.foreground_changed();
        return 0;
    case foreground_check: owner_.check_foreground(w); return 0;
    case preview_refresh: sync_previews(); return 0;
    case WM_TIMER:
        if (w == preview_timer && checking_) sync_previews(false);
        if (w == FavoritesDash::context_timer && dash_)
            if (const auto target = dash_->take_context()) dash_context(*target);
        return 0;
    case WM_CONTEXTMENU:
        if (dash_ && dash_->keyboard_target(reinterpret_cast<HWND>(w)) && l == -1) {
            dash_->cancel_context();
            if (const auto target = dash_->removal(owner_.library_)) dash_context(*target);
            return 0;
        }
        break;
    case WM_SHOWWINDOW:
        if (!w) clear_previews();
        return 0;
    case dash_capture:
        if (dash_ && dash_->dragging()) {
            POINT cursor{};
            if (GetKeyState(VK_LBUTTON) < 0 && GetForegroundWindow() == host_ && GetCursorPos(&cursor)) {
                SetCapture(host_);
                if (GetCapture() == host_) dash_->drag_over(cursor);
                else dash_->cancel_drag();
            }
            else dash_->cancel_drag();
        }
        return 0;
    case WM_CANCELMODE:
        if (dash_) dash_->cancel_context();
        [[fallthrough]];
    case WM_CAPTURECHANGED:
        if (dash_) dash_->cancel_drag();
        break;
    case WM_MOUSEMOVE:
        if (dash_ && dash_->dragging()) {
            POINT point{GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            if (ClientToScreen(host_, &point)) dash_->drag_over(point);
            return 0;
        }
        break;
    case WM_LBUTTONUP: {
        const auto x = GET_X_LPARAM(l), y = GET_Y_LPARAM(l);
        if (dash_ && dash_->dragging()) {
            POINT point{x, y};
            if (ClientToScreen(host_, &point)) {
                if (const auto move = dash_->drop(owner_.library_, point))
                    owner_.grid_.move_favorite(move->generation, move->from, move->to);
            } else dash_->cancel_drag();
            return 0;
        }
        const int edge = MulDiv(5, dpi_, 96);
        for (size_t i = 0; i < page_.slots.size(); ++i) {
            const auto& box = buttons_[i].content;
            if (box.right > box.left && x >= box.left - edge && x < box.right + edge &&
                y >= box.top - edge && y < box.bottom + edge) {
                    owner_.select(*this, i);
                return 0;
            }
        }
        break;
    }
    case WM_GETMINMAXINFO: {
        auto& minimum = reinterpret_cast<MINMAXINFO*>(l)->ptMinTrackSize;
        minimum = {MulDiv(480, dpi_, 96), MulDiv((dash_ ? 365 : 270) + workspace_strip_height, dpi_, 96)};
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
        if (dash_ && dash_->draw_insertion(item)) return TRUE;
        if (w < first_card || w >= first_card + buttons_.size()) break;
        const auto& button = buttons_[w - first_card];
        if (item.hwndItem != button.window || !button.window) break;
        SelectObject(item.hDC, font_ ? font_ : GetStockObject(DEFAULT_GUI_FONT));
        auto label = std::wstring_view(button.label);
        if (button.content.right > button.content.left) {
            label = label.substr(0, label.find(L'\n'));
            if (owner_.model_.selection() == button.token) label = label.substr(0, label.rfind(L" ("));
        }
        if (fallback_) {
            workspace::Cards win32(true, true);
            win32.draw(item, label, owner_.model_.selection() == button.token, dpi_);
        } else renderer_.draw(item, label, owner_.model_.selection() == button.token, dpi_);
        if (!metrics_.drew) metrics_.first_draw = elapsed(started_);
        metrics_.drew = true;
        metrics_.accelerated = !fallback_ && renderer_.accelerated();
        return TRUE;
    }
    case WM_COMMAND: {
        if (reinterpret_cast<HWND>(l) == search_ && HIWORD(w) == EN_CHANGE) {
            if (!owner_.grid_host_ && !composing_ && !search_posted_)
                search_posted_ = PostMessageW(host_, show_search, 0, 0) != FALSE;
            return 0;
        }
        if (HIWORD(w) != BN_CLICKED || !l || !visible() || owner_.grid_host_) break;
        const auto id = LOWORD(w);
        const auto button = reinterpret_cast<HWND>(l);
        if (dash_ && dash_->page(button)) { owner_.grid_.dash_selection_changed(); owner_.sync_dash(); }
        else if (id == exit_id && button == exit_) owner_.close();
        else if (id == applications_id && button == applications_) owner_.open_applications(*this);
        else if (id == evaluate_id && button == evaluate_) owner_.notify(OverviewIntent::evaluate);
        else if (id == activate_id && button == activate_) {
            if (std::exchange(activation_input_, false) && !InSendMessageEx(nullptr))
                owner_.notify(OverviewIntent::activate_fixture, host_);
        }
        else if (id == previous_id && button == previous_) turn_page(false);
        else if (id == next_id && button == next_) turn_page(true);
        else if (id == workspace_previous_id && button == workspace_previous_) step_workspace(VK_LEFT);
        else if (id == workspace_next_id && button == workspace_next_) step_workspace(VK_RIGHT);
        else if (id >= first_workspace && id < first_workspace + workspaces_.size()) {
            const auto& slot = workspaces_[id - first_workspace];
            if (slot.window == button && slot.key) owner_.select_workspace(*this, *slot.key);
        }
        else if (id >= first_card && id < first_card + buttons_.size() &&
                 button == buttons_[id - first_card].window) owner_.select(*this, id - first_card);
        return 0;
    }
    case WM_NOTIFY: {
        const auto* event = reinterpret_cast<const NMHDR*>(l);
        if (!dash_ || !event || !dash_->keyboard_target(event->hwndFrom)) break;
        if (event->code == NM_CUSTOMDRAW) return dash_->draw_icons(*reinterpret_cast<const NMLVCUSTOMDRAW*>(l));
        if (event->code == LVN_GETINFOTIPW) {
            dash_->info_tip(*reinterpret_cast<NMLVGETINFOTIPW*>(l));
        } else if (!dash_->updating()) {
            if (event->code == LVN_ITEMCHANGED) {
                const auto& item = *reinterpret_cast<const NMLISTVIEW*>(l);
                if ((item.uChanged & LVIF_STATE) && ((item.uOldState ^ item.uNewState) & (LVIS_SELECTED | LVIS_FOCUSED))) {
                    dash_->cancel_context();
                    owner_.grid_.dash_selection_changed();
                }
            } else if (event->code == NM_CLICK && !dash_double_) {
                dash_->defer_context(owner_.library_, *reinterpret_cast<const NMITEMACTIVATE*>(l));
            } else if (event->code == NM_KILLFOCUS) {
                dash_->cancel_context();
                owner_.grid_.dash_selection_changed();
            } else if (event->code == LVN_BEGINDRAG && available() && GetForegroundWindow() == host_ &&
                       dash_->begin_drag(reinterpret_cast<const NMLISTVIEW*>(l)->iItem)) {
                owner_.grid_.dash_selection_changed();
                if (!PostMessageW(host_, dash_capture, 0, 0)) dash_->cancel_drag();
            }
        }
        return 0;
    }
    case show_search: {
        search_posted_ = false;
        if (composing_ || owner_.grid_host_ || !visible() || GetFocus() != search_) return 0;
        std::array<wchar_t, catalog::query_limit + 1> query{};
        GetWindowTextW(search_, query.data(), static_cast<int>(query.size()));
        if (!windows::application_search_key(query.data()).empty()) owner_.open_applications(*this, query.data());
        return 0;
    }
    case WM_MOVE: case WM_EXITSIZEMOVE:
        if (available() && !placement_current()) owner_.topology_changed();
        return 0;
    case WM_DPICHANGED:
        if (visible()) owner_.topology_changed();
        return 0;
    case WM_SYSCOLORCHANGE: case WM_THEMECHANGED:
        if (preview_layout_ && !dark_background()) clear_previews();
        if (!host_) return 0;
        if (dash_ && visible()) owner_.sync_dash();
        RedrawWindow(host_, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
        break;
    case WM_CLOSE: owner_.close(); return 0;
    }
    return DefWindowProcW(host_, msg, w, l);
}

} // namespace gwin::ui
