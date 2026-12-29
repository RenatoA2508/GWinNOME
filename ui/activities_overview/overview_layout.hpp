#pragma once
#include "overview_model.hpp"
#include <span>

namespace gwin::overview {

inline constexpr size_t page_limit = 20;
struct Area {
    double x{}, y{}, width{}, height{};
    bool operator==(const Area&) const = default;
};
struct Placement {
    size_t index{};
    Area area;
    bool generic{};
    bool operator==(const Placement&) const = default;
};
struct Page {
    size_t number{}, count{};
    std::vector<Placement> slots;
    bool operator==(const Page&) const = default;
};
enum class Direction { left, right, up, down };
struct Point { double x{}, y{}; };

Page layout(std::span<const Card>, Area, size_t requested_page);
std::optional<size_t> navigate(std::span<const Point> centers, Point from, Direction);

} // namespace gwin::overview
