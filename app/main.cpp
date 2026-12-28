#include "ui/session_inspector/inspector.hpp"
#include <shellapi.h>
#include <string_view>

namespace {
using namespace gwin::ui;

struct App {
    bool safe, spanish;
    Inspector view{this, route, spanish, safe};

    static void route(void* owner, Intent intent) { static_cast<App*>(owner)->handle(intent); }
    void handle(Intent intent) {
        switch (intent) {
        case Intent::close: DestroyWindow(view.window()); return;
        case Intent::safe_mode: safe = true; view.safe_mode(); break;
        case Intent::language: view.switch_language(); break;
        default: break;
        }
        render();
    }
    void render() {
        const bool es = view.spanish();
        view.display(safe ? (es ? L"Modo seguro" : L"Safe mode") : L"GWinNOME Core",
                     es ? L"Inspector listo." : L"Inspector ready.");
    }
};
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show) {
    int count{};
    const auto args = CommandLineToArgvW(GetCommandLineW(), &count);
    if (!args) return 1;
    bool safe{}, spanish = PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_SPANISH;
    for (int i = 1; i < count; ++i) {
        const std::wstring_view arg = args[i];
        if (arg == L"--safe-mode") safe = true;
        if (arg == L"--es") spanish = true;
        if (arg == L"--en") spanish = false;
    }
    LocalFree(args);
    App app{safe, spanish};
    if (!app.view.create(instance, show)) return 2;
    app.render();
    MSG message{};
    int status{};
    while ((status = GetMessageW(&message, nullptr, 0, 0)) > 0) {
        if (app.view.keyboard(message)) continue;
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return status < 0 ? 3 : static_cast<int>(message.wParam);
}
