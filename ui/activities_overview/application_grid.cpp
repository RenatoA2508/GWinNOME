#include "application_grid.hpp"

#include <oleacc.h>

#include <algorithm>
#include <array>
#include <iterator>

namespace gwin::ui {
namespace {
constexpr wchar_t grid_class[] = L"GWinNOME.ApplicationGrid";
constexpr int back_id = 310, refresh_id = 311, search_id = 312, list_id = 313, favorite_id = 314,
              previous_id = 315, next_id = 316, status_id = 317;
constexpr UINT apply_search = WM_APP + 1;
constexpr UINT_PTR deadline_timer = 1;
constexpr std::size_t max_page = 32, icon_cache_limit = 64;
constexpr int cell_width = 145, cell_height = 95;
using Clock = std::chrono::steady_clock;
}

bool ApplicationGrid::open(HWND parent, bool spanish) {
    if (window_) return false;
    const INITCOMMONCONTROLSEX common{sizeof(common), ICC_LISTVIEW_CLASSES};
    if (!InitCommonControlsEx(&common)) return false;
    const auto instance = reinterpret_cast<HINSTANCE>(GetWindowLongPtrW(parent, GWLP_HINSTANCE));
    WNDCLASSW type{};
    type.lpfnWndProc = procedure;
    type.hInstance = instance;
    type.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    type.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    type.hbrBackground = GetSysColorBrush(COLOR_WINDOW);
    type.lpszClassName = grid_class;
    if (!RegisterClassW(&type) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) return false;
    RECT bounds{};
    if (!GetWindowRect(parent, &bounds)) return false;
    spanish_ = spanish;
    const auto created = CreateWindowExW(WS_EX_CONTROLPARENT, grid_class, L"",
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, bounds.left, bounds.top, bounds.right - bounds.left,
        bounds.bottom - bounds.top, parent, nullptr, instance, this);
    if (!created) return false;
    language(spanish);
    ShowWindow(window_, SW_SHOWNORMAL);
    SetFocus(search_);
    refresh();
    return true;
}

void ApplicationGrid::close() {
    if (!window_) return;
    KillTimer(window_, deadline_timer);
    active_ = 0;
    source_.park();
    model_.close();
    matches_ = {};
    cache_.clear();
    search_posted_ = unavailable_ = icons_blocked_ = false;
    refresh_queued_ = 0;
    page_ = 0;
    clear_images();
    DestroyWindow(window_);
}

HWND ApplicationGrid::control(const wchar_t* type, DWORD style, int id, DWORD extended) {
    const auto instance = reinterpret_cast<HINSTANCE>(GetWindowLongPtrW(window_, GWLP_HINSTANCE));
    return CreateWindowExW(extended, type, L"", WS_CHILD | WS_VISIBLE | style, 0, 0, 0, 0, window_,
        reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), instance, nullptr);
}

bool ApplicationGrid::create_controls() {
    back_button_ = control(L"BUTTON", WS_TABSTOP, back_id);
    refresh_button_ = control(L"BUTTON", WS_TABSTOP, refresh_id);
    search_label_ = control(L"STATIC", SS_NOPREFIX, 0);
    search_ = control(L"EDIT", WS_TABSTOP | ES_AUTOHSCROLL, search_id, WS_EX_CLIENTEDGE);
    const DWORD list_style = WS_TABSTOP | LVS_ICON | LVS_AUTOARRANGE | LVS_SINGLESEL |
        LVS_SHOWSELALWAYS | LVS_SHAREIMAGELISTS;
    list_ = control(WC_LISTVIEWW, list_style, list_id, WS_EX_CLIENTEDGE);
    status_ = control(L"STATIC", SS_NOPREFIX, status_id);
    favorite_ = control(L"BUTTON", WS_TABSTOP, favorite_id);
    previous_ = control(L"BUTTON", WS_TABSTOP, previous_id);
    next_ = control(L"BUTTON", WS_TABSTOP, next_id);
    if (!back_button_ || !refresh_button_ || !search_label_ || !search_ || !list_ || !status_ ||
        !favorite_ || !previous_ || !next_) return false;
    SendMessageW(search_, EM_SETLIMITTEXT, catalog::query_limit, 0);
    ListView_SetExtendedListViewStyle(list_, LVS_EX_DOUBLEBUFFER | LVS_EX_LABELTIP);
    dpi_ = GetDpiForWindow(window_);
    if (!dpi_) dpi_ = 96;
    font();
    return true;
}

void ApplicationGrid::font() {
    NONCLIENTMETRICSW metrics{};
    metrics.cbSize = sizeof(metrics);
    if (!SystemParametersInfoForDpi(SPI_GETNONCLIENTMETRICS, sizeof(metrics), &metrics, 0, dpi_)) return;
    const auto next = CreateFontIndirectW(&metrics.lfMessageFont);
    if (!next) return;
    for (auto child : {back_button_, refresh_button_, search_label_, search_, list_, status_, favorite_, previous_, next_})
        if (child) SendMessageW(child, WM_SETFONT, reinterpret_cast<WPARAM>(next), TRUE);
    if (font_) DeleteObject(font_);
    font_ = next;
}

void ApplicationGrid::language(bool spanish) {
    spanish_ = spanish;
    if (!window_) return;
    SetWindowTextW(window_, spanish ? L"Aplicaciones" : L"Applications");
    SetWindowTextW(back_button_, spanish ? L"Volver a actividades" : L"Back to Activities");
    SetWindowTextW(refresh_button_, spanish ? L"Actualizar" : L"Refresh");
    SetWindowTextW(search_label_, spanish ? L"Buscar" : L"Search");
    SetWindowTextW(list_, spanish ? L"Cuadrícula de aplicaciones" : L"Application grid");
    SendMessageW(search_, EM_SETCUEBANNER, FALSE, reinterpret_cast<LPARAM>(
        spanish ? L"Buscar por nombre" : L"Search by name"));
    SetWindowTextW(previous_, spanish ? L"Anterior" : L"Previous");
    SetWindowTextW(next_, spanish ? L"Siguiente" : L"Next");
    show_page();
}

void ApplicationGrid::layout() {
    if (!list_) return;
    RECT client{};
    GetClientRect(window_, &client);
    auto px = [&](int dip) { return MulDiv(dip, dpi_, 96); };
    const auto width = static_cast<int>(client.right);
    const auto height = static_cast<int>(client.bottom);
    const auto grid_width = std::max(1, width - px(24));
    const auto grid_height = std::max(1, height - px(126));
    MoveWindow(back_button_, px(12), px(12), px(142), px(30), TRUE);
    MoveWindow(refresh_button_, std::max(px(157), width - px(112)), px(12), px(100), px(30), TRUE);
    MoveWindow(search_label_, px(165), px(18), px(56), px(24), TRUE);
    MoveWindow(search_, px(225), px(12), std::max(1, width - px(345)), px(30), TRUE);
    MoveWindow(list_, px(12), px(53), grid_width, grid_height, TRUE);
    MoveWindow(status_, px(12), std::max(px(54), height - px(68)), grid_width, px(28), TRUE);
    const auto bottom = std::max(px(54), height - px(39));
    MoveWindow(favorite_, px(12), bottom, px(160), px(29), TRUE);
    MoveWindow(previous_, std::max(px(175), width - px(218)), bottom, px(100), px(29), TRUE);
    MoveWindow(next_, std::max(px(278), width - px(112)), bottom, px(100), px(29), TRUE);

    RECT actual{};
    GetClientRect(list_, &actual);
    const auto columns = std::max(1L, (actual.right - px(2)) / px(cell_width));
    const auto rows = std::max(1L, (actual.bottom - px(2)) / px(cell_height));
    const auto fit = std::min(max_page, static_cast<std::size_t>(columns * rows));
    const auto pixels = std::clamp(px(40), 16, windows::icon_pixel_limit);
    const bool changed = fit != per_page_ || icon_pixels_ != pixels;
    if (icon_pixels_ != pixels) {
        cache_.clear();
        icons_blocked_ = false;
        icon_pixels_ = pixels;
    }
    ListView_SetIconSpacing(list_, px(cell_width), px(cell_height));
    per_page_ = fit;
    if (changed) show_page(true);
}

void ApplicationGrid::search(bool reveal_selection) {
    if (!window_) return;
    std::array<wchar_t, catalog::query_limit + 1> query{};
    GetWindowTextW(search_, query.data(), static_cast<int>(query.size()));
    const auto& visible = model_.snapshot();
    matches_ = visible ? catalog::filter(*visible, windows::application_search_key(query.data()), model_.favorites()) :
        std::vector<std::size_t>{};
    page_ = 0;
    show_page(reveal_selection);
}

std::optional<std::size_t> ApplicationGrid::row_index(int item) const {
    if (item < 0 || static_cast<std::size_t>(item) >= per_page_) return {};
    const auto index = page_ * per_page_ + static_cast<std::size_t>(item);
    if (index >= matches_.size()) return {};
    return matches_[index];
}

void ApplicationGrid::show_page(bool reveal_selection) {
    if (!list_) return;
    const auto& visible = model_.snapshot();
    if (visible && reveal_selection && model_.selection()) {
        const auto position = std::ranges::find_if(matches_, [&](auto row) {
            return visible->entries[row].identity == *model_.selection();
        });
        if (position != matches_.end()) page_ = static_cast<std::size_t>(position - matches_.begin()) / per_page_;
    }
    const auto pages = std::max(std::size_t{1}, (matches_.size() + per_page_ - 1) / per_page_);
    page_ = std::min(page_, pages - 1);
    rendering_ = true;
    SendMessageW(list_, WM_SETREDRAW, FALSE, 0);
    ListView_DeleteAllItems(list_);
    for (int item = 0; const auto index = row_index(item); ++item) {
        const auto& row = visible->entries[*index];
        auto label = row.name;
        auto same_name = [&](const auto& other) { return other.name == row.name; };
        if ((*index && same_name(visible->entries[*index - 1])) ||
            (*index + 1 < visible->entries.size() && same_name(visible->entries[*index + 1]))) {
            auto first = *index;
            while (first && same_name(visible->entries[first - 1])) --first;
            label += L" (" + std::to_wstring(*index - first + 1) + L")";
        }
        if (model_.favorites().contains(row.identity)) label += spanish_ ? L"  ★ Favorita" : L"  ★ Favorite";
        LVITEMW entry{};
        entry.mask = LVIF_TEXT | LVIF_IMAGE;
        entry.iItem = item;
        entry.pszText = label.data();
        entry.iImage = 0;
        const int inserted = ListView_InsertItem(list_, &entry);
        if (inserted < 0) break;
        if (model_.selection() == row.identity)
            ListView_SetItemState(list_, inserted, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
    }
    update_icons();
    ListView_Arrange(list_, LVA_DEFAULT);
    SendMessageW(list_, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(list_, nullptr, TRUE);
    rendering_ = false;
    update_actions();
    status();
    schedule();
}

void ApplicationGrid::page(int direction) {
    if (direction < 0 && page_) --page_;
    else if (direction > 0 && (page_ + 1) * per_page_ < matches_.size()) ++page_;
    else return;
    show_page();
}

void ApplicationGrid::select_row(int item) {
    const auto index = row_index(item);
    const auto& snapshot = model_.snapshot();
    if (index && snapshot && model_.select(snapshot->generation, *index)) update_actions();
}

void ApplicationGrid::update_actions() {
    const auto item = ListView_GetNextItem(list_, -1, LVNI_SELECTED);
    const bool selectable = item >= 0 && row_index(item).has_value() && model_.selection().has_value();
    if ((!selectable && GetFocus() == favorite_) || (!page_ && GetFocus() == previous_) ||
        ((page_ + 1) * per_page_ >= matches_.size() && GetFocus() == next_))
        SetFocus(ListView_GetItemCount(list_) ? list_ : search_);
    const bool favorite = selectable && model_.favorites().contains(*model_.selection());
    SetWindowTextW(favorite_, favorite ? (spanish_ ? L"Quitar de favoritos" : L"Remove favorite") :
        (spanish_ ? L"Marcar favorita" : L"Add favorite"));
    EnableWindow(favorite_, selectable);
    EnableWindow(previous_, page_ > 0);
    EnableWindow(next_, (page_ + 1) * per_page_ < matches_.size());
}

void ApplicationGrid::status() {
    if (!status_) return;
    const auto& visible = model_.snapshot();
    std::wstring value;
    if (model_.pending()) value = spanish_ ? L"Cargando aplicaciones…" : L"Loading applications…";
    else if (unavailable_) {
        value = spanish_ ? L"Catálogo no disponible" : L"Catalog unavailable";
        if (visible && visible->coverage != catalog::Coverage::unavailable)
            value += spanish_ ? L"  ·  Resultados anteriores" : L"  ·  Previous results";
    }
    else if (visible && visible->coverage == catalog::Coverage::partial)
        value = spanish_ ? L"Catálogo parcial" : L"Partial catalog";
    if (visible && visible->coverage != catalog::Coverage::unavailable) {
        if (!value.empty()) value += L"  ·  ";
        if (visible->entries.empty()) value += spanish_ ? L"Catálogo vacío" : L"Empty catalog";
        else if (matches_.empty()) value += spanish_ ? L"Sin resultados" : L"No results";
        else {
            const auto pages = (matches_.size() + per_page_ - 1) / per_page_;
            value += std::to_wstring(matches_.size()) + (spanish_ ? L" aplicaciones" : L" applications");
            if (pages > 1) value += (spanish_ ? L"  ·  Página " : L"  ·  Page ") +
                std::to_wstring(page_ + 1) + L"/" + std::to_wstring(pages);
        }
    }
    std::array<wchar_t, 256> previous{};
    GetWindowTextW(status_, previous.data(), static_cast<int>(previous.size()));
    if (value != previous.data()) {
        SetWindowTextW(status_, value.c_str());
        NotifyWinEvent(EVENT_OBJECT_NAMECHANGE, status_, OBJID_CLIENT, CHILDID_SELF);
    }
}

void ApplicationGrid::refresh() {
    if (refresh_queued_ || (active_ && !active_icons_)) return;
    refresh_queued_ = model_.request();
    unavailable_ = false;
    deadline_ = Clock::now() + std::chrono::seconds(3);
    if (!SetTimer(window_, deadline_timer, 3000, nullptr)) {
        timeout();
        return;
    }
    status();
    schedule();
}

void ApplicationGrid::schedule() {
    if (!window_ || active_ || source_.busy() || source_.retiring()) return;
    if (refresh_queued_) {
        const auto generation = std::exchange(refresh_queued_, 0);
        if (!submit(generation, 0)) timeout();
        return;
    }
    const auto& snapshot = model_.snapshot();
    if (unavailable_ || icons_blocked_ || !images_ || !snapshot || !icon_pixels_) return;
    std::vector<std::size_t> slots;
    for (int item = 0; const auto index = row_index(item); ++item) {
        const auto slot = snapshot->entries[*index].source_slot;
        if (std::ranges::find(cache_, slot, &windows::AppIcon::slot) == cache_.end()) slots.push_back(slot);
        if (slots.size() == windows::icon_batch_limit) break;
    }
    if (slots.empty()) return;
    deadline_ = Clock::now() + std::chrono::seconds(3);
    if (!SetTimer(window_, deadline_timer, 3000, nullptr) ||
        !submit(snapshot->generation, icon_pixels_, std::move(slots))) {
        KillTimer(window_, deadline_timer);
        icons_blocked_ = true;
    }
}

bool ApplicationGrid::submit(catalog::Generation generation, int pixels, std::vector<std::size_t> slots) {
    if (!windows::readable_session() || Clock::now() >= deadline_) return false;
    const auto serial = ++serial_;
    if (!source_.submit({serial, generation, deadline_, pixels, std::move(slots)}, fault_)) return false;
    if (!pixels && fault_ == windows::CatalogFault::slow_once) fault_ = windows::CatalogFault::none;
    active_ = serial;
    active_icons_ = pixels != 0;
    return true;
}

void ApplicationGrid::timeout() {
    if (!window_) return;
    KillTimer(window_, deadline_timer);
    if (active_) source_.invalidate();
    if (model_.pending()) {
        model_.cancel();
        unavailable_ = true;
    }
    if (active_icons_) icons_blocked_ = true;
    active_ = 0;
    refresh_queued_ = 0;
    status();
}

void ApplicationGrid::complete(windows::CatalogResult result) {
    if (!window_) return;
    if (!windows::readable_session()) { back_(owner_); return; }
    if (!active_ || result.job.serial != active_) { schedule(); return; }
    active_ = 0;
    if (!refresh_queued_) KillTimer(window_, deadline_timer);
    if (!result.job.pixels) {
        const bool accepted = result.snapshot && !result.expired && Clock::now() < result.job.deadline &&
            model_.publish(result.snapshot);
        unavailable_ = !accepted || result.snapshot->coverage == catalog::Coverage::unavailable;
        if (!accepted) model_.cancel();
        if (!unavailable_) {
            cache_.clear();
            icons_blocked_ = false;
        }
        search(true);
    } else {
        const auto& snapshot = model_.snapshot();
        if (!refresh_queued_ && (result.expired || Clock::now() >= result.job.deadline)) icons_blocked_ = true;
        else if (!refresh_queued_ && snapshot && result.job.generation == snapshot->generation &&
                 result.job.pixels == icon_pixels_) {
            for (const auto slot : result.job.slots) {
                const auto found = std::ranges::find(result.icons, slot, &windows::AppIcon::slot);
                if (cache_.size() == icon_cache_limit) cache_.pop_front();
                cache_.push_back(found == result.icons.end() ? windows::AppIcon{slot, 0, 0, {}} : std::move(*found));
            }
            update_icons();
        }
    }
    schedule();
}

void ApplicationGrid::source_exited(bool retired) {
    if (retired) schedule();
    else if (window_ && (active_ || refresh_queued_)) timeout();
}

std::size_t ApplicationGrid::icon_cache_bytes() const {
    std::size_t bytes{};
    for (const auto& icon : cache_) bytes += sizeof(icon) + icon.pixels.capacity() * sizeof(std::uint32_t);
    return bytes;
}

void ApplicationGrid::clear_images() {
    if (!images_) return;
    ListView_SetImageList(list_, nullptr, LVSIL_NORMAL);
    ImageList_Destroy(images_);
    images_ = nullptr;
}

int ApplicationGrid::add_image(const windows::AppIcon& value) {
    if (value.pixels.empty()) return 0;
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = icon_pixels_;
    info.bmiHeader.biHeight = -icon_pixels_;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    void* bytes{};
    const auto bitmap = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bytes, nullptr, 0);
    if (!bitmap) return 0;
    auto* pixels = static_cast<std::uint32_t*>(bytes);
    std::fill_n(pixels, icon_pixels_ * icon_pixels_, 0);
    const auto offset_x = (icon_pixels_ - value.width) / 2;
    const auto offset_y = (icon_pixels_ - value.height) / 2;
    for (int y = 0; y < value.height; ++y)
        std::copy_n(value.pixels.begin() + y * value.width, value.width,
                    pixels + (offset_y + y) * icon_pixels_ + offset_x);
    const auto index = ImageList_Add(images_, bitmap, nullptr);
    DeleteObject(bitmap);
    return std::max(0, index);
}

void ApplicationGrid::update_icons() {
    clear_images();
    if (!icon_pixels_) return;
    images_ = ImageList_Create(icon_pixels_, icon_pixels_, ILC_COLOR32 | ILC_MASK, 1, 8);
    if (!images_) return;
    const auto fallback = static_cast<HICON>(LoadImageW(nullptr, IDI_APPLICATION, IMAGE_ICON,
        icon_pixels_, icon_pixels_, LR_SHARED));
    if (!fallback || ImageList_AddIcon(images_, fallback) != 0) {
        ImageList_Destroy(images_);
        images_ = nullptr;
        return;
    }
    ListView_SetImageList(list_, images_, LVSIL_NORMAL);
    const auto& snapshot = model_.snapshot();
    for (int item = 0; const auto index = row_index(item); ++item) {
        const auto slot = snapshot->entries[*index].source_slot;
        const auto icon = std::ranges::find(cache_, slot, &windows::AppIcon::slot);
        LVITEMW patch{};
        patch.mask = LVIF_IMAGE;
        patch.iItem = item;
        patch.iImage = icon == cache_.end() ? 0 : add_image(*icon);
        ListView_SetItem(list_, &patch);
    }
}

bool ApplicationGrid::keyboard(MSG& msg) {
    if (!window_ || (msg.hwnd != window_ && !IsChild(window_, msg.hwnd))) return false;
    if (msg.message == WM_KEYDOWN) {
        if (msg.wParam == VK_ESCAPE) { back_(owner_); return true; }
        if (msg.wParam == VK_F5) {
            if (!(msg.lParam & (1LL << 30))) refresh();
            return true;
        }
        if (msg.wParam == VK_RETURN) {
            if (msg.hwnd == list_ || msg.hwnd == search_) {
                if (std::exchange(search_posted_, false)) search();
                // The native icon view owns spatial movement. Enter commits local selection only.
                auto item = ListView_GetNextItem(list_, -1, LVNI_FOCUSED);
                if (item < 0 && ListView_GetItemCount(list_)) item = 0;
                if (item >= 0) {
                    SetFocus(list_);
                    ListView_SetItemState(list_, item, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
                    select_row(item);
                }
                return true;
            }
            if (msg.hwnd == back_button_ || msg.hwnd == refresh_button_ || msg.hwnd == favorite_ ||
                msg.hwnd == previous_ || msg.hwnd == next_) {
                if (!(msg.lParam & (1LL << 30))) SendMessageW(msg.hwnd, BM_CLICK, 0, 0);
                return true;
            }
        }
    }
    return IsDialogMessageW(window_, &msg) != FALSE;
}

LRESULT CALLBACK ApplicationGrid::procedure(HWND hwnd, UINT msg, WPARAM w, LPARAM l) {
    auto self = reinterpret_cast<ApplicationGrid*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (msg == WM_NCCREATE) {
        self = static_cast<ApplicationGrid*>(reinterpret_cast<CREATESTRUCTW*>(l)->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
        self->window_ = hwnd;
    }
    if (!self) return DefWindowProcW(hwnd, msg, w, l);
    if (msg == WM_NCDESTROY) {
        if (self->font_) DeleteObject(self->font_);
        if (self->images_) ImageList_Destroy(self->images_);
        self->font_ = nullptr;
        self->images_ = nullptr;
        self->window_ = self->list_ = nullptr;
        self->icon_pixels_ = 0;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
        return DefWindowProcW(hwnd, msg, w, l);
    }
    return self->message(msg, w, l);
}

LRESULT ApplicationGrid::message(UINT msg, WPARAM w, LPARAM l) {
    switch (msg) {
    case WM_CREATE: return create_controls() ? 0 : -1;
    case WM_SIZE:
        if (w != SIZE_MINIMIZED) layout();
        return 0;
    case WM_SYSCOLORCHANGE:
        if (list_) {
            ListView_SetBkColor(list_, GetSysColor(COLOR_WINDOW));
            ListView_SetTextBkColor(list_, GetSysColor(COLOR_WINDOW));
            ListView_SetTextColor(list_, GetSysColor(COLOR_WINDOWTEXT));
            InvalidateRect(list_, nullptr, TRUE);
        }
        break;
    case WM_DPICHANGED: {
        dpi_ = HIWORD(w);
        font();
        const auto& r = *reinterpret_cast<const RECT*>(l);
        SetWindowPos(window_, nullptr, r.left, r.top, r.right - r.left, r.bottom - r.top, SWP_NOZORDER | SWP_NOACTIVATE);
        layout();
        return 0;
    }
    case WM_GETMINMAXINFO: {
        auto& minimum = reinterpret_cast<MINMAXINFO*>(l)->ptMinTrackSize;
        minimum = {MulDiv(490, dpi_, 96), MulDiv(275, dpi_, 96)};
        return 0;
    }
    case WM_COMMAND: {
        const auto child = reinterpret_cast<HWND>(l);
        if (!child) break;
        if (child == search_ && HIWORD(w) == EN_CHANGE) {
            if (!search_posted_) {
                search_posted_ = PostMessageW(window_, apply_search, 0, 0) != FALSE;
                if (!search_posted_) search();
            }
            return 0;
        }
        if (HIWORD(w) != BN_CLICKED || !IsWindowEnabled(child)) break;
        if (child == back_button_) back_(owner_);
        else if (child == refresh_button_) refresh();
        else if (child == previous_) page(-1);
        else if (child == next_) page(1);
        else if (child == favorite_ && ListView_GetNextItem(list_, -1, LVNI_SELECTED) >= 0 && model_.toggle_favorite())
            search(true);
        return 0;
    }
    case WM_NOTIFY: {
        const auto& notice = *reinterpret_cast<NMHDR*>(l);
        if (!rendering_ && notice.hwndFrom == list_ && notice.code == LVN_ITEMCHANGED) {
            const auto& changed = *reinterpret_cast<NMLISTVIEW*>(l);
            if ((changed.uChanged & LVIF_STATE) && ((changed.uNewState ^ changed.uOldState) & LVIS_SELECTED)) {
                if (changed.uNewState & LVIS_SELECTED) select_row(changed.iItem);
                else update_actions();
            }
        }
        return 0;
    }
    case apply_search:
        if (std::exchange(search_posted_, false)) search();
        return 0;
    case WM_TIMER:
        if (w == deadline_timer && Clock::now() >= deadline_) timeout();
        return 0;
    case WM_CLOSE: back_(owner_); return 0;
    }
    return DefWindowProcW(window_, msg, w, l);
}

} // namespace gwin::ui
