#pragma once
#include "state.hpp"
#include "native.hpp"

namespace observation {
inline Key key(HWND w) noexcept { return reinterpret_cast<Key>(w); }
inline unsigned marker(HWND w) noexcept {
    const auto value = reinterpret_cast<Key>(GetPropW(w,lab::marker));
    return value <= 1000000 ? static_cast<unsigned>(value) : 0;
}
Snapshot inspectDesktop();
struct LocalReader {
    void dispatch() const noexcept {
        MSG message{};
        PeekMessageW(&message,nullptr,0,0,PM_NOREMOVE);
    }
    std::optional<Key> foreground() const;
    Snapshot read(const Selection&) const;
};
struct Audit {
    const Registry& registry;
    Id total{}, missing{}, different{}, unknown{}, synthetic{}, syntheticDiff{}, syntheticUnknown{};
    std::set<Key> visited;
    Id extra{}, duplicateKeys{}, duplicateTokens{}, duplicateTags{}, identityDiff{}, identityUnknown{};
    Id visibilityDiff{}, boundsDiff{}, cloakDiff{}, ownerDiff{}, showDiff{}, styleDiff{}, focusDiff{};
    bool complete{};
    Key probe{};
    DWORD expectedPid{};
    enum class Match { absent, unknown, equal, different } match{};
    explicit Audit(const Registry& r) : registry(r) {}
    void run();
};
}
