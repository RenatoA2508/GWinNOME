#include "capture.hpp"
#include <windows.graphics.capture.interop.h>
#include <windows.graphics.directx.direct3d11.interop.h>

namespace render {
namespace {
namespace capture = winrt::Windows::Graphics::Capture;
namespace dx = winrt::Windows::Graphics::DirectX;
using winrt::Windows::Graphics::SizeInt32;
constexpr auto capture_format = dx::DirectXPixelFormat::B8G8R8A8UIntNormalized;

bool bounded(SizeInt32 size) {
    const auto limit = static_cast<int>(max_capture_edge);
    return size.Width > 0 && size.Height > 0 && size.Width <= limit && size.Height <= limit;
}
}
bool Capture::eligible(const Fixtures& fixtures) const {
    return active() && fixtures.eligible(index_) && fixtures.generation(index_) == fixture_generation_;
}
void Capture::start(unsigned index, const Fixtures& fixtures, Graphics& graphics, std::uint64_t generation) {
    operation_ = "capture_check";
    if (active() || index >= max_captures || !fixtures.eligible(index) || !graphics.device())
        check(E_ACCESSDENIED);
    if (!capture::GraphicsCaptureSession::IsSupported()) check(E_NOTIMPL);
    const HWND hwnd = fixtures.eligible(index);
    index_ = index;
    fixture_generation_ = fixtures.generation(index);
    generation_ = generation;
    delivered_ = 0;
    try {
        operation_ = "capture_create_item";
        const auto interop = winrt::get_activation_factory<capture::GraphicsCaptureItem, IGraphicsCaptureItemInterop>();
        check(interop->CreateForWindow(hwnd, winrt::guid_of<capture::IGraphicsCaptureItem>(), winrt::put_abi(item_)));
        size_ = item_.Size();
        if (!bounded(size_)) check(E_INVALIDARG);
        operation_ = "capture_device_interop";
        winrt::com_ptr<IDXGIDevice> adapter_device;
        check(graphics.device()->QueryInterface(__uuidof(IDXGIDevice), adapter_device.put_void()));
        winrt::com_ptr<::IInspectable> inspectable;
        check(CreateDirect3D11DeviceFromDXGIDevice(adapter_device.get(), inspectable.put()));
        device_ = inspectable.as<dx::Direct3D11::IDirect3DDevice>();
        operation_ = "capture_pool";
        pool_ = capture::Direct3D11CaptureFramePool::CreateFreeThreaded(device_, capture_format, pool_buffers, size_);
        operation_ = "capture_subscribe";
        signal_ = std::make_shared<Signal>(event_);
        closed_ = item_.Closed(winrt::auto_revoke, [signal = signal_](const auto&, const auto&) noexcept {
            signal->closed.store(true);
            if (signal->live.load()) SetEvent(signal->wake.get());
        });
        frames_ = pool_.FrameArrived(winrt::auto_revoke, [signal = signal_](const auto&, const auto&) noexcept {
            if (signal->live.load()) SetEvent(signal->wake.get());
        });
        operation_ = "capture_session";
        session_ = pool_.CreateCaptureSession(item_);
        session_.IsCursorCaptureEnabled(false);
        if (fixtures.eligible(index) != hwnd || !eligible(fixtures) || signal_->closed.load()) check(E_ACCESSDENIED);
        operation_ = "capture_start";
        session_.StartCapture();
    } catch (...) {
        stop();
        throw;
    }
}

void Capture::stop() noexcept {
    if (signal_) signal_->live.store(false);
    frames_.revoke();
    closed_.revoke();
    if (session_) { try { session_.Close(); } catch (...) { stop_error_ = winrt::to_hresult(); } }
    if (pool_) { try { pool_.Close(); } catch (...) { stop_error_ = winrt::to_hresult(); } }
    session_ = nullptr;
    pool_ = nullptr;
    item_ = nullptr;
    device_ = nullptr;
    bitmap_ = nullptr;
    texture_ = nullptr;
    signal_.reset();
    size_ = {};
}

bool Capture::consume(const Fixtures& fixtures, Graphics& graphics, std::uint64_t generation, Counters& counts) {
    if (!active()) return false;
    if (generation != generation_ || signal_->closed.load() || !eligible(fixtures)) {
        stop();
        return true;
    }
    auto frame = pool_.TryGetNextFrame();
    for (unsigned i = 1; frame && i < pool_buffers; ++i) {
        auto next = pool_.TryGetNextFrame();
        if (!next) break;
        frame.Close();
        frame = std::move(next);
    }
    if (!frame) return false;
    const auto size = frame.ContentSize();
    if (!bounded(size)) {
        frame.Close();
        stop();
        return true;
    }
    if (size.Height != size_.Height || size.Width != size_.Width) {
        frame.Close();
        bitmap_ = nullptr;
        texture_ = nullptr;
        pool_.Recreate(device_, capture_format, pool_buffers, size);
        size_ = size;
        return true;
    }
    const auto access = frame.Surface().as<::Windows::Graphics::DirectX::Direct3D11::IDirect3DDxgiInterfaceAccess>();
    winrt::com_ptr<ID3D11Texture2D> source;
    check(access->GetInterface(__uuidof(ID3D11Texture2D), source.put_void()));
    D3D11_TEXTURE2D_DESC desc{};
    source->GetDesc(&desc);
    if (desc.Width < static_cast<UINT>(size.Width) || desc.Height < static_cast<UINT>(size.Height) ||
        desc.Format != DXGI_FORMAT_B8G8R8A8_UNORM) {
        frame.Close();
        stop();
        return true;
    }
    if (!bitmap_) {
        desc = {};
        desc.Width = static_cast<UINT>(size.Width);
        desc.Height = static_cast<UINT>(size.Height);
        desc.ArraySize = desc.MipLevels = desc.SampleDesc.Count = 1;
        desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        check(graphics.device()->CreateTexture2D(&desc, nullptr, texture_.put()));
        const auto surface = texture_.as<IDXGISurface>();
        const auto properties = D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_NONE,
            D2D1::PixelFormat(desc.Format, D2D1_ALPHA_MODE_IGNORE), 96, 96);
        check(graphics.context()->CreateBitmapFromDxgiSurface(surface.get(), &properties, bitmap_.put()));
    }
    const D3D11_BOX box{0, 0, 0, static_cast<UINT>(size.Width), static_cast<UINT>(size.Height), 1};
    graphics.immediate()->CopySubresourceRegion(texture_.get(), 0, 0, 0, 0, source.get(), 0, &box);
    source = nullptr;
    frame.Close();
    ++counts.frames;
    ++delivered_;
    return true;
}
} // namespace render
