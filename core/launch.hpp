#pragma once

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <optional>

namespace gwin::launch {

using Clock = std::chrono::steady_clock;
enum class Target { none, fixture, edge, code, notepad, calculator, paint, count };
enum class Backend { none, fixture, win32, packaged };
constexpr Backend backend_for(Target target) {
    switch (target) {
    case Target::fixture: return Backend::fixture;
    case Target::edge: case Target::code: return Backend::win32;
    case Target::notepad: case Target::calculator: case Target::paint: return Backend::packaged;
    default: return Backend::none;
    }
}
constexpr std::size_t target_slots = static_cast<std::size_t>(Target::count);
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
               backend != Backend::none && backend == backend_for(selected) &&
               selected == visible && (backend == Backend::fixture || descriptor);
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
