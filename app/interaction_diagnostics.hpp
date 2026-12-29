#pragma once
#include "core/interaction.hpp"
#include <windows.h>

namespace gwin::ui {

const wchar_t* interaction_reason(interaction::Reason, bool es);

struct InteractionDiagnostics {
    enum class Origin { evaluation, replacement, selection, surface_close, native_event, native_readback,
                        snapshot, expiry_timer, early_timer, timer_setup, session_barrier, power_barrier,
                        power_resume, topology, safe_mode, shutdown };
    enum class Action { created, rejected, revoked, invalidated, evaluated };
    struct Sample {
        Id gate{}, epoch{}, identity{}, opening{}, topology{}, inventory{}, provider{};
        size_t pending{}, hosts{}, dwm_active{}, dwm_uncertain{};
        Id intent{}, workspace_request{};
    };
    struct CausalEvent {
        Origin origin{};
        Action action{};
        interaction::Reason reason{};
        Tick time{};
        Sample before, after;
        // Native Kind ordinal or WTS/PBT subtype, according to origin.
        unsigned detail{};
        FILETIME utc{};
        Id evaluations{};
    };
    struct Transition {
        UINT message{};
        WPARAM signal{};
        std::optional<DWORD> display;
        Tick received{};
        FILETIME utc{};
        Sample before, after;
        Id evaluations{}, revoked{}, simulated{};
        size_t causal_first{}, causal_last{};
        long long logical_ns{}, receipt_to_revoke_ns{}, transition_ns{}, trace_ns{};
        interaction::Power power{};
    };

    interaction::Gate gate;
    interaction::Power power{};
    std::optional<interaction::Evaluation> last;
    Id evaluated_opening{};
    Tick revoked_at{};
    interaction::Reason desktop{interaction::Reason::no_selection};
    Id evaluations{}, revoked{};
    long long build_ns{}, eval_ns{}, native_ns{}, logical_ns{};
    using Trace = std::array<Transition, 32>;
    using History = std::array<CausalEvent, 64>;
    std::unique_ptr<Trace> trace;
    std::unique_ptr<History> history;
    explicit InteractionDiagnostics(bool enabled) : trace(enabled ? std::make_unique<Trace>() : nullptr),
        history(enabled ? std::make_unique<History>() : nullptr) {}
    size_t written{}, causal_written{};

    void record(CausalEvent event);

    void revoke(interaction::Reason why) {
        if (gate.revoke()) {
            ++revoked;
            if (last) last->validity = why;
        }
    }
    std::wstring assessment(bool es) const;
    std::wstring report(bool es) const;
};

} // namespace gwin::ui
