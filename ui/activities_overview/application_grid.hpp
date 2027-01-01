#pragma once

#include "application_library.hpp"
#include "platform/windows/controlled_launch.hpp"
#include "platform/windows/indexed_search.hpp"

#include <commctrl.h>

namespace gwin::ui {

class FavoritesDash;

class ApplicationGrid {
public:
    using Back = void (*)(void*);
    ApplicationGrid(ApplicationLibrary& library, void* owner, Back back, Back changed, Back foreground_changed)
        : library_(library), owner_(owner), back_(back), changed_(changed), foreground_changed_(foreground_changed) {}
    ~ApplicationGrid() { close(); }

    bool open(HWND parent, bool spanish, std::wstring_view query = {});
    void close();
    void begin_overview(HWND anchor, FavoritesDash&);
    void end_overview();
    void leave_dash();
    void dash_selection_changed();
    bool dash_input(const MSG& msg);
    bool move_favorite(catalog::Generation, const catalog::Identity&, const catalog::Identity&);
    bool remove_dash_favorite(catalog::Generation, const catalog::Identity&);
    void dash_icons(int pixels, std::vector<std::size_t> slots);
    bool watching_catalog() const { return anchor_ != nullptr; }
    static constexpr UINT_PTR deadline_timer = 7;
    static constexpr UINT_PTR launch_timer = 8;
    void catalog_timer();
    void launch_tick();
    bool keyboard(MSG&);
    void language(bool spanish);
    void complete(windows::CatalogResult);
    void source_exited(bool retired);
    void set_fault(windows::CatalogFault fault) { fault_ = fault; }
    void configure_launch(windows::LaunchMode mode) { launcher_.configure(mode); }
    HANDLE launch_event(std::size_t slot) const { return launcher_.event(slot); }
    void launch_update(std::size_t slot, bool messages_drained);
    std::wstring launch_diagnostics(bool spanish) const;
    HANDLE organization_event() const { return library_.store.event(); }
    void organization_update();
    std::wstring organization_diagnostics() const;
    bool overview_search() const { return overview_search_; }
    HANDLE index_event() const { return indexed_.event(); }
    void index_update();
    void index_test_mode(windows::IndexedSearch::TestMode mode) { indexed_.test_mode(mode); }
    std::wstring search_diagnostics() const;

    HWND window() const { return destroying_ ? nullptr : window_; }
    windows::ApplicationSource& source() { return library_.source; }
    std::size_t icon_cache_bytes() const;

private:
    static LRESULT CALLBACK procedure(HWND, UINT, WPARAM, LPARAM);
    LRESULT message(UINT, WPARAM, LPARAM);
    HWND control(const wchar_t*, DWORD, int, DWORD extended = 0);
    bool create_controls();
    void retire_visit();
    void clear_controls();
    void layout();
    void font();
    void search(bool reveal_selection = false);
    void show_page(bool reveal_selection = false);
    void page(int direction);
    void select_row(int);
    void status();
    void update_actions();
    void refresh();
    void load_organization();
    void refresh_dash();
    void reset_catalog_work();
    void schedule();
    bool submit(catalog::Generation, int, std::vector<std::size_t> slots = {});
    void timeout();
    void clear_images();
    void update_icons();
    std::optional<std::size_t> row_index(int item) const;
    std::optional<std::size_t> match_position(int item) const;
    std::size_t tile_count() const;
    std::size_t folder_count() const;
    catalog::FolderId folder_tile(int item) const;
    void show_folder(catalog::FolderId);
    void update_back_label();
    void begin_drag(int);
    void update_drag(POINT);
    void finish_drag(POINT);
    void cancel_drag();
    int hit_tile(POINT screen) const;
    void organization_menu(POINT);
    std::vector<catalog::Identity> visible_identities() const;
    bool visible_selection() const;
    launch::Context launch_context() const;
    HWND launch_surface() const;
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
    bool set_favorite(catalog::Generation, const catalog::Identity&, bool favorite);
    INT_PTR choice(HWND) const;
    bool create_search_groups();
    void layout_search_groups(int width, int height);
    void update_search_groups(std::wstring_view);
    void render_search_groups();
    void withdraw_index();
    void submit_index();
    static constexpr UINT_PTR index_timer = 4;

    ApplicationLibrary& library_;
    void* owner_;
    Back back_, changed_, foreground_changed_;
    HWND anchor_{};
    FavoritesDash* dash_{};
    std::vector<std::size_t> dash_slots_;
    int dash_pixels_{};
    HWND window_{}, back_button_{}, refresh_button_{}, search_label_{}, search_{}, list_{}, status_{},
        favorite_{}, previous_{}, next_{}, open_button_{}, launch_status_{};
    HWND view_label_{}, view_{}, organize_{}, folder_label_{}, folder_name_{}, folder_add_{},
        folder_rename_{}, folder_delete_{}, destination_label_{}, destination_{}, move_app_{},
        move_up_{}, move_down_{}, folder_up_{}, folder_down_{}, forget_{}, reset_{};
    HWND apps_group_{}, file_group_{}, files_{}, settings_group_{}, settings_{};
    HFONT font_{};
    HIMAGELIST images_{};
    HICON folder_icon_{};
    UINT dpi_{96};
    int icon_pixels_{};
    bool spanish_{}, rendering_{}, search_posted_{}, icons_blocked_{}, destroying_{};
    catalog::Generation refresh_queued_{};
    std::size_t per_page_{1}, page_{};
    std::uint64_t serial_{}, active_{};
    Tick deadline_{};
    bool active_icons_{};
    catalog::FolderId open_folder_{};
    bool favorites_view_{}, organization_open_{}, organization_saving_{}, searching_{};
    std::optional<windows::OrganizationStore::Status> organization_status_;
    bool organization_invalid_{}, fixture_favorite_{};
    long long organization_load_us_{}, organization_save_us_{}, projection_us_{};
    std::vector<std::size_t> matches_;
    windows::IndexedSearch indexed_;
    search::Generation index_generation_;
    std::wstring index_query_;
    std::optional<windows::IndexedSearch::Result> index_result_;
    bool overview_search_{}, index_pending_{}, index_sent_{};
    Tick index_due_{};
    std::uint64_t index_submitted_{}, index_received_{}, index_withdrawn_{};
    long long index_first_us_{}, index_complete_us_{};
    struct Drag {
        catalog::Identity item;
        catalog::Generation generation{};
    };
    std::optional<Drag> drag_;
    Tick drag_finished_{};
    int drop_item_{-1};
    long long drag_update_us_{};
    std::uint64_t drag_commits_{}, drag_cancellations_{}, drag_notifications_{};
    windows::CatalogFault fault_{};
    windows::ControlledLaunch launcher_;
    launch::Gate launch_gate_;
    launch::Outcome launch_outcome_;
    windows::LaunchReport launch_report_;
    std::uint64_t surface_epoch_{}, selection_epoch_{}, gesture_{};
    Tick permit_deadline_{}, outcome_deadline_{};
    WPARAM launch_press_{};
    POINT dash_press_origin_{};
    long long issue_us_{}, consume_us_{};
};

} // namespace gwin::ui
