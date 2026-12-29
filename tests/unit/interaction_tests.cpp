#include "core/interaction.hpp"

#include <iostream>
#include <stdexcept>
#include <string_view>

namespace {
using namespace gwin;
using namespace gwin::interaction;
using namespace std::chrono_literals;
using ActivationIntent = interaction::Intent;

#define CHECK(condition) do { if (!(condition)) throw std::runtime_error(#condition); } while (false)

struct Fixture {
    Snapshot observed;
    Token selected{1, 2, 3};
    Id opening{5};
    Power power{Power::on};
    bool readable{true};
    bool host_foreground{true};
    Tick tick{1s};

    Fixture() {
        observed.identity_generation = 2;
        observed.inventory = 1;
        observed.session = Session::active;
        observed.freshness = observed.monitor_freshness = observed.workspace_freshness = Freshness::current;
        observed.events = observed.session_watch = Capability::available;
        observed.provider = Provider::ready;
        observed.displays.push_back({1, {0, 0, 800, 600}, {0, 0, 800, 560}, 96, true});
        WindowView row;
        row.token = selected;
        row.freshness = Freshness::current;
        row.access = Access::known;
        row.eligibility = Eligibility::candidate;
        row.show = Show::normal;
        row.visible = row.enabled = true;
        row.cloaked = row.dialog_role = false;
        row.owner_known = row.guid_observed = true;
        row.monitor = row.workspace = 1;
        row.membership = workspace::Membership::current;
        observed.windows.push_back(row);
    }

    Context ctx() const { return context(observed, opening, power, readable); }
    Reason candidate(Reason native = Reason::ready) const {
        return interaction::candidate(observed, ctx(), selected, native);
    }
    auto record(Gate& gate) const { return gate.record(observed, ctx(), selected, tick); }
    Reason validity(const Gate& gate, const ActivationIntent& intent) const {
        return gate.validity(intent, observed, ctx(), selected, tick);
    }
};

// Compiled into the portable test target only. Grants are confined to one
// activation intent, a shorter interval, and a separately revocable generation.
enum class SimulatedOutcome { not_requested, denied, confirmed, indeterminate };

class Simulation {
public:
    void grant(ActivationIntent intent, Tick until) { permit_ = {intent, until, generation_}; }
    void revoke() { ++generation_; permit_.reset(); }

    Evaluation submit(Gate& gate, const ActivationIntent& intent, const Fixture& fixture,
                      SimulatedOutcome response = SimulatedOutcome::confirmed) {
        Evaluation result{fixture.candidate(), fixture.validity(gate, intent)};
        outcome = SimulatedOutcome::not_requested;
        ++attempts;
        if (result.candidate == Reason::ready && result.validity == Reason::ready &&
            fixture.host_foreground && !fixture.observed.safe &&
            permit_ && permit_->intent == intent && permit_->generation == generation_ &&
            fixture.tick < permit_->until &&
            gate.consume(intent, fixture.observed, fixture.ctx(), fixture.selected, fixture.tick)) {
            result.authority = Authority::simulation_only;
            result.execution = Execution::simulated;
            submitted = intent;
            outcome = response;
            ++simulated;
            permit_.reset();
        }
        return result;
    }

    Id attempts{}, simulated{};
    std::optional<ActivationIntent> submitted;
    SimulatedOutcome outcome{SimulatedOutcome::not_requested};
private:
    struct Permit { ActivationIntent intent; Tick until; Id generation; };
    Id generation_{};
    std::optional<Permit> permit_;
};

void eligibility() {
    Fixture f;
    CHECK(f.candidate() == Reason::ready);
    CHECK(production_authority() == Authority::blocked);
    CHECK(candidate(f.observed, f.ctx(), {}, Reason::ready) == Reason::no_selection);
    CHECK(candidate(f.observed, f.ctx(), Token{}, Reason::ready) == Reason::unknown_identity);
    CHECK(f.candidate(Reason::replaced) == Reason::replaced);
    CHECK(f.candidate(Reason::protection_unknown) == Reason::protection_unknown);
    auto& row = f.observed.windows.front();
    row.protected_preview = true;
    CHECK(f.candidate() == Reason::protected_window);
    row.protected_preview = false;
    row.access = Access::restricted;
    CHECK(f.candidate() == Reason::restricted);
    row.access = Access::known;
    row.show = Show::minimized;
    CHECK(f.candidate() == Reason::minimized);
    row.show = Show::normal;
    row.enabled = false;
    CHECK(f.candidate() == Reason::modality);
    row.enabled = true;
    row.monitor.reset();
    CHECK(f.candidate() == Reason::topology);
    row.monitor = 1;
    f.observed.workspace_freshness = Freshness::stale;
    CHECK(f.candidate() == Reason::desktop_unknown);
    f.observed.workspace_freshness = Freshness::current;
    row.guid_observed = false;
    CHECK(f.candidate() == Reason::desktop_unknown);
    row.guid_observed = true;
    row.membership = workspace::Membership::inconsistent;
    CHECK(f.candidate() == Reason::desktop_unknown);
    row.membership = workspace::Membership::other;
    CHECK(f.candidate() == Reason::other_desktop);
    row.membership = workspace::Membership::current;
    f.observed.provider = Provider::quarantined;
    CHECK(f.candidate() == Reason::desktop_unknown);
    f.observed.freshness = Freshness::degraded;
    CHECK(f.candidate() == Reason::inventory);
}

void lifetime() {
    Fixture f;
    Gate gate;
    Reason admission{};
    CHECK(!gate.record(f.observed, f.ctx(), {}, f.tick, &admission));
    CHECK(admission == Reason::no_selection);
    CHECK(!gate.record(f.observed, f.ctx(), Token{1, 2, 4}, f.tick));
    const auto initial = f.record(gate).value();
    const auto first = gate.record(f.observed, f.ctx(), f.selected, f.tick, &admission).value();
    CHECK(admission == Reason::ready && first.serial == initial.serial + 1 && first.revocation == initial.revocation + 1);
    CHECK(f.validity(gate, initial) == Reason::context_changed);
    CHECK(f.validity(gate, first) == Reason::ready);
    auto tampered = first;
    tampered.until += 1s;
    CHECK(f.validity(gate, tampered) == Reason::consumed);
    ++f.observed.inventory;
    CHECK(f.validity(gate, first) == Reason::ready);
    ++f.opening;
    CHECK(f.validity(gate, first) == Reason::context_changed);
    --f.opening;
    ++f.observed.topology;
    CHECK(f.validity(gate, first) == Reason::context_changed);
    --f.observed.topology;
    ++f.observed.epoch;
    CHECK(f.validity(gate, first) == Reason::context_changed);
    CHECK(f.candidate() == Reason::stale_identity);
    --f.observed.epoch;
    ++f.observed.identity_generation;
    CHECK(f.validity(gate, first) == Reason::context_changed);
    --f.observed.identity_generation;
    ++f.observed.provider_generation;
    CHECK(f.validity(gate, first) == Reason::context_changed);
    --f.observed.provider_generation;
    auto other_window = f.observed.windows.front();
    other_window.token.instance++;
    f.observed.windows.push_back(other_window);
    const auto original_selection = f.selected;
    f.selected = other_window.token;
    CHECK(f.candidate() == Reason::ready);
    CHECK(f.validity(gate, first) == Reason::context_changed);
    f.selected = original_selection;
    f.observed.windows.front().token.generation++; // Same displayed instance, different identity.
    CHECK(f.validity(gate, first) == Reason::stale_identity);
    CHECK(!f.record(gate));
    f.selected = f.observed.windows.front().token;
    const auto second = f.record(gate).value();
    CHECK(f.validity(gate, first) == Reason::context_changed);
    f.tick += 60s - 1ms;
    CHECK(f.validity(gate, second) == Reason::ready);
    f.tick += 1ms;
    CHECK(f.validity(gate, second) == Reason::expired);
}

void barriers() {
    Fixture f;
    Gate gate;
    const auto old = f.record(gate).value();
    f.power = Power::unknown;
    CHECK(f.validity(gate, old) == Reason::power);
    CHECK(f.candidate() == Reason::power);
    CHECK(gate.revoke());
    CHECK(!f.record(gate));
    f.power = Power::on;
    CHECK(f.candidate() == Reason::ready);
    CHECK(!gate.pending() && f.validity(gate, old) == Reason::context_changed);
    const auto next = f.record(gate).value();
    f.observed.session = Session::blocked;
    CHECK(f.validity(gate, next) == Reason::session);
    CHECK(gate.revoke());
    f.observed.session = Session::revalidating;
    CHECK(!f.record(gate));
    f.observed.session = Session::active;
    CHECK(!gate.pending());
    const auto active = f.record(gate).value();
    f.observed.monitor_freshness = Freshness::stale;
    CHECK(f.validity(gate, active) == Reason::topology);
    CHECK(gate.revoke());
    CHECK(!gate.pending());
}

void pilot_lifetime() {
    Fixture f;
    Gate gate;
    const auto make = [&] {
        return gate.record(f.observed, f.ctx(), f.selected, f.tick, nullptr, activation_limit).value();
    };
    const auto first = make();
    CHECK(first.until == f.tick + 250ms);
    CHECK(gate.consume(first, f.observed, f.ctx(), f.selected, f.tick + 249ms));
    CHECK(!gate.consume(first, f.observed, f.ctx(), f.selected, f.tick + 249ms));
    const auto expired = make();
    CHECK(!gate.consume(expired, f.observed, f.ctx(), f.selected, f.tick + 250ms));
    const auto revoked = make();
    CHECK(gate.revoke() && !gate.consume(revoked, f.observed, f.ctx(), f.selected, f.tick));
    f.observed.provider = Provider::partial;
    f.observed.workspace_freshness = Freshness::degraded;
    CHECK(fixture_desktop(f.observed, f.selected) == Reason::ready);
    CHECK(desktop(f.observed, f.selected) == Reason::desktop_unknown);
    f.observed.request = 7;
    CHECK(fixture_desktop(f.observed, f.selected) == Reason::desktop_unknown);
    f.observed.request = 0;
    f.observed.windows.front().membership = workspace::Membership::inconsistent;
    CHECK(fixture_desktop(f.observed, f.selected) == Reason::desktop_unknown);
    f.observed.windows.front().membership = workspace::Membership::other;
    CHECK(fixture_desktop(f.observed, f.selected) == Reason::other_desktop);
}

void simulation() {
    Fixture f;
    Gate gate;
    Simulation simulator;
    const auto old = f.record(gate).value();
    CHECK(simulator.submit(gate, old, f).authority == Authority::blocked);
    simulator.grant(old, f.tick + 5s);
    simulator.revoke();
    CHECK(simulator.submit(gate, old, f).execution == Execution::none);
    simulator.grant(old, f.tick);
    CHECK(simulator.submit(gate, old, f).execution == Execution::none);
    simulator.grant(old, f.tick + 5s);
    const auto revision = f.observed.revision;
    const auto result = simulator.submit(gate, old, f);
    CHECK(result.authority == Authority::simulation_only && result.execution == Execution::simulated);
    CHECK(simulator.submitted == old && simulator.outcome == SimulatedOutcome::confirmed);
    CHECK(f.observed.revision == revision && f.candidate() == Reason::ready);
    CHECK(!gate.pending() && simulator.submit(gate, old, f).validity == Reason::consumed);
    const auto after = f.record(gate).value();
    simulator.grant(after, f.tick + 5s);
    f.observed.windows.front().enabled = false;
    CHECK(simulator.submit(gate, after, f).candidate == Reason::modality);
    f.power = Power::blocked;
    CHECK(gate.revoke());
    f.power = Power::on;
    CHECK(simulator.submit(gate, after, f).execution == Execution::none);
    CHECK(simulator.attempts == 7 && simulator.simulated == 1);
}

void simulated_results() {
    Fixture f;
    Gate gate;
    Simulation simulator;
    const auto foreground_intent = f.record(gate).value();
    simulator.grant(foreground_intent, f.tick + 5s);
    f.host_foreground = false;
    CHECK(simulator.submit(gate, foreground_intent, f).execution == Execution::none);
    CHECK(simulator.outcome == SimulatedOutcome::not_requested && !simulator.submitted);
    simulator.revoke();
    CHECK(gate.revoke());
    f.host_foreground = true;
    CHECK(!gate.pending());
    CHECK(simulator.submit(gate, foreground_intent, f).execution == Execution::none);
    CHECK(simulator.simulated == 0);

    for (const auto response : {SimulatedOutcome::denied, SimulatedOutcome::indeterminate}) {
        const auto intent = f.record(gate).value();
        simulator.grant(intent, f.tick + 5s);
        const auto before = simulator.simulated;
        CHECK(simulator.submit(gate, intent, f, response).execution == Execution::simulated);
        CHECK(simulator.outcome == response && simulator.submitted == intent);
        CHECK(!gate.pending() && simulator.simulated == before + 1);
        CHECK(simulator.submit(gate, intent, f).validity == Reason::consumed);
        CHECK(simulator.outcome == SimulatedOutcome::not_requested && simulator.simulated == before + 1);
    }
}

void measure() {
    Fixture f;
    Gate gate;
    long long build{}, evaluate{}, revoke{};
    constexpr auto copies = 10000;
    using Clock = std::chrono::steady_clock;
    auto elapsed = [](Tick start) { return std::chrono::duration_cast<std::chrono::nanoseconds>(
        Clock::now() - start).count(); };
    for (int i = 0; i < copies; ++i) {
        auto start = Clock::now();
        CHECK(f.record(gate));
        build += elapsed(start);
        start = Clock::now();
        CHECK(f.candidate() == Reason::ready);
        evaluate += elapsed(start);
        start = Clock::now();
        CHECK(gate.revoke());
        revoke += elapsed(start);
    }
    std::cout << "iterations=" << copies << " mean_build_ns=" << build / copies
              << " mean_evaluate_ns=" << evaluate / copies << " mean_revoke_ns=" << revoke / copies << '\n';
}
}

int main(int argc, char** argv) {
    if (argc != 2) return 2;
    try {
        const std::string_view test = argv[1];
        if (test == "eligibility") { eligibility(); measure(); }
        else if (test == "lifetime") lifetime();
        else if (test == "barriers") barriers();
        else if (test == "pilot-lifetime") pilot_lifetime();
        else if (test == "simulation") { simulation(); simulated_results(); }
        else return 2;
        std::cout << "PASS\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
