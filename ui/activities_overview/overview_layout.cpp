#include "overview_layout.hpp"

#include <cmath>
#include <tuple>

namespace gwin::overview {
namespace {

constexpr double margin = 12, gap = 12, min_width = 136, min_height = 86;

Placement fit(const Card& card, size_t index, Area cell) {
    auto result = Placement{index, cell, true};
    if (!card.bounds || card.visual == Visual::minimized) return result;
    const auto& b = *card.bounds;
    const auto width = static_cast<double>(b.right) - b.left;
    const auto height = static_cast<double>(b.bottom) - b.top;
    if (width <= 0 || height <= 0) return result;
    const auto scale = std::min(cell.width / width, cell.height / height);
    const auto w = scale * width, h = scale * height;
    if (w < min_width || h < min_height) return result;
    return {index, {cell.x + (cell.width - w) / 2, cell.y + (cell.height - h) / 2, w, h}, false};
}

double center_x(const Area& a) { return a.x + a.width / 2; }
double center_y(const Area& a) { return a.y + a.height / 2; }

} // namespace

Page layout(std::span<const Card> cards, Area area, size_t requested_page) {
    if (cards.empty() || !std::isfinite(area.x) || !std::isfinite(area.y) ||
        !std::isfinite(area.width) || !std::isfinite(area.height) ||
        area.width < 2 * margin + min_width || area.height < 2 * margin + min_height)
        return {};
    area.x += margin;
    area.y += margin;
    area.width -= 2 * margin;
    area.height -= 2 * margin;

    const auto max_columns = static_cast<size_t>(std::min<double>(
        page_limit, (area.width + gap) / (min_width + gap)));
    const auto max_rows = static_cast<size_t>(std::min<double>(
        page_limit, (area.height + gap) / (min_height + gap)));
    const auto capacity = std::min(page_limit, max_columns * max_rows);
    const auto pages = 1 + (cards.size() - 1) / capacity;
    const auto number = std::min(requested_page, pages - 1);
    const auto first = number * capacity;
    const auto count = std::min(capacity, cards.size() - first);

    Page best{number, pages, {}};
    std::pair<size_t, double> best_score{};
    for (size_t cols = 1; cols <= std::min(max_columns, count); ++cols) {
        const auto rows = (count + cols - 1) / cols;
        if (rows > max_rows) continue;
        const auto w = (area.width - (cols - 1) * gap) / static_cast<double>(cols);
        const auto h = (area.height - (rows - 1) * gap) / static_cast<double>(rows);
        std::vector<Placement> slots;
        slots.reserve(count);
        std::pair<size_t, double> score{};
        for (size_t i = 0; i < count; ++i) {
            const auto row = i / cols;
            const auto occupied = std::min(cols, count - row * cols);
            const auto inset = (cols - occupied) * (w + gap) / 2;
            Area cell{area.x + inset + (i % cols) * (w + gap), area.y + row * (h + gap), w, h};
            auto slot = fit(cards[first + i], first + i, cell);
            score.first += !slot.generic;
            score.second += slot.area.width * slot.area.height;
            slots.push_back(slot);
        }
        if (best.slots.empty() || score > best_score) {
            best_score = score;
            best.slots = std::move(slots);
        }
    }
    return best;
}

std::optional<size_t> navigate(const Page& page, std::span<const Card> cards,
                              size_t from, Direction direction) {
    const auto source = std::ranges::find(page.slots, from, &Placement::index);
    if (source == page.slots.end()) return {};
    const bool horizontal = direction == Direction::left || direction == Direction::right;
    const bool forward = direction == Direction::right || direction == Direction::down;
    std::optional<std::tuple<bool, double, size_t>> best;
    for (const auto& slot : page.slots) {
        if (!cards[slot.index].selectable || slot.index == from) continue;
        const auto dx = center_x(slot.area) - center_x(source->area);
        const auto dy = center_y(slot.area) - center_y(source->area);
        const auto advance = (horizontal ? dx : dy) * (forward ? 1 : -1);
        if (advance <= 0) continue;
        const auto cross = std::abs(horizontal ? dy : dx);
        const auto score = std::tuple{cross > advance, advance * advance + 2 * cross * cross, slot.index};
        if (!best || score < *best) best = score;
    }
    return best ? std::optional{std::get<2>(*best)} : std::nullopt;
}

} // namespace gwin::overview
