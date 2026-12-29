#pragma once
#include "state.hpp"

namespace gwin::interaction {

enum class Reason {
    ready, no_selection, unknown_identity, stale_identity, replaced, session, topology,
    inventory, power, minimized, restricted, protected_window, protection_unknown,
    modality, desktop_unknown, other_desktop, unavailable, context_changed, expired, consumed,
    pilot_disabled, pilot_scope, fixture_origin, foreground
};
enum class Power { unknown, on, blocked };
enum class Authority { blocked, simulation_only };
enum class Execution { none, simulated };

struct Stamp {
    Id epoch{}, identity{}, opening{}, topology{}, inventory{}, provider{}, workspace_request{};
    Provider workspace_provider{};
    Freshness workspace_freshness{};
    bool operator==(const Stamp&) const = default;
};
struct Context {
    Stamp stamp;
    Power power{};
    bool session_readable{};
};
struct Intent {
    Id serial{}, revocation{};
    Token target;
    Stamp stamp;
    Tick until{};
    bool operator==(const Intent&) const = default;
};
struct Evaluation {
    Reason candidate{Reason::no_selection};
    Reason validity{Reason::no_selection};
    Authority authority{Authority::blocked};
    Execution execution{Execution::none};
};

Context context(const Snapshot&, Id opening, Power, bool session_readable);
Reason surface_context(const Snapshot&, const Context&);
Reason desktop(const Snapshot&, std::optional<Token>);
Reason candidate(const Snapshot&, const Context&, std::optional<Token>, Reason native_observation);
Reason observed_candidate(const Snapshot&, const Context&, std::optional<Token>);
Reason fixture_desktop(const Snapshot&, std::optional<Token>);

inline constexpr auto activation_limit = std::chrono::milliseconds(250);

class Gate {
public:
    std::optional<Intent> record(const Snapshot&, const Context&, std::optional<Token>, Tick,
                                 Reason* admission = nullptr,
                                 std::chrono::milliseconds lifetime = std::chrono::seconds(60));
    Reason validity(const Intent&, const Snapshot&, const Context&, std::optional<Token>, Tick) const;
    bool consume(const Intent&, const Snapshot&, const Context&, std::optional<Token>, Tick);
    bool revoke();
    Id generation() const { return revocation_; }
    const std::optional<Intent>& pending() const { return pending_; }

private:
    Id next_{}, revocation_{1};
    std::optional<Intent> pending_;
};

constexpr Authority production_authority() {
    static_assert(authorize(gwin::Intent::activate_external) == Decision::safety_blocked);
    return Authority::blocked;
}

} // namespace gwin::interaction
