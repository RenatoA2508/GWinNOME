#include "input.hpp"
#include <algorithm>
#include <cmath>

namespace input {
bool Gesture::begin(Generation g, unsigned contacts) {
    if (contacts != 3 || !g || !std::isfinite(threshold) || threshold <= 0 ||
        phase == Phase::Tracking || phase == Phase::Pending) {
        cancel();
        return false;
    }
    phase = Phase::Pending;
    generation = g;
    progress = 0;
    dominant = false;
    return true;
}

void Gesture::move(Generation g, float x, float y) {
    if (g != generation || (phase != Phase::Pending && phase != Phase::Tracking)) return;
    if (!std::isfinite(x) || !std::isfinite(y)) return cancel();
    if (phase == Phase::Pending) {
        if (std::max(std::abs(x), std::abs(y)) < threshold / 5) return;
        horizontal = std::abs(x) > std::abs(y);
        if (std::max(std::abs(x), std::abs(y)) < 1.5f * std::min(std::abs(x), std::abs(y))) return;
        phase = Phase::Tracking;
    }
    const float along = horizontal ? x : y;
    dominant = std::abs(along) >= 1.5f * std::abs(horizontal ? y : x);
    progress = std::clamp(along / threshold, -1.f, 1.f);
}

std::optional<Command> Gesture::finish(Generation g) {
    if (g != generation || phase == Phase::Completed || phase == Phase::Cancelled) return {};
    if (phase != Phase::Tracking || !dominant || std::abs(progress) < 1) {
        cancel();
        return {};
    }
    phase = Phase::Completed;
    if (horizontal) return progress < 0 ? Command::Left : Command::Right;
    return progress < 0 ? Command::Down : Command::Up; // Swipe up advances the list.
}
}
