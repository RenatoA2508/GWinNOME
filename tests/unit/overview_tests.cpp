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
    s.workspace_observation = RequestStamp{1, s.inventory, s.epoch, s.topology, s.provider_generation};
    s.windows[0].membership = workspace::Membership::current;
    Model m;
    CHECK(m.open(s, 7) && m.show(m.generation()));
    CHECK(m.cards(7).size() == 3);
    CHECK(m.cards(7)[0].token == s.windows[1].token && m.cards(7)[0].desktop == Desktop::unknown);
    CHECK(m.cards(7)[0].show == Show::maximized && m.cards(7)[0].monitor == 7);
    CHECK(m.cards(7)[1].owner == 2 && m.cards(7)[1].owner_disabled && m.cards(7)[1].dialog);
    CHECK(m.cards(7)[1].visual == Visual::minimized && m.cards(7)[1].desktop == Desktop::current);
    CHECK(!m.cards(7)[2].selectable && m.cards(7)[2].desktop == Desktop::unknown);
    CHECK(!m.select({}, m.generation()));
    s.windows[0].membership = workspace::Membership::denied;
    s.windows[1].membership = workspace::Membership::inconsistent;
    ++s.revision;
    CHECK(m.update(s));
    CHECK(m.cards(7)[0].desktop == Desktop::inconsistent && m.cards(7)[1].desktop == Desktop::restricted);
    s.workspace_freshness = Freshness::stale;
    s.provider = Provider::quarantined;
    ++s.revision;
    ++s.provider_generation;
    CHECK(m.update(s));
    CHECK(m.cards(7)[0].desktop == Desktop::stale && m.cards(7)[0].selectable);
    auto obsolete = s;
    ++obsolete.revision;
    --obsolete.provider_generation;
    CHECK(!m.update(obsolete));
    for (auto provider : {Provider::disabled, Provider::unavailable, Provider::pending}) {
        s.provider = provider;
        s.workspace_freshness = Freshness::unknown;
        ++s.revision;
        CHECK(m.update(s) && m.cards(7)[0].desktop == Desktop::unknown);
    }
}

void workspaces() {
    auto s = snapshot();
    s.identity_generation = 200;
    s.displays.push_back({8, {0, 0, 1680, 1050}, {0, 0, 1680, 1000}, 96, true});
    s.provider = Provider::partial;
    s.workspace_freshness = Freshness::degraded;
    s.workspace_observation = RequestStamp{1, s.inventory, s.epoch, s.topology, s.provider_generation};
    for (Id id = 1; id <= workspace_limit; ++id) s.workspace_groups.push_back({id, id == 1});
    auto active = window(1);
    active.membership = workspace::Membership::current;
    active.workspace = 1;
    active.guid_observed = true;
    auto no_guid = window(2);
    no_guid.membership = workspace::Membership::current;
    auto other = window(3);
    other.monitor = 8;
    other.bounds = Rect{100, 30, 370, 350};
    other.cloaked = true;
    other.eligibility = Eligibility::cloaked;
    other.owner_known = other.shell_cloaked_placeholder = other.guid_observed = true;
    other.membership = workspace::Membership::other;
    other.workspace = workspace_limit;
    auto app_cloaked = other;
    app_cloaked.token = window(4).token;
    app_cloaked.shell_cloaked_placeholder = false;
    auto hidden = other;
    hidden.token = window(5).token;
    hidden.visible = false;
    auto owned = other;
    owned.token = window(6).token;
    owned.has_owner = true;
    auto protected_window = other;
    protected_window.token = window(7).token;
    protected_window.protected_preview = true;
    auto stale = other;
    stale.token = window(8).token;
    stale.token.epoch = 1;
    auto no_other_id = other;
    no_other_id.token = window(9).token;
    no_other_id.workspace.reset();
    auto unknown = window(10);
    s.windows = {active, no_guid, other, app_cloaked, hidden, owned, protected_window, stale, no_other_id, unknown};

    const GroupKey active_key{GroupKind::observed, 1};
    const GroupKey other_key{GroupKind::observed, workspace_limit};
    Model m;
    CHECK(m.open(s, 7) && m.show(m.generation()));
    CHECK(m.groups().size() == workspace_limit + 1);
    CHECK(m.groups()[1].key == active_key && m.groups()[1].active);
    CHECK(m.cards(7).size() == 3 && m.cards(8).empty());
    CHECK(m.select(unknown.token, m.generation()));
    CHECK(m.select_group(active_key, s) && !m.selection());
    CHECK(m.cards(7).size() == 2 && m.select(no_guid.token, m.generation()));
    CHECK(m.select_group(other_key, s) && !m.selection());
    CHECK(m.cards(7).empty() && m.cards(8).size() == 1);
    CHECK(m.cards(8).front().desktop == Desktop::other && !m.cards(8).front().bounds);
    CHECK(!m.cards(8).front().selectable && !m.select(other.token, m.generation()));

    ++s.revision;
    ++s.inventory;
    CHECK(m.update(s) && m.groups().size() == 1 && m.cards(8).empty());
    CHECK(!m.select_group(other_key, s));
    CHECK(m.workspace_freshness() == Freshness::stale);
    ++s.revision;
    s.workspace_observation->inventory = s.inventory;
    CHECK(m.update(s) && m.selected_group() == other_key);

    ++s.revision;
    s.workspace_groups.erase(s.workspace_groups.begin());
    s.windows.erase(s.windows.begin());
    CHECK(m.update(s) && m.groups()[1].key.kind == GroupKind::current_without_id && m.groups()[1].active);
    CHECK(m.select_group(m.groups()[1].key, s));
    CHECK(m.cards(7).size() == 1 && m.cards(7).front().token == no_guid.token);
    m.revoke();
    CHECK(m.groups().empty() && m.cards(7).empty() && !m.selection() && m.selected_group() == GroupKey{});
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
    CHECK(model.cards(7).size() == 1 && model.cards(7)[0].visual == Visual::protected_window);
    CHECK(!model.cards(7)[0].token.instance && !model.cards(7)[0].bounds && !model.cards(7)[0].selectable);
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
    const std::array grid{Point{50, 50}, Point{170, 50}, Point{50, 170}, Point{170, 170}};
    CHECK(navigate(grid, grid[0], Direction::right) == 1);
    CHECK(navigate(grid, grid[3], Direction::left) == 2);
    CHECK(navigate(grid, grid[3], Direction::up) == 1);
    CHECK(navigate(grid, grid[0], Direction::down) == 2);
    CHECK(!navigate(grid, grid[0], Direction::left));
    CHECK(!navigate(std::span(grid).first(1), grid[0], Direction::right));
    const std::array tie{Point{50, 150}, Point{170, 110}, Point{170, 190}};
    CHECK(navigate(tie, tie[0], Direction::right) == 1);
}

void multi_monitor() {
    auto s = snapshot();
    s.displays.push_back({8, {0, -160, 2560, 1280}, {0, -160, 2560, 1240}, 96, true});
    s.displays.push_back({9, {-1080, -1920, 0, 0}, {-1080, -1920, 0, 0}, 120, false});
    for (Id id = 1; id <= 21; ++id) s.windows.push_back(window(id));
    // Positive and negative desktop coordinates, including a spanning window.
    s.windows[0].bounds = Rect{-50, 40, 800, 480};
    auto right = window(22);
    right.bounds = Rect{100, 40, 1000, 420};
    right.monitor = 8;
    auto unknown = window(23);
    unknown.monitor = 123;
    auto inconsistent = right;
    inconsistent.token = {2, 24, 24};
    inconsistent.monitor = 7;
    auto missing = window(25);
    missing.monitor.reset();
    auto stale = window(26);
    stale.token.epoch = 1;
    auto conflict = window(27);
    s.windows.insert(s.windows.end(), {right, unknown, inconsistent, missing, stale, conflict, conflict});

    Model m;
    CHECK(m.open(s, 8) && m.show(m.generation()));
    CHECK(m.displays().size() == 3);
    CHECK(m.displays()[0].identity == 9 && m.displays()[1].identity == 8 && m.displays()[2].identity == 7);
    CHECK(m.cards(9).empty() && m.cards(7).size() == 21 && m.cards(8).size() == 5);
    CHECK(m.cards(7).front().token == s.windows[0].token && m.cards(7).front().monitor == 7);
    CHECK(m.cards(8)[0].monitor == 8 && m.cards(8)[1].selectable);
    CHECK(!m.cards(8)[1].monitor && !m.cards(8)[2].monitor && !m.cards(8)[3].monitor);
    CHECK(!m.cards(8).back().token.instance && !m.cards(8).back().selectable);
    CHECK(!m.select(conflict.token, m.generation()));
    CHECK(m.select(s.windows[0].token, m.generation()));
    const Area large{0, 32, 1700, 680};
    CHECK(layout(m.cards(7), large, 1).slots.size() == 1);
    CHECK(layout(m.cards(8), large, 1).number == 0);
    CHECK(layout(m.cards(9), large, 0).slots.empty());

    ++s.revision;
    s.windows[0].bounds = right.bounds;
    s.windows[0].monitor = 8;
    CHECK(m.update(s) && m.cards(7).size() == 20 && m.cards(8).size() == 6);
    CHECK(m.selection() == s.windows[0].token && m.cards(8)[0].token == m.selection());
    CHECK(m.select(right.token, m.generation()) && m.selection() == right.token);
    auto old = s;
    ++s.topology;
    ++s.revision;
    CHECK(m.update(s) && m.lifecycle() == Lifecycle::revoking);
    CHECK(m.cards(7).empty() && m.cards(8).empty() && !m.selection() && !m.update(old));
    m.revoke();
    m.close();
    m.finish();
    m.finish();
    s.displays.pop_back();
    const auto previous = m.generation();
    CHECK(m.open(s, 8) && m.displays().size() == 2 && m.generation() != previous);
    CHECK(m.show(m.generation()) && !m.select(right.token, previous));
    ++s.revision;
    s.displays[0].primary = true;
    s.displays[1].primary = false;
    CHECK(m.update(s) && m.lifecycle() == Lifecycle::revoking);
    m.finish();
    auto clone = s.displays[0];
    clone.identity = 10;
    clone.primary = false;
    s.displays.push_back(clone);
    CHECK(m.open(s, 10) && m.displays().size() == 2 && m.surface_for(10) == 7);
    m.close();
    m.finish();
    ++*s.displays.back().dpi;
    CHECK(!m.open(s, 10));
}

void multi_navigation() {
    // Centers already converted from each host's DPI and client origin to device pixels.
    const std::array centers{Point{-400, 280}, Point{650, 300}, Point{660, -510}, Point{645, 995}};
    CHECK(navigate(centers, centers[0], Direction::right) == 1);
    CHECK(navigate(centers, centers[1], Direction::left) == 0);
    CHECK(navigate(centers, centers[1], Direction::up) == 2);
    CHECK(navigate(centers, centers[1], Direction::down) == 3);
    CHECK(!navigate(centers, centers[2], Direction::up));
    const previews::Lease lease{Tick{} + std::chrono::seconds(100)};
    const auto transfer = lease.opened + std::chrono::seconds(59);
    CHECK(!lease.can_attach(transfer, previews::relation_limit, 0));
    CHECK(!lease.can_attach(transfer, 0, 1));
    CHECK(!lease.can_attach(transfer, previews::relation_limit - 1, 1));
    CHECK(lease.can_attach(transfer, 0, 0));
    CHECK(!lease.can_attach(lease.opened + std::chrono::seconds(60), 0, 0));
    CHECK(!lease.permits(lease.opened - std::chrono::seconds(1)));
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
    CHECK(!m.dismiss_for_foreground(Foreground::outside));
    CHECK(!m.dismiss_for_foreground(Foreground::session));
    CHECK(!m.dismiss_for_foreground(Foreground::unknown));
    CHECK(!m.dismiss_for_foreground(Foreground::session) && m.selection() == token);
    CHECK(m.dismiss_for_foreground(Foreground::outside));
    auto earlier = s;
    ++s.revision;
    ++s.identity_generation;
    s.windows.insert(s.windows.begin(), window(3));
    CHECK(m.update(s) && m.selection() == token && m.cards(7)[0].token == token);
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
    CHECK(m.update(s) && !m.selection() && m.cards(7).empty());
    ++s.revision;
    ++s.topology;
    CHECK(m.update(s) && m.lifecycle() == Lifecycle::revoking && !m.open(s, 7));
    m.finish();
    s.freshness = Freshness::current;
    s.awaiting_resync = false;
    CHECK(m.open(s, 7) && m.show(m.generation()) && !m.select(renewed, generation));
    CHECK(!m.dismiss_for_foreground(Foreground::outside));
    ++s.revision;
    ++s.epoch;
    s.session = Session::suspended;
    CHECK(m.update(s) && m.lifecycle() == Lifecycle::revoking);
    m.finish();
    CHECK(!m.open(s, 7));
    s.session = Session::safe;
    CHECK(m.open(s, 7));
    m.close();
    CHECK(m.lifecycle() == Lifecycle::closing && m.cards(7).empty());
    m.finish();
    CHECK(m.lifecycle() == Lifecycle::closed);
}
}

int main(int argc, char** argv) {
    if (argc != 2) return 2;
    try {
        const std::string_view test = argv[1];
        if (test == "projection") projection();
        else if (test == "workspaces") workspaces();
        else if (test == "layout") geometries();
        else if (test == "navigation") navigation();
        else if (test == "lifecycle") lifecycle();
        else if (test == "preview-policy") preview_policy();
        else if (test == "multi-monitor") multi_monitor();
        else if (test == "multi-navigation") multi_navigation();
        else return 2;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
