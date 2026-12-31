#pragma once

#include "application_library.hpp"

namespace gwin::ui {

class FavoritesDash {
public:
    static constexpr int height = 110;
    FavoritesDash() = default;
    ~FavoritesDash();
    FavoritesDash(const FavoritesDash&) = delete;
    FavoritesDash& operator=(const FavoritesDash&) = delete;
    bool create(HWND parent);
    void detach();
    void font(HFONT);
    void layout(int width, int top, UINT dpi);
    std::vector<std::size_t> update(const ApplicationLibrary&, bool spanish);
    bool page(HWND button);
    bool keyboard_target(HWND child) const { return child == list_; }
    bool invoke(const NMHDR&) const;
    std::optional<catalog::Identity> selected(const ApplicationLibrary&) const;
    void tab_order() const;
    int icon_pixels() const { return pixels_; }

private:
    void clear_images();
    HWND parent_{}, list_{}, status_{}, previous_{}, next_{};
    HIMAGELIST images_{};
    catalog::Generation generation_{};
    std::vector<std::size_t> visible_;
    std::size_t page_{}, page_size_{1}, count_{};
    int pixels_{};
};

} // namespace gwin::ui
