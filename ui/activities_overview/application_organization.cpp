#include "application_grid.hpp"
#include "favorites_dash.hpp"
#include "edit_field.hpp"

#include <array>
#include <algorithm>

namespace gwin::ui {
namespace {
constexpr INT_PTR favorites_choice = -2;
}

bool ApplicationGrid::create_organization_controls() {
    view_label_ = control(L"STATIC", SS_NOPREFIX, 0);
    view_ = control(L"COMBOBOX", WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST, 320);
    organize_ = control(L"BUTTON", WS_TABSTOP, 321);
    folder_label_ = control(L"STATIC", SS_NOPREFIX, 0);
    folder_name_ = control(edit_field_class(), WS_TABSTOP | ES_AUTOHSCROLL, 322, WS_EX_CLIENTEDGE);
    folder_add_ = control(L"BUTTON", WS_TABSTOP, 323);
    folder_rename_ = control(L"BUTTON", WS_TABSTOP, 324);
    folder_delete_ = control(L"BUTTON", WS_TABSTOP, 325);
    destination_label_ = control(L"STATIC", SS_NOPREFIX, 0);
    destination_ = control(L"COMBOBOX", WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST, 326);
    move_app_ = control(L"BUTTON", WS_TABSTOP, 327);
    move_up_ = control(L"BUTTON", WS_TABSTOP, 328);
    move_down_ = control(L"BUTTON", WS_TABSTOP, 329);
    folder_up_ = control(L"BUTTON", WS_TABSTOP, 330);
    folder_down_ = control(L"BUTTON", WS_TABSTOP, 331);
    forget_ = control(L"BUTTON", WS_TABSTOP, 332);
    reset_ = control(L"BUTTON", WS_TABSTOP, 333);
    const std::array controls{view_label_, view_, organize_, folder_label_, folder_name_, folder_add_, folder_rename_,
        folder_delete_, destination_label_, destination_, move_app_, move_up_, move_down_, folder_up_, folder_down_,
        forget_, reset_};
    if (std::ranges::find(controls, nullptr) != controls.end()) return false;
    initialize_edit_field(folder_name_, catalog::folder_name_limit);
    return true;
}

void ApplicationGrid::organization_language() {
    SetWindowTextW(view_label_, spanish_ ? L"Vista" : L"View");
    SetWindowTextW(organize_, organization_open_ ? (spanish_ ? L"Cerrar organización" : L"Close organization") :
        (spanish_ ? L"Organizar" : L"Organize"));
    SetWindowTextW(folder_label_, spanish_ ? L"Nombre" : L"Folder name");
    SetWindowTextW(folder_add_, spanish_ ? L"Crear carpeta" : L"New folder");
    SetWindowTextW(folder_rename_, spanish_ ? L"Renombrar" : L"Rename");
    SetWindowTextW(folder_delete_, spanish_ ? L"Eliminar" : L"Delete");
    SetWindowTextW(destination_label_, spanish_ ? L"Destino" : L"Destination");
    SetWindowTextW(move_app_, spanish_ ? L"Mover app" : L"Move app");
    SetWindowTextW(move_up_, spanish_ ? L"App antes" : L"App earlier");
    SetWindowTextW(move_down_, spanish_ ? L"App después" : L"App later");
    SetWindowTextW(folder_up_, spanish_ ? L"Carpeta antes" : L"Folder earlier");
    SetWindowTextW(folder_down_, spanish_ ? L"Carpeta después" : L"Folder later");
    SetWindowTextW(forget_, spanish_ ? L"Quitar ausentes" : L"Forget missing");
    SetWindowTextW(reset_, spanish_ ? L"Restablecer" : L"Reset");
    organization_lists();
}

INT_PTR ApplicationGrid::choice(HWND combo) const {
    const auto selected = SendMessageW(combo, CB_GETCURSEL, 0, 0);
    return selected == CB_ERR ? 0 : SendMessageW(combo, CB_GETITEMDATA, selected, 0);
}

void ApplicationGrid::organization_lists() {
    auto fill = [&](HWND combo, INT_PTR current, bool view) {
        SendMessageW(combo, CB_RESETCONTENT, 0, 0);
        auto add = [&](const wchar_t* label, INT_PTR id) {
            const auto row = SendMessageW(combo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(label));
            if (row < 0) return;
            SendMessageW(combo, CB_SETITEMDATA, row, id);
            if (current == id) SendMessageW(combo, CB_SETCURSEL, row, 0);
        };
        add(view ? (spanish_ ? L"Aplicaciones sin carpeta" : L"Apps outside folders") :
            (spanish_ ? L"Fuera de carpetas" : L"Outside folders"), 0);
        if (view) add(spanish_ ? L"Favoritos" : L"Favorites", favorites_choice);
        for (const auto& group : library_.organization.folders()) add(group.name.c_str(), group.id);
        if (SendMessageW(combo, CB_GETCURSEL, 0, 0) == CB_ERR) SendMessageW(combo, CB_SETCURSEL, 0, 0);
    };
    fill(view_, favorites_view_ ? favorites_choice : static_cast<INT_PTR>(open_folder_), true);
    fill(destination_, choice(destination_), false);
}

void ApplicationGrid::layout_organization(int width, int height) {
    if (!reset_) return;
    auto px = [&](int dip) { return MulDiv(dip, dpi_, 96); };
    const auto place = [&](HWND child, int x, int y, int w, int h = 28) {
        MoveWindow(child, px(x), y, px(w), px(h), TRUE);
    };
    place(view_label_, 12, px(57), 56);
    MoveWindow(view_, px(71), px(51), std::max(px(90), width - px(247)), px(220), TRUE);
    MoveWindow(organize_, std::max(px(175), width - px(169)), px(51), px(157), px(28), TRUE);
    const auto top = height - px(192);
    place(folder_label_, 12, top + px(4), 70);
    place(folder_name_, 85, top, 139);
    place(folder_add_, 228, top, 90);
    place(folder_rename_, 322, top, 75);
    place(folder_delete_, 401, top, 66);
    place(destination_label_, 12, top + px(39), 70);
    place(destination_, 85, top + px(35), 139, 220);
    place(move_app_, 228, top + px(35), 72);
    place(move_up_, 304, top + px(35), 76);
    place(move_down_, 384, top + px(35), 83);
    place(folder_up_, 12, top + px(70), 103);
    place(folder_down_, 119, top + px(70), 112);
    place(forget_, 235, top + px(70), 117);
    place(reset_, 356, top + px(70), 111);
    for (auto child : {folder_label_, folder_name_, folder_add_, folder_rename_, folder_delete_, destination_label_,
        destination_, move_app_, move_up_, move_down_, folder_up_, folder_down_, forget_, reset_}) {
        if (!organization_open_ && GetFocus() == child) SetFocus(organize_);
        ShowWindow(child, organization_open_ ? SW_SHOWNA : SW_HIDE);
    }
}

void ApplicationGrid::organization_actions(bool selected) {
    if (!reset_) return;
    const bool editable = !library_.organization_loading && organization_open_;
    const auto& snapshot = library_.model.snapshot();
    const auto& selection = library_.model.selection();
    const bool app = editable && selected && selection->kind != catalog::IdentityKind::launch_fixture;
    const auto position = match_position(ListView_GetNextItem(list_, -1, LVNI_SELECTED));
    const auto folder = std::ranges::find(library_.organization.folders(), open_folder_, &catalog::Folder::id);
    const auto& folders = library_.organization.folders();
    const auto target = static_cast<catalog::FolderId>(choice(destination_));
    const bool moving = app && target != library_.organization.membership(*selection);
    const auto enable = [&](HWND child, bool active) {
        if (!active && GetFocus() == child) SetFocus(organize_);
        EnableWindow(child, active);
    };
    enable(folder_name_, editable);
    enable(folder_add_, editable);
    enable(folder_rename_, editable && folder != folders.end());
    enable(folder_delete_, editable && folder != folders.end());
    enable(move_app_, moving);
    enable(move_up_, app && !searching_ && position && *position > 0);
    enable(move_down_, app && !searching_ && position && *position + 1 < matches_.size());
    enable(folder_up_, editable && folder != folders.end() && folder != folders.begin());
    enable(folder_down_, editable && folder != folders.end() && folder + 1 != folders.end());
    enable(forget_, editable && snapshot && snapshot->coverage == catalog::Coverage::complete && !library_.model.pending() && !library_.unavailable);
    enable(reset_, editable);
}

bool ApplicationGrid::organization_command(HWND child, unsigned notice) {
    auto folder_name = [&] {
        std::array<wchar_t, catalog::folder_name_limit + 1> name{};
        GetWindowTextW(folder_name_, name.data(), static_cast<int>(name.size()));
        return std::wstring(name.data());
    };
    auto show_name = [&] {
        const auto* group = library_.organization.folder(open_folder_);
        SetWindowTextW(folder_name_, group ? group->name.c_str() : L"");
    };
    if (notice == CBN_SELCHANGE && child == view_) {
        const auto current = choice(view_);
        favorites_view_ = current == favorites_choice;
        open_folder_ = current > 0 ? static_cast<catalog::FolderId>(current) : 0;
        organization_invalid_ = false;
        show_name();
        search();
        return true;
    }
    if (notice == CBN_SELCHANGE && child == destination_) {
        organization_actions(visible_selection());
        return true;
    }
    if (notice != BN_CLICKED || !IsWindowEnabled(child)) return false;
    if (child == organize_) {
        organization_open_ = !organization_open_;
        organization_language();
        if (organization_open_) show_name();
        layout();
        organization_actions(visible_selection());
        return true;
    }
    if (library_.organization_loading || !organization_open_) return false;
    bool changed{}, folders{};
    if (child == folder_add_) {
        changed = folders = library_.organization.name_folder(0, folder_name());
        if (changed) {
            open_folder_ = library_.organization.folders().back().id;
            favorites_view_ = false;
        }
    } else if (child == folder_rename_) {
        changed = folders = library_.organization.name_folder(open_folder_, folder_name());
    } else if (child == folder_delete_) {
        changed = folders = library_.organization.remove_folder(open_folder_);
        if (changed) open_folder_ = 0;
    } else if (child == move_app_) {
        if (!search_posted_ && visible_selection())
            changed = library_.organization.move_to(*library_.model.selection(), static_cast<catalog::FolderId>(choice(destination_)));
    } else if (child == move_up_ || child == move_down_) {
        if (!searching_ && !search_posted_ && visible_selection()) {
            const auto position = match_position(ListView_GetNextItem(list_, -1, LVNI_SELECTED));
            if (position) changed = library_.organization.order(favorites_view_, visible_identities(), *position,
                child == move_up_ ? -1 : 1);
        }
    } else if (child == folder_up_ || child == folder_down_) {
        changed = folders = library_.organization.move_folder(open_folder_, child == folder_up_ ? -1 : 1);
    } else if (child == forget_ || child == reset_) {
        const auto prompt = child == reset_ ?
            (spanish_ ? L"¿Restablecer favoritos, carpetas y orden de GWinNOME?" :
                L"Reset GWinNOME favorites, folders and order?") :
            (spanish_ ? L"¿Quitar referencias a aplicaciones ausentes del catálogo actual?" :
                L"Remove references to apps missing from the current catalog?");
        if (MessageBoxW(window_, prompt, L"GWinNOME", MB_ICONQUESTION | MB_YESNO | MB_DEFBUTTON2) != IDYES ||
            !window_) return true;
        if (child == reset_) {
            changed = folders = true;
            library_.organization = {};
            favorites_view_ = false;
            open_folder_ = 0;
        } else if (library_.model.snapshot() && !library_.model.pending() && !library_.unavailable) {
            changed = library_.organization.forget_absent(*library_.model.snapshot());
        }
    } else return false;
    if (changed) {
        if (folders) show_name();
        organization_changed(folders);
    } else if (child != forget_) {
        organization_invalid_ = true;
        status();
    }
    return true;
}

void ApplicationGrid::organization_changed(bool folders) {
    organization_invalid_ = false;
    organization_saving_ = library_.store.save(library_.organization);
    if (!organization_saving_) organization_status_ = windows::OrganizationStore::Status::failed;
    if (folders) organization_lists();
    search(true);
    changed_(owner_);
}

bool ApplicationGrid::set_favorite(catalog::Generation generation, const catalog::Identity& identity, bool favorite) {
    const auto& snapshot = library_.model.snapshot();
    if (!library_.organization_readable || library_.organization_loading ||
        !snapshot || snapshot->generation != generation ||
        std::ranges::find(snapshot->entries, identity, &catalog::Entry::identity) == snapshot->entries.end())
        return false;
    const auto& favorites = library_.organization.favorites();
    if ((std::ranges::find(favorites, identity) != favorites.end()) == favorite) return false;
    if (!library_.organization.toggle(identity)) return false;
    organization_changed();
    return true;
}

bool ApplicationGrid::remove_dash_favorite(catalog::Generation generation, const catalog::Identity& identity) {
    if (!dash_ || GetForegroundWindow() != dash_->surface() || !windows::readable_session()) return false;
    const auto target = dash_->removal(library_);
    if (!target || target->generation != generation || target->identity != identity) return false;
    dash_selection_changed();
    return set_favorite(generation, identity, false);
}

bool ApplicationGrid::move_favorite(catalog::Generation generation, const catalog::Identity& from,
                                    const catalog::Identity& to) {
    if (!dash_ || GetForegroundWindow() != dash_->surface() || !windows::readable_session()) return false;
    const auto favorites = library_.favorites();
    if (!favorites.snapshot || favorites.snapshot->generation != generation) return false;
    std::vector<catalog::Identity> order;
    order.reserve(favorites.rows.size());
    for (const auto row : favorites.rows) order.push_back(favorites.snapshot->entries[row].identity);
    const auto source = std::ranges::find(order, from), target = std::ranges::find(order, to);
    if (source == order.end() || target == order.end()) return false;
    const auto i = static_cast<std::size_t>(source - order.begin()), j = static_cast<std::size_t>(target - order.begin());
    dash_selection_changed();
    if (!library_.organization.relocate(true, std::move(order), i, j, true)) return false;
    organization_changed();
    return true;
}

void ApplicationGrid::organization_update() {
    auto result = library_.store.take();
    if (!result) return;
    organization_status_ = result->status;
    if (result->loaded) {
        library_.organization = std::move(*result->loaded);
        library_.organization_loading = false;
        library_.organization_readable = result->status != windows::OrganizationStore::Status::blocked;
        organization_load_us_ = result->elapsed_us;
        if (window()) {
            organization_lists();
            search(true);
        }
        refresh_dash();
    } else {
        organization_saving_ = false;
        organization_save_us_ = result->elapsed_us;
        status();
        if (dash_) launch_status();
    }
}

std::wstring ApplicationGrid::organization_diagnostics() const {
    if (!library_.store.event()) return {};
    return L"organization_load_us=" + std::to_wstring(organization_load_us_) +
        L" organization_save_us=" + std::to_wstring(organization_save_us_) +
        L" organization_projection_us=" + std::to_wstring(projection_us_) +
        L" drag_commits=" + std::to_wstring(drag_commits_) + L" drag_cancellations=" + std::to_wstring(drag_cancellations_) +
        L" drag_notifications=" + std::to_wstring(drag_notifications_) +
        L" drag_update_us=" + std::to_wstring(drag_update_us_) + L"\r\n";
}

} // namespace gwin::ui
