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

Box grid_cell(int index, int count, Box area) {
    if (index < 0 || index >= count || count > 20 || area.width <= 0 || area.height <= 0) return {};
    int cols = 1;
    while (cols * cols < count) ++cols;
    const int rows = (count + cols - 1) / cols;
    const int col = index % cols, row = index / cols;
    const auto edge = [](int span, int n, int parts) {
        return static_cast<int>(std::int64_t{span} * n / parts);
    };
    const int x = edge(area.width, col, cols), y = edge(area.height, row, rows);
    return {area.x + x, area.y + y, edge(area.width, col+1, cols)-x,
            edge(area.height, row+1, rows)-y};
}

Reason listing(WindowFacts w) {
    if (!w.visible) return Reason::hidden;
    if (!w.top_level) return Reason::child;
    if (w.own_process) return Reason::own_process;
    if (w.shell_surface) return Reason::shell;
    if (w.cloaked) return Reason::cloaked;
    if (w.tool) return Reason::tool;
    if (w.no_activate) return Reason::no_activate;
    if (w.owned && !w.app_window) return Reason::owned;
    return Reason::allowed;
}

bool eligible(WindowFacts w) { return listing(w) == Reason::allowed; }

Eligibility evaluate(Reason reason, bool dimensions, bool minimized, Protection protection) {
    if (reason != Reason::allowed) return {};
    const bool overview = dimensions || minimized;
    if (protection == Protection::detected) return {true, overview, Status::restricted};
    if (protection == Protection::unknown) return {true, overview, Status::unknown_affinity};
    if (minimized) return {true, true, Status::minimized};
    return {true, overview, dimensions ? Status::ready : Status::unavailable};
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
