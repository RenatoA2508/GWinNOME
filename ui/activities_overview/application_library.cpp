#include "application_library.hpp"

#include <algorithm>

namespace gwin::ui {

ApplicationLibrary::Favorites ApplicationLibrary::favorites() const {
    const auto snapshot = model.snapshot();
    if (organization_loading || model.pending()) return {{}, {}, FavoritesStatus::loading};
    if (!organization_readable || unavailable) return {{}, {}, FavoritesStatus::unavailable};
    if (!snapshot) return {{}, {}, organization.favorites().empty() ? FavoritesStatus::ready : FavoritesStatus::unavailable};
    return {snapshot, catalog::favorite_rows(*snapshot, organization.favorites()),
        snapshot->coverage == catalog::Coverage::partial ? FavoritesStatus::partial : FavoritesStatus::ready};
}

int add_application_image(HIMAGELIST images, int pixels, const windows::AppIcon& icon) {
    if (icon.pixels.empty() || icon.width > pixels || icon.height > pixels) return 0;
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = pixels;
    info.bmiHeader.biHeight = -pixels;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    void* bytes{};
    const auto bitmap = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bytes, nullptr, 0);
    if (!bitmap) return 0;
    auto* data = static_cast<std::uint32_t*>(bytes);
    std::fill_n(data, pixels * pixels, 0);
    const int left = (pixels - icon.width) / 2, top = (pixels - icon.height) / 2;
    for (int y = 0; y < icon.height; ++y)
        std::copy_n(icon.pixels.begin() + y * icon.width, icon.width, data + (top + y) * pixels + left);
    const auto index = ImageList_Add(images, bitmap, nullptr);
    DeleteObject(bitmap);
    return std::max(0, index);
}

const windows::AppIcon* ApplicationLibrary::icon(std::size_t slot, int pixels) const {
    if (pixels != icon_pixels) return nullptr;
    const auto found = std::ranges::find(icons, slot, &windows::AppIcon::slot);
    return found == icons.end() ? nullptr : &*found;
}

} // namespace gwin::ui
