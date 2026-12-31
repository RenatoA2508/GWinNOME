#pragma once
#include <windows.h>
#include <array>
#include <string>
#include "ui/rendering/cards.hpp"

namespace gwin::ui {

enum class View { windows, monitors, capabilities, diagnostics };
enum class Intent { refresh, language, safe_mode, close, export_diagnostics, view, activities, top_bar, reserve_bar, tray };
using Dispatch = void (*)(void*, Intent);
using SystemMessage = void (*)(void*, UINT, WPARAM, LPARAM);

class Inspector {
public:
    Inspector(void* owner, Dispatch dispatch, SystemMessage system, bool spanish, bool safe, bool fallback)
        : owner_(owner), dispatch_(dispatch), system_(system), spanish_(spanish), safe_(safe), cards_(fallback) {}
    ~Inspector();
    bool create(HINSTANCE instance, int show);
    bool keyboard(MSG& message);
    HWND window() const { return host_; }
    bool spanish() const { return spanish_; }
    View view() const { return view_; }
    bool accelerated() const { return !safe_ && cards_.accelerated(); }
    void switch_language();
    void safe_mode();
    void activities_available(bool available);
    void top_bar_available(bool available);
    void shell_controls(bool reserve, bool tray, const wchar_t* reserve_action,
                        const wchar_t* tray_action, const wchar_t* status);
    void display(std::wstring summary, std::wstring body, bool purge = false);

private:
    static LRESULT CALLBACK procedure(HWND, UINT, WPARAM, LPARAM);
    LRESULT message(UINT, WPARAM, LPARAM);
    bool controls();
    void labels();
    void layout();
    void update_font();
    void send(Intent intent) { dispatch_(owner_, intent); }

    void* owner_;
    Dispatch dispatch_;
    SystemMessage system_;
    bool spanish_, safe_;
    View view_{View::windows};
    HWND host_{}, summary_{}, text_{}, shell_status_{};
    std::array<HWND, 13> buttons_{};
    HFONT font_{};
    workspace::Cards cards_;
    std::wstring status_;
    std::wstring displayed_;
};

} // namespace gwin::ui
