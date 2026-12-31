#pragma once

#include "core/state.hpp"

#include <windows.h>

namespace gwin::ui {

enum class BarAction { activities, inspector, close };

class TopBar {
public:
    using Dispatch = void (*)(void*, BarAction, HWND);
    using NativeMessage = void (*)(void*, UINT, WPARAM, LPARAM);
    TopBar(void* owner, Dispatch dispatch, NativeMessage native = nullptr)
        : owner_(owner), dispatch_(dispatch), native_(native) {}
    ~TopBar() { close(); }
    TopBar(const TopBar&) = delete;
    TopBar& operator=(const TopBar&) = delete;

    bool open(HWND inspector, const MonitorView&, bool spanish, bool limited);
    bool prepare_reserved(Rect placement, unsigned dpi, bool spanish);
    bool show_reserved(Rect placement);
    void hide_reserved();
    void focus_reserved();
    void language(bool spanish, bool limited);
    static bool clear_foreground(NativeKey key = 0);
    void close();
    void focus(HWND inspector);
    void update(const MonitorView&, bool spanish, bool limited);
    void validate_foreground(NativeKey key = 0);
    bool keyboard(MSG&);
    HWND window() const { return window_; }
    std::uint64_t clock_updates() const { return clock_updates_; }

private:
    static LRESULT CALLBACK procedure(HWND, UINT, WPARAM, LPARAM);
    LRESULT message(UINT, WPARAM, LPARAM);
    bool create_controls();
    void layout_controls(unsigned dpi);
    bool create_window(HWND parent);
    void request_close();
    void labels();
    bool clock();
    bool placement_current() const;

    void* owner_;
    Dispatch dispatch_;
    NativeMessage native_;
    HWND window_{}, activities_{}, clock_{}, status_{}, inspector_{}, close_{};
    HFONT font_{};
    HBRUSH background_{};
    MonitorView monitor_;
    Rect placement_;
    bool spanish_{}, limited_{};
    std::uint64_t clock_updates_{};
};

} // namespace gwin::ui
