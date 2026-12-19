#pragma once
#include <cstdint>
#include <optional>
namespace explorer {
struct Box {
    int left{}, top{}, right{}, bottom{};
    bool operator==(const Box&) const = default;
};
inline bool inside(Box r, Box m) {
    return m.left <= r.left && r.left < r.right && r.right <= m.right &&
           m.top <= r.top && r.top < r.bottom && r.bottom <= m.bottom;
}
inline std::optional<Box> strip(Box monitor, Box edge, unsigned dpi) {
    if (!dpi || dpi > 960 || edge.left < monitor.left || edge.right > monitor.right ||
        edge.left >= edge.right || edge.top < monitor.top) return {};
    auto bottom = std::int64_t(edge.top) + (32 * dpi + 48) / 96;
    if (bottom > monitor.bottom) return {};
    edge.bottom = static_cast<int>(bottom);
    return edge;
}
struct Gate {
    bool safe, instance, session, standard, disposable, shell, storage, channel, stable;
    bool permits() const {
        return !safe && instance && session && standard && disposable && shell && storage && channel && stable;
    }
};
enum class AfterNew { uncertain, withdraw, negotiate };
constexpr AfterNew registrationResult(bool accepted,bool current) {
    if (!accepted) return AfterNew::uncertain;
    return current?AfterNew::negotiate:AfterNew::withdraw;
}
enum class Change { ignore, replaceShell, withdraw };
constexpr Change invalidation(bool registered,bool oldShellDead,bool sameEffect,bool samePrimary) {
    if (!registered) return Change::ignore;
    if (oldShellDead) return Change::replaceShell;
    return sameEffect && samePrimary ? Change::ignore : Change::withdraw;
}
struct Intent {
    std::uint64_t operation{}, shell{};
    bool wanted{};
    bool begin() {
        if (wanted) return false;
        wanted = true;
        ++operation;
        return true;
    }
    void cancel() { wanted = false; ++operation; }
    bool current(std::uint64_t op, std::uint64_t epoch) const {
        return wanted && op == operation && epoch == shell;
    }
};
}
