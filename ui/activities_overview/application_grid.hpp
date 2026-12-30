#pragma once

#include "platform/windows/application_source.hpp"
#include "platform/windows/controlled_launch.hpp"
#include "platform/windows/organization_store.hpp"

#include <commctrl.h>
#include <deque>

namespace gwin::ui {

class ApplicationGrid {
public:
    using Back = void (*)(void*);
    ApplicationGrid(void* owner, Back back) : owner_(owner), back_(back) {}
    ~ApplicationGrid() { close(); }

    bool open(HWND parent, bool spanish);
    void close();
    bool keyboard(MSG&);
    void language(bool spanish);
    void complete(windows::CatalogResult);
    void source_exited(bool retired);
    void set_fault(windows::CatalogFault fault) { fault_ = fault; }
    void configure_launch(windows::LaunchMode mode) { launcher_.configure(mode); }
    HANDLE launch_event(std::size_t slot) const { return launcher_.event(slot); }
    void launch_update(std::size_t slot, bool messages_drained);
    std::wstring launch_diagnostics(bool spanish) const;
    HANDLE organization_event() const { return store_.event(); }
    void organization_update();
    std::wstring organization_diagnostics() const;

    HWND window() const { return window_; }
    windows::ApplicationSource& source() { return source_; }
    std::size_t icon_cache_bytes() const;

private:
    static LRESULT CALLBACK procedure(HWND, UINT, WPARAM, LPARAM);
    LRESULT message(UINT, WPARAM, LPARAM);
    HWND control(const wchar_t*, DWORD, int, DWORD extended = 0);
    bool create_controls();
    void layout();
    void font();
    void search(bool reveal_selection = false);
    void show_page(bool reveal_selection = false);
    void page(int direction);
    void select_row(int);
    void status();
    void update_actions();
    void refresh();
    void schedule();
    bool submit(catalog::Generation, int, std::vector<std::size_t> slots = {});
    void timeout();
    void clear_images();
    void update_icons();
    int add_image(const windows::AppIcon&);
    std::optional<std::size_t> row_index(int item) const;
    bool visible_selection() const;
    launch::Context launch_context() const;
    void launch_status();
    bool launch_input(const MSG&);
    void launch_request();
    void revoke_launch();
    bool create_organization_controls();
    void layout_organization(int width, int height);
    void organization_language();
    void organization_lists();
    void organization_actions(bool selectable);
    bool organization_command(HWND, unsigned);
    void organization_changed(bool folders = false);
    INT_PTR choice(HWND) const;

    void* owner_;
    Back back_;
    HWND window_{}, back_button_{}, refresh_button_{}, search_label_{}, search_{}, list_{}, status_{},
        favorite_{}, previous_{}, next_{}, open_button_{}, launch_status_{};
    HWND view_label_{}, view_{}, organize_{}, folder_label_{}, folder_name_{}, folder_add_{},
        folder_rename_{}, folder_delete_{}, destination_label_{}, destination_{}, move_app_{},
        move_up_{}, move_down_{}, folder_up_{}, folder_down_{}, forget_{}, reset_{};
    HFONT font_{};
    HIMAGELIST images_{};
    UINT dpi_{96};
    int icon_pixels_{};
    bool spanish_{}, rendering_{}, search_posted_{}, unavailable_{}, icons_blocked_{};
    catalog::Generation refresh_queued_{};
    std::size_t per_page_{1}, page_{};
    std::uint64_t serial_{}, active_{};
    Tick deadline_{};
    bool active_icons_{};
    catalog::Model model_;
    catalog::Organization organization_;
    windows::OrganizationStore store_;
    catalog::FolderId open_folder_{};
    bool favorites_view_{}, organization_open_{}, organization_loading_{true}, organization_saving_{}, searching_{};
    std::optional<windows::OrganizationStore::Status> organization_status_;
    bool organization_invalid_{}, fixture_favorite_{};
    long long organization_load_us_{}, organization_save_us_{}, projection_us_{};
    std::vector<std::size_t> matches_;
    std::deque<windows::AppIcon> cache_;
    windows::ApplicationSource source_;
    windows::CatalogFault fault_{};
    windows::ControlledLaunch launcher_;
    launch::Gate launch_gate_;
    launch::Outcome launch_outcome_;
    windows::LaunchReport launch_report_;
    std::uint64_t surface_epoch_{}, selection_epoch_{}, gesture_{};
    Tick permit_deadline_{}, outcome_deadline_{};
    WPARAM launch_press_{};
    long long issue_us_{}, consume_us_{};
};

} // namespace gwin::ui
