#pragma once
#include "observation.hpp"

namespace gwin::windows {

// Shared qualification of the owner-bound G16. The launch path has its own authority.
bool qualified_controlled_launch_environment();

// The launch instance, operational handle and short-lived intent stay behind
// this boundary. Overview receives dispositions and never receives a target HWND.
class FixtureActivation {
public:
    enum class Result { idle, omitted, denied, awaiting, confirmed, indeterminate, revoked };
    struct GestureContext {
        interaction::Context observation;
        std::optional<Token> selection;
        bool placeholders{};
    };
    using ReadContext = GestureContext (*)(void*, const Snapshot&);
    struct Sample {
        Result result{};
        interaction::Reason reason{interaction::Reason::ready};
        Id gestures{}, issued{}, consumed{}, requests{}, accepted{}, confirmed{}, revoked{};
        unsigned fixture{};
        long long revalidation_ns{}, issue_ns{}, consume_ns{}, request_ns{}, confirmation_ns{};
    };

    explicit FixtureActivation(bool enabled) : enabled_(enabled) {}
    void start();
    void stop();
    std::array<Token, 2> workspace_priority(const State&) const;
    void revoke(interaction::Reason);
    void request(const State&, HWND host, void*, ReadContext);
    void confirm(const State&, void*, ReadContext, std::optional<NativeKey> foreground_event = {});
    void admitted(const State&, NativeKey, Kind);
    bool pending_confirmation() const { return confirmation_.has_value(); }
    bool permit_pending() const { return gate_.pending().has_value(); }
    const Sample& sample() const { return sample_; }
    static int fixture_process(HINSTANCE);

#ifdef GWIN_ACTIVATION_TEST
    // Only the test executable can interpose, and it cannot invoke the real API.
    void (*after_issue)(void*){};
    std::optional<interaction::Reason> test_native_reason;
    bool test_accept{}, test_own_host{}, test_replay_rejected{};
    DWORD test_fixture_pid() const { return process_ ? GetProcessId(process_.get()) : 0; }
    static HWND test_window(const State& state, Token token) { return ActivationObservation::resolve(state, token); }
#endif
private:
    struct Target { HWND window{}; unsigned fixture{}; };
    struct Permit {
        Permit(interaction::Intent value, Target fixture) : intent(value), target(fixture) {}
        Permit(const Permit&) = delete;
        Permit& operator=(const Permit&) = delete;
        const interaction::Intent intent;
        const Target target;
    };
    struct Confirmation {
        Target target;
        Token token;
        interaction::Stamp stamp;
        Tick requested{}, until{};
    };
    Target provenance(HWND) const;
    interaction::Reason verify(const State&, const Snapshot&, const GestureContext&, HWND host, Target&) const;
    bool foreground_host(HWND) const;
    bool execute(const Permit&, const Snapshot&, const GestureContext&);
    void read_foreground(const State&, bool last);

    bool enabled_{}, running_{};
    Handle job_, process_, thread_;
    interaction::Gate gate_;
    std::optional<Confirmation> confirmation_;
    Sample sample_;
};

} // namespace gwin::windows
