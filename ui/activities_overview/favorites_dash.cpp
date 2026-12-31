#include "favorites_dash.hpp"

#include <algorithm>

namespace gwin::ui {

FavoritesDash::~FavoritesDash() {
    if (images_) ImageList_Destroy(images_);
}

bool FavoritesDash::create(HWND parent) {
    parent_ = parent;
    const INITCOMMONCONTROLSEX common{sizeof(common), ICC_LISTVIEW_CLASSES};
    if (!InitCommonControlsEx(&common)) return false;
    const auto control = [&](const wchar_t* cls, DWORD style, INT_PTR id) {
        return CreateWindowExW(0, cls, L"", WS_CHILD | style, 0, 0, 0, 0, parent,
            reinterpret_cast<HMENU>(id), GetModuleHandleW(nullptr), nullptr);
    };
    status_ = control(L"STATIC", WS_VISIBLE | SS_NOPREFIX, 240);
    list_ = control(WC_LISTVIEWW, WS_TABSTOP | LVS_ICON | LVS_AUTOARRANGE | LVS_SINGLESEL |
        LVS_NOLABELWRAP | LVS_SHAREIMAGELISTS | LVS_NOSCROLL, 241);
    previous_ = control(L"BUTTON", WS_TABSTOP, 242);
    next_ = control(L"BUTTON", WS_TABSTOP, 243);
    if (!status_ || !list_ || !previous_ || !next_) return false;
    ListView_SetExtendedListViewStyle(list_, LVS_EX_DOUBLEBUFFER | LVS_EX_LABELTIP);
    return true;
}

void FavoritesDash::detach() {
    clear_images();
    parent_ = list_ = status_ = previous_ = next_ = nullptr;
    pixels_ = 0;
}

void FavoritesDash::font(HFONT font) {
    for (const auto control : {status_, list_, previous_, next_})
        SendMessageW(control, WM_SETFONT, reinterpret_cast<WPARAM>(font), FALSE);
}

void FavoritesDash::layout(int width, int top, UINT dpi) {
    const auto px = [dpi](int value) { return MulDiv(value, dpi, 96); };
    const int available = std::max(1, width - px(160));
    const auto fit = std::clamp(available / px(112), 1, static_cast<int>(windows::icon_batch_limit));
    page_size_ = static_cast<std::size_t>(fit);
    pixels_ = std::clamp(px(40), 16, windows::icon_pixel_limit);
    MoveWindow(list_, px(12), top + px(27), available, px(79), TRUE);
    ListView_SetIconSpacing(list_, std::min(available, px(112)), px(75));
    MoveWindow(status_, px(12), top + px(3), std::max(1, available - px(206)), px(23), TRUE);
    MoveWindow(previous_, px(12) + available - px(200), top, px(96), px(25), TRUE);
    MoveWindow(next_, px(12) + available - px(100), top, px(100), px(25), TRUE);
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

    if (GetFocus() == list_ && !count) SetFocus(GetDlgItem(parent_, 237));
    if ((GetFocus() == previous_ || GetFocus() == next_) && pages < 2)
        SetFocus(count ? list_ : GetDlgItem(parent_, 237));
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
    if (changed && count) ListView_SetItemState(list_, 0, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
    // WM_SETREDRAW adjusts WS_VISIBLE. Restore the empty-list state after it.
    SendMessageW(list_, WM_SETREDRAW, TRUE, 0);
    if (!count) ShowWindow(list_, SW_HIDE);
    InvalidateRect(list_, nullptr, TRUE);
    generation_ = generation;
    visible_ = std::move(rows);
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

bool FavoritesDash::invoke(const NMHDR& event) const {
    return event.hwndFrom == list_ && event.code == NM_DBLCLK &&
        reinterpret_cast<const NMITEMACTIVATE&>(event).iItem >= 0;
}

std::optional<catalog::Identity> FavoritesDash::selected(const ApplicationLibrary& library) const {
    const auto index = ListView_GetNextItem(list_, -1, LVNI_SELECTED);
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

void FavoritesDash::tab_order() const {
    for (const auto control : {list_, previous_, next_})
        SetWindowPos(control, HWND_BOTTOM, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
}

} // namespace gwin::ui
