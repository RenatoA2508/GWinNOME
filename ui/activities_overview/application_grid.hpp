#pragma once

#include "platform/windows/application_source.hpp"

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

    void* owner_;
    Back back_;
    HWND window_{}, back_button_{}, refresh_button_{}, search_label_{}, search_{}, list_{}, status_{},
        favorite_{}, previous_{}, next_{};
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
    std::vector<std::size_t> matches_;
    std::deque<windows::AppIcon> cache_;
    windows::ApplicationSource source_;
    windows::CatalogFault fault_{};
};

} // namespace gwin::ui
