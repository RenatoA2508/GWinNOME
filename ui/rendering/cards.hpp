#pragma once

#include <windows.h>
#include <wrl/client.h>
#include <d2d1.h>
#include <dwrite.h>
#include <string_view>

namespace workspace {
class Cards {
public:
    explicit Cards(bool force_fallback, bool multiline = false)
        : fallback_(force_fallback), multiline_(multiline) {}
    void release();
    void draw(const DRAWITEMSTRUCT& item, std::wstring_view label, bool active, UINT dpi);
    bool accelerated() const { return rendered_; }

private:
    bool fallback_{}, multiline_{}, rendered_{};
    UINT dpi_{};
    Microsoft::WRL::ComPtr<ID2D1Factory> factory_;
    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> target_;
    Microsoft::WRL::ComPtr<IDWriteFactory> write_;
    Microsoft::WRL::ComPtr<IDWriteTextFormat> text_;
    bool paint(const DRAWITEMSTRUCT& item, std::wstring_view label, bool active, UINT dpi);
};
} // namespace workspace
