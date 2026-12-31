#include "core/state.hpp"

#include <iostream>
#include <stdexcept>
#include <string_view>

namespace {
using namespace gwin;
using namespace std::chrono_literals;

#define CHECK(condition) do { if (!(condition)) throw std::runtime_error(#condition); } while (false)

Facts window(Id birth = 3, NativeKey owner = 0) {
    Facts value;
    value.fingerprint = {1, 2, birth, 5};
    value.access = Access::known;
    value.visible = true;
    value.cloaked = false;
    value.show = Show::normal;
    value.owner = owner;
    value.monitor_key = L"left";
    value.dpi = 120;
    return value;
}

Inventory inventory() {
    Inventory out;
    out.complete = out.monitors_complete = true;
    out.foreground = 10;
    out.monitors = {{L"left", {-1920, 0, 0, 1080}, {-1920, 0, 0, 1040}, 120, false},
                    {L"right", {0, 0, 1920, 1080}, {0, 0, 1920, 1040}, 96, true}};
    out.rows.emplace(10, window());
    out.rows.emplace(20, window(5, 10));
    return out;
}

struct Replay {
    State state;
    Tick tick{};
    explicit Replay(size_t capacity = 8) : state(capacity) {
        state.subscriptions(true, true, 0, 0, tick);
        state.open_session(tick);
    }
    void event(NativeKey key, Kind kind) { state.admit(key, kind, tick += 1ms); }
    Scan plan() {
        auto scan = state.plan(tick += 1ms);
        CHECK(scan.has_value());
        return *scan;
    }
    void apply(Inventory values) {
        auto scan = plan();
        CHECK(state.commit(scan, std::move(values), tick += 1ms, 50us));
    }
    std::shared_ptr<const Snapshot> s() const { return state.snapshot(); }
};

workspace::Reading reading(unsigned id, bool current) {
    workspace::Reading r;
    if (id) {
        workspace::NativeDesktopId guid{};
        guid[0] = static_cast<uint8_t>(id);
        r.guid = guid;
    }
    r.current = current;
    return r;
}

void replay() {
    auto run = [] {
        Replay e;
        auto data = inventory();
        e.apply(data);
        e.event(20, Kind::location);
        e.event(10, Kind::location);
        e.event(20, Kind::location);
        data.rows.at(20).show = Show::maximized;
        e.apply(data);
        e.event(20, Kind::destroy);
        data.rows.erase(20);
        e.apply(data);
        return e.s();
    };
    const auto a = run(), b = run();
    CHECK(a->revision == b->revision && a->updated == b->updated);
    CHECK(a->windows.size() == 1 && b->windows.size() == 1);
    CHECK(a->windows.front().token == b->windows.front().token);
    CHECK(a->counters.grouped == 1 && a->counters.incremental == 1 && a->counters.full == 2);
}

void identity() {
    Replay e;
    auto data = inventory();
    e.apply(data);
    const auto initial = e.s();
    e.event(10, Kind::hide);
    data.rows.at(10).visible = false;
    e.apply(data);
    CHECK(e.s()->windows.front().token == initial->windows.front().token);
    CHECK(e.s()->windows.front().eligibility == Eligibility::hidden);
    e.event(10, Kind::destroy);
    e.event(10, Kind::create);
    e.apply(data);
    CHECK(e.s()->windows.back().token != initial->windows.front().token);
    const auto previous = e.s()->windows.back().token;
    e.event(10, Kind::foreground);
    data.rows.at(10).fingerprint.birth = 40;
    e.apply(data);
    CHECK(e.s()->windows.back().token != previous);
    CHECK(initial->windows.front().visible == true);
    const auto last_live = e.s()->windows.back().token;
    e.state.subscriptions(false, true, 0, 0, e.tick);
    e.state.refresh();
    e.apply(data);
    CHECK(e.s()->windows.back().token != last_live);
}

void admission() {
    Replay e;
    auto data = inventory();
    e.apply(data);
    const auto old_token = e.s()->windows.front().token;
    e.event(10, Kind::location);
    e.event(10, Kind::location);
    e.event(10, Kind::hide);
    e.event(10, Kind::location);
    auto scan = e.plan();
    CHECK(!scan.full && scan.keys.size() == 2);
    CHECK(!e.state.plan(e.tick));
    e.event(10, Kind::create); // Arrives while the first read is in progress.
    CHECK(!e.state.commit(scan, data, e.tick, 100us));
    CHECK(e.s()->freshness == Freshness::stale && e.s()->counters.abandoned == 1);
    e.apply(data);
    CHECK(e.s()->counters.grouped == 1);
    CHECK(e.s()->windows.back().token != old_token);
}

void overflow() {
    Replay e(1);
    auto data = inventory();
    e.apply(data);
    const auto old = e.s()->windows.front().token;
    e.event(10, Kind::location);
    e.event(10, Kind::destroy);
    e.event(30, Kind::create);
    auto scan = e.plan();
    CHECK(scan.recovery && scan.full);
    CHECK(e.s()->awaiting_resync && e.s()->freshness == Freshness::stale);
    auto partial = data;
    partial.rows.erase(10);
    partial.complete = false;
    CHECK(e.state.commit(scan, partial, e.tick, 300us));
    CHECK(e.s()->windows.size() == 2);
    CHECK(e.s()->awaiting_resync && e.s()->freshness == Freshness::degraded);
    CHECK(e.s()->counters.lost == 2 && e.s()->counters.overflows == 1);
    e.state.refresh();
    e.apply(data);
    CHECK(!e.s()->awaiting_resync && e.s()->windows.front().token != old);
}

void correlation() {
    Replay e;
    e.state.provider_enabled(true, 0, e.tick);
    e.apply(inventory());
    auto old = e.state.workspace_job(e.tick).value();
    e.state.mark_topology(e.tick);
    e.apply(inventory());
    auto current = e.state.workspace_job(e.tick).value();
    WorkspaceResult stale{old.stamp, {{old.targets.at(0).token, reading(1, true)}}, 0, {}, true};
    CHECK(!e.state.workspace_result(stale, e.tick));
    CHECK(e.s()->request == current.stamp.request && e.s()->counters.cancelled == 1);
    Token forged = current.targets.front().token;
    forged.generation += 1;
    WorkspaceResult result{current.stamp, {{forged, reading(1, true)},
                           {current.targets.back().token, reading(0, true)}}, 0, {}, true};
    CHECK(e.state.workspace_result(result, e.tick));
    CHECK(e.s()->provider == Provider::partial && e.s()->counters.discarded == 2);
    CHECK(e.s()->windows.front().membership == workspace::Membership::unknown);
    CHECK(e.s()->windows.back().membership == workspace::Membership::current);
}

void snapshot() {
    Replay e;
    e.state.provider_enabled(true, 0, e.tick);
    e.apply(inventory());
    auto job = e.state.workspace_job(e.tick).value();
    auto prior = e.s();
    CHECK(prior->windows.back().has_owner);
    CHECK(prior->windows.back().owner == prior->windows.front().token.instance);
    CHECK(!prior->windows.back().dialog_role);
    WorkspaceResult conflict{job.stamp, {{job.targets.front().token, reading(1, true)},
                             {job.targets.back().token, reading(1, false)}}, 0, {}, true};
    CHECK(e.state.workspace_result(conflict, e.tick));
    CHECK(e.s()->windows.front().membership == workspace::Membership::inconsistent);
    CHECK(!e.s()->windows.back().workspace);
    CHECK(prior->provider == Provider::pending);
}

void providers() {
    Replay e;
    e.state.provider_enabled(true, 0, e.tick);
    e.apply(inventory());
    auto job = e.state.workspace_job(e.tick).value();
    CHECK(!e.state.expire_workspace(job.deadline - 1ms));
    CHECK(e.state.expire_workspace(job.deadline));
    e.tick = job.deadline;
    e.event(10, Kind::foreground);
    e.apply(inventory());
    CHECK(e.s()->provider == Provider::quarantined && e.s()->freshness == Freshness::current);
    CHECK(!e.state.workspace_job(e.tick));
    CHECK(!e.state.workspace_result({job.stamp, {}, 0, {}, true}, e.tick));
    CHECK(e.s()->counters.discarded == 1);

    Replay crowded;
    crowded.state.provider_enabled(true, 0, crowded.tick);
    auto windows = inventory();
    for (NativeKey i = 30; i < workspace_limit + 40; ++i) windows.rows.emplace(i, window());
    crowded.apply(std::move(windows));
    const auto last = crowded.s()->windows.back().token;
    const std::array priority{Token{}, last, last};
    const auto bounded = crowded.state.workspace_job(crowded.tick, priority).value();
    CHECK(bounded.partial && bounded.targets.size() == workspace_limit);
    CHECK(bounded.targets.front().token == last);
    CHECK(std::ranges::count(bounded.targets, last, &Target::token) == 1);
}

void churn() {
    Replay e;
    e.state.provider_enabled(true, 0, e.tick);
    auto data = inventory();
    data.rows.emplace(30, Facts{.access = Access::restricted});
    data.rows.emplace(40, Facts{});
    e.apply(data);
    const auto initial = e.s()->identity_generation;
    auto job = e.state.workspace_job(e.tick).value();
    e.event(10, Kind::reorder);
    auto delta = data;
    delta.rows.erase(30);
    delta.rows.erase(40);
    e.apply(delta);
    CHECK(e.s()->counters.incremental == 1);
    CHECK(e.s()->request == job.stamp.request);
    CHECK(e.s()->counters.cancelled == 0);
    CHECK(e.state.workspace_result({job.stamp, {{job.targets.front().token, reading(1, true)}},
                                    0, {}, true}, e.tick));
    e.event(10, Kind::foreground);
    e.apply(data);
    CHECK(e.s()->identity_generation == initial);
    const auto restricted = std::ranges::count_if(e.s()->windows, [](const auto& w) {
        return w.access != Access::known && w.token.instance == 0;
    });
    CHECK(restricted == 2);
    e.event(30, Kind::state);
    delta = data;
    delta.rows.erase(10);
    delta.rows.erase(20);
    delta.rows.erase(40);
    e.apply(delta);
    CHECK(e.s()->counters.incremental == 2);
    auto recent = e.state.workspace_job(e.tick).value();
    e.event(10, Kind::desktop);
    CHECK(!e.state.workspace_result({recent.stamp, {}, 0, {}, true}, e.tick));
    CHECK(e.s()->request == 0);
    e.apply(data);
    recent = e.state.workspace_job(e.tick).value();
    e.event(10, Kind::location);
    delta = data;
    delta.rows.erase(30);
    delta.rows.erase(40);
    delta.rows.at(10).visible = false;
    e.apply(delta);
    CHECK(e.s()->request == 0);
    CHECK(!e.state.workspace_result({recent.stamp, {}, 0, {}, true}, e.tick));
}

void groups() {
    workspace::ObservedGroups groups;
    auto row = [](unsigned id, bool cur) {
        workspace::WorkspaceRow r;
        if (id) {
            workspace::NativeDesktopId guid{};
            guid[0] = static_cast<std::uint8_t>(id);
            r.reading.guid = guid;
        }
        r.reading.current = cur;
        return r;
    };
    // Primera observación: grupo 1 con escritorio actual confirmado, grupo 2 en otro escritorio.
    groups.update({row(1, true), row(2, false)}, true);
    const auto p1 = groups.presentation();
    CHECK(p1.size() == 2);
    CHECK(p1[0].id == 1 && p1[0].active && p1[0].active_confirmed && p1[0].windows == 1);
    CHECK(p1[1].id == 2 && !p1[1].active && p1[1].windows == 1);
    CHECK(groups.active() == 1 && groups.active_confirmed());
    // El orden de presentación es estable y el GUID conserva su identificador lógico.
    groups.update({row(1, false), row(2, true)}, true);
    const auto p2 = groups.presentation();
    CHECK(p2.size() == 2);
    CHECK(p2[0].id == 1 && !p2[0].active && p2[1].id == 2 && p2[1].active && p2[1].active_confirmed);
    CHECK(groups.active() == 2 && groups.active_confirmed());
    // Sin observación correlacionada no hay grupo activo confirmado.
    groups.update({row(1, true)}, false);
    const auto p3 = groups.presentation();
    CHECK(p3.size() == 1 && p3[0].id == 1 && p3[0].windows == 1);
    CHECK(!p3[0].active && !groups.active_confirmed());
    // Un GUID ya observado conserva su identidad lógica aunque desaparezca y regrese.
    groups.update({row(2, false)}, true);
    const auto p4 = groups.presentation();
    CHECK(p4.size() == 1 && p4[0].id == 2 && p4[0].windows == 1);
    // Pertenencia actual confirmada aunque falte el GUID.
    workspace::Reading no_guid;
    no_guid.current = true;
    CHECK(no_guid.membership() == workspace::Membership::current);
    workspace::Reading no_current{};
    no_current.guid.emplace();
    CHECK(no_current.membership() == workspace::Membership::unknown);
}

void authority() {
    for (auto intent : {Intent::refresh, Intent::safe_mode, Intent::change_language,
                        Intent::close, Intent::export_diagnostics})
        CHECK(authorize(intent) == Decision::local);
    CHECK(authorize(Intent::activate_external) == Decision::safety_blocked);
    CHECK(authorize(Intent::mutate_external) == Decision::safety_blocked);
    for (auto intent : {Intent::manage_desktops, Intent::integrate_global, Intent::capture})
        CHECK(authorize(intent) == Decision::owner_blocked);
}

void session() {
    Replay e;
    e.state.provider_enabled(true, 0, e.tick);
    e.apply(inventory());
    auto job = e.state.workspace_job(e.tick).value();
    const auto epoch = e.s()->epoch;
    e.state.session_barrier(Session::suspended, e.tick);
    CHECK(e.s()->windows.empty() && e.s()->displays.empty());
    CHECK(e.s()->epoch > epoch && e.s()->freshness == Freshness::withheld);
    CHECK(!e.state.workspace_result({job.stamp, {}, 0, {}, true}, e.tick));
    e.state.open_session(e.tick);
    e.apply(inventory());
    CHECK(e.s()->windows.front().token.epoch > epoch);
    CHECK(authorize(Intent::mutate_external) == Decision::safety_blocked);
    e.state.safe_mode(e.tick, true);
    e.apply(inventory());
    CHECK(e.s()->safe && !e.state.workspace_job(e.tick));
}

void topology() {
    Replay e;
    auto data = inventory();
    e.apply(data);
    const auto before = e.s();
    CHECK(before->displays.front().bounds.left < 0 && before->displays.front().dpi == 120);
    std::ranges::reverse(data.monitors);
    e.state.refresh();
    e.apply(data);
    CHECK(e.s()->topology == before->topology && e.s()->displays.front().identity == before->displays.front().identity);
    e.state.mark_topology(e.tick);
    CHECK(e.s()->monitor_freshness == Freshness::stale && !e.s()->windows.front().monitor);
    data.monitors.pop_back();
    e.apply(data);
    CHECK(e.s()->topology > before->topology);
    CHECK(e.s()->displays.front().identity == before->displays.back().identity);
    CHECK(!e.s()->windows.front().monitor);
}
}

int main(int argc, char** argv) {
    const std::map<std::string_view, void (*)()> cases{
        {"replay", replay}, {"identity", identity}, {"admission", admission}, {"overflow", overflow},
        {"correlation", correlation}, {"snapshot", snapshot}, {"providers", providers},
        {"authority", authority}, {"session", session}, {"topology", topology}, {"churn", churn}
    };
    try {
        if (argc != 2) return 2;
        cases.at(argv[1])();
        std::cout << argv[1] << " PASS\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << (argc > 1 ? argv[1] : "case") << ": " << e.what() << '\n';
        return 1;
    }
}
