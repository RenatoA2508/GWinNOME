#include "policy.hpp"

#include <iostream>
#include <stdexcept>
#include <string_view>

using namespace workspace;

void check(bool condition, const char* what) {
    if (!condition) throw std::runtime_error(what);
}

void policy() {
    for (const unsigned size : {1u, 5u, 10u, 20u}) {
        DynamicPolicy demo;
        const auto first = demo.active();
        check(demo.spaces().size() == 2, "two initial slots");
        for (unsigned i = 0; i < size; ++i) {
            const auto spare = demo.spaces().back().id;
            check(demo.select(spare) && demo.add(spare), "fill trailing slot");
            check(demo.spaces().back().id != spare && !demo.spaces().back().occupied(), "new spare");
        }
        check(demo.spaces().size() == size + 1, "stable occupied slots");
        check(!demo.select(first), "selection for pruned space cancelled");
        const auto occupied = demo.spaces().front().id;
        check(demo.select(occupied), "select occupied");
        check(demo.protect(occupied, Hold::dialog, true), "protect dialog");
        check(demo.protect(occupied, Hold::pending, true), "protect pending");
        check(demo.remove(occupied) && demo.active() == occupied, "preserve active");
        const auto trailing = demo.spaces().back().id;
        check(demo.select(trailing), "select spare");
        check(demo.protect(occupied, Hold::transition, true), "protect transition");
        check(demo.protect(occupied, Hold::dialog, false), "release dialog");
        check(demo.protect(occupied, Hold::pending, false), "release pending");
        check(demo.spaces().front().id == occupied, "transition still holds");
        check(demo.protect(occupied, Hold::transition, false), "release transition");
        check(!demo.select(occupied), "released space pruned");
        check(demo.add(trailing, true) && !demo.spaces().back().occupied(), "pinned excluded");
        check(!demo.remove(trailing) && demo.remove(trailing, true), "pinned removal");
        demo.reset();
        check(!demo.select(trailing) && demo.spaces().size() == 2, "reset revokes selection");
        for (int n = 0; n < 500; ++n) {
            const auto id = demo.spaces().back().id;
            check(demo.select(id) && demo.add(id) && demo.remove(id), "rapid sequence");
            check(demo.active() == id && !demo.spaces().back().occupied(), "rapid invariants");
        }
    }
}

struct Row { Reading reading; };
void membership() {
    NativeDesktopId a{1}, b{2};
    std::vector<Row> rows{{{a, true}}, {{b, false}}, {{b, {}}}, {{{}, false}}, {{{}, true}}};
    check_coherence(rows);
    check(rows[0].reading.membership() == Membership::current, "current");
    check(rows[1].reading.membership() == Membership::other, "other");
    check(rows[2].reading.membership() == Membership::unknown, "GUID alone");
    check(rows[3].reading.membership() == Membership::unknown, "false alone");
    check(rows[4].reading.membership() == Membership::current, "independent successful current");
    rows.push_back({{a, false, true}});
    check_coherence(rows);
    check(rows.back().reading.membership() == Membership::denied, "denied");
    rows.push_back({{a, false}});
    check_coherence(rows);
    check(rows[0].reading.membership() == Membership::inconsistent, "mixed group");
    ObservedGroups groups;
    groups.update(rows);
    check(groups.groups().size() == 1, "only observed consistent group");
    const auto old = groups.groups().at(b);
    groups.update(rows);
    check(groups.groups().at(b) == old, "stable logical group");
    groups.clear();
    groups.update(rows);
    check(groups.groups().at(b) != old, "no reuse after barrier");
    rows = {{{a, true}}, {{b, true}}};
    check_coherence(rows);
    check(std::ranges::all_of(rows, [](auto row) { return row.reading.inconsistent; }), "multiple current GUIDs");
}

void generations() {
    Publication state;
    const auto first = state.stamp();
    check(state.publish(first, false), "initial publication");
    check(!state.publish(first, false), "no duplicate");
    state.invalidate();
    const auto in_flight = state.stamp();
    for (int n = 0; n < 10000; ++n) state.invalidate();
    check(state.freshness() == Freshness::stale, "withhold old publication");
    check(!state.publish(in_flight, false), "obsolete response");
    const auto before_barrier = state.stamp();
    state.invalidate(true, true);
    check(!state.publish(before_barrier, false), "barrier cancellation");
    check(state.stamp().session == first.session + 1 && state.stamp().topology == first.topology + 1,
          "separate generations");
    check(state.publish(state.stamp(), true) && state.freshness() == Freshness::degraded, "degraded publication");
}

int main(int argc, char** argv) {
    try {
        if (argc != 2) return 2;
        const std::string_view test = argv[1];
        if (test == "policy") policy();
        else if (test == "membership") membership();
        else if (test == "generations") generations();
        else return 2;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
