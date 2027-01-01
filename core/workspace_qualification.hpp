#pragma once

#include <algorithm>
#include <array>
#include <cstdint>
#include <span>

namespace gwin::qualification {

struct Build {
    std::uint32_t number{}, update{};
    std::uint16_t architecture{};
    std::array<std::uint64_t, 3> shell_versions{};
    bool operator==(const Build&) const = default;
};

struct Contract {
    Build build;
    std::uint32_t revision{}, first_review{}, second_review{};
};

inline bool verified_contract(const Build& actual, std::span<const Contract> approved) {
    if (!actual.number || !actual.update || actual.architecture != 0x8664 ||
        std::ranges::find(actual.shell_versions, 0) != actual.shell_versions.end()) return false;
    return std::ranges::any_of(approved, [&](const Contract& entry) {
        return entry.build == actual && entry.revision && entry.first_review && entry.second_review &&
            entry.first_review != entry.second_review;
    });
}

using Desktop = std::array<std::uint64_t, 2>;
struct Stamp {
    std::uint64_t request{}, shell_creation{};
    std::uint32_t shell_pid{}, session{};
    bool operator==(const Stamp&) const = default;
};

struct Snapshot {
    Stamp stamp;
    std::array<Desktop, 64> order{};
    Desktop current{};
    std::uint32_t count{};
};

inline bool valid_snapshot(const Snapshot& snapshot, Stamp expected, bool within_deadline) {
    if (!within_deadline || !expected.request || !expected.shell_creation || !expected.shell_pid || !expected.session ||
        snapshot.stamp != expected || !snapshot.count || snapshot.count > snapshot.order.size() ||
        snapshot.current == Desktop{}) return false;
    const auto desktops = std::span(snapshot.order).first(snapshot.count);
    for (auto item = desktops.begin(); item != desktops.end(); ++item)
        if (*item == Desktop{} || std::find(desktops.begin(), item, *item) != item) return false;
    return std::ranges::find(desktops, snapshot.current) != desktops.end();
}

} // namespace gwin::qualification
