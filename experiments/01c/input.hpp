#pragma once

#include <array>
#include <cstdint>
#include <optional>

namespace input {
using Generation = std::uint64_t;
enum class Command {
    Toggle, Show, Dismiss, Up, Down, Left, Right, Confirm, Cancel, Suspend
};
enum class Source { Panel, Hotkey, Keyboard, Gesture };

struct Intent {
    Command command;
    Source source;
    Generation generation;
};

struct Session {
    bool locked{}, disconnected{}, sleeping{}, uncertain{}, manual{}, safe{}, observed{};
    bool interactive() const { return !locked && !disconnected && !sleeping; }
    bool global() const { return interactive() && observed && !uncertain && !manual && !safe; }
};

struct Model {
    Session session;
    Generation generation{1};
    bool visible{}, focused{};
    int selected{}, confirmed{-1};
    static constexpr int count = 5;

    void invalidate() {
        ++generation;
        visible = focused = false;
    }
    bool accepts(Intent i) const {
        if (i.generation != generation || !session.interactive()) return false;
        switch (i.source) {
        case Source::Hotkey:
            return session.global() && (i.command == Command::Toggle || i.command == Command::Suspend);
        case Source::Panel:
            return i.command == Command::Show || i.command == Command::Dismiss ||
                   i.command == Command::Suspend;
        case Source::Keyboard:
        case Source::Gesture:
            if (!visible || !focused) return false;
            if (i.source == Source::Gesture && !session.global()) return false;
            return (i.command >= Command::Up && i.command <= Command::Right) ||
                   (i.source == Source::Keyboard && (i.command == Command::Confirm || i.command == Command::Cancel));
        default: return false;
        }
    }
    // Called only after accepts(), without yielding the writer.
    void apply(Command c) {
        switch (c) {
        case Command::Toggle: visible = !visible; break;
        case Command::Show: visible = true; break;
        case Command::Cancel:
        case Command::Dismiss: visible = false; break;
        case Command::Up:
        case Command::Left: selected = (selected + count - 1) % count; break;
        case Command::Down:
        case Command::Right: selected = (selected + 1) % count; break;
        case Command::Confirm: confirmed = selected; break;
        case Command::Suspend: session.manual = true; invalidate(); break;
        }
        if (!visible) focused = false;
    }
};

constexpr unsigned modifiers = 0x0006; // MOD_CONTROL | MOD_SHIFT
constexpr unsigned firstKey = 0x74, lastKey = 0x7a; // F5..F11
struct Chord {
    unsigned mods{}, key{};
    bool operator==(const Chord&) const = default;
    bool valid() const {
        return (!key && !mods) || (mods == modifiers && key >= firstKey && key <= lastKey);
    }
};
using Bindings = std::array<Chord, 2>;
constexpr Bindings defaults{{{modifiers, 0x78}, {modifiers, 0x79}}};
inline bool valid(const Bindings& b) {
    return b[0].valid() && b[1].valid() && (!b[0].key || b[0] != b[1]);
}
constexpr bool repeated(std::intptr_t bits) { return (bits & (1L << 30)) != 0; }

struct Gesture {
    enum class Phase { Idle, Pending, Tracking, Completed, Cancelled };
    Phase phase{};
    Generation generation{};
    float threshold{12}, progress{};
    bool horizontal{}, dominant{};

    bool begin(Generation g, unsigned contacts);
    void move(Generation g, float x, float y);
    std::optional<Command> finish(Generation g);
    void cancel() { phase = Phase::Cancelled; progress = 0; }
};
}
