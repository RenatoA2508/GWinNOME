#include "native.hpp"

#include <cwchar>
#include <iterator>
#include <string_view>

namespace {
constexpr UINT_PTR tick = 1;

LRESULT CALLBACK counter_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_TIMER:
        if (wp == tick) {
            auto count = GetWindowLongPtrW(hwnd, GWLP_USERDATA);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, (count + 1) % 1000000);
            InvalidateRect(hwnd, nullptr, FALSE);
        }
        return 0;
    case WM_PAINT: {
        PAINTSTRUCT paint{};
        HDC dc = BeginPaint(hwnd, &paint);
        RECT area{};
        GetClientRect(hwnd, &area);
        FillRect(dc, &area, GetSysColorBrush(COLOR_WINDOW));
        auto count = GetWindowLongPtrW(hwnd, GWLP_USERDATA);
        // The alternating half-width stripe can be checked even on a small preview.
        RECT stripe = area;
        stripe.top = area.bottom * 2 / 3;
        if (count % 2) stripe.left = area.right / 2;
        else stripe.right = area.right / 2;
        FillRect(dc, &stripe, GetSysColorBrush(COLOR_HIGHLIGHT));
        wchar_t label[64]{};
        std::swprintf(label, std::size(label), L"Synthetic tick %lld", static_cast<long long>(count));
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, GetSysColor(COLOR_WINDOWTEXT));
        DrawTextW(dc, label, -1, &area, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        EndPaint(hwnd, &paint);
        return 0;
    }
    case WM_DESTROY:
        KillTimer(hwnd, tick);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

int failure(const wchar_t* operation) {
    wchar_t text[128]{};
    std::swprintf(text, std::size(text), L"%ls failed (Win32 %lu).", operation, GetLastError());
    MessageBoxW(nullptr, text, L"Synthetic fixture", MB_ICONERROR);
    return 1;
}
} // namespace

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR command, int show) {
    std::wstring_view mode(command);
    const bool restricted = mode == L"--protected";
    const bool tool = mode == L"--tool";
    const bool still = mode == L"--static";
    if (!mode.empty() && !restricted && !tool && !still) {
        MessageBoxW(nullptr, L"Use no arguments, --static, --protected, or --tool.", L"Synthetic fixture", MB_OK);
        return 2;
    }
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    WNDCLASSW wc{};
    wc.hInstance = instance;
    wc.lpfnWndProc = counter_proc;
    wc.lpszClassName = restricted ? preview::protected_class : L"GWinNOME.01A.Counter";
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    if (!RegisterClassW(&wc)) return failure(L"RegisterClassW");
    const wchar_t* kind = restricted ? L"restricted" : tool ? L"tool" : still ? L"static" : L"live";
    wchar_t title[80]{};
    std::swprintf(title, std::size(title), L"Synthetic %ls counter (%lu)", kind, GetCurrentProcessId());
    HWND hwnd = CreateWindowExW(tool ? WS_EX_TOOLWINDOW : 0, wc.lpszClassName, title,
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 480, 300, nullptr, nullptr, instance, nullptr);
    if (!hwnd) return failure(L"CreateWindowExW");
    if (restricted && !SetWindowDisplayAffinity(hwnd, WDA_EXCLUDEFROMCAPTURE)) {
        const int result = failure(L"SetWindowDisplayAffinity");
        DestroyWindow(hwnd);
        return result;
    }
    if (!still && !SetTimer(hwnd, tick, 500, nullptr)) {
        const int result = failure(L"SetTimer");
        DestroyWindow(hwnd);
        return result;
    }
    ShowWindow(hwnd, show);
    MSG msg{};
    BOOL received;
    while ((received = GetMessageW(&msg, nullptr, 0, 0)) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    if (received == -1) return failure(L"GetMessageW");
    return static_cast<int>(msg.wParam);
}
