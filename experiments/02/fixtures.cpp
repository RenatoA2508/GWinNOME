#include "fixtures.hpp"
#include <cwchar>

namespace render {
namespace {
constexpr wchar_t fixture_class[] = L"GWinNOME Render Lab Fixture";
constexpr UINT_PTR tick_timer = 1;
}

void Fixtures::configure(unsigned count, bool capture, bool minimized_first) {
    const HINSTANCE module = GetModuleHandle(nullptr);
    WNDCLASS klass{};
    klass.lpfnWndProc = proc;
    klass.hInstance = module;
    klass.lpszClassName = fixture_class;
    klass.hCursor = LoadCursor(nullptr, IDC_ARROW);
    if (!RegisterClass(&klass) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
        check(HRESULT_FROM_WIN32(GetLastError()));
    for (unsigned i = 0; i < entries_.size(); ++i) {
        auto& entry = entries_[i];
        if (i >= count) {
            entry.window.reset();
        } else if (!entry.window && !entry.identity) {
            entry.owner = this;
            entry.index = i;
            entry.tick = 0;
            entry.protected_or_uncertain = false;
            ++entry.generation;
            wchar_t title[64]{};
            swprintf_s(title, L"GWinNOME · Synthetic %u", i+1);
            const DWORD style = capture ? 0 : WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW;
            entry.window.reset(CreateWindowEx(style,
                fixture_class, title, WS_OVERLAPPEDWINDOW,
                30+static_cast<int>(i%5)*55, 120+static_cast<int>(i/5)*50,
                270+static_cast<int>(i%3)*60, 180+static_cast<int>(i%4)*20,
                nullptr, nullptr, module, &entry));
            if (!entry.window) check(HRESULT_FROM_WIN32(GetLastError()));
            ShowWindow(entry.window.get(), minimized_first && i == 0 ? SW_SHOWMINNOACTIVE : SW_SHOWNOACTIVATE);
        }
    }
}
void Fixtures::clear() {
    for (auto& entry : entries_) entry.window.reset();
}
void Fixtures::resize_first() {
    if (auto window = eligible(0, true)) {
        RECT rc{};
        if (GetWindowRect(window, &rc)) {
            const int width = rc.right-rc.left < 390 ? 460 : 290;
            SetWindowPos(window, nullptr, 0, 0, width, 230, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
        }
    }
}
void Fixtures::minimize_first() {
    if (auto window = eligible(0, true))
        ShowWindow(window, IsIconic(window) ? SW_SHOWNOACTIVATE : SW_SHOWMINNOACTIVE);
}
void Fixtures::close(unsigned index, UINT generation) {
    if (index < entries_.size() && generation == entries_[index].generation)
        entries_[index].window.reset();
}

bool Fixtures::protect_first() {
    auto& entry = entries_[0];
    if (!entry.identity) return false;
    // Uncertainty is sticky until this fixture is destroyed.
    entry.protected_or_uncertain = true;
    return SetWindowDisplayAffinity(entry.identity, WDA_EXCLUDEFROMCAPTURE) != FALSE;
}
HWND Fixtures::eligible(unsigned index, bool allow_minimized) const {
    if (index >= entries_.size()) return nullptr;
    const auto& entry = entries_[index];
    HWND hwnd = entry.identity;
    DWORD pid{};
    DWORD affinity{};
    if (!hwnd || hwnd != entry.window.get() || entry.protected_or_uncertain ||
        GetWindowThreadProcessId(hwnd, &pid) != GetCurrentThreadId() ||
        pid != GetCurrentProcessId() || GetAncestor(hwnd, GA_ROOT) != hwnd ||
        reinterpret_cast<const Entry*>(GetWindowLongPtr(hwnd, GWLP_USERDATA)) != &entry ||
        !IsWindowVisible(hwnd) || (!allow_minimized && IsIconic(hwnd)) ||
        !GetWindowDisplayAffinity(hwnd, &affinity) || affinity != WDA_NONE) return nullptr;
    return hwnd;
}

LRESULT CALLBACK Fixtures::proc(HWND hwnd, UINT message, WPARAM w, LPARAM l) {
    if (message == WM_NCCREATE) {
        const auto create = reinterpret_cast<const CREATESTRUCT*>(l);
        auto* entry = static_cast<Entry*>(create->lpCreateParams);
        entry->identity = hwnd;
        SetWindowLongPtr(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(entry));
    }
    auto* entry = reinterpret_cast<Entry*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
    if (!entry) return DefWindowProc(hwnd, message, w, l);
    switch (message) {
    case WM_CREATE:
        // Only synthetic sources animate, with distinct and deliberately modest rates.
        SetTimer(hwnd, tick_timer, 135+entry->index%4*75, nullptr);
        return 0;
    case WM_TIMER:
        if (!IsIconic(hwnd)) {
            ++entry->tick;
            InvalidateRect(hwnd, nullptr, FALSE);
        }
        return 0;
    case WM_SIZE:
        PostMessage(entry->owner->notify_, changed, entry->index, 0);
        return 0;
    case WM_CLOSE:
        // The lab must retire its preview and capture bindings before destroying the source.
        PostMessage(entry->owner->notify_, close_requested, entry->index, entry->generation);
        return 0;
    case WM_PAINT: {
        const auto start = seconds();
        PAINTSTRUCT ps{};
        HDC dc = BeginPaint(hwnd, &ps);
        RECT rect{};
        GetClientRect(hwnd, &rect);
        SetDCBrushColor(dc, entry->index%2 ? RGB(7,100,110) : RGB(38,72,155));
        FillRect(dc, &rect, static_cast<HBRUSH>(GetStockObject(DC_BRUSH)));
        SetTextColor(dc, RGB(255,255,255));
        SetBkMode(dc, TRANSPARENT);
        wchar_t text[64]{};
        const int length = swprintf_s(text, L"Fixture %u · %u", entry->index+1, entry->tick);
        if (length > 0) TextOut(dc, 10, 10, text, length);
        const LONG span = (std::max)(1L, rect.right-68);
        const LONG x = static_cast<LONG>((entry->tick*13u)%static_cast<unsigned>(span));
        RECT block{x, 38, x+64, 79};
        SetDCBrushColor(dc, RGB(253,182,48));
        FillRect(dc, &block, static_cast<HBRUSH>(GetStockObject(DC_BRUSH)));
        EndPaint(hwnd, &ps);
        entry->owner->counts_.fixture_ms += (seconds()-start)*1000.;
        return 0;
    }
    case WM_NCDESTROY:
        KillTimer(hwnd, tick_timer);
        entry->identity = nullptr;
        ++entry->generation;
        SetWindowLongPtr(hwnd, GWLP_USERDATA, 0);
        PostMessage(entry->owner->notify_, changed, entry->index, 0);
        break;
    }
    return DefWindowProc(hwnd, message, w, l);
}

HRESULT Thumbnails::release(Relation& relation) noexcept {
    if (!relation.handle) return S_OK;
    const HRESULT hr = DwmUnregisterThumbnail(relation.handle);
    if (SUCCEEDED(hr) || hr == E_INVALIDARG) {
        relation = {};
        return S_OK;
    }
    return hr;
}
HRESULT Thumbnails::clear() noexcept {
    HRESULT result = S_OK;
    for (auto& relation : relations_)
        if (const HRESULT hr = release(relation); FAILED(hr)) result = hr;
    return result;
}
unsigned Thumbnails::count() const {
    return static_cast<unsigned>(std::count_if(relations_.begin(), relations_.end(),
        [](const auto& relation) { return relation.handle != nullptr; }));
}
void Thumbnails::update(HWND target, const Fixtures& fixtures, const Scene& scene, UINT dpi, bool crop) {
    last_error_ = S_OK;
    for (unsigned i = 0; i < relations_.size(); ++i) {
        auto& relation = relations_[i];
        const auto& card = scene.cards[i];
        HWND source = card.visible ? fixtures.eligible(i) : nullptr;
        if (!source || relation.generation != fixtures.generation(i)) {
            check(release(relation));
            if (!source) continue;
        }
        if (!relation.handle) {
            const HRESULT hr = DwmRegisterThumbnail(target, source, &relation.handle);
            if (FAILED(hr)) { last_error_ = hr; continue; }
            relation.generation = fixtures.generation(i);
        }
        SIZE size{};
        HRESULT hr = DwmQueryThumbnailSourceSize(relation.handle, &size);
        if (SUCCEEDED(hr) && size.cx > 0 && size.cy > 0) {
            const LONG width = crop ? size.cx/2 : size.cx;
            const LONG height = crop ? size.cy/2 : size.cy;
            const auto fitted = fit(static_cast<float>(width), static_cast<float>(height),
                {card.box.x+2, card.box.y+2, card.box.w-4, card.box.h-24});
            const auto dest = pixels(fitted, dpi);
            DWM_THUMBNAIL_PROPERTIES props{};
            props.dwFlags = DWM_TNP_RECTDESTINATION | DWM_TNP_VISIBLE | DWM_TNP_OPACITY;
            props.rcDestination = {dest.left, dest.top, dest.right, dest.bottom};
            props.fVisible = TRUE;
            props.opacity = static_cast<BYTE>(scene.alpha ? 195 : 255);
            if (crop) {
                props.dwFlags |= DWM_TNP_RECTSOURCE;
                props.rcSource = {0, 0, width, height};
            }
            hr = DwmUpdateThumbnailProperties(relation.handle, &props);
        }
        if (FAILED(hr) || size.cx <= 0 || size.cy <= 0) {
            last_error_ = FAILED(hr) ? hr : E_UNEXPECTED;
            check(release(relation));
        }
    }
}
} // namespace render
