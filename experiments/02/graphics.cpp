#include "native.hpp"
#include <wincodec.h>
#include <string>

namespace render {
namespace {
constexpr auto format = DXGI_FORMAT_B8G8R8A8_UNORM;
constexpr auto alpha = D2D1_ALPHA_MODE_PREMULTIPLIED;

void fail(Failure fault) {
    switch (fault) {
    case Failure::initialization: check(E_FAIL); break;
    case Failure::surface: check(DXGI_ERROR_INVALID_CALL); break;
    case Failure::allocation: check(E_OUTOFMEMORY); break;
    case Failure::present: check(DXGI_ERROR_INVALID_CALL); break;
    case Failure::recreate: check(D2DERR_RECREATE_TARGET); break;
    case Failure::removed: check(DXGI_ERROR_DEVICE_REMOVED); break;
    case Failure::reset: check(DXGI_ERROR_DEVICE_RESET); break;
    default: break;
    }
}
void factory(winrt::com_ptr<ID2D1Factory1>& result) {
    check(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory1),
                          nullptr, result.put_void()));
}
}

Graphics::Graphics(HWND window, Variant variant, Counters& counts, Failure fault)
    : variant_(variant), window_(window), counts_(counts) {
    if (fault == Failure::initialization) fail(fault);
    factory(d2d_);
    winrt::com_ptr<IDWriteFactory> write;
    check(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
        reinterpret_cast<IUnknown**>(write.put())));
    check(write->CreateTextFormat(L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 15, L"", text_.put()));
    check(text_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP));
    winrt::com_ptr<IDWriteInlineObject> ellipsis;
    check(write->CreateEllipsisTrimmingSign(text_.get(), ellipsis.put()));
    const DWRITE_TRIMMING trimming{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
    check(text_->SetTrimming(&trimming, ellipsis.get()));
    if (variant_ == Variant::a) return;

    check(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
        D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0, D3D11_SDK_VERSION,
        device_.put(), nullptr, immediate_.put()));
    const auto dxgi = device_.as<IDXGIDevice>();
    check(dxgi->GetAdapter(adapter_.put()));
    winrt::com_ptr<ID2D1Device> d2d_device;
    check(d2d_->CreateDevice(dxgi.get(), d2d_device.put()));
    check(d2d_device->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE, context_.put()));
    check(DCompositionCreateDevice(dxgi.get(), __uuidof(IDCompositionDevice), compositor_.put_void()));
    check(compositor_->CreateTargetForHwnd(window_, TRUE, target_.put()));
    check(compositor_->CreateVisual(visual_.put()));
    check(compositor_->CreateEffectGroup(effect_.put()));
    check(compositor_->CreateScaleTransform(scale_.put()));
    check(visual_->SetEffect(effect_.get()));
    check(visual_->SetTransform(scale_.get()));
    check(target_->SetRoot(visual_.get()));
}
Graphics::~Graphics() {
    if (context_) context_->SetTarget(nullptr);
    if (target_) {
        target_->SetRoot(nullptr);
        compositor_->Commit();
    }
}

void Graphics::resize(UINT width, UINT height, UINT dpi, Failure fault) {
    if (fault == Failure::surface || fault == Failure::allocation) fail(fault);
    if (!width || !height) return;
    if (width == width_ && height == height_ && dpi == dpi_) return;
    const float dpi_value = static_cast<float>(dpi);
    if (variant_ == Variant::a) {
        if (!hwnd_) {
            auto properties = D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_DEFAULT,
                D2D1::PixelFormat(format, D2D1_ALPHA_MODE_IGNORE), dpi_value, dpi_value);
            check(d2d_->CreateHwndRenderTarget(properties,
                D2D1::HwndRenderTargetProperties(window_, D2D1::SizeU(width, height)),
                hwnd_.put()));
        } else {
            check(hwnd_->Resize(D2D1::SizeU(width, height)));
            hwnd_->SetDpi(dpi_value, dpi_value);
        }
    } else {
        context_->SetTarget(nullptr);
        bitmap_ = nullptr;
        if (!swap_) {
            winrt::com_ptr<IDXGIFactory2> dxgi_factory;
            check(adapter_->GetParent(__uuidof(IDXGIFactory2), dxgi_factory.put_void()));
            DXGI_SWAP_CHAIN_DESC1 desc{};
            desc.Width = width;
            desc.Height = height;
            desc.Format = format;
            desc.SampleDesc.Count = 1;
            desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
            desc.BufferCount = 2;
            desc.Scaling = DXGI_SCALING_STRETCH;
            desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
            desc.AlphaMode = DXGI_ALPHA_MODE_PREMULTIPLIED;
            check(dxgi_factory->CreateSwapChainForComposition(device_.get(), &desc, nullptr, swap_.put()));
            check(visual_->SetContent(swap_.get()));
        } else if (width != width_ || height != height_) {
            check(swap_->ResizeBuffers(0, width, height, DXGI_FORMAT_UNKNOWN, 0));
        }
        winrt::com_ptr<IDXGISurface> buffer;
        check(swap_->GetBuffer(0, __uuidof(IDXGISurface), buffer.put_void()));
        const auto properties = D2D1::BitmapProperties1(
            D2D1_BITMAP_OPTIONS_TARGET | D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
            D2D1::PixelFormat(format, alpha), dpi_value, dpi_value);
        check(context_->CreateBitmapFromDxgiSurface(buffer.get(), &properties, bitmap_.put()));
        context_->SetTarget(bitmap_.get());
        context_->SetDpi(dpi_value, dpi_value);
    }
    width_ = width;
    height_ = height;
    dpi_ = dpi;
}
void Graphics::paint(ID2D1RenderTarget* target, const DrawState& state) {
    const auto& scene = state.scene;
    const auto ink = D2D1::ColorF(scene.dark ? 0xf4f7fb : 0x102030);
    target->Clear(D2D1::ColorF(scene.dark ? 0x142339 : 0xe5edf3,
        compositor_ && scene.alpha && variant_ != Variant::c ? .66f : 1.f));
    target->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    winrt::com_ptr<ID2D1SolidColorBrush> brush;
    check(target->CreateSolidColorBrush(ink, brush.put()));
    const std::wstring header = state.spanish ? L"Composición · píxeles y texto Unicode"
                                              : L"Composition · pixels and Unicode text";
    target->DrawText(header.data(), static_cast<UINT32>(header.size()), text_.get(),
        D2D1::RectF(8, 7, state.width-8, 34), brush.get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
    for (const auto& card : scene.cards) {
        if (!card.visible) continue;
        const auto r = card.box;
        const auto body = Rect{r.x, r.y, r.w, r.h-20};
        const auto edge = D2D1::RoundedRect(bounds(body), 8, 8);
        brush->SetColor(D2D1::ColorF(card.id % 2 ? 0x058574 : 0x316ab7, card.opacity));
        target->FillRoundedRectangle(edge, brush.get());

        if (card.content == Content::capture && card.id <= state.capture.size()) {
            if (auto* image = state.capture[card.id-1]) {
                const auto size = image->GetSize();
                const auto fitted = fit(size.width, size.height, body);
                winrt::com_ptr<ID2D1RoundedRectangleGeometry> mask;
                if (scene.clip) {
                    check(d2d_->CreateRoundedRectangleGeometry(edge, mask.put()));
                    target->PushLayer(D2D1::LayerParameters(bounds(body), mask.get()), nullptr);
                }
                target->DrawBitmap(image, bounds(fitted), 1.f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
                if (mask) target->PopLayer();
            }
        } else if (card.content == Content::own) {
            const auto clip = bounds(body);
            if (scene.clip) target->PushAxisAlignedClip(clip, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
            brush->SetColor(D2D1::ColorF(0xf0a248, .55f * card.opacity));
            target->FillRectangle(bounds({r.x+r.w*.25f, r.y+8, r.w*.85f, body.h*.70f}), brush.get());
            if (scene.clip) target->PopAxisAlignedClip();
        }

        brush->SetColor(ink);
        target->DrawRoundedRectangle(edge, brush.get());
        const auto label = std::to_wstring(card.id) + (state.spanish ?
            L" · Fuente sintética: Ángulos y proporción" : L" · Synthetic source: angles and aspect ratio");
        const float y = state.compare_overlay ? r.y+9 : r.y+r.h-19;
        target->DrawText(label.data(), static_cast<UINT32>(label.size()), text_.get(),
            D2D1::RectF(r.x+4, y, r.x+r.w-4, y+19), brush.get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
    }
}

void Graphics::draw(const DrawState& state, const Motion& motion, Failure fault) {
    if (fault == Failure::recreate || fault == Failure::removed || fault == Failure::reset) fail(fault);
    const double start = seconds();
    ID2D1RenderTarget* target = hwnd_ ? static_cast<ID2D1RenderTarget*>(hwnd_.get()) : context_.get();
    if (!target || !width_ || !height_) return;
    const float position = motion.at(start);
    target->BeginDraw();
    bool layer = false;
    try {
        if (hwnd_) {
            target->SetTransform(D2D1::Matrix3x2F::Scale(1.f-.12f*position, 1.f-.12f*position)
                * D2D1::Matrix3x2F::Translation(25.f*position, 0));
            if (position != 0) {
                target->Clear(D2D1::ColorF(state.scene.dark ? 0x142339 : 0xe5edf3));
                target->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), nullptr,
                    D2D1_ANTIALIAS_MODE_PER_PRIMITIVE, D2D1::Matrix3x2F::Identity(), 1.f-.6f*position), nullptr);
                layer = true;
            }
        }
        paint(target, state);
    } catch (...) {
        if (layer) target->PopLayer();
        target->EndDraw();
        throw;
    }
    if (layer) target->PopLayer();
    check(target->EndDraw());
    ++counts_.draws;
    counts_.draw_ms += (seconds()-start)*1000.;
    if (fault == Failure::present) fail(fault);
    if (swap_) {
        const double present = seconds();
        check(swap_->Present(1, 0));
        ++counts_.presents;
        counts_.present_ms += (seconds()-present)*1000.;
        if (fresh_) {
            commit();
            fresh_ = false;
        }
    }
}

void Graphics::commit() {
    const double start = seconds();
    check(compositor_->Commit());
    ++counts_.commits;
    counts_.commit_ms += (seconds()-start)*1000.;
}
void Graphics::animate(const Motion& motion, UINT dpi) {
    if (!compositor_) return;
    const float d = render::scale(dpi);
    const auto apply = [&](float low, float high, auto setter) {
        if (!motion.active) {
            check(setter(low+(high-low)*motion.to));
            return;
        }
        winrt::com_ptr<IDCompositionAnimation> curve;
        check(compositor_->CreateAnimation(curve.put()));
        const float a = low+(high-low)*motion.from;
        const float b = low+(high-low)*motion.to;
        check(curve->AddCubic(0, a, (b-a)/static_cast<float>(Motion::duration), 0, 0));
        check(curve->End(Motion::duration, b));
        check(setter(curve.get()));
    };
    apply(0, 25*d, [this](auto value) { return visual_->SetOffsetX(value); });
    apply(1, .4f, [this](auto value) { return effect_->SetOpacity(value); });
    apply(1, .88f, [this](auto value) { return scale_->SetScaleX(value); });
    apply(1, .88f, [this](auto value) { return scale_->SetScaleY(value); });
    commit();
}

void Graphics::budgets(FILE* file) const {
    if (!adapter_) return;
    DXGI_ADAPTER_DESC desc{};
    if (SUCCEEDED(adapter_->GetDesc(&desc)))
        std::fprintf(file, "graphics_device luid=%08lx:%08lx removed_reason=%08lx\n",
            static_cast<unsigned long>(desc.AdapterLuid.HighPart), desc.AdapterLuid.LowPart,
            static_cast<unsigned long>(device_->GetDeviceRemovedReason()));
    const auto budget_adapter = adapter_.try_as<IDXGIAdapter3>();
    budgets(file, budget_adapter.get());
}

void Graphics::budgets(FILE* file, IDXGIAdapter3* adapter) {
    if (!adapter) return;
    for (const auto group : {DXGI_MEMORY_SEGMENT_GROUP_LOCAL, DXGI_MEMORY_SEGMENT_GROUP_NON_LOCAL}) {
        DXGI_QUERY_VIDEO_MEMORY_INFO budget{};
        if (SUCCEEDED(adapter->QueryVideoMemoryInfo(0, group, &budget)))
            std::fprintf(file, "gpu segment=%u usage_bytes=%llu budget_bytes=%llu\n",
                static_cast<unsigned>(group), budget.CurrentUsage, budget.Budget);
    }
}

bool Graphics::pixel_probe() {
    winrt::com_ptr<IWICImagingFactory> wic;
    check(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
        __uuidof(IWICImagingFactory), wic.put_void()));
    winrt::com_ptr<IWICBitmap> pixels;
    check(wic->CreateBitmap(8, 4, GUID_WICPixelFormat32bppPBGRA, WICBitmapCacheOnLoad, pixels.put()));
    winrt::com_ptr<ID2D1Factory1> d2d;
    factory(d2d);
    winrt::com_ptr<ID2D1RenderTarget> target;
    check(d2d->CreateWicBitmapRenderTarget(pixels.get(),
        D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_SOFTWARE, D2D1::PixelFormat(format, alpha)),
        target.put()));
    winrt::com_ptr<ID2D1SolidColorBrush> brush;
    check(target->CreateSolidColorBrush(D2D1::ColorF(1.f, 0.f, 0.f, .5f), brush.put()));
    target->BeginDraw();
    target->Clear(D2D1::ColorF(0.f, 0.f, 0.f, 0.f));
    target->FillRectangle(D2D1::RectF(2, 0, 6, 4), brush.get());
    brush->SetColor(D2D1::ColorF(0.f, 0.f, 1.f, .5f));
    target->FillRectangle(D2D1::RectF(4, 0, 8, 4), brush.get());
    check(target->EndDraw());
    std::array<BYTE, 128> bytes{};
    check(pixels->CopyPixels(nullptr, 32, static_cast<UINT>(bytes.size()), bytes.data()));
    const std::array<std::array<int, 4>, 4> expected{{{0,0,0,0},{0,0,128,128},
        {128,0,64,192},{128,0,0,128}}};
    for (std::size_t i = 0; i < expected.size(); ++i)
        for (std::size_t c = 0; c < 4; ++c)
            if (std::abs(bytes[32+8*i+c]-expected[i][c]) > 2) return false;
    return true;
}
} // namespace render
