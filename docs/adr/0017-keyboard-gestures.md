# ADR 0017 · Keyboard and gesture integration

**Status:** Proposed · owner authorization restricted to the 01C experiment, 2026-12-13.

## Context and decision

A Windows companion needs a recoverable entry point while the system retains its own shortcuts, focus and gesture arbitration. [D29–D38](../experiments/PHASE_01C_OWNER_APPROVAL.md) authorize an isolated interactive lab (D29), C++20 and the existing SDK toolchain (D30), remappable registered hotkeys without global interception (D31–32), optional direct touchpad input and a manual Windows shortcut trial (D33–34). D35–36 limit execution to one pumped writer, typed intents, standard user and independent recovery. D37 fixes the [tests and budgets](../experiments/PHASE_01C_TEST_PROTOCOL.md). D38 reserves final acceptance for the owner.

## Mechanism and alternatives

Use RegisterHotKey and WM_HOTKEY with fresh IDs, local dialog input and an opt-in STA controller for three-finger manipulations on the focused picker. Reject stale generations, cancel on focus and session barriers, preserve manual pause. A separate panel survives shortcut conflicts. [Contracts and alternatives](../experiments/PHASE_01C_KEYBOARD_GESTURES.md) explain why hooks, polling, synthetic input, global background gesture assumptions and service-based capture are excluded. Manual mapping remains Windows-owned.

## Consequences and adoption gate

Benefits include local operation with no SDK gesture projection, bounded state and OS-managed registration lifetime. Costs include contested chords, possible foreground denial, unavailable hardware or runtime, preliminary contracts and a user setting that may outlive the lab. A failed registration leaves local navigation available. Without a usable controller the direct path remains off. Explicit event tokens avoid the weak-reference failure observed in [C06](../experiments/PHASE_01C_RESULTS.md).

Review physical foreground and background delivery, native coexistence, session recovery, accessibility, performance and confirmed restoration. Any unresolved blocker prevents recommendation. If neither gesture route is demonstrated, obtain an explicit owner resolution. The production model, thresholds and later phases remain open.
