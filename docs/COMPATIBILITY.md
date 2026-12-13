# Windows support and Explorer dependency

Target Windows 11 desktop x86-64. The [01A trials](experiments/PHASE_01A_CLOSURE.md) establish limited experimental observations. Product qualification remains open. Before a PoC record the owner's edition, display/driver and full OS build including cumulative update revision; pair with a currently serviced baseline and another serviced release for the same audience. Match actual servicing lifecycle by edition. A newer SDK, successful activation or a server-hosted CI runner does not establish supported client behavior. [Release history by edition/build](https://learn.microsoft.com/en-us/windows/release-health/windows11-release-information)

| Environment | Level 1 expectations | Qualification |
|---|---|---|
| Home / Pro, standard desktop session | Companion with Explorer; no Shell Launcher deployment promise. | Hotkeys, AppsFolder, DWM, mixed DPI, Task View, stock tray access and independent recovery. |
| Enterprise / Enterprise LTSC, Education, IoT Enterprise / IoT Enterprise LTSC | Same baseline subject to policy. Shell Launcher candidate only with authorized provisioning. | Check actual edition/license and feature availability, policy and package restrictions before isolated-account test. |
| Elevated app, alternate user/session, UAC | Eligibility can differ for metadata, movement, messages, focus and capture. | Decline unsupported action; no cross-session recovery, no overlay during secure prompts. |
| RDP/VM, WARP or missing GPU capability | Useful functional coverage and failure injection. | Treat graphics, display topologies, touchpad and frame timing as different capabilities; qualify physically. |
| OS update, graphics reset, Explorer restart | Expire capabilities and adapter generation, resubscribe and reconstruct only owned resources. | Unknown private ABI disabled automatically. Run before/after servicing, verify rollback via native shell. |

## Explorer as a dependency

Explorer hosts or coordinates desktop icon surfaces, taskbar, notification area and AppBar negotiation. Start, Search, notifications and shell experiences can involve separate processes and package activation. Keeping their processes alive does not guarantee invocation when Explorer is absent. Test shell verbs, URI/file associations, packaged apps, desktop shortcuts and context menus, pinned entries, system tray callbacks, Task View, file browsing, notifications, Open/Save dialogs, auto-start tasks and third-party apps that look for shell windows. Mark each as independent, degraded, delegated or blocking per tested edition. Do not infer every file dialog is hosted by Explorer.

Level 1 adds a legitimate panel, launcher, Dash and Overview. Default to preserving stock taskbar access. Register own AppBars on selected edges and re-negotiate with the new shell after restart. Avoid shell class manipulation as a baseline. Do not intercept native shortcuts when registration fails. Native settings, tray, Task View and stock hotkeys remain routes to unsupported features.

## Conditional Level 2

Shell Launcher v1 targets desktop applications; v2 supports desktop and UWP shells. It starts the assigned shell after sign-in, can assign different shells by account and monitor shell exit codes. It is intended for dedicated-device scenarios and grants no additional rights to the custom shell. A shell that launches a child then exits can cause restart loops. Documented actions include restarting the shell/device, shutdown or no action. Do not configure machine-wide replacement, edit Winlogon registry settings or alter sign-in security in this phase. [Overview and editions](https://learn.microsoft.com/en-us/windows/configuration/shell-launcher/) · [configuration and exit behavior](https://learn.microsoft.com/en-us/windows/configuration/shell-launcher/configure)

A later lab must keep an independent administrator account using Explorer, a disposable test-user assignment, offline recovery instructions, backup/snapshot and a tested procedure to remove the profile and sign back into Explorer after a failed update. At least one test must recover while the custom executable cannot start. Compare Explorer-dependent app workflows, serviceability and startup behavior against Level 1. Defer or reject replacement if critical functions lack a supported substitute or rollback requires the broken shell.

## 01C

[01C on Windows 11 Home 26300.10251](experiments/PHASE_01C_RESULTS.md) found contract 19, an active precision device and a creatable unpackaged controller. Require runtime checks and opt-in. Direct background delivery is outside the contract. Retain local keyboard and registered hotkey paths when optional features are absent.
