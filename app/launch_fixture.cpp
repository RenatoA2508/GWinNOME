#include <windows.h>
#include "platform/windows/launch_fixture.hpp"

using namespace gwin::windows;

static LRESULT CALLBACK fixture_window(HWND window, UINT message, WPARAM w, LPARAM l) {
    switch (message) {
    case WM_DESTROY:
        RemovePropW(window, launch_fixture_ready);
        PostQuitMessage(0);
        return 0;
    case WM_PAINT: {
        PAINTSTRUCT paint{};
        const auto dc = BeginPaint(window, &paint);
        RECT bounds{};
        GetClientRect(window, &bounds);
        DrawTextW(dc, L"Fixture de lanzamiento  /  Launch fixture", -1, &bounds,
                  DT_SINGLELINE | DT_CENTER | DT_VCENTER);
        EndPaint(window, &paint);
        return 0;
    }
    }
    return DefWindowProcW(window, message, w, l);
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR arguments, int show) {
    if (*arguments) return 1;
    WNDCLASSW type{};
    type.hInstance = instance;
    type.lpfnWndProc = fixture_window;
    type.lpszClassName = launch_fixture_class;
    type.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    type.hbrBackground = GetSysColorBrush(COLOR_WINDOW);
    if (!RegisterClassW(&type)) return 2;
    const auto window = CreateWindowExW(0, launch_fixture_class, launch_fixture_title, WS_OVERLAPPEDWINDOW,
                                       CW_USEDEFAULT, CW_USEDEFAULT, 445, 170, nullptr, nullptr, instance, nullptr);
    if (!window || !SetPropW(window, launch_fixture_ready, reinterpret_cast<HANDLE>(1))) return 3;
    ShowWindow(window, show);
    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == WM_KEYDOWN && msg.wParam == VK_ESCAPE) DestroyWindow(window);
        else {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    return 0;
}
