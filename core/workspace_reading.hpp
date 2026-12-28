#pragma once

#include <algorithm>
#include <array>
#include <compare>
#include <cstdint>
#include <map>
#include <optional>
#include <vector>

namespace workspace {

using WorkspaceId = std::uint64_t;
using NativeDesktopId = std::array<std::uint8_t, 16>;

struct Stamp {
    std::uint64_t revision{}, session{}, topology{};
    auto operator<=>(const Stamp&) const = default;
};

struct WindowInstanceId {
    std::uint64_t revision{};
    unsigned number{};
    auto operator<=>(const WindowInstanceId&) const = default;
};

enum class Membership { unknown, current, other, denied, inconsistent };
enum class Capability { available, unavailable, unknown, owner_blocked, safety_blocked };
enum class Freshness { empty, stale, current, degraded };

struct Reading {
    std::optional<NativeDesktopId> guid;
    std::optional<bool> current;
    bool denied{}, inconsistent{};
    std::int32_t guid_code{}, current_code{};

    Membership membership() const {
        if (inconsistent) return Membership::inconsistent;
        if (denied) return Membership::denied;
        if (!current) return Membership::unknown;
        if (*current) return Membership::current;
        return guid ? Membership::other : Membership::unknown;
    }
};

// A contradiction is evidence of an ambiguous snapshot, possibly including
// pinned windows or a switch in flight. Neither explanation is asserted.
inline void check_coherence(auto& windows) {
    std::map<NativeDesktopId, unsigned> flags;
    unsigned current_groups{};
    for (const auto& window : windows) {
        const auto& r = window.reading;
        if (!r.guid || !r.current || r.denied || r.inconsistent) continue;
        auto& mask = flags[*r.guid];
        if (*r.current && !(mask & 1)) ++current_groups;
        mask |= *r.current ? 1 : 2;
    }
    for (auto& window : windows) {
        auto& r = window.reading;
        if (r.guid && (flags[*r.guid] == 3 || (current_groups > 1 && r.current == true)))
            r.inconsistent = true;
    }
}

class Publication {
public:
    Stamp stamp() const { return stamp_; }
    Freshness freshness() const { return freshness_; }

    void invalidate(bool session = false, bool topology = false) {
        ++stamp_.revision;
        if (session) ++stamp_.session;
        if (topology) ++stamp_.topology;
        if (freshness_ != Freshness::empty) freshness_ = Freshness::stale;
    }

    bool publish(Stamp received, bool degraded) {
        if (received != stamp_ || published_ == received) return false;
        published_ = received;
        freshness_ = degraded ? Freshness::degraded : Freshness::current;
        return true;
    }

private:
    Stamp stamp_{1, 1, 1};
    std::optional<Stamp> published_;
    Freshness freshness_{Freshness::empty};
};

class ObservedGroups {
public:
    const auto& groups() const { return groups_; }
    void clear() { groups_.clear(); }

    void update(const auto& windows) {
        std::map<NativeDesktopId, WorkspaceId> next;
        for (const auto& w : windows) {
            const auto& r = w.reading;
            if (!r.guid || r.denied || r.inconsistent || next.contains(*r.guid)) continue;
            const auto old = groups_.find(*r.guid);
            next.emplace(*r.guid, old == groups_.end() ? ++last_ : old->second);
        }
        groups_ = std::move(next);
    }

private:
    std::map<NativeDesktopId, WorkspaceId> groups_;
    WorkspaceId last_{};
};

} // namespace workspace
