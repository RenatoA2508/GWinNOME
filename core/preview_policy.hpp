#pragma once
#include "state.hpp"

namespace gwin::previews {

inline constexpr size_t relation_limit = 20;

struct Lease {
    static constexpr auto duration = std::chrono::seconds(60);
    Tick opened{};
    bool permits(Tick now) const { return now >= opened && now - opened < duration; }
    bool can_attach(Tick now, size_t active, size_t uncertain) const {
        return permits(now) && active == 0 && uncertain == 0;
    }
};

enum class Status { unavailable, eligible, linked, minimized, restricted, protection_unknown,
                    identity, stale, error, limit, disabled };

struct Stamp {
    Id epoch{}, topology{}, generation{};
};

struct Request {
    Token token;
    Rect content;
};

inline bool current(const Snapshot& s, Stamp stamp) {
    return stamp.generation && s.epoch == stamp.epoch && s.topology == stamp.topology &&
        s.inventory && s.freshness == Freshness::current && s.monitor_freshness == Freshness::current &&
        s.session == Session::active && s.events == Capability::available &&
        s.session_watch == Capability::available && !s.awaiting_resync && !s.safe;
}

inline Status eligible(const Snapshot& snapshot, const WindowView& row, Stamp stamp) {
    const auto& token = row.token;
    if (!token.epoch || !token.instance || !token.generation) return Status::identity;
    if (token.epoch != stamp.epoch || token.generation > snapshot.identity_generation ||
        !current(snapshot, stamp) || row.freshness != Freshness::current) return Status::stale;
    if (row.access == Access::restricted) return Status::restricted;
    if (row.access != Access::known || row.visible != true || row.cloaked != false ||
        (row.eligibility != Eligibility::candidate && row.eligibility != Eligibility::owned))
        return Status::unavailable;
    if (row.show == Show::minimized) return Status::minimized;
    return row.show == Show::normal || row.show == Show::maximized ? Status::eligible : Status::unavailable;
}

inline bool invalidates_source(Kind kind) {
    return kind == Kind::create || kind == Kind::destroy || kind == Kind::hide ||
        kind == Kind::cloak || kind == Kind::minimize || kind == Kind::parent;
}

inline Status protection(bool known, unsigned affinity) {
    if (!known) return Status::protection_unknown;
    return affinity == 0 ? Status::eligible : Status::restricted;
}

// Windows passes physical client pixels. The domain is also directly testable on Linux.
inline std::optional<Rect> fit(Rect box, int width, int height) {
    using Wide = std::int64_t;
    const Wide w = Wide{box.right} - box.left, h = Wide{box.bottom} - box.top;
    if (w <= 0 || h <= 0 || width <= 0 || height <= 0 || w > INT32_MAX || h > INT32_MAX) return {};
    const bool width_limited = w * height <= h * width;
    const Wide x = width_limited ? w : h * width / height;
    const Wide y = width_limited ? w * height / width : h;
    if (!x || !y) return {};
    const auto left = static_cast<int>(box.left + (w - x) / 2);
    const auto top = static_cast<int>(box.top + (h - y) / 2);
    return Rect{left, top, static_cast<int>(left + x), static_cast<int>(top + y)};
}

} // namespace gwin::previews
