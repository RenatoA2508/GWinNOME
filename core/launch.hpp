#pragma once

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <optional>

namespace gwin::launch {

using Clock = std::chrono::steady_clock;
enum class Backend { none, fixture, win32, packaged };
struct Target {
    std::uint32_t slot{};
    Backend backend{};
    bool operator==(const Target&) const = default;
};
inline constexpr Target fixture_target{1, Backend::fixture};
enum class Stage { idle, pending, denied, revoked, dispatched, returned, error, unknown, observed };

// The UI projects the selected identity and the actual visible row independently.
// Surface and selection are locally minted epochs, never native handles or row offsets.
struct Context {
    std::uint64_t generation{}, surface{}, selection{};
    std::uint32_t session{};
    Target selected{}, visible{};
    bool query_pending{}, catalog_pending{}, locked{}, safe{}, qualified{};
    std::uint64_t descriptor{};
    Backend backend{};
    bool operator==(const Context&) const = default;

    bool eligible() const {
        return qualified && !locked && !safe && !query_pending && !catalog_pending &&
               generation && surface && selection && session &&
               selected.slot && backend != Backend::none && backend == selected.backend &&
               selected == visible && (backend == Backend::fixture ? selected == fixture_target : descriptor != 0);
    }
};

class Gate {
public:
    bool issue(std::uint64_t gesture, const Context& context, Clock::time_point until, Clock::time_point now) {
        if (permit_) {
            if (gesture > last_) last_ = gesture;
            revoke();
            return false;
        }
        if (!gesture || gesture <= last_) return false;
        last_ = gesture;
        if (!context.eligible() || now >= until) return false;
        permit_ = Permit{context, until};
        return true;
    }

    bool consume(std::uint64_t gesture, const Context& context, Clock::time_point now) {
        if (!permit_ || gesture != last_) return false;
        const auto permit = *permit_;
        revoke();
        return context.eligible() && context == permit.context && now < permit.until;
    }

    void revoke() { permit_.reset(); }

private:
    struct Permit { Context context; Clock::time_point until; };
    std::optional<Permit> permit_;
    std::uint64_t last_{};
};

struct Outcome {
    std::uint64_t request{};
    Stage stage{};

    bool admit(std::uint64_t id, Stage next) {
        if (!request || id != request) return false;
        const bool valid =
            (stage == Stage::pending && (next == Stage::dispatched || next == Stage::revoked || next == Stage::denied || next == Stage::error)) ||
            (stage == Stage::dispatched && (next == Stage::returned || next == Stage::error || next == Stage::unknown)) ||
            (stage == Stage::returned && (next == Stage::observed || next == Stage::unknown));
        if (valid) stage = next;
        return valid;
    }
};
}
