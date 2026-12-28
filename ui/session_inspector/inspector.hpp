#pragma once
#include <windows.h>
#include <array>
#include <string>

namespace gwin::ui {

enum class View { windows, monitors, capabilities, diagnostics };
enum class Intent { refresh, language, safe_mode, close, export_diagnostics, view };
using Dispatch = void (*)(void*, Intent);
using SystemMessage = void (*)(void*, UINT, WPARAM, LPARAM);

class Inspector {
public:
    Inspector(void* owner, Dispatch dispatch, SystemMessage system, bool spanish, bool safe)
        : owner_(owner), dispatch_(dispatch), system_(system), spanish_(spanish), safe_(safe) {}
    bool create(HINSTANCE instance, int show);
    bool keyboard(MSG& message);
    HWND window() const { return host_; }
    bool spanish() const { return spanish_; }
    View view() const { return view_; }
    void switch_language();
    void safe_mode();
    void display(std::wstring summary, std::wstring body, bool purge = false);

private:
    static LRESULT CALLBACK procedure(HWND, UINT, WPARAM, LPARAM);
    LRESULT message(UINT, WPARAM, LPARAM);
    bool controls();
    void labels();
    void layout();
    void send(Intent intent) { dispatch_(owner_, intent); }

    void* owner_;
    Dispatch dispatch_;
    SystemMessage system_;
    bool spanish_, safe_;
    View view_{View::windows};
    HWND host_{}, summary_{}, text_{};
    std::array<HWND, 9> buttons_{};
    std::wstring displayed_;
};

} // namespace gwin::ui
