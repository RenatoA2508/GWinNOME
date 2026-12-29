#pragma once
#include <algorithm>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

namespace observation {
using Key = std::uintptr_t;
using Id = std::uint64_t;
using Tick = std::int64_t;
enum class Kind { create, destroy, show, hide, location, cloak, uncloak,
                  foreground, minimize, restore, moveStart, moveEnd, parent, state, desktop, reorder,
                  app_activation, count };
struct Event {
    Key key;
    Kind kind;
    Tick first, last;
    Id sequence, count, lastSequence;
    Tick joined{}; // T2 of a bounded second intake before fallback.
};

struct Queue {
    explicit Queue(std::size_t capacity) : limit(capacity) {
        if (!capacity || capacity > 65536) throw std::invalid_argument("capacity");
        events.reserve(limit);
    }
    const std::size_t limit;
    std::vector<Event> events;
    Id received{}, merged{}, lost{}, overflows{}, peak{};
    bool overflow{}, barrier{};

    std::size_t segment{};
    // Scan a bounded suffix of one uninterrupted geometry segment. Preserve admission order.
    void push(Key key, Kind kind, Tick now) noexcept {
        ++received;
        const bool separate = std::exchange(barrier,false);
        if (events.empty() || separate) segment = events.size();
        if (kind != Kind::location) segment = events.size()+1;
        else if (!overflow) {
            for (auto i=events.size(); i>segment && events.size()-i<64; ) {
                auto& prior = events[--i];
                if (prior.key != key) continue;
                prior.last = now;
                prior.lastSequence = received;
                ++prior.count;
                ++merged;
                return;
            }
        }
        if (events.size() == limit) {
            if (!overflow) ++overflows;
            overflow = true;
            ++lost;
            return;
        }
        events.push_back({key,kind,now,now,received,1,received});
        peak = std::max<Id>(peak, events.size());
    }
};

} // namespace observation
