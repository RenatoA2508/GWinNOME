#pragma once
#include "input.hpp"
#include <windows.h>

namespace input {
inline bool afterBarrier(DWORD messageTime, ULONGLONG barrier) {
    const auto current = GetTickCount64();
    const DWORD age = static_cast<DWORD>(current) - messageTime;
    return current - barrier > age;
}
class Hotkeys {
public:
    explicit Hotkeys(HWND window) : window_(window) {}
    ~Hotkeys() { clear(); }
    Hotkeys(const Hotkeys&) = delete;
    Hotkeys& operator=(const Hotkeys&) = delete;

    // A slot is changed independently. No destructive swap or rollback gap.
    DWORD change(size_t index, Chord chord);
    void clear();
    std::optional<Command> resolve(WPARAM id, LPARAM bits, DWORD time) const;
    unsigned active() const { return !!ids_[0] + !!ids_[1] + !!debt_; }
    int id(size_t index) const { return ids_[index]; }
    Chord binding(size_t index) const { return bindings_[index]; }
    DWORD error(size_t index) const { return errors_[index]; }
    DWORD cleanupError() const { return cleanup_; }
    void barrier() { barrier_ = GetTickCount64(); }

private:
    HWND window_;
    int next_{1}, debt_{};
    DWORD cleanup_{};
    ULONGLONG barrier_{};
    Bindings bindings_{defaults};
    std::array<int, 2> ids_{};
    std::array<DWORD, 2> errors_{};
};
}
