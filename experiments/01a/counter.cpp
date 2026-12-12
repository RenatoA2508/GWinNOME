#include "native.hpp"

#include <cwchar>
#include <shellapi.h>
#include <memory>
#include <iterator>
#include <string_view>

namespace {
constexpr UINT_PTR tick = 1;
int fixture_id{};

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
        std::swprintf(label, std::size(label), L"#%02d   Tick %lld", fixture_id, static_cast<long long>(count));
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

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show) {
    bool restricted{}, tool{}, still{};
    int x = CW_USEDEFAULT, y = CW_USEDEFAULT, width = 480, height = 300;
    int argc{};
    auto argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (!argv) return failure(L"CommandLineToArgvW");
    std::unique_ptr<void, decltype(&LocalFree)> args(argv, LocalFree);
    for (int i = 1; i < argc; ++i) {
        const std::wstring_view arg(argv[i]);
        if (arg == L"--protected") restricted = true;
        else if (arg == L"--tool") tool = true;
        else if (arg == L"--static") still = true;
        else if (arg == L"--id" && ++i < argc) {
            wchar_t* end{};
            const long n = std::wcstol(argv[i], &end, 10);
            if (*end || n < 1 || n > 20) return 2;
            fixture_id = static_cast<int>(n);
        } else if (arg == L"--rect" && i + 4 < argc) {
            for (int* field : {&x, &y, &width, &height}) {
                wchar_t* end{};
                const auto value = std::wcstol(argv[++i], &end, 10);
                if (end == argv[i] || *end || value < -65535 || value > 65535) return 2;
                *field = static_cast<int>(value);
            }
            if (width < 1 || height < 1) return 2;
        } else return 2;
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
    std::swprintf(title, std::size(title), L"Synthetic %ls #%02d (%lu)", kind, fixture_id, GetCurrentProcessId());
    // Keep every measured source on the same layered, fully opaque GDI path.
    const DWORD ex_style = WS_EX_LAYERED | (tool ? WS_EX_TOOLWINDOW : 0);
    HWND hwnd = CreateWindowExW(ex_style, wc.lpszClassName, title,
        WS_OVERLAPPEDWINDOW, x, y, width, height, nullptr, nullptr, instance, nullptr);
    if (!hwnd) return failure(L"CreateWindowExW");
    if (!SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA)) return failure(L"SetLayeredWindowAttributes");
    if ((GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & (WS_EX_TOOLWINDOW | WS_EX_APPWINDOW)) !=
        (tool ? WS_EX_TOOLWINDOW : 0)) { SetLastError(ERROR_INVALID_DATA); return failure(L"Style readback"); }
    if (restricted && !SetWindowDisplayAffinity(hwnd, WDA_EXCLUDEFROMCAPTURE)) {
        const int result = failure(L"SetWindowDisplayAffinity");
        DestroyWindow(hwnd);
        return result;
    }
    DWORD observed{};
    if (!GetWindowDisplayAffinity(hwnd, &observed)) return failure(L"GetWindowDisplayAffinity");
    if (observed != static_cast<DWORD>(restricted ? WDA_EXCLUDEFROMCAPTURE : WDA_NONE)) {
        SetLastError(ERROR_INVALID_DATA);
        return failure(L"Affinity readback");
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
