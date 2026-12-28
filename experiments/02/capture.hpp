#pragma once
#include "fixtures.hpp"
#include <atomic>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.Capture.h>
#include <winrt/Windows.Graphics.DirectX.Direct3D11.h>

namespace render {
class Capture {
public:
    explicit Capture(std::shared_ptr<void> event) : event_(std::move(event)) {}
    ~Capture() { stop(); }
    Capture(const Capture&) = delete;
    Capture& operator=(const Capture&) = delete;
    void start(unsigned index, const Fixtures& fixtures, Graphics& graphics, std::uint64_t generation);
    void stop() noexcept;
    bool consume(const Fixtures& fixtures, Graphics& graphics, std::uint64_t generation, Counters& counts);
    bool active() const { return static_cast<bool>(session_); }
    bool eligible(const Fixtures& fixtures) const;
    unsigned index() const { return index_; }
    unsigned frames() const { return delivered_; }
    const char* operation() const { return operation_; }
    HRESULT stop_error() const { return stop_error_; }
    ID2D1Bitmap* image() const { return bitmap_.get(); }
    unsigned long long bytes() const { return active() ? pool_bytes(size_.Width, size_.Height) : 0; }
private:
    struct Signal {
        explicit Signal(std::shared_ptr<void> event) : wake(std::move(event)) {}
        std::shared_ptr<void> wake;
        std::atomic_bool live{true}, closed{false};
    };
    std::shared_ptr<void> event_;
    std::shared_ptr<Signal> signal_;
    winrt::Windows::Graphics::Capture::GraphicsCaptureItem item_{nullptr};
    winrt::Windows::Graphics::Capture::Direct3D11CaptureFramePool pool_{nullptr};
    winrt::Windows::Graphics::Capture::GraphicsCaptureSession session_{nullptr};
    winrt::Windows::Graphics::Capture::GraphicsCaptureItem::Closed_revoker closed_;
    winrt::Windows::Graphics::Capture::Direct3D11CaptureFramePool::FrameArrived_revoker frames_;
    winrt::Windows::Graphics::DirectX::Direct3D11::IDirect3DDevice device_{nullptr};
    winrt::Windows::Graphics::SizeInt32 size_{};
    winrt::com_ptr<ID3D11Texture2D> texture_;
    winrt::com_ptr<ID2D1Bitmap1> bitmap_;
    unsigned index_{};
    unsigned delivered_{};
    const char* operation_{"capture_check"};
    HRESULT stop_error_{S_OK};
    UINT fixture_generation_{};
    std::uint64_t generation_{};
};
} // namespace render
