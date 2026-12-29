#include "ui/activities_overview/overview_layout.hpp"
#include "core/preview_policy.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string_view>

namespace {
using namespace gwin;
using namespace gwin::overview;
#define CHECK(condition) do { if (!(condition)) throw std::runtime_error(#condition); } while (false)

WindowView window(Id instance) {
    WindowView w{};
    w.token = instance ? Token{2, instance, instance} : Token{};
    w.freshness = Freshness::current;
    w.access = Access::known;
    w.show = Show::normal;
    w.eligibility = Eligibility::candidate;
    w.visible = true;
    w.cloaked = false;
    w.monitor = 7;
    w.bounds = Rect{-800, 20, -400, 320};
    return w;
}

Snapshot snapshot() {
    Snapshot s{};
    s.revision = s.inventory = 1;
    s.epoch = 2;
    s.identity_generation = 30;
    s.session = Session::active;
    s.freshness = s.monitor_freshness = Freshness::current;
    s.displays.push_back({7, {-1920, 0, 0, 1080}, {-1920, 0, 0, 1040}, 144, false});
    return s;
}

void projection() {
    auto s = snapshot();
    s.windows = {window(9), window(2), window(0), window(4), window(5), window(6), window(7), window(8)};
    s.windows[0].eligibility = Eligibility::owned;
    s.windows[0].has_owner = true;
    s.windows[0].dialog_role = s.windows[0].owner_disabled = true;
    s.windows[0].owner = 2;
    s.windows[0].show = Show::minimized;
    s.windows[1].show = Show::maximized;
    s.windows[3].eligibility = Eligibility::own;
    s.windows[4].eligibility = Eligibility::auxiliary;
    s.windows[5].visible = false;
    s.windows[6].cloaked = true;
    s.windows[7].freshness = Freshness::stale;
    s.provider = Provider::partial;
    s.workspace_freshness = Freshness::degraded;
    s.windows[0].membership = workspace::Membership::current;
    s.windows[1].membership = workspace::Membership::other;
    Model m;
    CHECK(m.open(s, 7) && m.show(m.generation()));
    CHECK(m.cards().size() == 3);
    CHECK(m.cards()[0].token == s.windows[1].token && m.cards()[0].desktop == Desktop::other);
    CHECK(m.cards()[0].show == Show::maximized && m.cards()[0].monitor == 7);
    CHECK(m.cards()[1].owner == 2 && m.cards()[1].owner_disabled && m.cards()[1].dialog);
    CHECK(m.cards()[1].visual == Visual::minimized && m.cards()[1].desktop == Desktop::current);
    CHECK(!m.cards()[2].selectable && m.cards()[2].desktop == Desktop::unknown);
    CHECK(!m.select({}, m.generation()));
    s.windows[0].membership = workspace::Membership::denied;
    s.windows[1].membership = workspace::Membership::inconsistent;
    ++s.revision;
    CHECK(m.update(s));
    CHECK(m.cards()[0].desktop == Desktop::inconsistent && m.cards()[1].desktop == Desktop::restricted);
    s.workspace_freshness = Freshness::stale;
    s.provider = Provider::quarantined;
    ++s.revision;
    ++s.provider_generation;
    CHECK(m.update(s));
    CHECK(m.cards()[0].desktop == Desktop::stale && m.cards()[0].selectable);
    auto obsolete = s;
    ++obsolete.revision;
    --obsolete.provider_generation;
    CHECK(!m.update(obsolete));
    for (auto provider : {Provider::disabled, Provider::unavailable, Provider::pending}) {
        s.provider = provider;
        s.workspace_freshness = Freshness::unknown;
        ++s.revision;
        CHECK(m.update(s) && m.cards()[0].desktop == Desktop::unknown);
    }
}

void preview_policy() {
    using namespace previews;
    auto s = snapshot();
    s.events = s.session_watch = Capability::available;
    const Stamp stamp{s.epoch, s.topology, 1};
    auto row = window(10);
    CHECK(previews::eligible(s, row, stamp) == Status::eligible);
    CHECK(previews::eligible(s, row, {s.epoch, s.topology, 0}) == Status::stale);
    CHECK(previews::eligible(s, row, {s.epoch + 1, s.topology, 1}) == Status::stale);
    CHECK(previews::eligible(s, row, {s.epoch, s.topology + 1, 1}) == Status::stale);
    row.token.generation = s.identity_generation + 1;
    CHECK(previews::eligible(s, row, stamp) == Status::stale);
    row = window(10);
    auto stale = s;
    stale.awaiting_resync = true;
    CHECK(previews::eligible(stale, row, stamp) == Status::stale);
    stale = s;
    stale.session_watch = Capability::degraded;
    CHECK(previews::eligible(stale, row, stamp) == Status::stale);
    stale = s;
    stale.safe = true;
    CHECK(previews::eligible(stale, row, stamp) == Status::stale);
    row.freshness = Freshness::stale;
    CHECK(previews::eligible(s, row, stamp) == Status::stale);
    row = window(0);
    CHECK(previews::eligible(s, row, stamp) == Status::identity);
    row = window(10);
    row.show = Show::minimized;
    CHECK(previews::eligible(s, row, stamp) == Status::minimized);
    row = window(10);
    row.cloaked = true;
    CHECK(previews::eligible(s, row, stamp) == Status::unavailable);
    row = window(10);
    row.eligibility = Eligibility::own;
    CHECK(previews::eligible(s, row, stamp) == Status::unavailable);
    row = window(10);
    row.access = Access::restricted;
    CHECK(previews::eligible(s, row, stamp) == Status::restricted);
    CHECK(protection(false, 0) == Status::protection_unknown);
    CHECK(protection(true, 0) == Status::eligible);
    CHECK(protection(true, 0x11) == Status::restricted);
    CHECK(invalidates_source(Kind::create) && invalidates_source(Kind::destroy));
    CHECK(invalidates_source(Kind::minimize) && invalidates_source(Kind::cloak));
    CHECK(!invalidates_source(Kind::location));
    const Rect region{-16, 10, 84, 110};
    const Rect landscape{-16, 35, 84, 85};
    const Rect portrait{9, 10, 59, 110};
    CHECK(previews::fit(region, 200, 100) == landscape);
    CHECK(previews::fit(region, 150, 300) == portrait);
    CHECK(!previews::fit(region, 0, 10));
    CHECK(!previews::fit({9, 0, 9, 1}, 100, 100));
    CHECK(relation_limit == 20 && page_limit == relation_limit);
    row = window(0);
    row.access = Access::restricted;
    row.protected_preview = true;
    s.windows = {row};
    Model model;
    CHECK(model.open(s, 7, true));
    CHECK(model.cards().size() == 1 && model.cards()[0].visual == Visual::protected_window);
    CHECK(!model.cards()[0].token.instance && !model.cards()[0].bounds && !model.cards()[0].selectable);
}

void geometries() {
    for (const size_t count : {0, 1, 3, 5, 7, 10, 20, 41, 1024}) {
        std::vector<Card> cards(count);
        const std::array bounds{Rect{0, 0, 600, 400}, Rect{-199, -799, 201, -199},
                                Rect{0, 0, 99999, 1}, Rect{4, 6, 2, 6}};
        for (size_t i = 0; i < count; ++i) cards[i].bounds = bounds[i % bounds.size()];
        for (auto area : {Area{-900, -20, 988, 580}, Area{100, 50, 420, 960},
                          Area{0, 0, 1800, 300}, Area{0, 0, 160, 110}}) {
            const auto initial = layout(cards, area, 0);
            if (!count) CHECK(initial.count == 0 && initial.slots.empty());
            size_t next{};
            for (size_t n = 0; n < initial.count; ++n) {
                const auto page = layout(cards, area, n);
                CHECK(page == layout(cards, area, n));
                CHECK(!page.slots.empty() && page.slots.size() <= page_limit);
                for (const auto& slot : page.slots) {
                    const auto& a = slot.area;
                    CHECK(slot.index == next++);
                    CHECK(a.width > 0 && a.height > 0 && a.x >= area.x && a.y >= area.y);
                    CHECK(a.x + a.width <= area.x + area.width && a.y + a.height <= area.y + area.height);
                    if (!slot.generic) {
                        const auto b = *cards[slot.index].bounds;
                        CHECK(std::abs(a.width / a.height - double(b.right - b.left) / (b.bottom - b.top)) < 1e-8);
                    }
                    if (slot.index % 4 >= 2) CHECK(slot.generic);
                    for (const auto& other : page.slots) {
                        if (other.index == slot.index) continue;
                        const auto& b = other.area;
                        CHECK(a.x + a.width <= b.x || b.x + b.width <= a.x ||
                              a.y + a.height <= b.y || b.y + b.height <= a.y);
                    }
                }
            }
            CHECK(next == count);
            if (count) CHECK(layout(cards, area, 9999).number == initial.count - 1);
        }
        CHECK(layout(cards, {-50, 0, 120, 60}, 0).slots.empty());
        auto compatible = cards;
        for (auto& c : compatible) c.desktop = Desktop::other;
        CHECK(layout(cards, {-8, 9, 800, 500}, 0) == layout(compatible, {-8, 9, 800, 500}, 0));
    }
}

void navigation() {
    Page p{0, 1, {{0, {0, 0, 100, 100}}, {1, {120, 0, 100, 100}},
                  {2, {0, 120, 100, 100}}, {3, {120, 120, 100, 100}}}};
    std::array<Card, 4> cards{};
    for (auto& c : cards) c.selectable = true;
    CHECK(navigate(p, cards, 0, Direction::right) == 1);
    CHECK(navigate(p, cards, 3, Direction::left) == 2);
    CHECK(navigate(p, cards, 3, Direction::up) == 1);
    CHECK(navigate(p, cards, 0, Direction::down) == 2);
    CHECK(!navigate(p, cards, 0, Direction::left));
    cards[1].selectable = cards[3].selectable = false;
    CHECK(!navigate(p, cards, 0, Direction::right));
    CHECK(!navigate(p, cards, 9, Direction::right));
    Page tie{0, 1, {{0, {0, 100, 100, 100}}, {2, {120, 140, 100, 100}}, {1, {120, 60, 100, 100}}}};
    cards[1].selectable = true;
    CHECK(navigate(tie, cards, 0, Direction::right) == 1);
}

void lifecycle() {
    Model m;
    auto s = snapshot();
    s.windows = {window(1), window(2)};
    CHECK(!m.open(s, 8) && m.lifecycle() == Lifecycle::closed);
    CHECK(m.open(s, 7) && m.lifecycle() == Lifecycle::opening);
    const auto generation = m.generation();
    const auto token = s.windows.front().token;
    CHECK(!m.select(token, generation) && !m.show(generation - 1));
    CHECK(m.show(generation) && m.select(token, generation));
    auto earlier = s;
    ++s.revision;
    ++s.identity_generation;
    s.windows.insert(s.windows.begin(), window(3));
    CHECK(m.update(s) && m.selection() == token && m.cards()[0].token == token);
    CHECK(!m.update(earlier));
    ++s.revision;
    s.windows[1].token.generation = ++s.identity_generation;
    CHECK(m.update(s) && !m.selection() && !m.select(token, generation));
    const auto renewed = s.windows[1].token;
    CHECK(m.select(renewed, generation));
    ++s.revision;
    s.windows[1].cloaked = true;
    CHECK(m.update(s) && !m.selection());
    ++s.revision;
    s.windows[1].cloaked = false;
    CHECK(m.update(s) && m.select(renewed, generation));
    ++s.revision;
    s.freshness = Freshness::stale;
    s.awaiting_resync = true;
    CHECK(m.update(s) && !m.selection() && m.cards().empty());
    ++s.revision;
    ++s.topology;
    CHECK(m.update(s) && m.lifecycle() == Lifecycle::revoking && !m.open(s, 7));
    m.finish();
    s.freshness = Freshness::current;
    s.awaiting_resync = false;
    CHECK(m.open(s, 7) && m.show(m.generation()) && !m.select(renewed, generation));
    ++s.revision;
    ++s.epoch;
    s.session = Session::suspended;
    CHECK(m.update(s) && m.lifecycle() == Lifecycle::revoking);
    m.finish();
    CHECK(!m.open(s, 7));
    s.session = Session::safe;
    CHECK(m.open(s, 7));
    m.close();
    CHECK(m.lifecycle() == Lifecycle::closing && m.cards().empty());
    m.finish();
    CHECK(m.lifecycle() == Lifecycle::closed);
}
}

int main(int argc, char** argv) {
    if (argc != 2) return 2;
    try {
        const std::string_view test = argv[1];
        if (test == "projection") projection();
        else if (test == "layout") geometries();
        else if (test == "navigation") navigation();
        else if (test == "lifecycle") lifecycle();
        else if (test == "preview-policy") preview_policy();
        else return 2;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
