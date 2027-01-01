#include "application_grid.hpp"

#include <algorithm>
#include <utility>

namespace gwin::ui {

std::size_t ApplicationGrid::folder_count() const {
    return searching_ || overview_search_ || favorites_view_ || open_folder_ ? 0 : library_.organization.folders().size();
}

std::size_t ApplicationGrid::tile_count() const { return folder_count() + matches_.size(); }

std::optional<std::size_t> ApplicationGrid::match_position(int item) const {
    if (item < 0 || static_cast<std::size_t>(item) >= per_page_) return {};
    const auto at = page_ * per_page_ + static_cast<std::size_t>(item);
    if (at < folder_count() || at >= tile_count()) return {};
    return at - folder_count();
}

catalog::FolderId ApplicationGrid::folder_tile(int item) const {
    if (item < 0 || static_cast<std::size_t>(item) >= per_page_) return 0;
    const auto at = page_ * per_page_ + static_cast<std::size_t>(item);
    return at < folder_count() ? library_.organization.folders()[at].id : 0;
}

void ApplicationGrid::update_back_label() {
    const auto* group = library_.organization.folder(open_folder_);
    SetWindowTextW(back_button_, group && !searching_ ? (spanish_ ? L"Volver a cuadrícula" : L"Back to grid") :
        (spanish_ ? L"Volver a actividades" : L"Back to Activities"));
    if (!overview_search_) {
        std::wstring title = spanish_ ? L"Aplicaciones" : L"Applications";
        if (group && !searching_) title += L"  ·  " + group->name;
        SetWindowTextW(window_, title.c_str());
    }
}

void ApplicationGrid::show_folder(catalog::FolderId folder) {
    if (folder && !library_.organization.folder(folder)) return;
    open_folder_ = folder;
    favorites_view_ = false;
    organization_invalid_ = false;
    const auto* group = library_.organization.folder(folder);
    SetWindowTextW(folder_name_, group ? group->name.c_str() : L"");
    organization_lists();
    search();
    SetFocus(ListView_GetItemCount(list_) ? list_ : back_button_);
}

std::vector<catalog::Identity> ApplicationGrid::visible_identities() const {
    std::vector<catalog::Identity> result;
    if (const auto& snapshot = library_.model.snapshot()) {
        result.reserve(matches_.size());
        for (const auto row : matches_) result.push_back(snapshot->entries[row].identity);
    }
    return result;
}

int ApplicationGrid::hit_tile(POINT screen) const {
    if (WindowFromPoint(screen) != list_ || !ScreenToClient(list_, &screen)) return -1;
    LVHITTESTINFO hit{};
    hit.pt = screen;
    const auto item = ListView_HitTest(list_, &hit);
    return (hit.flags & LVHT_ONITEM) ? item : -1;
}

void ApplicationGrid::begin_drag(int item) {
    const auto index = row_index(item);
    const auto& snapshot = library_.model.snapshot();
    if (!index || !snapshot || library_.organization_loading || overview_search_ || searching_ || search_posted_ ||
        library_.model.pending() || library_.unavailable || GetForegroundWindow() != window_) return;
    const auto& id = snapshot->entries[*index].identity;
    if (id.kind == catalog::IdentityKind::launch_fixture) return;
    launch_press_ = 0;
    revoke_launch();
    drag_ = Drag{id, snapshot->generation};
}

void ApplicationGrid::update_drag(POINT point) {
    const auto item = hit_tile(point);
    const bool root = open_folder_ && WindowFromPoint(point) == back_button_;
    SetCursor(LoadCursorW(nullptr, item >= 0 || root ? IDC_SIZEALL : IDC_NO));
    if (item == drop_item_) return;
    if (drop_item_ >= 0) ListView_SetItemState(list_, drop_item_, 0, LVIS_DROPHILITED);
    drop_item_ = item;
    if (drop_item_ >= 0) ListView_SetItemState(list_, drop_item_, LVIS_DROPHILITED, LVIS_DROPHILITED);
}

void ApplicationGrid::cancel_drag() {
    if (!drag_) return;
    drag_.reset();
    drag_finished_ = std::chrono::steady_clock::now();
    ++drag_cancellations_;
    if (drop_item_ >= 0) ListView_SetItemState(list_, std::exchange(drop_item_, -1), 0, LVIS_DROPHILITED);
    if (GetCapture() == window_) ReleaseCapture();
}

void ApplicationGrid::finish_drag(POINT point) {
    const auto started = std::chrono::steady_clock::now();
    auto drag = std::exchange(drag_, std::nullopt);
    drag_finished_ = started;
    if (drop_item_ >= 0) ListView_SetItemState(list_, std::exchange(drop_item_, -1), 0, LVIS_DROPHILITED);
    if (GetCapture() == window_) ReleaseCapture();
    const auto& snapshot = library_.model.snapshot();
    if (!drag || !snapshot || drag->generation != snapshot->generation || library_.model.pending() || library_.unavailable ||
        search_posted_ || searching_ || GetForegroundWindow() != window_) {
        ++drag_cancellations_;
        return;
    }
    auto visible = visible_identities();
    const auto source = std::ranges::find(visible, drag->item);
    if (source == visible.end()) { ++drag_cancellations_; return; }
    const auto item = hit_tile(point);
    const auto folder = folder_tile(item);
    bool changed{};
    if (folder || (open_folder_ && WindowFromPoint(point) == back_button_))
        changed = library_.organization.move_to(drag->item, folder);
    else if (const auto target = match_position(item)) {
        const auto from = static_cast<std::size_t>(source - visible.begin());
        changed = library_.organization.relocate(favorites_view_, std::move(visible), from, *target);
    }
    if (changed) {
        ++drag_commits_;
        organization_changed();
        drag_update_us_ = std::chrono::duration_cast<std::chrono::microseconds>(
            std::chrono::steady_clock::now() - started).count();
    } else ++drag_cancellations_;
}

void ApplicationGrid::organization_menu(POINT point) {
    if (overview_search_ || library_.organization_loading) return;
    int item = hit_tile(point);
    if (point.x == -1 && point.y == -1) {
        item = ListView_GetNextItem(list_, -1, LVNI_FOCUSED);
        RECT bounds{};
        if (item < 0 || !ListView_GetItemRect(list_, item, &bounds, LVIR_BOUNDS)) return;
        point = {bounds.left, bounds.bottom};
        ClientToScreen(list_, &point);
    }
    const auto& snapshot = library_.model.snapshot();
    if (!snapshot || item < 0 || search_posted_ || library_.model.pending()) return;
    const auto generation = snapshot->generation;
    const auto folder = folder_tile(item);
    const auto row = row_index(item);
    const auto id = row ? std::optional{snapshot->entries[*row].identity} : std::nullopt;
    if (!folder && (!id || id->kind == catalog::IdentityKind::launch_fixture)) return;
    const auto menu = CreatePopupMenu();
    if (!menu) return;
    const auto add = [&](UINT_PTR command, const wchar_t* es, const wchar_t* en) {
        AppendMenuW(menu, MF_STRING, command, spanish_ ? es : en);
    };
    bool adding_favorite = false;
    if (folder) {
        add(1, L"Abrir carpeta", L"Open folder");
        add(2, L"Organizar carpeta", L"Organize folder");
    } else {
        const auto& favorites = library_.organization.favorites();
        adding_favorite = std::ranges::find(favorites, *id) == favorites.end();
        if (adding_favorite) add(3, L"Marcar favorita", L"Add favorite");
        else add(3, L"Quitar de favoritos", L"Remove favorite");
        if (library_.organization.membership(*id)) add(4, L"Mover fuera de carpetas", L"Move outside folders");
        if (!library_.organization.folders().empty()) {
            const auto rooms = CreatePopupMenu();
            if (rooms) {
                for (const auto& group : library_.organization.folders())
                    AppendMenuW(rooms, MF_STRING, 100 + group.id, group.name.c_str());
                if (!AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(rooms),
                    spanish_ ? L"Mover a carpeta" : L"Move to folder")) DestroyMenu(rooms);
            }
        }
    }
    const auto command = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON,
        point.x, point.y, 0, window_, nullptr);
    DestroyMenu(menu);
    if (!command || !window_ || !library_.model.snapshot() || generation != library_.model.snapshot()->generation ||
        search_posted_ || library_.model.pending()) return;
    if (command == 1 || command == 2) {
        show_folder(folder);
        if (command == 2 && !organization_open_) SendMessageW(organize_, BM_CLICK, 0, 0);
    } else if (id) {
        if (command == 3) set_favorite(generation, *id, adding_favorite);
        else if (library_.organization.move_to(*id, command == 4 ? 0 : static_cast<catalog::FolderId>(command - 100)))
            organization_changed();
    }
}
} // namespace gwin::ui
