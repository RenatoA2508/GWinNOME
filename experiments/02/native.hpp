#pragma once
#include "scene.hpp"
#include <windows.h>
#include <d2d1_1.h>
#include <d2d1helper.h>
#include <dwrite.h>
#include <d3d11.h>
#include <dcomp.h>
#include <dxgi1_6.h>
#include <dwmapi.h>
#include <winrt/base.h>
#include <cstdio>
#include <memory>

namespace render {

inline double seconds() {
    static const auto frequency = [] { LARGE_INTEGER v{}; QueryPerformanceFrequency(&v); return v.QuadPart; }();
    LARGE_INTEGER now{};
    QueryPerformanceCounter(&now);
    return static_cast<double>(now.QuadPart) / static_cast<double>(frequency);
}
inline void check(HRESULT hr) { winrt::check_hresult(hr); }

struct CloseHandleDeleter {
    void operator()(void* handle) const { CloseHandle(handle); }
};
using Handle = std::unique_ptr<void, CloseHandleDeleter>;
struct DestroyWindowDeleter {
    void operator()(HWND window) const { DestroyWindow(window); }
};
using Window = std::unique_ptr<std::remove_pointer_t<HWND>, DestroyWindowDeleter>;

inline D2D1_RECT_F bounds(Rect r) { return D2D1::RectF(r.x,r.y,r.x+r.w,r.y+r.h); }

struct Counters {
    unsigned long long draws{}, presents{}, commits{}, frames{}, failures{}, rebuilds{};
    double draw_ms{}, present_ms{}, commit_ms{}, fixture_ms{};
};
struct DrawState {
    const Scene& scene;
    float width, height;
    bool spanish;
    bool compare_overlay;
    std::array<ID2D1Bitmap*, max_captures> capture;
};

class Graphics {
public:
    Graphics(HWND window, Variant variant, Counters& counts, Failure fault);
    ~Graphics();
    void resize(UINT width, UINT height, UINT dpi, Failure fault);
    void draw(const DrawState& state, const Motion& motion, Failure fault);
    void animate(const Motion& motion, UINT dpi);
    void budgets(FILE* file) const;
    winrt::com_ptr<IDXGIAdapter3> budget_adapter() const { return adapter_.try_as<IDXGIAdapter3>(); }
    static void budgets(FILE* file, IDXGIAdapter3* adapter);
    ID3D11Device* device() const { return device_.get(); }
    ID3D11DeviceContext* immediate() const { return immediate_.get(); }
    ID2D1DeviceContext* context() const { return context_.get(); }
    static bool pixel_probe();
private:
    void paint(ID2D1RenderTarget* target, const DrawState& state);
    void commit();

    Variant variant_;
    HWND window_;
    Counters& counts_;
    winrt::com_ptr<ID2D1Factory1> d2d_;
    winrt::com_ptr<IDWriteTextFormat> text_;
    winrt::com_ptr<ID2D1HwndRenderTarget> hwnd_;
    winrt::com_ptr<ID3D11Device> device_;
    winrt::com_ptr<ID3D11DeviceContext> immediate_;
    winrt::com_ptr<IDXGIAdapter> adapter_;
    winrt::com_ptr<ID2D1DeviceContext> context_;
    winrt::com_ptr<IDXGISwapChain1> swap_;
    winrt::com_ptr<IDCompositionDevice> compositor_;
    winrt::com_ptr<IDCompositionTarget> target_;
    winrt::com_ptr<IDCompositionVisual> visual_;
    winrt::com_ptr<IDCompositionEffectGroup> effect_;
    winrt::com_ptr<IDCompositionScaleTransform> scale_;
    winrt::com_ptr<ID2D1Bitmap1> bitmap_;
    UINT width_{}, height_{}, dpi_{};
    bool fresh_{true};
};
} // namespace render
