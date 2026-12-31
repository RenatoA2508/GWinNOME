#pragma once

#include <array>
#include <cstdint>
#include <optional>

namespace gwin::appbar {

struct Box {
    int left{}, top{}, right{}, bottom{};
    bool operator==(const Box&) const = default;
};

constexpr bool inside(Box box, Box bounds) {
    return bounds.left <= box.left && box.left < box.right && box.right <= bounds.right &&
           bounds.top <= box.top && box.top < box.bottom && box.bottom <= bounds.bottom;
}

struct Display {
    Box bounds{}, work{};
    std::array<wchar_t, 32> device{};
    unsigned dpi{};
    bool operator==(const Display&) const = default;
};

struct Snapshot {
    std::array<Display, 8> displays{};
    unsigned count{};
    bool operator==(const Snapshot&) const = default;
};

constexpr std::optional<Box> strip(const Display& display, Box edge) {
    if (!display.dpi || display.dpi > 960 || edge.top != display.work.top) return {};
    const auto height = (42 * display.dpi + 48) / 96;
    const auto bottom = std::int64_t(edge.top) + height;
    if (bottom >= display.work.bottom) return {};
    edge.bottom = static_cast<int>(bottom);
    if (!inside(edge, display.bounds)) return {};
    return edge;
}

constexpr bool grant_matches(Box granted, Box queried, const Display& primary) {
    return inside(granted, primary.bounds) && granted.top == queried.top &&
           granted.bottom == queried.bottom && granted.left >= queried.left && granted.right <= queried.right;
}

constexpr Snapshot with_reservation(Snapshot base, Box grant) {
    base.displays.front().work.top = grant.bottom;
    return base;
}

constexpr std::uint64_t verification_interval = 250;
constexpr std::uint64_t negotiation_window = 3000;

struct Stability {
    std::optional<std::uint64_t> first_match;
    bool observe(bool matches, std::uint64_t tick) {
        if (!matches) first_match.reset();
        else if (!first_match) first_match = tick;
        return first_match && tick - *first_match >= verification_interval;
    }
};

enum class Command { idle, reserve, withdraw, stop };

struct Intent {
    Command pending{};
    std::uint64_t generation{};
    bool wanted{}, stopping{};

    bool submit(Command next) {
        if (stopping || (next == Command::reserve && (wanted || pending != Command::idle))) return false;
        if (next != Command::reserve && next != Command::stop && !wanted) return false;
        wanted = next == Command::reserve;
        stopping = next == Command::stop;
        pending = next;
        ++generation;
        return true;
    }

    bool current(std::uint64_t requested) const { return wanted && generation == requested; }
};

} // namespace gwin::appbar
