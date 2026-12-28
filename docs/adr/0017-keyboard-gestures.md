# ADR 0017 · Keyboard and gesture integration

**Status:** Accepted · validated 01C experimental architecture only, 2026-12-17, under [D47](../experiments/PHASE_01C_OWNER_APPROVAL.md).

## Context and decision

A Windows companion needs a recoverable entry point while the system retains its own shortcuts, focus and gesture arbitration. [D29–D38](../experiments/PHASE_01C_OWNER_APPROVAL.md) authorize an isolated interactive lab (D29), C++20 and the existing SDK toolchain (D30), remappable registered hotkeys without global interception (D31–32), optional direct touchpad input and a manual Windows shortcut trial (D33–34). D35–36 limit execution to one pumped writer, typed intents, standard user and independent recovery. D37 fixes the [tests and budgets](../experiments/PHASE_01C_TEST_PROTOCOL.md). D38 reserves final acceptance for the owner.

## Mechanism and alternatives

Use RegisterHotKey and WM_HOTKEY with fresh IDs, local dialog input and an opt-in STA controller for three-finger manipulations on the focused picker. Reject stale generations, cancel on focus and session barriers, preserve manual pause. A separate panel survives shortcut conflicts. [Contracts and alternatives](../experiments/PHASE_01C_KEYBOARD_GESTURES.md) explain why hooks, polling, synthetic input, global background gesture assumptions and service-based capture are excluded. Manual mapping remains Windows-owned.

## Consequences and adoption gate

Benefits include local operation with no SDK gesture projection, bounded state and OS-managed registration lifetime. Costs include contested chords, possible foreground denial, unavailable hardware or runtime, preliminary contracts and a user setting that may outlive the lab. A failed registration leaves local navigation available. Without a usable controller the direct path remains off. Explicit event tokens avoid the weak-reference failure observed in [C06](../experiments/PHASE_01C_RESULTS.md).

After the [C09 incident](../experiments/PHASE_01C_C09_INCIDENT.md), the experiment keeps one disabled controller between focus intervals instead of releasing it during deactivation. Each interval owns a fresh recognizer and explicit event tokens. This bounds controller lifetime to the message loop and keeps in-flight delegates alive through retirement. The disabled reconnection test passed. The corrected process survived three physical focus-loss trials and exited normally. The original crash and uncertain mechanism remain documented.

The owner accepted the experimental limits on gesture attribution and UIA coverage. D44 requires validation of the internal Modern Standby barrier before these mechanisms perform operations on real windows. The [Fedora 44 native supplement](../experiments/PHASE_01C_RESULTS.md#validación-portable-en-fedora-44-nativo) completed D46 with five passing portable tests. Production adoption and broader compatibility require separate decisions. [Formal closure](../experiments/PHASE_01C_CLOSURE.md).

[Phase 02 closure](../experiments/PHASE_02_CLOSURE.md#orientaciones-experimentales-y-estado-de-adr) records the experimental findings and confirms the status and scope of this ADR.
