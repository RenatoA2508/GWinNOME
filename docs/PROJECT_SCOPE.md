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

Phase 01A is accepted with exceptions. 01B and 01C are closed with limitations. [D49–D58](experiments/PHASE_01D_OWNER_APPROVAL.md) authorize only experimental 01D. Historically Phase 00 delivered analysis, references and proposals only. No GUI, prototype, production source, dependency setup, registry modification, Explorer replacement or execution of external code was authorized in 00. Later phases require separate authorization. Secure desktop, protected content bypass, driver/kernel work, replacement of DWM and mandatory telemetry are outside the product boundary. Direct compatibility with GNOME Shell extensions is unnecessary.

Open decisions include language standard, UI framework, renderer, capture backend, workspace scope, thread/process topology, performance thresholds, dependency/packaging policy, extension model and publication license. See [decision status](adr/README.md) and [gates](ROADMAP.md).
