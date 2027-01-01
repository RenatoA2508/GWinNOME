#include "favorites_dash.hpp"

#include <algorithm>
#include <oleacc.h>

namespace gwin::ui {

FavoritesDash::~FavoritesDash() {
    if (images_) ImageList_Destroy(images_);
}

bool FavoritesDash::create(HWND parent, HWND applications) {
    parent_ = parent;
    applications_ = applications;
    const INITCOMMONCONTROLSEX common{sizeof(common), ICC_LISTVIEW_CLASSES};
    if (!InitCommonControlsEx(&common)) return false;
    const auto control = [&](const wchar_t* cls, DWORD style, INT_PTR id) {
        return CreateWindowExW(0, cls, L"", WS_CHILD | style, 0, 0, 0, 0, parent,
            reinterpret_cast<HMENU>(id), GetModuleHandleW(nullptr), nullptr);
    };
    status_ = control(L"STATIC", WS_VISIBLE | SS_CENTER | SS_NOPREFIX, 240);
    feedback_ = control(L"STATIC", SS_CENTER | SS_NOPREFIX | SS_ENDELLIPSIS, 244);
    list_ = control(WC_LISTVIEWW, WS_TABSTOP | LVS_ICON | LVS_SINGLESEL | LVS_SHOWSELALWAYS |
        LVS_SHAREIMAGELISTS | LVS_NOSCROLL, 241);
    previous_ = control(L"BUTTON", WS_TABSTOP, 242);
    next_ = control(L"BUTTON", WS_TABSTOP, 243);
    insertion_ = control(L"STATIC", SS_OWNERDRAW, 245);
    if (!status_ || !feedback_ || !list_ || !previous_ || !next_ || !insertion_) return false;
    ListView_SetExtendedListViewStyle(list_, LVS_EX_DOUBLEBUFFER | LVS_EX_HIDELABELS | LVS_EX_INFOTIP);
    return true;
}

void FavoritesDash::detach() {
    cancel_context();
    cancel_drag();
    clear_images();
    parent_ = list_ = status_ = feedback_ = previous_ = next_ = applications_ = insertion_ = nullptr;
    pixels_ = 0;
}

void FavoritesDash::font(HFONT font) {
    for (const auto control : {status_, feedback_, list_, previous_, next_})
        SendMessageW(control, WM_SETFONT, reinterpret_cast<WPARAM>(font), FALSE);
}

void FavoritesDash::layout(int width, int top, UINT dpi) {
    if (width != width_ || top != top_ || dpi != dpi_) {
        cancel_drag();
        cancel_context();
    }
    width_ = width;
    top_ = top;
    dpi_ = dpi;
    const auto px = [dpi](int value) { return MulDiv(value, dpi, 96); };
    const int available = width - px(298);
    const auto fit = std::clamp(available / px(54), 1, static_cast<int>(windows::icon_batch_limit));
    page_size_ = static_cast<std::size_t>(fit);
    pixels_ = std::clamp(px(40), 16, windows::icon_pixel_limit);
    ListView_SetIconSpacing(list_, px(54), px(48));
    arrange(visible_.size(), count_ > page_size_);
}

void FavoritesDash::arrange(std::size_t count, bool paged) {
    const auto px = [this](int value) { return MulDiv(value, dpi_, 96); };
    const int gap = px(6), pager = px(73), apps = px(116), tile = px(54);
    const int list_width = tile * static_cast<int>(count);
    const int row_width = list_width + (count ? gap : 0) + apps + (paged ? 2 * (pager + gap) : 0);
    int x = std::max(0, (width_ - row_width) / 2);
    const int middle = top_ + px(50);
    if (paged) {
        MoveWindow(previous_, x, middle - px(15), pager, px(30), TRUE);
        x += pager + gap;
    }
    MoveWindow(list_, x, middle - px(24), list_width, px(48), TRUE);
    for (int i = 0; i < static_cast<int>(count); ++i) {
        ListView_SetItemPosition32(list_, i, i * tile, px(2));
    }
    x += list_width + (count ? gap : 0);
    if (paged) {
        MoveWindow(next_, x, middle - px(15), pager, px(30), TRUE);
        x += pager + gap;
    }
    MoveWindow(applications_, x, middle - px(15), apps, px(30), TRUE);
    MoveWindow(status_, px(6), top_ + px(3), std::max(1, width_ - px(12)), px(21), TRUE);
    MoveWindow(feedback_, px(6), top_ + px(80), std::max(1, width_ - px(12)), px(25), TRUE);
}

std::vector<std::size_t> FavoritesDash::update(const ApplicationLibrary& library, bool es) {
    using enum ApplicationLibrary::FavoritesStatus;
    auto favorites = library.favorites();
    const auto generation = favorites.snapshot ? favorites.snapshot->generation : 0;
    const auto pages = (favorites.rows.size() + page_size_ - 1) / page_size_;
    if (page_ >= pages) page_ = pages ? pages - 1 : 0;
    const auto offset = page_ * page_size_;
    const auto count = std::min(page_size_, favorites.rows.size() - offset);
    std::vector<std::size_t> rows(favorites.rows.begin() + offset, favorites.rows.begin() + offset + count);
    const bool changed = rows != visible_ || generation != generation_;
    if (changed || es != spanish_) cancel_context();
    spanish_ = es;
    updating_ = true;
    const int prior = ListView_GetNextItem(list_, -1, LVNI_SELECTED);
    const auto keep = generation_ == generation && prior >= 0 && static_cast<std::size_t>(prior) < visible_.size() ?
        std::ranges::find(rows, visible_[prior]) : rows.end();
    if (changed) cancel_drag();
    count_ = favorites.rows.size();
    auto label = std::wstring(es ? L"Favoritas" : L"Favorites");
    switch (favorites.status) {
    case loading: label += es ? L" · Cargando…" : L" · Loading…"; break;
    case unavailable: label += es ? L" · No disponibles" : L" · Unavailable"; break;
    case partial: label += es ? L" · Catálogo parcial" : L" · Partial catalog"; break;
    case ready:
        if (!count_) label += es ? L" · Sin aplicaciones" : L" · No apps yet";
        break;
    }
    if (pages > 1) label += L" · " + std::to_wstring(page_ + 1) + L"/" + std::to_wstring(pages);
    SetWindowTextW(status_, label.c_str());
    SetWindowTextW(list_, es ? L"Aplicaciones favoritas" : L"Favorite applications");
    SetWindowTextW(previous_, es ? L"Anteriores" : L"Previous");
    SetWindowTextW(next_, es ? L"Siguientes" : L"Next");
    HIGHCONTRASTW contrast{sizeof(contrast)};
    const bool themed = SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(contrast), &contrast, 0) &&
        !(contrast.dwFlags & HCF_HIGHCONTRASTON);
    // Use the surrounding Overview surface behind transparent icon pixels.
    ListView_SetBkColor(list_, themed ? RGB(33, 43, 51) : GetSysColor(COLOR_WINDOW));
    ListView_SetTextBkColor(list_, CLR_NONE);

    if (GetFocus() == list_ && !count) SetFocus(applications_);
    if ((GetFocus() == previous_ || GetFocus() == next_) && pages < 2)
        SetFocus(count ? list_ : applications_);
    ShowWindow(list_, count ? SW_SHOWNA : SW_HIDE);
    ShowWindow(previous_, pages > 1 ? SW_SHOWNA : SW_HIDE);
    ShowWindow(next_, pages > 1 ? SW_SHOWNA : SW_HIDE);
    if ((GetFocus() == previous_ && !page_) || (GetFocus() == next_ && page_ + 1 >= pages)) SetFocus(list_);
    EnableWindow(previous_, page_ != 0);
    EnableWindow(next_, page_ + 1 < pages);

    SendMessageW(list_, WM_SETREDRAW, FALSE, 0);
    clear_images();
    if (changed) ListView_DeleteAllItems(list_);
    if (count) {
        images_ = ImageList_Create(pixels_, pixels_, ILC_COLOR32 | ILC_MASK, 1, static_cast<int>(count));
        if (images_) {
            const auto fallback = static_cast<HICON>(LoadImageW(nullptr, IDI_APPLICATION, IMAGE_ICON,
                pixels_, pixels_, LR_SHARED));
            if (!fallback || ImageList_AddIcon(images_, fallback) != 0) clear_images();
        }
        ListView_SetImageList(list_, images_, LVSIL_NORMAL);
    }
    std::vector<std::size_t> slots;
    for (std::size_t i = 0; i < count; ++i) {
        const auto& row = favorites.snapshot->entries[rows[i]];
        const auto* icon = library.icon(row.source_slot, pixels_);
        slots.push_back(row.source_slot);
        LVITEMW item{};
        item.iItem = static_cast<int>(i);
        item.mask = LVIF_IMAGE;
        item.iImage = icon && images_ ? add_application_image(images_, pixels_, *icon) : 0;
        if (changed) {
            auto name = row.name;
            item.mask |= LVIF_TEXT | LVIF_PARAM;
            item.pszText = name.data();
            item.lParam = static_cast<LPARAM>(rows[i]);
            ListView_InsertItem(list_, &item);
        } else ListView_SetItem(list_, &item);
    }
    if (changed && count) ListView_SetItemState(list_, keep == rows.end() ? 0 : static_cast<int>(keep - rows.begin()),
        LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
    // WM_SETREDRAW adjusts WS_VISIBLE. Restore the empty-list state after it.
    SendMessageW(list_, WM_SETREDRAW, TRUE, 0);
    if (!count) ShowWindow(list_, SW_HIDE);
    InvalidateRect(list_, nullptr, TRUE);
    generation_ = generation;
    visible_ = std::move(rows);
    arrange(count, pages > 1);
    ShowWindow(feedback_, count || !feedback_text_.empty() ? SW_SHOWNA : SW_HIDE);
    updating_ = false;
    return slots;
}

void FavoritesDash::clear_images() {
    if (!images_) return;
    if (list_) ListView_SetImageList(list_, nullptr, LVSIL_NORMAL);
    ImageList_Destroy(std::exchange(images_, nullptr));
}

bool FavoritesDash::page(HWND button) {
    if (button == previous_ && page_) --page_;
    else if (button == next_ && (page_ + 1) * page_size_ < count_) ++page_;
    else return false;
    return true;
}

void FavoritesDash::feedback(const wchar_t* value) {
    if (!feedback_ || feedback_text_ == value) return;
    feedback_text_ = value;
    SetWindowTextW(feedback_, value);
    ShowWindow(feedback_, !visible_.empty() || *value ? SW_SHOWNA : SW_HIDE);
    NotifyWinEvent(EVENT_OBJECT_NAMECHANGE, feedback_, OBJID_CLIENT, CHILDID_SELF);
}

void FavoritesDash::info_tip(NMLVGETINFOTIPW& tip) const {
    if (tip.iItem >= 0 && tip.pszText && tip.cchTextMax > 0)
        ListView_GetItemText(list_, tip.iItem, 0, tip.pszText, tip.cchTextMax);
}

std::optional<catalog::Identity> FavoritesDash::identity_at(const ApplicationLibrary& library, int index) const {
    if (index < 0 || static_cast<std::size_t>(index) >= visible_.size()) return {};
    auto favorites = library.favorites();
    if (!favorites.snapshot || favorites.snapshot->generation != generation_ ||
        std::ranges::find(favorites.rows, visible_[index]) == favorites.rows.end()) return {};
    LVITEMW item{};
    item.mask = LVIF_PARAM;
    item.iItem = index;
    if (!ListView_GetItem(list_, &item) || item.lParam != static_cast<LPARAM>(visible_[index])) return {};
    return favorites.snapshot->entries[visible_[index]].identity;
}

std::optional<catalog::Identity> FavoritesDash::selected(const ApplicationLibrary& library) const {
    const int selected = ListView_GetNextItem(list_, -1, LVNI_SELECTED);
    if (selected != ListView_GetNextItem(list_, -1, LVNI_FOCUSED)) return {};
    return identity_at(library, selected);
}

std::optional<FavoritesDash::Removal> FavoritesDash::removal(const ApplicationLibrary& library) const {
    if (drag_ || !IsWindowVisible(list_)) return {};
    const auto identity = selected(library);
    return identity ? std::optional{Removal{generation_, *identity}} : std::nullopt;
}

bool FavoritesDash::removal_anchor(RECT& bounds) const {
    const auto item = ListView_GetNextItem(list_, -1, LVNI_SELECTED);
    if (item < 0 || !ListView_GetItemRect(list_, item, &bounds, LVIR_ICON)) return false;
    POINT left{bounds.left, bounds.top}, right{bounds.right, bounds.bottom};
    if (!ClientToScreen(list_, &left) || !ClientToScreen(list_, &right)) return false;
    bounds = {left.x, left.y, right.x, right.y};
    return true;
}

void FavoritesDash::defer_context(const ApplicationLibrary& library, const NMITEMACTIVATE& click) {
    if (!focused() || click.iItem < 0) return;
    LVHITTESTINFO hit{click.ptAction};
    if (ListView_HitTest(list_, &hit) != ListView_GetNextItem(list_, -1, LVNI_SELECTED) ||
        !(hit.flags & LVHT_ONITEMICON)) return;
    auto target = removal(library);
    const auto delay = GetDoubleClickTime();
    if (!target || !SetTimer(parent_, context_timer, delay, nullptr)) return;
    context_due_ = GetTickCount64() + delay;
    pending_context_ = std::move(target);
}

bool FavoritesDash::cancel_context() {
    if (!pending_context_) return false;
    pending_context_.reset();
    KillTimer(parent_, context_timer);
    return true;
}

std::optional<FavoritesDash::Removal> FavoritesDash::take_context() {
    if (!pending_context_ || GetTickCount64() < context_due_) return {};
    auto target = std::move(pending_context_);
    cancel_context();
    return target;
}

std::optional<FavoritesDash::Move> FavoritesDash::move(const ApplicationLibrary& library, int from, int to) const {
    if (from == to) return {};
    const auto source = identity_at(library, from), destination = identity_at(library, to);
    if (!source || !destination) return {};
    return Move{generation_, *source, *destination};
}

std::optional<FavoritesDash::Move> FavoritesDash::key_move(const ApplicationLibrary& library, int direction) const {
    const int from = ListView_GetNextItem(list_, -1, LVNI_SELECTED);
    if (!focused()) return {};
    return move(library, from, from + direction);
}

bool FavoritesDash::begin_drag(int from) {
    if (drag_ || !generation_ || from < 0 || static_cast<std::size_t>(from) >= visible_.size()) return false;
    cancel_context();
    drag_ = Drag{from};
    return true;
}

bool FavoritesDash::recent_drag() const {
    return std::chrono::steady_clock::now() - drag_finished_ < std::chrono::milliseconds(GetDoubleClickTime());
}

void FavoritesDash::drag_over(POINT screen) {
    if (!drag_) return;
    RECT client{};
    const int tile = MulDiv(54, dpi_, 96);
    int boundary = -1;
    if (ScreenToClient(list_, &screen) && GetClientRect(list_, &client) && PtInRect(&client, screen)) {
        boundary = std::min(static_cast<int>(visible_.size()), (static_cast<int>(screen.x) + tile / 2) / tile);
    }
    if (boundary == drag_->boundary) return;
    POINT origin{};
    const int stroke = MulDiv(3, dpi_, 96);
    if (boundary >= 0 && ClientToScreen(list_, &origin) && ScreenToClient(parent_, &origin) &&
        SetWindowPos(insertion_, HWND_TOP, origin.x + boundary * tile - stroke / 2,
            origin.y + MulDiv(5, dpi_, 96), stroke, MulDiv(38, dpi_, 96), SWP_NOACTIVATE | SWP_SHOWWINDOW)) {
        drag_->boundary = boundary;
    } else {
        drag_->boundary = -1;
        ShowWindow(insertion_, SW_HIDE);
    }
}

std::optional<FavoritesDash::Move> FavoritesDash::drop(const ApplicationLibrary& library, POINT screen) {
    if (!drag_ || GetCapture() != parent_) { cancel_drag(); return {}; }
    drag_over(screen);
    const auto [from, boundary] = *drag_;
    cancel_drag();
    if (boundary < 0) return {};
    return move(library, from, boundary > from ? boundary - 1 : boundary);
}

void FavoritesDash::cancel_drag() {
    if (!drag_) return;
    drag_.reset();
    drag_finished_ = std::chrono::steady_clock::now();
    ShowWindow(insertion_, SW_HIDE);
    if (GetCapture() == parent_) ReleaseCapture();
}

bool FavoritesDash::draw_insertion(const DRAWITEMSTRUCT& item) const {
    if (item.hwndItem != insertion_) return false;
    FillRect(item.hDC, &item.rcItem, GetSysColorBrush(COLOR_HIGHLIGHT));
    return true;
}

LRESULT FavoritesDash::draw_icons(const NMLVCUSTOMDRAW& draw) const {
    const auto& item = draw.nmcd;
    if (item.dwDrawStage == CDDS_PREPAINT) return CDRF_NOTIFYITEMDRAW;
    if (item.dwDrawStage != CDDS_ITEMPREPAINT || !images_ || item.dwItemSpec >= visible_.size())
        return CDRF_DODEFAULT;
    const auto index = static_cast<int>(item.dwItemSpec);
    RECT bounds{};
    LVITEMW row{};
    row.mask = LVIF_IMAGE;
    row.iItem = index;
    if (!ListView_GetItemRect(list_, index, &bounds, LVIR_ICON) || !ListView_GetItem(list_, &row))
        return CDRF_DODEFAULT;
    const auto x = bounds.left + (bounds.right - bounds.left - pixels_) / 2;
    const auto y = bounds.top + (bounds.bottom - bounds.top - pixels_) / 2;
    // Paint the shared image list without the native selected-image blend.
    if (!ImageList_DrawEx(images_, row.iImage, item.hdc, x, y, 0, 0, CLR_NONE, CLR_NONE, ILD_TRANSPARENT))
        return CDRF_DODEFAULT;
    const auto state = ListView_GetItemState(list_, index, LVIS_SELECTED | LVIS_FOCUSED);
    RECT frame{x - 1, y - 1, x + pixels_ + 1, y + pixels_ + 1};
    if (state & LVIS_SELECTED) FrameRect(item.hdc, &frame, GetSysColorBrush(COLOR_HIGHLIGHT));
    if ((state & LVIS_FOCUSED) && GetFocus() == list_) DrawFocusRect(item.hdc, &frame);
    return CDRF_SKIPDEFAULT;
}

void FavoritesDash::tab_order() const {
    for (const auto control : {list_, previous_, next_})
        SetWindowPos(control, HWND_BOTTOM, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
}

} // namespace gwin::ui
