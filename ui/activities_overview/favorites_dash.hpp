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
    bool create(HWND parent, HWND applications);
    void detach();
    void font(HFONT);
    void layout(int width, int top, UINT dpi);
    std::vector<std::size_t> update(const ApplicationLibrary&, bool spanish);
    bool page(HWND button);
    bool keyboard_target(HWND child) const { return child == list_; }
    HWND list_window() const { return list_; }
    HWND surface() const { return parent_; }
    bool focused() const { return list_ && GetFocus() == list_ && IsWindowVisible(list_) && !drag_; }
    bool spanish() const { return spanish_; }
    bool updating() const { return updating_; }
    void feedback(const wchar_t*);
    void info_tip(NMLVGETINFOTIPW&) const;
    std::optional<catalog::Identity> selected(const ApplicationLibrary&) const;
    struct Removal {
        catalog::Generation generation;
        catalog::Identity identity;
        bool operator==(const Removal&) const = default;
    };
    std::optional<Removal> removal(const ApplicationLibrary&) const;
    bool removal_anchor(RECT&) const;
    void defer_context(const ApplicationLibrary&, const NMITEMACTIVATE&);
    bool cancel_context();
    std::optional<Removal> take_context();
    static constexpr UINT_PTR context_timer = 2;
    struct Move { catalog::Generation generation; catalog::Identity from, to; };
    std::optional<Move> key_move(const ApplicationLibrary&, int direction) const;
    bool begin_drag(int from);
    bool dragging() const { return drag_.has_value(); }
    bool recent_drag() const;
    bool draw_insertion(const DRAWITEMSTRUCT&) const;
    LRESULT draw_icons(const NMLVCUSTOMDRAW&) const;
    void drag_over(POINT screen);
    std::optional<Move> drop(const ApplicationLibrary&, POINT screen);
    void cancel_drag();
    void tab_order() const;
    int icon_pixels() const { return pixels_; }

private:
    void clear_images();
    void arrange(std::size_t count, bool paged);
    std::optional<catalog::Identity> identity_at(const ApplicationLibrary&, int item) const;
    std::optional<Move> move(const ApplicationLibrary&, int from, int to) const;
    HWND parent_{}, list_{}, status_{}, feedback_{}, previous_{}, next_{}, applications_{}, insertion_{};
    HIMAGELIST images_{};
    catalog::Generation generation_{};
    std::vector<std::size_t> visible_;
    std::size_t page_{}, page_size_{1}, count_{};
    int pixels_{}, width_{}, top_{};
    UINT dpi_{96};
    bool spanish_{}, updating_{};
    std::wstring feedback_text_;
    std::optional<Removal> pending_context_;
    ULONGLONG context_due_{};
    struct Drag { int from; int boundary{-1}; };
    std::optional<Drag> drag_;
    Tick drag_finished_{};
};

} // namespace gwin::ui
