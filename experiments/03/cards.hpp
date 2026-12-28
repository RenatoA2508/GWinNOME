#pragma once

#include "platform.hpp"
#include <d2d1.h>
#include <dwrite.h>
#include <string_view>

namespace workspace {
class Cards {
public:
    explicit Cards(bool force_fallback) : fallback_(force_fallback) {}
    void release();
    void draw(const DRAWITEMSTRUCT& item, std::wstring_view label, bool active, UINT dpi);
    bool accelerated() const { return rendered_; }

private:
    bool fallback_{}, rendered_{};
    UINT dpi_{};
    ComPtr<ID2D1Factory> factory_;
    ComPtr<ID2D1DCRenderTarget> target_;
    ComPtr<IDWriteFactory> write_;
    ComPtr<IDWriteTextFormat> text_;
    bool paint(const DRAWITEMSTRUCT& item, std::wstring_view label, bool active, UINT dpi);
};
} // namespace workspace
