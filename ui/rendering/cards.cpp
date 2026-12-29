#include "cards.hpp"
#include <algorithm>

namespace workspace {
using Microsoft::WRL::ComPtr;
void Cards::release() {
    rendered_ = false;
    target_.Reset();
    text_.Reset();
    write_.Reset();
    factory_.Reset();
}

bool Cards::paint(const DRAWITEMSTRUCT& item, std::wstring_view label, bool active, UINT dpi) {
    if (dpi != dpi_) { release(); dpi_ = dpi; }
    if (!factory_ && FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, factory_.GetAddressOf())))
        return false;
    if (!write_ && FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                              reinterpret_cast<IUnknown**>(write_.GetAddressOf()))))
        return false;
    if (!text_) {
        if (FAILED(write_->CreateTextFormat(L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                    DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, multiline_ ? 13.f : 14.f, L"",
                    text_.GetAddressOf()))) return false;
        text_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        text_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    }
    const auto properties = D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_DEFAULT,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE),
        static_cast<float>(dpi), static_cast<float>(dpi));
    if (!target_ && FAILED(factory_->CreateDCRenderTarget(&properties, target_.GetAddressOf()))) return false;
    if (FAILED(target_->BindDC(item.hDC, &item.rcItem))) return false;
    ComPtr<ID2D1SolidColorBrush> brush;
    if (FAILED(target_->CreateSolidColorBrush(D2D1::ColorF(active ? 0xF1FBFF : 0x14344B),
                                                brush.GetAddressOf()))) return false;
    const auto size = target_->GetSize();
    const auto rect = D2D1::RectF(5.f, 3.f, size.width - 5.f, size.height - 3.f);
    target_->BeginDraw();
    target_->Clear(D2D1::ColorF(active ? 0x155674 : 0xE2EDF4));
    target_->DrawText(label.data(), static_cast<UINT32>(label.size()), text_.Get(), rect,
                      brush.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
    return SUCCEEDED(target_->EndDraw());
}

void Cards::draw(const DRAWITEMSTRUCT& item, std::wstring_view label, bool active, UINT dpi) {
    HIGHCONTRASTW contrast{sizeof(contrast), 0, nullptr};
    const bool themed = SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(contrast), &contrast, 0) &&
                        !(contrast.dwFlags & HCF_HIGHCONTRASTON);
    const int saved = SaveDC(item.hDC);
    rendered_ = saved && !fallback_ && themed && paint(item, label, active, dpi);
    if (!rendered_) {
        release();
        auto rect = item.rcItem;
        FillRect(item.hDC, &rect, GetSysColorBrush(active ? COLOR_HIGHLIGHT : COLOR_BTNFACE));
        SetBkMode(item.hDC, TRANSPARENT);
        SetTextColor(item.hDC, GetSysColor(active ? COLOR_HIGHLIGHTTEXT : COLOR_BTNTEXT));
        InflateRect(&rect, -5, -3);
        const auto length = static_cast<int>(label.size());
        if (multiline_) {
            RECT measured{rect.left, 0, rect.right, 0};
            DrawTextW(item.hDC, label.data(), length, &measured, DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX);
            rect.top += std::max(0L, ((rect.bottom - rect.top) - measured.bottom) / 2);
        }
        DrawTextW(item.hDC, label.data(), length, &rect, DT_CENTER | DT_END_ELLIPSIS | DT_NOPREFIX |
                  (multiline_ ? DT_WORDBREAK : DT_VCENTER | DT_SINGLELINE));
    }
    if (item.itemState & ODS_FOCUS) {
        auto rect = item.rcItem;
        InflateRect(&rect, -3, -3);
        DrawFocusRect(item.hDC, &rect);
    }
    if (saved) RestoreDC(item.hDC, saved);
}
} // namespace workspace
