#pragma once
#include "core/interaction.hpp"
#include <windows.h>

namespace gwin::ui {

const wchar_t* interaction_reason(interaction::Reason, bool es);

struct InteractionDiagnostics {
    struct Sample {
        Id gate{}, epoch{}, identity{}, opening{}, topology{}, inventory{}, provider{};
        size_t pending{}, hosts{}, dwm_active{}, dwm_uncertain{};
    };
    struct Transition {
        UINT message{};
        WPARAM signal{};
        std::optional<DWORD> display;
        Tick received{};
        FILETIME utc{};
        Sample before, after;
        Id evaluations{}, revoked{}, simulated{};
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
    std::unique_ptr<Trace> trace;
    explicit InteractionDiagnostics(bool enabled) : trace(enabled ? std::make_unique<Trace>() : nullptr) {}
    size_t written{};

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
