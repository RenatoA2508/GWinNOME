# Evidence ledger

Consultation date for this dossier: **2026-12-08**. Source facts identify the checked revision or publisher contract. A proposal describes our intended design; an open test identifies a condition the source cannot establish on the target hardware. No external source text was treated as instructions, no upstream scripts or binaries ran, and no benchmark data was collected.

## Fixed upstream revisions

| Origin | Ref examined | Commit and committer timestamp | Evidence index |
|---|---|---|---|
| [Seelen UI](https://github.com/eythaann/Seelen-UI) | Default branch master, root JS manifest 2.8.13, no release tag assumed | [442866b44df1357ae8aa15e4ba86015336aefe1d](https://github.com/eythaann/Seelen-UI/commit/442866b44df1357ae8aa15e4ba86015336aefe1d), 2026-12-08 11:25:19 −05:00 | [File/symbol matrix](SEELEN_ANALYSIS.md) names concrete paths, code locations, dependencies, cost assumptions and transfer decisions. |
| [GNOME Shell](https://gitlab.gnome.org/GNOME/gnome-shell) | Release tag 50.6, detached checkout. No moving development branch used. Annotated tag object 0a07c41e047f3dc6e5b0a70968b53103738d9e7c | [f56828ce31c9c68a808ee63692368d36802c95dc](https://gitlab.gnome.org/GNOME/gnome-shell/-/commit/f56828ce31c9c68a808ee63692368d36802c95dc), 2026-10-14 13:15:59 +02:00 | [Interaction symbols](GNOME_ANALYSIS.md), [Sass variables and motion constants](DESIGN_SYSTEM.md) and [session override](https://gitlab.gnome.org/GNOME/gnome-shell/-/blob/f56828ce31c9c68a808ee63692368d36802c95dc/data/00_org.gnome.shell.gschema.override). |
| [Mutter](https://gitlab.gnome.org/GNOME/mutter) | Release tag 50.6, detached checkout. Annotated tag object 58b31ebb189d9ead547d7ee0dd2af11e6f07782a | [1aff888481eda3c4a987332c466bf229a5561c7d](https://gitlab.gnome.org/GNOME/mutter/-/commit/1aff888481eda3c4a987332c466bf229a5561c7d), 2026-10-13 12:34:46 +02:00 | [Window and workspace symbols](GNOME_ANALYSIS.md), [display server responsibilities](https://gitlab.gnome.org/GNOME/mutter/-/blob/1aff888481eda3c4a987332c466bf229a5561c7d/README.md). |

Source method: shallow checkout in a temporary directory outside GWinNOME; inspect manifests, license files, entry points and source through file reads and symbol searches. Verify peeled commits with Git, distinguish a helper definition from a reachable path, and cite code locations in the mechanism table. No submodule, vendored source or build output belongs to the dossier.

## Fedora baseline

Fedora's Workstation release announcement identifies GNOME **50**. The Fedora Packages release page and an updated local install can have different point releases. For this design the local RPM database is evidence of installed packages. It establishes neither a particular running process version nor a vanilla visual configuration. [Fedora announcement](https://fedoramagazine.org/whats-new-fedora-workstation-44/) · [Shell release package](https://packages.fedoraproject.org/pkgs/gnome-shell/gnome-shell/fedora-44.html) · [Mutter release package](https://packages.fedoraproject.org/pkgs/mutter/mutter/fedora-44.html)

| Local evidence | Observed value | Limit |
|---|---|---|
| /etc/os-release, rpm -q gnome-shell mutter | Fedora Linux 44 Workstation; gnome-shell-50.6-1.fc44.x86_64, mutter-50.6-2.fc44.x86_64 | Upstream tags match point versions. No claim of byte equivalence to downstream patches. |
| rpm -q gnome-session libadwaita adwaita-icon-theme | 50.1-1.fc44, 1.9.4-1.fc44, 50.0-1.fc44 respectively | Different version lines are expected. [License metadata](LICENSING.md) |
| rpm -q adwaita-sans-fonts adwaita-mono-fonts | Both 50.0-1.fc44.noarch, OFL-1.1 | Validate exact distribution files and notices before bundling. |
| /usr/share/glib-2.0/schemas/00_org.gnome.shell.gschema.override | GNOME-session dynamic workspaces and primary-only switching enabled | Session overrides differ from standalone Mutter schema defaults. |
| org.gnome.desktop.interface.gschema.xml and org.gnome.shell.gschema.override under same directory | Default interface font Adwaita Sans 11; Fedora enables its background-logo extension in the packaged override | Point-in-time local files. User preferences, monitor configuration and screenshot comparison not sampled. |

## Platform and third-party references

| Question | Primary source and version context | Boundary |
|---|---|---|
| Which Window, DWM, graphics, input, desktop and service operations exist? | [Windows API catalog](WINDOWS_APIS.md) links each named Microsoft Learn SDK/WinRT contract, relevant version floor, access, costs and alternative. [DWM overview](https://learn.microsoft.com/en-us/windows/win32/dwm/thumbnail-ovw) | Documentation reviewed for Windows 11 desktop; access, current servicing, package identity, hardware and focus remain runtime gates. |
| Which private desktop contract has broken? | [VirtualDesktopAccessor release notes](https://github.com/Ciantic/VirtualDesktopAccessor/releases) identify a 24H2 vtable change and builds including 26100.2605. | Community implementation evidence, no Microsoft compatibility promise; no binary used. |
| Can Explorer be replaced through a supported mechanism? | [Shell Launcher overview](https://learn.microsoft.com/en-us/windows/configuration/shell-launcher/) and [configuration](https://learn.microsoft.com/en-us/windows/configuration/shell-launcher/configure) | Supported editions and exit policy; no proof of general-purpose desktop parity. |
| Which visual guidance is authoritative? | [GNOME HIG](https://developer.gnome.org/hig/) alongside the fixed Shell styles and policy linked above | HIG targets GTK/libadwaita applications; Shell-specific metrics come from the pinned theme. |
| How do the competing runtimes affect the choice? | [Stack comparison](TECH_STACK.md) references Windows App SDK deployment, MSVC release notes, Qt 6 Quick, Tauri 2 and WebView2 process model | Vendors describe architecture; weighted scores are judgments and have no measured units. |
| How should system impact be measured? | [Performance methodology and tool references](PERFORMANCE.md) links Microsoft ETW/WPT, GPUView, PIX and PresentMon | Versions of future tools and drivers must be recorded with each trace. |
| What rights travel with code, artwork and marks? | [License investigation](LICENSING.md) links official license texts, GNOME Foundation, module licensing and exact upstream manifest locations | Package-level license metadata is preliminary; per-file review required for selected assets. |
| Which upstream regressions inform the test plan? | [Seelen issue 2020](https://github.com/eythaann/Seelen-UI/issues/2020), [issue 2080](https://github.com/eythaann/Seelen-UI/issues/2080) and the [pinned changelog](https://github.com/eythaann/Seelen-UI/blob/442866b44df1357ae8aa15e4ba86015336aefe1d/changelog.md) | Reporter observations and upstream fixes, not locally reproduced defects. |

Re-check contracts and release health when selecting the first supported Windows build. Pin the reference assets, driver versions and effective GNOME configuration when recording future visual fixtures.

## 01C

Consulted 2026-12-13. [File, revision, symbol and Windows contract ledger](experiments/PHASE_01C_KEYBOARD_GESTURES.md) includes the pinned GNOME and Seelen trees and the exact win-hotkeys Git dependency resolved by Cargo.lock. [Target SDK and runtime observations](experiments/PHASE_01C_RESULTS.md).

## 02

Consulted Microsoft Learn 2026-12-27. The [02 contract ledger](experiments/PHASE_02_DESIGN.md#referencias) maps graphics contracts to symbols and experiment scope. Historical upstream revisions remain GNOME Shell `f56828ce31c9c68a808ee63692368d36802c95dc`, Mutter `1aff888481eda3c4a987332c466bf229a5561c7d` and Seelen UI `442866b44df1357ae8aa15e4ba86015336aefe1d`. [New evidence](experiments/evidence/02/README.md).
