# Project scope

GWinNOME aims to make real Windows 11 applications usable through the visual language, navigation and workspace interactions of Fedora 44 GNOME Shell. Success requires real window discovery, activation, launch and workspace-aware navigation. A UI-only simulation would fail the product objective.

| Boundary | Owner decision |
|---|---|
| Platform | Windows 11 x86-64, C++ primary, logical modules and event-driven integration. |
| Experience | Fedora 44 GNOME Shell and Mutter reference, highest technically feasible visual and behavioral fidelity. English and Spanish, accessibility and multi-monitor operation. |
| Integration | Start alongside Explorer and DWM, reversible per-user operation. Evaluate alternative shell only after demonstrated stability and independent restoration. |
| Engineering | Native efficiency and low idle burden, optional extensions designed in, no third-party code copied from reference projects. Private APIs require justification, isolation, disablement and recovery. |
| Distribution | Public development under [D12](experiments/PHASE_01B_OWNER_APPROVAL.md), replacing the original private plan. Releases require rights and brand review. Existing MIT file is recorded; publication choice belongs to owner. |

The complete scope covers top bar, Dash, wallpaper/themes, Activities, real previews, application grid/search, grouped window management, dynamic workspaces, gestures/keyboard, system status/control, preferences, extensions, benchmarking and recovery. Feature-level coverage, Windows restrictions and first validation phase are in the [requirements register](FEASIBILITY.md).

Phase 00 delivered analysis, references and proposals. Experimental and integrated deliveries through Phase 07 have their own mandates and closure records in the [agent handoff](AGENT_HANDOFF.md). Every later phase requires separate authorization. Secure desktop, protected content bypass, driver/kernel work, replacement of DWM and mandatory telemetry are outside the product boundary. Direct compatibility with GNOME Shell extensions is unnecessary.

C++20, the build tooling and the dependency policy are accepted for the scopes recorded in ADR 0002, 0011 and 0012 and D109/D144. Product-wide choices for a renderer, workspace backend, extension model, packaging and publication remain subject to their own decisions. [Owner decisions](DECISIONS.md) · [ADR status](adr/README.md) · [Gates](ROADMAP.md).
