#include "policy.hpp"

#include <algorithm>

namespace preview {

Box fit(Size source, Box area) {
    if (source.width <= 0 || source.height <= 0 || area.width <= 0 || area.height <= 0)
        return {};
    // Integer cross products avoid overflow at ordinary 32-bit coordinate limits.
    const auto by_width = std::int64_t{area.width} * source.height;
    const auto by_height = std::int64_t{area.height} * source.width;
    int width = area.width, height = area.height;
    if (by_width <= by_height)
        height = std::max(1, static_cast<int>(by_width / source.width));
    else
        width = std::max(1, static_cast<int>(by_height / source.height));
    return {area.x + (area.width - width) / 2, area.y + (area.height - height) / 2,
            width, height};
}

bool eligible(WindowFacts w) {
    return w.visible && w.top_level && !w.own_process && !w.shell_surface && !w.cloaked &&
           !w.tool && !w.no_activate && (!w.owned || w.app_window);
}

Error Session::detach(Provider& provider) {
    if (bound_) {
        if (auto error = provider.release()) return error;
        bound_ = 0;
    }
    return {};
}

Result Session::sync(Provider& provider, Source source, Status desired, Box area) {
    if (desired == Status::ready && (!source || area.width <= 0 || area.height <= 0))
        desired = Status::unavailable;
    if (desired != Status::ready || source != bound_) {
        if (auto error = detach(provider)) return {Status::api_error, {}, error};
    }
    if (desired != Status::ready) return {desired, {}, {}};
    if (!bound_) {
        if (auto error = provider.attach(source)) return {Status::api_error, error, {}};
        bound_ = source;
    }
    if (auto error = provider.place(area))
        return {Status::api_error, error, detach(provider)};
    return {Status::submitted, {}, {}};
}

} // namespace preview
