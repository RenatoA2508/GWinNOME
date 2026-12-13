#include "hotkeys.hpp"

namespace input {
DWORD Hotkeys::change(size_t index, Chord chord) {
    if (index >= ids_.size()) return ERROR_INVALID_PARAMETER;
    auto proposed = bindings_;
    proposed[index] = chord;
    if (!valid(proposed)) return errors_[index] = ERROR_INVALID_PARAMETER;
    if (cleanup_) return cleanup_;
    auto& current = ids_[index];
    if (current && bindings_[index] == chord) return errors_[index] = 0;
    int candidate{};
    if (chord.key) {
        if (next_ > 0xbfff) return errors_[index] = ERROR_NO_MORE_ITEMS;
        candidate = next_++;
        if (!RegisterHotKey(window_, candidate, chord.mods | MOD_NOREPEAT, chord.key))
            return errors_[index] = GetLastError();
    }
    const int retired = current;
    current = candidate;
    bindings_ = proposed;
    errors_[index] = 0;
    barrier();
    if (retired && !UnregisterHotKey(window_, retired)) {
        debt_ = retired;
        return cleanup_ = GetLastError();
    }
    return 0;
}

void Hotkeys::clear() {
    cleanup_ = 0;
    for (auto* id : {&ids_[0], &ids_[1], &debt_}) {
        if (!*id) continue;
        if (UnregisterHotKey(window_, *id)) *id = 0;
        else cleanup_ = GetLastError();
    }
    barrier();
}

std::optional<Command> Hotkeys::resolve(WPARAM id, LPARAM bits, DWORD time) const {
    // Same-tick input at a configuration barrier is deliberately discarded.
    if (!id || cleanup_ || static_cast<LONG>(time - barrier_) <= 0) return {};
    for (size_t i = 0; i < ids_.size(); ++i) {
        if (id == static_cast<WPARAM>(ids_[i]) && HIWORD(bits) == bindings_[i].key &&
            (LOWORD(bits) & ~static_cast<unsigned>(MOD_NOREPEAT)) == bindings_[i].mods)
            return i ? Command::Suspend : Command::Toggle;
    }
    return {};
}
}
