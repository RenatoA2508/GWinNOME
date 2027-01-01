#include "application_grid.hpp"
#include "edit_field.hpp"
#include "favorites_dash.hpp"

#include <oleacc.h>
#include <shellapi.h>
#include <windowsx.h>

#include <algorithm>
#include <array>
#include <iterator>
#include <map>

namespace gwin::ui {
namespace {
constexpr wchar_t grid_class[] = L"GWinNOME.ApplicationGrid";
constexpr int back_id = 310, refresh_id = 311, search_id = 312, list_id = 313, favorite_id = 314,
              previous_id = 315, next_id = 316, status_id = 317, open_id = 318, launch_status_id = 319;
constexpr UINT apply_search = WM_APP + 1;
constexpr UINT take_drag_capture = WM_APP + 2;
constexpr std::size_t max_page = 32, icon_cache_limit = 64;
constexpr int cell_width = 145, cell_height = 95;
using Clock = std::chrono::steady_clock;

}

bool ApplicationGrid::open(HWND parent, bool spanish, std::wstring_view query) {
    if (window_) return false;
    ++surface_epoch_;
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
    overview_search_ = !query.empty();
    const auto created = CreateWindowExW(WS_EX_CONTROLPARENT, grid_class, L"",
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, bounds.left, bounds.top, bounds.right - bounds.left,
        bounds.bottom - bounds.top, parent, nullptr, instance, this);
    if (!created) return false;
    load_organization();
    language(spanish);
    ShowWindow(window_, SW_SHOWNORMAL);
    SetFocus(search_);
    if (overview_search_) {
        const std::wstring initial(query);
        SetWindowTextW(search_, initial.c_str());
        SendMessageW(search_, EM_SETSEL, initial.size(), static_cast<LPARAM>(initial.size()));
    }
    refresh();
    return true;
}

void ApplicationGrid::close() {
    if (const auto hwnd = window()) DestroyWindow(hwnd);
}

void ApplicationGrid::retire_visit() {
    destroying_ = true;
    revoke_launch();
    cancel_drag();
    launcher_.clear_reviews();
    withdraw_index();
    overview_search_ = false;
    launch_outcome_ = {};
    if (anchor_) KillTimer(anchor_, launch_timer);
    if (library_.model.pending() || library_.organization.favorites().empty()) library_.model.close();
    reset_catalog_work();
    if (library_.organization.favorites().empty()) {
        library_.source.park();
        library_.icons.clear();
    }
    library_.model.clear_selection();
    matches_ = {};
    search_posted_ = false;
    page_ = 0;
    open_folder_ = 0;
    favorites_view_ = organization_open_ = searching_ = organization_invalid_ = false;
    clear_images();
}

void ApplicationGrid::clear_controls() {
    window_ = back_button_ = refresh_button_ = search_label_ = search_ = list_ = status_ = nullptr;
    favorite_ = previous_ = next_ = open_button_ = launch_status_ = nullptr;
    view_label_ = view_ = organize_ = folder_label_ = folder_name_ = folder_add_ = nullptr;
    folder_rename_ = folder_delete_ = destination_label_ = destination_ = move_app_ = nullptr;
    move_up_ = move_down_ = folder_up_ = folder_down_ = forget_ = reset_ = nullptr;
    apps_group_ = file_group_ = files_ = settings_group_ = settings_ = nullptr;
    if (const auto font = std::exchange(font_, nullptr)) DeleteObject(font);
    if (const auto images = std::exchange(images_, nullptr)) ImageList_Destroy(images);
    if (const auto icon = std::exchange(folder_icon_, nullptr)) DestroyIcon(icon);
    icon_pixels_ = 0;
    destroying_ = false;
}

void ApplicationGrid::load_organization() {
    if (library_.organization_loading && !library_.store.event() && !library_.store.load()) {
        library_.organization_loading = false;
        organization_status_ = windows::OrganizationStore::Status::blocked;
    }
}

void ApplicationGrid::begin_overview(HWND anchor, FavoritesDash& dash) {
    anchor_ = anchor;
    dash_ = &dash;
    ++surface_epoch_;
    ++selection_epoch_;
    load_organization();
    refresh_dash();
}

void ApplicationGrid::end_overview() {
    leave_dash();
    close();
    reset_catalog_work();
    anchor_ = nullptr;
    if (library_.source.thread_handle()) library_.source.park();
    library_.model.close();
    library_.icons.clear();
    library_.icon_pixels = 0;
    library_.unavailable = false;
    dash_slots_.clear();
    dash_pixels_ = 0;
}

void ApplicationGrid::leave_dash() {
    if (!dash_) return;
    dash_->cancel_context();
    dash_->cancel_drag();
    dash_ = nullptr;
    revoke_launch();
    launcher_.clear_reviews();
    launch_outcome_ = {};
    if (anchor_) KillTimer(anchor_, launch_timer);
}

void ApplicationGrid::dash_selection_changed() {
    if (!dash_) return;
    ++selection_epoch_;
    revoke_launch();
    launch_status();
}

bool ApplicationGrid::dash_input(const MSG& msg) {
    return dash_ && !dash_->dragging() && launch_input(msg);
}

void ApplicationGrid::reset_catalog_work() {
    if (anchor_) KillTimer(anchor_, deadline_timer);
    if (active_) library_.source.invalidate(!active_icons_);
    active_ = 0;
    refresh_queued_ = 0;
    icons_blocked_ = false;
}

void ApplicationGrid::refresh_dash() {
    if (anchor_ && !window() && !library_.model.snapshot() && !library_.unavailable &&
        library_.organization_readable && !library_.organization.favorites().empty()) refresh();
    else changed_(owner_);
}

void ApplicationGrid::dash_icons(int pixels, std::vector<std::size_t> slots) {
    dash_pixels_ = pixels;
    dash_slots_ = std::move(slots);
    if (!window()) schedule();
    launch_status();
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
    search_ = control(edit_field_class(), WS_TABSTOP | ES_AUTOHSCROLL, search_id, WS_EX_CLIENTEDGE);
    const DWORD list_style = WS_TABSTOP | LVS_ICON | LVS_AUTOARRANGE | LVS_SINGLESEL |
        LVS_SHOWSELALWAYS | LVS_SHAREIMAGELISTS;
    list_ = control(WC_LISTVIEWW, list_style, list_id, WS_EX_CLIENTEDGE);
    status_ = control(L"STATIC", SS_NOPREFIX, status_id);
    favorite_ = control(L"BUTTON", WS_TABSTOP, favorite_id);
    open_button_ = control(L"BUTTON", WS_TABSTOP | WS_DISABLED, open_id);
    launch_status_ = control(L"STATIC", SS_NOPREFIX, launch_status_id);
    previous_ = control(L"BUTTON", WS_TABSTOP, previous_id);
    next_ = control(L"BUTTON", WS_TABSTOP, next_id);
    if (!back_button_ || !refresh_button_ || !search_label_ || !search_ || !list_ || !status_ ||
        !favorite_ || !previous_ || !next_ || !open_button_ || !launch_status_ ||
        !create_organization_controls() || !create_search_groups()) return false;
    initialize_edit_field(search_, catalog::query_limit);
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
    for (auto child = GetWindow(window_, GW_CHILD); child; child = GetWindow(child, GW_HWNDNEXT))
        if (child) SendMessageW(child, WM_SETFONT, reinterpret_cast<WPARAM>(next), TRUE);
    if (font_) DeleteObject(font_);
    font_ = next;
}

void ApplicationGrid::language(bool spanish) {
    spanish_ = spanish;
    if (!window()) return;
    SetWindowTextW(window_, overview_search_ ? (spanish ? L"Búsqueda de actividades" : L"Activities Search") :
        (spanish ? L"Aplicaciones" : L"Applications"));
    update_back_label();
    SetWindowTextW(refresh_button_, spanish ? L"Actualizar" : L"Refresh");
    SetWindowTextW(search_label_, spanish ? L"Buscar" : L"Search");
    SetWindowTextW(list_, spanish ? L"Cuadrícula de aplicaciones" : L"Application grid");
    SendMessageW(search_, EM_SETCUEBANNER, FALSE, reinterpret_cast<LPARAM>(
        spanish ? L"Buscar por nombre" : L"Search by name"));
    SetWindowTextW(previous_, spanish ? L"Anterior" : L"Previous");
    SetWindowTextW(next_, spanish ? L"Siguiente" : L"Next");
    SetWindowTextW(open_button_, spanish ? L"Abrir" : L"Open");
    organization_language();
    render_search_groups();
    layout();
    show_page();
}

void ApplicationGrid::layout() {
    if (!list_) return;
    RECT client{};
    GetClientRect(window_, &client);
    auto px = [&](int dip) { return MulDiv(dip, dpi_, 96); };
    const auto width = static_cast<int>(client.right);
    const auto height = static_cast<int>(client.bottom);
    const auto grid_width = overview_search_ ? std::max(1, width * 3 / 5 - px(18)) : std::max(1, width - px(24));
    const auto grid_height = std::max(1, height - px(182 + (organization_open_ ? 105 : 0)));
    MoveWindow(back_button_, px(12), px(12), px(142), px(30), TRUE);
    MoveWindow(refresh_button_, std::max(px(157), width - px(112)), px(12), px(100), px(30), TRUE);
    MoveWindow(search_label_, px(165), px(18), px(56), px(24), TRUE);
    MoveWindow(search_, px(225), px(12), std::max(1, width - px(345)), px(30), TRUE);
    MoveWindow(list_, px(12), px(87), grid_width, grid_height, TRUE);
    MoveWindow(status_, px(12), std::max(px(54), height - px(91)), grid_width, px(23), TRUE);
    MoveWindow(launch_status_, px(12), std::max(px(54), height - px(67)), grid_width, px(28), TRUE);
    const auto bottom = std::max(px(54), height - px(39));
    MoveWindow(favorite_, px(12), bottom, px(160), px(29), TRUE);
    MoveWindow(open_button_, px(176), bottom, px(90), px(29), TRUE);
    MoveWindow(previous_, std::max(px(270), width - px(218)), bottom, px(94), px(29), TRUE);
    MoveWindow(next_, std::max(px(368), width - px(112)), bottom, px(94), px(29), TRUE);
    layout_organization(width, height);
    layout_search_groups(width, height);

    RECT actual{};
    GetClientRect(list_, &actual);
    const auto columns = std::max(1L, (actual.right - px(2)) / px(cell_width));
    const auto rows = std::max(1L, (actual.bottom - px(2)) / px(cell_height));
    const auto fit = std::min(max_page, static_cast<std::size_t>(columns * rows));
    const auto pixels = std::clamp(px(40), 16, windows::icon_pixel_limit);
    const bool changed = fit != per_page_ || icon_pixels_ != pixels;
    if (icon_pixels_ != pixels) {
        icons_blocked_ = false;
        icon_pixels_ = pixels;
    }
    ListView_SetIconSpacing(list_, px(cell_width), px(cell_height));
    per_page_ = fit;
    if (changed) show_page(true);
}

void ApplicationGrid::search(bool reveal_selection) {
    if (!window()) return;
    const auto start = Clock::now();
    std::array<wchar_t, catalog::query_limit + 1> query{};
    GetWindowTextW(search_, query.data(), static_cast<int>(query.size()));
    const auto& visible = library_.model.snapshot();
    const auto key = windows::application_search_key(query.data());
    if (overview_search_) update_search_groups(key);
    searching_ = !key.empty();
    update_back_label();
    auto favorites = library_.organization.favorite_set();
    if (visible && fixture_favorite_)
        for (const auto& row : visible->entries)
            if (row.identity.kind == catalog::IdentityKind::launch_fixture) favorites.insert(row.identity);
    matches_ = visible ? catalog::filter(*visible, key, favorites) : std::vector<std::size_t>{};
    if (visible && !searching_) {
        std::erase_if(matches_, [&](std::size_t row) {
            const auto& id = visible->entries[row].identity;
            return favorites_view_ ? !favorites.contains(id) : library_.organization.membership(id) != open_folder_;
        });
        const auto& order = favorites_view_ ? library_.organization.favorites() : library_.organization.application_order();
        std::map<catalog::Identity, std::size_t> position;
        for (std::size_t i = 0; i < order.size(); ++i) position.emplace(order[i], i);
        const auto rank = [&](std::size_t row) {
            const auto found = position.find(visible->entries[row].identity);
            return found == position.end() ? order.size() : found->second;
        };
        if (!order.empty()) std::stable_sort(matches_.begin(), matches_.end(),
            [&](auto left, auto right) { return rank(left) < rank(right); });
    }
    projection_us_ = std::chrono::duration_cast<std::chrono::microseconds>(Clock::now() - start).count();
    page_ = 0;
    show_page(reveal_selection);
}

std::optional<std::size_t> ApplicationGrid::row_index(int item) const {
    const auto index = match_position(item);
    return index ? std::optional{matches_[*index]} : std::nullopt;
}

bool ApplicationGrid::visible_selection() const {
    const auto index = row_index(ListView_GetNextItem(list_, -1, LVNI_SELECTED));
    const auto& snapshot = library_.model.snapshot();
    return index && snapshot && library_.model.selection() == snapshot->entries[*index].identity;
}

void ApplicationGrid::show_page(bool reveal_selection) {
    if (!list_) return;
    cancel_drag();
    revoke_launch();
    const auto& visible = library_.model.snapshot();
    if (visible && reveal_selection && library_.model.selection()) {
        const auto position = std::ranges::find_if(matches_, [&](auto row) {
            return visible->entries[row].identity == *library_.model.selection();
        });
        if (position != matches_.end()) page_ = (folder_count() + static_cast<std::size_t>(position - matches_.begin())) / per_page_;
    }
    const auto pages = std::max(std::size_t{1}, (tile_count() + per_page_ - 1) / per_page_);
    page_ = std::min(page_, pages - 1);
    rendering_ = true;
    SendMessageW(list_, WM_SETREDRAW, FALSE, 0);
    ListView_DeleteAllItems(list_);
    for (int item = 0; static_cast<std::size_t>(item) < per_page_ &&
        page_ * per_page_ + static_cast<std::size_t>(item) < tile_count(); ++item) {
        if (const auto* folder = library_.organization.folder(folder_tile(item))) {
            auto label = folder->name + (spanish_ ? L"  ·  Carpeta" : L"  ·  Folder");
            LVITEMW entry{};
            entry.mask = LVIF_TEXT | LVIF_IMAGE;
            entry.iItem = item;
            entry.pszText = label.data();
            entry.iImage = 0;
            if (ListView_InsertItem(list_, &entry) < 0) break;
            continue;
        }
        const auto index = row_index(item);
        if (!index || !visible) break;
        const auto& row = visible->entries[*index];
        auto label = row.name;
        auto same_name = [&](const auto& other) { return other.name == row.name; };
        if ((*index && same_name(visible->entries[*index - 1])) ||
            (*index + 1 < visible->entries.size() && same_name(visible->entries[*index + 1]))) {
            auto first = *index;
            while (first && same_name(visible->entries[first - 1])) --first;
            label += L" (" + std::to_wstring(*index - first + 1) + L")";
        }
        const auto& favorites = library_.organization.favorites();
        if (std::ranges::find(favorites, row.identity) != favorites.end() ||
            (fixture_favorite_ && row.identity.kind == catalog::IdentityKind::launch_fixture))
            label += spanish_ ? L"  ★ Favorita" : L"  ★ Favorite";
        if (searching_)
            if (const auto* group = library_.organization.folder(library_.organization.membership(row.identity)))
                label += L"  ·  " + group->name;
        LVITEMW entry{};
        entry.mask = LVIF_TEXT | LVIF_IMAGE;
        entry.iItem = item;
        entry.pszText = label.data();
        entry.iImage = 0;
        const int inserted = ListView_InsertItem(list_, &entry);
        if (inserted < 0) break;
        if (library_.model.selection() == row.identity)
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
    else if (direction > 0 && (page_ + 1) * per_page_ < tile_count()) ++page_;
    else return;
    show_page();
}

void ApplicationGrid::select_row(int item) {
    const auto index = row_index(item);
    const auto& snapshot = library_.model.snapshot();
    if (!index || !snapshot) { revoke_launch(); update_actions(); return; }
    if (library_.model.selection() != snapshot->entries[*index].identity) {
        ++selection_epoch_;
        revoke_launch();
    }
    if (library_.model.select(snapshot->generation, *index)) update_actions();
}

void ApplicationGrid::update_actions() {
    const bool selectable = visible_selection();
    if ((!selectable && GetFocus() == favorite_) || (!page_ && GetFocus() == previous_) ||
        ((page_ + 1) * per_page_ >= tile_count() && GetFocus() == next_))
        SetFocus(ListView_GetItemCount(list_) ? list_ : search_);
    const auto& favorites = library_.organization.favorites();
    const bool favorite = selectable && (std::ranges::find(favorites, *library_.model.selection()) != favorites.end() ||
        (fixture_favorite_ && library_.model.selection()->kind == catalog::IdentityKind::launch_fixture));
    SetWindowTextW(favorite_, favorite ? (spanish_ ? L"Quitar de favoritos" : L"Remove favorite") :
        (spanish_ ? L"Marcar favorita" : L"Add favorite"));
    EnableWindow(favorite_, selectable && !library_.organization_loading);
    EnableWindow(previous_, page_ > 0);
    EnableWindow(next_, (page_ + 1) * per_page_ < tile_count());
    launch_status();
    organization_actions(selectable);
}

void ApplicationGrid::status() {
    if (!window() || !status_) return;
    const auto& visible = library_.model.snapshot();
    std::wstring value;
    if (library_.model.pending()) value = spanish_ ? L"Cargando aplicaciones…" : L"Loading applications…";
    else if (library_.unavailable) {
        value = spanish_ ? L"Catálogo no disponible" : L"Catalog unavailable";
        if (visible && visible->coverage != catalog::Coverage::unavailable)
            value += spanish_ ? L"  ·  Resultados anteriores" : L"  ·  Previous results";
    }
    else if (visible && visible->coverage == catalog::Coverage::partial)
        value = spanish_ ? L"Catálogo parcial" : L"Partial catalog";
    if (visible && visible->coverage != catalog::Coverage::unavailable) {
        if (!value.empty()) value += L"  ·  ";
        if (visible->entries.empty()) value += spanish_ ? L"Catálogo vacío" : L"Empty catalog";
        else if (!tile_count()) value += spanish_ ? L"Sin resultados" : L"No results";
        else {
            const auto pages = (tile_count() + per_page_ - 1) / per_page_;
            value += std::to_wstring(matches_.size()) + (spanish_ ? L" aplicaciones" : L" applications");
            if (pages > 1) value += (spanish_ ? L"  ·  Página " : L"  ·  Page ") +
                std::to_wstring(page_ + 1) + L"/" + std::to_wstring(pages);
        }
    }
    if (organization_invalid_) value += spanish_ ? L"  ·  Cambio no válido o límite alcanzado" : L"  ·  Invalid change or limit reached";
    if (library_.organization_loading) value += spanish_ ? L"  ·  Cargando organización…" : L"  ·  Loading organization…";
    else if (organization_saving_) value += spanish_ ? L"  ·  Guardando organización…" : L"  ·  Saving organization…";
    else if (organization_status_) {
        using Status = windows::OrganizationStore::Status;
        if (*organization_status_ == Status::recovered)
            value += spanish_ ? L"  ·  Archivo dañado, se cargó la copia o valores iniciales" :
                L"  ·  Damaged file, loaded backup or defaults";
        else if (*organization_status_ == Status::blocked || *organization_status_ == Status::failed)
            value += spanish_ ? L"  ·  Cambios de organización sin guardar" : L"  ·  Organization changes not saved";
    }
    std::array<wchar_t, 512> previous{};
    GetWindowTextW(status_, previous.data(), static_cast<int>(previous.size()));
    if (value != previous.data()) {
        SetWindowTextW(status_, value.c_str());
        NotifyWinEvent(EVENT_OBJECT_NAMECHANGE, status_, OBJID_CLIENT, CHILDID_SELF);
    }
}

void ApplicationGrid::refresh() {
    if (window()) cancel_drag();
    if (refresh_queued_ || (active_ && !active_icons_)) return;
    if (window()) {
        revoke_launch();
        if (!launcher_.busy()) launch_outcome_ = {};
    }
    if (dash_) {
        dash_->cancel_context();
        dash_->cancel_drag();
        revoke_launch();
        launcher_.clear_reviews();
        if (!launcher_.busy()) launch_outcome_ = {};
    }
    refresh_queued_ = library_.model.request();
    library_.unavailable = false;
    deadline_ = Clock::now() + std::chrono::seconds(3);
    if (!SetTimer(anchor_, deadline_timer, 3000, nullptr)) {
        timeout();
        return;
    }
    status();
    launch_status();
    changed_(owner_);
    schedule();
}

void ApplicationGrid::schedule() {
    if (!anchor_ || active_ || library_.source.busy() || library_.source.retiring()) return;
    if (refresh_queued_) {
        const auto generation = std::exchange(refresh_queued_, 0);
        if (!submit(generation, 0)) timeout();
        return;
    }
    const auto& snapshot = library_.model.snapshot();
    const bool grid_active = window() != nullptr;
    const auto pixels = grid_active ? icon_pixels_ : dash_pixels_;
    if (library_.unavailable || icons_blocked_ || !snapshot || !pixels || (grid_active && !images_)) return;
    if (pixels != library_.icon_pixels) {
        library_.icons.clear();
        library_.icon_pixels = pixels;
    }
    std::vector<std::size_t> slots;
    if (!grid_active) {
        for (const auto slot : dash_slots_)
            if (!library_.icon(slot, pixels)) slots.push_back(slot);
    } else for (int item = 0; item < ListView_GetItemCount(list_); ++item) {
        const auto index = row_index(item);
        if (!index) continue;
        const auto slot = snapshot->entries[*index].source_slot;
        if (slot == windows::launch_fixture_slot) continue;
        if (!library_.icon(slot, pixels)) slots.push_back(slot);
        if (slots.size() == windows::icon_batch_limit) break;
    }
    if (slots.empty()) return;
    deadline_ = Clock::now() + std::chrono::seconds(3);
    if (!SetTimer(anchor_, deadline_timer, 3000, nullptr) ||
        !submit(snapshot->generation, pixels, std::move(slots))) {
        KillTimer(anchor_, deadline_timer);
        icons_blocked_ = true;
    }
}

bool ApplicationGrid::submit(catalog::Generation generation, int pixels, std::vector<std::size_t> slots) {
    if (!windows::readable_session() || Clock::now() >= deadline_) return false;
    const auto serial = ++serial_;
    if (!library_.source.submit({serial, generation, deadline_, pixels, std::move(slots), launcher_.fixture_enabled()}, fault_))
        return false;
    if (!pixels && fault_ == windows::CatalogFault::slow_once) fault_ = windows::CatalogFault::none;
    active_ = serial;
    active_icons_ = pixels != 0;
    return true;
}

void ApplicationGrid::timeout() {
    if (!anchor_) return;
    KillTimer(anchor_, deadline_timer);
    if (active_) library_.source.invalidate(!active_icons_);
    if (library_.model.pending()) {
        library_.model.cancel();
        library_.unavailable = true;
    }
    if (active_icons_) icons_blocked_ = true;
    active_ = 0;
    refresh_queued_ = 0;
    status();
    launch_status();
    changed_(owner_);
}

void ApplicationGrid::catalog_timer() {
    if ((active_ || refresh_queued_) && Clock::now() >= deadline_) timeout();
}

void ApplicationGrid::complete(windows::CatalogResult result) {
    if (!anchor_) return;
    if (!active_ || result.job.serial != active_) { schedule(); return; }
    active_ = 0;
    if (!refresh_queued_) KillTimer(anchor_, deadline_timer);
    if (!result.job.pixels) {
        const bool accepted = result.snapshot && !result.expired && Clock::now() < result.job.deadline &&
            library_.model.publish(result.snapshot);
        library_.unavailable = !accepted || result.snapshot->coverage == catalog::Coverage::unavailable;
        if (!accepted) library_.model.cancel();
        if (!library_.unavailable) {
            library_.icons.clear();
            icons_blocked_ = false;
            if (window() || (dash_ && !library_.organization.favorites().empty()))
                launcher_.discover(library_.model.snapshot()->generation);
        }
        search(true);
    } else {
        const auto& snapshot = library_.model.snapshot();
        if (!refresh_queued_ && (result.expired || Clock::now() >= result.job.deadline)) icons_blocked_ = true;
        else if (!refresh_queued_ && snapshot && result.job.generation == snapshot->generation &&
                 result.job.pixels == (window() ? icon_pixels_ : dash_pixels_)) {
            for (const auto slot : result.job.slots) {
                const auto found = std::ranges::find(result.icons, slot, &windows::AppIcon::slot);
                if (library_.icons.size() == icon_cache_limit) library_.icons.pop_front();
                library_.icons.push_back(found == result.icons.end() ? windows::AppIcon{slot, 0, 0, {}} : std::move(*found));
            }
            if (window()) update_icons();
        }
    }
    changed_(owner_);
    schedule();
}

void ApplicationGrid::source_exited(bool retired) {
    if (!retired && anchor_ && (active_ || refresh_queued_)) timeout();
    else schedule();
}

std::size_t ApplicationGrid::icon_cache_bytes() const {
    std::size_t bytes{};
    for (const auto& icon : library_.icons) bytes += sizeof(icon) + icon.pixels.capacity() * sizeof(std::uint32_t);
    return bytes;
}

void ApplicationGrid::clear_images() {
    if (!images_) return;
    if (list_) ListView_SetImageList(list_, nullptr, LVSIL_NORMAL);
    ImageList_Destroy(images_);
    images_ = nullptr;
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
    if (!folder_icon_ && folder_count()) {
        SHSTOCKICONINFO info{sizeof(info)};
        if (SUCCEEDED(SHGetStockIconInfo(SIID_FOLDER, SHGSI_ICON | SHGSI_LARGEICON, &info))) folder_icon_ = info.hIcon;
    }
    const auto folder_image = folder_icon_ && folder_count() ? ImageList_AddIcon(images_, folder_icon_) : 0;
    const auto& snapshot = library_.model.snapshot();
    for (int item = 0; item < ListView_GetItemCount(list_); ++item) {
        LVITEMW patch{};
        patch.mask = LVIF_IMAGE;
        patch.iItem = item;
        if (const auto index = row_index(item); index && snapshot) {
            const auto slot = snapshot->entries[*index].source_slot;
            const auto* icon = library_.icon(slot, icon_pixels_);
            patch.iImage = icon ? add_application_image(images_, icon_pixels_, *icon) : 0;
        } else patch.iImage = std::max(0, folder_image);
        ListView_SetItem(list_, &patch);
    }
}

HWND ApplicationGrid::launch_surface() const {
    return dash_ ? dash_->surface() : window();
}

launch::Context ApplicationGrid::launch_context() const {
    const auto& snapshot = library_.model.snapshot();
    const auto favorite = dash_ ? dash_->selected(library_) : std::nullopt;
    const auto item = window() ? row_index(ListView_GetNextItem(list_, -1, LVNI_SELECTED)) : std::nullopt;
    DWORD session{};
    ProcessIdToSessionId(GetCurrentProcessId(), &session);
    const auto generation = snapshot ? snapshot->generation : 0;
    const auto target = [&](const catalog::Identity& identity) {
        if (identity == windows::launch_fixture_identity) return launch::fixture_target;
        return identity.kind == catalog::IdentityKind::app_model ? launcher_.lookup(identity.value) : launch::Target{};
    };
    const auto& identity = dash_ ? favorite : library_.model.selection();
    const auto selection = identity ? target(*identity) : launch::Target{};
    const bool qualified = launcher_.eligible(selection, generation);
    return {
        generation, surface_epoch_, selection_epoch_, session, selection,
        dash_ ? selection : snapshot && item ? target(snapshot->entries[*item].identity) : launch::Target{},
        !dash_ && search_posted_, library_.model.pending() || library_.unavailable, false, false,
        qualified && (!dash_ || dash_->focused()),
        launcher_.commercial() && qualified ? generation : 0,
        selection.backend
    };
}

void ApplicationGrid::launch_status() {
    if (!dash_ && (!window() || !launch_status_)) return;
    using launch::Stage;
    const auto context = launch_context();
    const bool enable = context.eligible() && !launcher_.busy();
    if (enable && launcher_.commercial() && launch_outcome_.stage == Stage::denied) launch_outcome_ = {};
    if (!dash_) {
        if (!enable && GetFocus() == open_button_) SetFocus(list_);
        EnableWindow(open_button_, enable);
    }
    const bool spanish = dash_ ? dash_->spanish() : spanish_;
    auto label = [&](const wchar_t* es, const wchar_t* en) { return spanish ? es : en; };
    const wchar_t* value{};
    const bool different_row = launcher_.commercial() && !launcher_.busy() && launch_report_.target.slot &&
        launch_report_.target != context.selected;
    switch (different_row ? Stage::idle : launch_outcome_.stage) {
    case Stage::pending: value = label(L"Validando destino…", L"Validating target…"); break;
    case Stage::denied:
        value = launcher_.commercial() ?
            label(L"Apertura denegada. Actualiza el catálogo y verifica la instalación.",
                  L"Open denied. Refresh the catalog and check the installation.") :
            label(L"Destino denegado. Revisa el fixture.", L"Target denied. Check the fixture.");
        break;
    case Stage::revoked: value = label(L"Permiso retirado antes del envío.", L"Permission withdrawn before dispatch."); break;
    case Stage::dispatched: value = label(L"Solicitud enviada a Windows…", L"Request dispatched to Windows…"); break;
    case Stage::returned: value = label(L"Windows respondió. Buscando la ventana…", L"Windows returned success. Looking for the window…"); break;
    case Stage::error: value = label(L"Error en la solicitud de apertura.", L"Error in the open request."); break;
    case Stage::unknown:
        value = launcher_.commercial() && launch_report_.returns ?
            (launch_report_.reused_process ?
                label(L"Proceso existente. Efecto sin confirmar.", L"Existing process. Effect unconfirmed.") :
            launch_report_.new_process ? label(L"Nuevo proceso. Efecto sin confirmar.", L"New process. Effect unconfirmed.") :
                label(L"Windows aceptó la solicitud. Efecto sin confirmar.", L"Windows accepted the request. Effect unconfirmed.")) :
            label(L"Resultado desconocido tras el envío.", L"Result unknown after dispatch.");
        break;
    case Stage::observed:
        value = launcher_.commercial() ? label(L"Ventana del nuevo proceso observada.", L"New process window observed.") :
            label(L"Ventana del fixture observada.", L"Fixture window observed.");
        break;
    default:
        if (!launcher_.enabled()) value = label(L"Apertura experimental deshabilitada.", L"Experimental launch disabled.");
        else if (launcher_.busy()) value = label(L"Hay una solicitud anterior pendiente.", L"A previous request is still pending.");
        else if (launcher_.commercial() && context.catalog_pending && !library_.unavailable)
            value = label(L"Validación pendiente.", L"Validation pending.");
        else if (launcher_.commercial()) {
            using Availability = windows::ControlledLaunch::Availability;
            switch (launcher_.availability(context.selected, context.generation)) {
            case Availability::review:
                value = label(L"Destino compatible. Pulsa F9 en la tarjeta para autorizar.",
                    L"Compatible target. Press F9 on its card to approve."); break;
            case Availability::pending: value = label(L"Validación pendiente.", L"Validation pending."); break;
            case Availability::unavailable:
                value = label(L"Resolución temporalmente indisponible.", L"Resolution temporarily unavailable."); break;
            case Availability::eligible:
                value = dash_ ? label(L"Autorizada. Intro o doble clic para abrir.", L"Authorized. Enter or double-click to open.") :
                    launcher_.reviewable(context.selected, context.generation) ?
                    label(L"Autorizada. Abrir o F9 para retirar.", L"Approved. Open or press F9 to withdraw.") :
                    label(L"Aplicación autorizada. Pulsa Abrir.", L"Application authorized. Press Open."); break;
            default: value = label(L"La selección no tiene un destino acreditado.",
                                   L"The selection has no approved launch target.");
            }
        } else if (dash_) value = label(L"La favorita no tiene un destino acreditado.", L"This favorite has no approved launch target.");
        else if (!enable) value = label(L"Selecciona el fixture visible para abrirlo.", L"Select the visible fixture to open it.");
        else value = label(L"Fixture autorizado. Pulsa Abrir.", L"Fixture authorized. Press Open.");
    }
    if (dash_) {
        using Storage = windows::OrganizationStore::Status;
        if (organization_saving_)
            value = label(L"Guardando organización…", L"Saving organization…");
        else if (organization_status_ == Storage::failed || organization_status_ == Storage::blocked)
            value = label(L"Cambios de organización sin guardar", L"Organization changes not saved");
        else if (dash_slots_.empty())
            value = L"";
        dash_->feedback(value);
        return;
    }
    wchar_t previous[128]{};
    GetWindowTextW(launch_status_, previous, ARRAYSIZE(previous));
    if (std::wstring_view(previous) != value) {
        SetWindowTextW(launch_status_, value);
        NotifyWinEvent(EVENT_OBJECT_NAMECHANGE, launch_status_, OBJID_CLIENT, CHILDID_SELF);
    }
}

bool ApplicationGrid::launch_input(const MSG& msg) {
    const auto list = dash_ ? dash_->list_window() : list_;
    const bool card = msg.hwnd == list && (dash_ || launcher_.commercial());
    const auto dash_moved = [&] {
        const auto dpi = GetDpiForWindow(list);
        return std::abs(msg.pt.x - dash_press_origin_.x) >= GetSystemMetricsForDpi(SM_CXDRAG, dpi) ||
            std::abs(msg.pt.y - dash_press_origin_.y) >= GetSystemMetricsForDpi(SM_CYDRAG, dpi);
    };
    if (dash_ && launch_press_ == VK_LBUTTON + 0x100 && msg.message == WM_MOUSEMOVE && dash_moved()) launch_press_ = 0;
    if (msg.hwnd != open_button_ && !card) {
        if (msg.message == WM_KEYDOWN || msg.message == WM_LBUTTONDOWN) launch_press_ = 0;
        return false;
    }
    if (card && msg.message == WM_LBUTTONDOWN) {
        launch_press_ = 0;
        return false;
    }
    const UINT mouse_down = card ? WM_LBUTTONDBLCLK : WM_LBUTTONDOWN;
    const bool mouse = msg.message == mouse_down || msg.message == WM_LBUTTONUP;
    const bool review = card && msg.wParam == VK_F9 && (msg.message == WM_KEYDOWN || msg.message == WM_KEYUP);
    const bool key = (msg.message == WM_KEYDOWN || msg.message == WM_KEYUP) &&
        (review || msg.wParam == VK_RETURN || (!card && msg.wParam == VK_SPACE));
    if (!mouse && !key) return false;
    INPUT_MESSAGE_SOURCE input{};
    const bool explicit_input = GetCurrentInputMessageSource(&input) &&
        (input.originId == IMO_HARDWARE || (input.originId == IMO_INJECTED && launcher_.injected_input())) &&
        (mouse ? input.deviceType == IMDT_MOUSE : input.deviceType == IMDT_KEYBOARD);
    bool in_control = mouse ? WindowFromPoint(msg.pt) == msg.hwnd : GetFocus() == msg.hwnd;
    if (card && in_control) {
        const int selected = ListView_GetNextItem(list, -1, LVNI_SELECTED);
        if (mouse) {
            LVHITTESTINFO hit{};
            hit.pt = msg.pt;
            in_control = ScreenToClient(list, &hit.pt) &&
                ListView_HitTest(list, &hit) == selected && (hit.flags & LVHT_ONITEM);
        } else {
            in_control = selected >= 0 && selected == static_cast<int>(ListView_GetNextItem(list, -1, LVNI_FOCUSED));
        }
    }
    const auto context = review || dash_ ? launch_context() : launch::Context{};
    const bool allowed = review ? context.selected == context.visible && !context.query_pending &&
        !context.catalog_pending && launcher_.reviewable(context.selected, context.generation) :
        dash_ ? context.eligible() && !launcher_.busy() : IsWindowEnabled(open_button_) != FALSE;
    const bool valid = explicit_input && in_control && allowed && GetForegroundWindow() == launch_surface();
    const WPARAM action = (mouse ? VK_LBUTTON : msg.wParam) + (card ? 0x100 : 0);
    const bool down = msg.message == WM_KEYDOWN || msg.message == WM_LBUTTONDOWN || msg.message == WM_LBUTTONDBLCLK;
    if (dash_ && mouse && !down && launch_press_ != action) return false;
    if (card && !valid && launch_press_ != action) return dash_ && (key || msg.message == WM_LBUTTONDBLCLK);
    if (down) {
        if (!key || !(msg.lParam & (1LL << 30))) {
            launch_press_ = valid ? action : 0;
            if (dash_ && mouse) dash_press_origin_ = msg.pt;
        }
    } else if (std::exchange(launch_press_, 0) == action && valid && (!dash_ || !mouse || !dash_moved())) {
        if (key && !card) SendMessageW(open_button_, BM_SETSTATE, FALSE, 0);
        if (review) {
            if (windows::readable_session()) {
                revoke_launch();
                if (launch_outcome_.stage != launch::Stage::dispatched) launch_outcome_ = {};
                launcher_.toggle_review(context.selected);
                launch_status();
            }
        } else launch_request();
    }
    // Mouse capture and native drawing still belong to the button.
    if (key && !card && IsWindowEnabled(open_button_)) SendMessageW(open_button_, BM_SETSTATE, down && valid, 0);
    return key || card;
}

void ApplicationGrid::launch_request() {
    if (launcher_.busy()) { revoke_launch(); return; }
    if (std::exchange(search_posted_, false)) search();
    auto context = launch_context();
    context.locked = !windows::readable_session();
    const auto surface = launch_surface();
    context.qualified = context.qualified && surface && GetForegroundWindow() == surface;
    const auto since = Clock::now();
    permit_deadline_ = since + std::chrono::seconds(2);
    outcome_deadline_ = {};
    launch_outcome_ = {++gesture_, launch::Stage::pending};
    launch_report_ = {};
    consume_us_ = 0;
    const auto issued = launch_gate_.issue(gesture_, context, permit_deadline_, since);
    issue_us_ = std::chrono::duration_cast<std::chrono::microseconds>(Clock::now() - since).count();
    if (!issued) launch_outcome_.admit(gesture_, launch::Stage::denied);
    else if (!anchor_ || !SetTimer(anchor_, launch_timer, 2000, nullptr) ||
             !launcher_.start(context.selected, context.generation, gesture_, surface, context.session, permit_deadline_)) {
        launch_gate_.revoke();
        if (anchor_) KillTimer(anchor_, launch_timer);
        launch_outcome_.admit(gesture_, launch::Stage::error);
    }
    launch_status();
}

void ApplicationGrid::revoke_launch() {
    launch_press_ = 0;
    launch_gate_.revoke();
    if (launcher_.revoke() && launch_outcome_.admit(launch_outcome_.request, launch::Stage::revoked) && anchor_)
        KillTimer(anchor_, launch_timer);
}

void ApplicationGrid::launch_tick() {
    if (!anchor_ || !launch_surface() || !launcher_.busy()) { if (anchor_) KillTimer(anchor_, launch_timer); return; }
    if (launch_outcome_.stage == launch::Stage::pending && Clock::now() >= permit_deadline_) revoke_launch();
    if (outcome_deadline_ != Tick{}) {
        const auto left = std::chrono::ceil<std::chrono::milliseconds>(outcome_deadline_ - Clock::now()).count();
        if (left <= 0 || !SetTimer(anchor_, launch_timer, static_cast<UINT>(left), nullptr)) {
            launch_outcome_.admit(launch_outcome_.request, launch::Stage::unknown);
            KillTimer(anchor_, launch_timer);
        }
    }
    launch_status();
}

void ApplicationGrid::launch_update(std::size_t slot, bool messages_drained) {
    using Stage = launch::Stage;
    using Update = windows::LaunchReport::Update;
    const auto update = launcher_.report(slot);
    if ((window() || (dash_ && !library_.organization.favorites().empty())) && library_.model.snapshot() &&
        !library_.model.pending() && !library_.unavailable)
        launcher_.discover(library_.model.snapshot()->generation);
    if (!update.gesture) { launch_status(); return; }
    launch_report_ = update;
    const auto& report = launch_report_;
    const auto surface = launch_surface();
    if (!surface || !anchor_ || report.gesture != launch_outcome_.request) {
        launch_status();
        return;
    }
    if (report.update == Update::ready) {
        auto context = launch_context();
        context.locked = !windows::readable_session();
        context.qualified = context.qualified && messages_drained && GetForegroundWindow() == surface;
        const auto before = Clock::now();
        const bool consumed = launch_gate_.consume(report.gesture, context, before);
        consume_us_ = std::chrono::duration_cast<std::chrono::microseconds>(Clock::now() - before).count();
        if (!consumed || !launcher_.approve()) revoke_launch();
    }
    if (report.dispatches && launch_outcome_.admit(report.gesture, Stage::dispatched)) {
        outcome_deadline_ = report.dispatched_at + std::chrono::seconds(3);
        const auto remaining = std::chrono::ceil<std::chrono::milliseconds>(outcome_deadline_ - Clock::now()).count();
        if (remaining <= 0 || !SetTimer(anchor_, launch_timer, static_cast<UINT>(remaining), nullptr))
            launch_outcome_.admit(report.gesture, Stage::unknown);
    }
    if (report.returns) launch_outcome_.admit(report.gesture, Stage::returned);
    switch (report.update) {
    case Update::denied: launch_outcome_.admit(report.gesture, Stage::denied); break;
    case Update::revoked: launch_outcome_.admit(report.gesture, Stage::revoked); break;
    case Update::error: launch_outcome_.admit(report.gesture, Stage::error); break;
    case Update::unknown: launch_outcome_.admit(report.gesture, Stage::unknown); break;
    case Update::observed: launch_outcome_.admit(report.gesture, Stage::observed); break;
    default: break;
    }
    if (report.finished) {
        launch_gate_.revoke();
        KillTimer(anchor_, launch_timer);
    }
    launch_status();
}

std::wstring ApplicationGrid::launch_diagnostics(bool spanish) const {
    if (!launcher_.enabled()) return {};
    const auto& r = launch_report_;
    std::wstring result = spanish ? L"Lanzamiento controlado (µs)\r\n" : L"Controlled launch (µs)\r\n";
    result += L"gesture=" + std::to_wstring(gesture_) + L" report=" + std::to_wstring(r.gesture) +
        L" requests=" + std::to_wstring(r.dispatches) + L" returns=" + std::to_wstring(r.returns) +
        L" pid=" + std::to_wstring(r.pid) + L" error=" + std::to_wstring(r.error) + L"\r\n" +
        L"validation=" + std::to_wstring(r.validation_us) + L" issue=" + std::to_wstring(issue_us_) +
        L" consume=" + std::to_wstring(consume_us_) + L" dispatch=" + std::to_wstring(r.dispatch_us) +
        L" api=" + std::to_wstring(r.api_us) + L" observation=" + std::to_wstring(r.observation_us) + L"\r\n";
    if (launcher_.commercial()) {
        const auto generation = library_.model.snapshot() ? library_.model.snapshot()->generation : 0;
        std::size_t managed{}, packaged{}, compatible{}, total{};
        if (const auto& snapshot = library_.model.snapshot()) {
            total = snapshot->entries.size();
            for (const auto& row : snapshot->entries) {
                if (row.identity.kind != catalog::IdentityKind::app_model) continue;
                const auto target = launcher_.lookup(row.identity.value);
                const auto state = launcher_.availability(target, generation);
                using Availability = windows::ControlledLaunch::Availability;
                if (state == Availability::eligible) {
                    if (target.backend == launch::Backend::win32) ++managed;
                    else if (target.backend == launch::Backend::packaged) ++packaged;
                } else if (state == Availability::review) ++compatible;
            }
        }
        result += L"discovery=" + std::to_wstring(launcher_.discovery_us()) +
            L" new_process=" + std::to_wstring(r.new_process) +
            L" outcome=" + std::to_wstring(static_cast<unsigned>(launch_outcome_.stage)) +
            L" target=" + std::to_wstring(r.target.slot) +
            L" activation_returned=" + std::to_wstring(r.activation_returned) +
            L" hresult=" + std::to_wstring(r.activation_hr) +
            L" reused_process=" + std::to_wstring(r.reused_process) +
            launcher_.policy_report(generation) +
            L" total=" + std::to_wstring(total) + L" managed=" + std::to_wstring(managed) +
            L" packaged=" + std::to_wstring(packaged) + L" compatible=" + std::to_wstring(compatible) + L"\r\n";
    }
    return result;
}

bool ApplicationGrid::keyboard(MSG& msg) {
    if (!window() || (msg.hwnd != window_ && !IsChild(window_, msg.hwnd))) return false;
    if (drag_ && msg.message == WM_KEYDOWN && msg.wParam == VK_ESCAPE) { cancel_drag(); return true; }
    if (msg.hwnd == list_ && msg.message == WM_LBUTTONDBLCLK &&
        Clock::now() - drag_finished_ < std::chrono::milliseconds(GetDoubleClickTime())) {
        auto press = msg;
        press.message = WM_LBUTTONDOWN;
        DispatchMessageW(&press);
        return true;
    }
    if (msg.hwnd == list_ && msg.message == WM_KEYDOWN && msg.wParam == VK_RETURN) {
        if (const auto folder = folder_tile(ListView_GetNextItem(list_, -1, LVNI_FOCUSED))) {
            if (!(msg.lParam & (1LL << 30))) show_folder(folder);
            return true;
        }
    }
    if (msg.hwnd == list_ && msg.message == WM_LBUTTONDBLCLK && folder_tile(hit_tile(msg.pt))) {
        show_folder(folder_tile(hit_tile(msg.pt)));
        return true;
    }
    if (!drag_ && launch_input(msg)) return true;
    if (msg.message == WM_KEYDOWN) {
        if (msg.wParam == VK_TAB && (msg.hwnd == search_ || msg.hwnd == folder_name_) &&
            !(GetKeyState(VK_CONTROL) & 0x8000)) {
            if (const auto next = GetNextDlgTabItem(window_, msg.hwnd, (GetKeyState(VK_SHIFT) & 0x8000) != 0))
                SetFocus(next);
            return true;
        }
        if ((msg.wParam == VK_ESCAPE || msg.wParam == VK_RETURN) &&
            (msg.hwnd == view_ || msg.hwnd == destination_) &&
            SendMessageW(msg.hwnd, CB_GETDROPPEDSTATE, 0, 0)) return false;
        if (msg.wParam == VK_ESCAPE) {
            if (open_folder_ && !searching_) show_folder(0);
            else back_(owner_);
            return true;
        }
        if (msg.hwnd == list_ && (msg.wParam == VK_APPS ||
            (msg.wParam == VK_F10 && GetKeyState(VK_SHIFT) < 0))) {
            organization_menu({-1, -1});
            return true;
        }
        if (msg.wParam == VK_RETURN && (msg.hwnd == files_ || msg.hwnd == settings_)) return true;
        if (msg.wParam == VK_F5) {
            if (!(msg.lParam & (1LL << 30))) refresh();
            return true;
        }
        if (msg.wParam == VK_RETURN) {
            if (msg.hwnd == list_ || msg.hwnd == search_) {
                if (overview_search_ && !GetWindowTextLengthW(search_)) { back_(owner_); return true; }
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
                msg.hwnd == previous_ || msg.hwnd == next_ || msg.hwnd == organize_ ||
                msg.hwnd == folder_add_ || msg.hwnd == folder_rename_ || msg.hwnd == folder_delete_ ||
                msg.hwnd == move_app_ || msg.hwnd == move_up_ || msg.hwnd == move_down_ ||
                msg.hwnd == folder_up_ || msg.hwnd == folder_down_ || msg.hwnd == forget_ || msg.hwnd == reset_) {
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
    if (msg == WM_DESTROY) {
        self->retire_visit();
        return 0;
    }
    if (msg == WM_NCDESTROY) {
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
        self->clear_controls();
        return DefWindowProcW(hwnd, msg, w, l);
    }
    return self->destroying_ ? DefWindowProcW(hwnd, msg, w, l) : self->message(msg, w, l);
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
        minimum = {MulDiv(490, dpi_, 96), MulDiv(organization_open_ ? 410 : 310, dpi_, 96)};
        return 0;
    }
    case WM_COMMAND: {
        const auto child = reinterpret_cast<HWND>(l);
        if (!child) break;
        if (organization_command(child, HIWORD(w))) return 0;
        if (child == search_ && HIWORD(w) == EN_CHANGE) {
            cancel_drag();
            revoke_launch();
            if (overview_search_) withdraw_index();
            if (!search_posted_) {
                search_posted_ = PostMessageW(window_, apply_search, 0, 0) != FALSE;
                if (!search_posted_) search();
            }
            launch_status();
            return 0;
        }
        if (HIWORD(w) != BN_CLICKED || !IsWindowEnabled(child)) break;
        if (child == back_button_) {
            if (open_folder_ && !searching_) show_folder(0);
            else back_(owner_);
        }
        else if (child == refresh_button_) refresh();
        else if (child == previous_) page(-1);
        else if (child == next_) page(1);
        else if (child == favorite_ && !library_.organization_loading && !search_posted_ && visible_selection()) {
            if (library_.model.selection()->kind == catalog::IdentityKind::launch_fixture) {
                fixture_favorite_ = !fixture_favorite_;
                search(true);
            } else {
                const auto identity = *library_.model.selection();
                const auto& favorites = library_.organization.favorites();
                set_favorite(library_.model.snapshot()->generation, identity,
                    std::ranges::find(favorites, identity) == favorites.end());
            }
        }
        return 0;
    }
    case WM_NOTIFY: {
        const auto& notice = *reinterpret_cast<NMHDR*>(l);
        if (!rendering_ && notice.hwndFrom == list_ && notice.code == LVN_BEGINDRAG) {
            ++drag_notifications_;
            begin_drag(reinterpret_cast<NMLISTVIEW*>(l)->iItem);
            if (drag_ && !PostMessageW(window_, take_drag_capture, 0, 0)) cancel_drag();
        }
        if (!rendering_ && notice.hwndFrom == list_ && notice.code == LVN_ITEMCHANGED) {
            const auto& changed = *reinterpret_cast<NMLISTVIEW*>(l);
            if ((changed.uChanged & LVIF_STATE) && ((changed.uNewState ^ changed.uOldState) & LVIS_SELECTED)) {
                if (changed.uNewState & LVIS_SELECTED) select_row(changed.iItem);
                else {
                    ++selection_epoch_;
                    revoke_launch();
                    update_actions();
                }
            }
        }
        return 0;
    }
    case WM_MOUSEMOVE: case WM_LBUTTONUP:
        if (drag_) {
            POINT point{GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            ClientToScreen(window_, &point);
            if (msg == WM_MOUSEMOVE) update_drag(point);
            else finish_drag(point);
            return 0;
        }
        break;
    case WM_CAPTURECHANGED: cancel_drag(); break;
    case take_drag_capture:
        if (drag_ && !library_.model.pending() && GetKeyState(VK_LBUTTON) < 0) SetCapture(window_);
        else cancel_drag();
        return 0;
    case WM_CONTEXTMENU:
        if (reinterpret_cast<HWND>(w) == list_) {
            organization_menu({GET_X_LPARAM(l), GET_Y_LPARAM(l)});
            return 0;
        }
        break;
    case apply_search:
        if (std::exchange(search_posted_, false)) {
            if (overview_search_ && !GetWindowTextLengthW(search_)) { back_(owner_); return 0; }
            search();
        }
        return 0;
    case WM_TIMER:
        if (w == index_timer) submit_index();
        return 0;
    case WM_ACTIVATE:
        if (LOWORD(w) == WA_INACTIVE) { cancel_drag(); revoke_launch(); }
        foreground_changed_(owner_);
        break;
    case WM_CANCELMODE:
        cancel_drag();
        revoke_launch();
        break;
    case WM_CLOSE: back_(owner_); return 0;
    }
    return DefWindowProcW(window_, msg, w, l);
}

} // namespace gwin::ui
