# ADR 0028 · Companion Top Bar and Dash

**Status** Proposed. Implementation and directed verification are authorized under [D245–D252](../experiments/PHASE_07_01_OWNER_MANDATE.md). Acceptance requires independent review and Renato’s express decision.

A non-reserving primary-monitor popup opens from the Session Inspector and hands explicit local navigation to the existing Activities controller. The existing session and observation channels retire the popup when its conditions cease to hold. The Activities entry host projects a page of favorites from the same ordered organization, catalog snapshot and icon cache as Application Grid. Navigation is bound to the current generation and exact identity. It takes the user to the Grid with the favorite selected. Launch and external activation keep their existing authority boundaries.

Alternatives considered were a topmost overlay, which could obstruct native controls, an AppBar reservation, which requires independently verified recovery, and a separate favorite provider or launcher, which would duplicate identity, persistence and lifecycle rules. The selected design trades guaranteed visibility for normal window stacking and uses the existing per-visit lifetime and event loop.

[Technical design](../experiments/PHASE_07_01_DESIGN.md) · [Directed window-lifetime correction](../experiments/PHASE_07_01_RESULTS.md#corrección-dirigida-de-ciclo-de-vida) · [AppBar and Native Tray proposal](../experiments/PHASE_07_02_APPBAR_TRAY_PROPOSAL.md).
