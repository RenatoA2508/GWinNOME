#pragma once

#include "core/state.hpp"

#include <windows.h>

namespace gwin::ui {

enum class BarAction { activities, inspector };

class TopBar {
public:
    using Dispatch = void (*)(void*, BarAction, HWND);
    TopBar(void* owner, Dispatch dispatch) : owner_(owner), dispatch_(dispatch) {}
    ~TopBar() { close(); }
    TopBar(const TopBar&) = delete;
    TopBar& operator=(const TopBar&) = delete;

    bool open(HWND inspector, const MonitorView&, bool spanish, bool limited);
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
    void labels();
    bool clock();
    bool placement_current() const;

    void* owner_;
    Dispatch dispatch_;
    HWND window_{}, activities_{}, clock_{}, status_{}, inspector_{}, close_{};
    HFONT font_{};
    HBRUSH background_{};
    MonitorView monitor_;
    Rect placement_;
    bool spanish_{}, limited_{};
    std::uint64_t clock_updates_{};
};

} // namespace gwin::ui
