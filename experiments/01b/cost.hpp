#pragma once
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>

namespace observation {
// One message-loop writer. Portable replay leaves the clock unset.
enum class Stage {
    receive, pump, queue, classify, desktop, enumerate, inspect, identity, open, times, close,
    dwm, compare, apply, publish, reconcile, record, audit, flush, render, ready, between,
    threadId, atom, marker, root, owner, style, visible, placement, iconic, zoomed, rect, foreground,
    openDenied, timesDenied, otherDenied, membership, filteredControl, health, intake, joined, count
};
constexpr const char* names[] = {
    "receive","pump","queue","classify","desktop","enumerate","inspect","identity","open","times","close",
    "dwm","compare","apply","publish","reconcile","record","audit","flush","render","ready","between",
    "threadId","atom","marker","root","owner","style","visible","placement","iconic","zoomed","rect","foreground",
    "openDenied","timesDenied","otherDenied","membership","filteredControl","health","intake","joined"
};
static_assert(std::size(names) == static_cast<unsigned>(Stage::count));
struct Cost {
    std::uint64_t calls{}, ticks{}, maximum{};
    std::array<std::uint64_t,65> histogram{};
    std::int64_t first{}, last{};
    void sample(std::int64_t start, std::int64_t stop) noexcept {
        ++calls;
        if (!start) return;
        if (!first) first = start;
        last = stop;
        const auto t = static_cast<std::uint64_t>(stop-start);
        ++histogram[std::bit_width(t)];
        ticks += t;
        maximum = std::max(maximum,t);
    }
};
inline thread_local std::array<Cost,std::size(names)> costs{};
inline thread_local std::int64_t (*timer)() noexcept{};
inline auto stamp() noexcept { return timer ? timer() : 0; }
inline Cost& cost(Stage s) noexcept { return costs[static_cast<unsigned>(s)]; }
inline void count(Stage s) noexcept { ++cost(s).calls; }
struct Span {
    Stage stage;
    std::int64_t begin = stamp();
    ~Span() { cost(stage).sample(begin,stamp()); }
};
} // namespace observation
