#pragma once

#include "platform/windows/application_source.hpp"
#include "platform/windows/organization_store.hpp"

#include <commctrl.h>
#include <deque>

namespace gwin::ui {

// UI-thread state shared by the Grid and Dash. Only ApplicationGrid writes it.
class ApplicationLibrary {
public:
    enum class FavoritesStatus { loading, unavailable, partial, ready };
    struct Favorites {
        std::shared_ptr<const catalog::Snapshot> snapshot;
        std::vector<std::size_t> rows;
        FavoritesStatus status{};
    };

    Favorites favorites() const;
    const windows::AppIcon* icon(std::size_t slot, int pixels) const;

private:
    friend class ApplicationGrid;
    catalog::Model model;
    catalog::Organization organization;
    windows::OrganizationStore store;
    windows::ApplicationSource source;
    std::deque<windows::AppIcon> icons;
    int icon_pixels{};
    bool organization_loading{true}, organization_readable{}, unavailable{};
};

int add_application_image(HIMAGELIST, int pixels, const windows::AppIcon&);

} // namespace gwin::ui
