# GWinNOME

GWinNOME is an independent native C++ companion shell for real Windows 11 x86-64 applications. It brings the navigation and visual language of Fedora 44 GNOME Shell to Windows while keeping Explorer and Desktop Window Manager active. The priorities are fidelity, low idle overhead, responsiveness, keyboard accessibility, English and Spanish, and reliable recovery.

**[Phase 07 · Accepted with Limitations](docs/experiments/PHASE_07_CLOSURE.md).** The optional AppBar accredited a 42 DIP reservation on the primary monitor, independent restoration of both monitor work areas and owner-confirmed maximization with the bar visible. Ordinary startup leaves the reservation off. The floating Top Bar remains available. [Scope and limits](docs/experiments/PHASE_07_02_CLOSURE.md) · [Recovery guide](docs/experiments/PHASE_07_02_RECOVERY.md).

## What is available

| Capability | Use and scope |
|---|---|
| Session Inspector | The bilingual `gwinnome.exe` entry point for live window inventory, display and workspace observations and diagnostics. F5 refreshes. `--safe-mode` provides manual observation. [Core closure](docs/experiments/PHASE_04_CLOSURE.md). |
| Activities Overview | Open **Activities** from Inspector or start with `--overview`. It shows coordinated monitors, window cards with placeholders and local keyboard or pointer navigation. DWM previews are opt-in. Window activation is restricted to the approved fixture pilot. [Phase 05 scope](docs/experiments/PHASE_05_CLOSURE.md) · [Overview guide](docs/experiments/PHASE_05_03_MANUAL.md). |
| Application Grid and search | Current-user apps, icons, local search, persistent favorites, folders and manual ordering. Activities can also show indexed files and settings topics. Controlled launch is opt-in and retains the qualified G16 build and target policy. [Phase 06 scope](docs/experiments/PHASE_06_CLOSURE.md) · [Search guide](docs/experiments/PHASE_06_04_MANUAL.md) · [Launch limits](docs/experiments/PHASE_06_02_CLOSURE.md). |
| Top Bar and Dash | Open the floating Top Bar from Inspector. The centered Dash in Activities shares ordered favorites with the Grid, supports drag or Ctrl+arrow reordering and uses the same qualified launch policy. [07.1 scope](docs/experiments/PHASE_07_01_CLOSURE.md) · [Guide](docs/experiments/PHASE_07_01_B_MANUAL.md). |

## Start here

- [Agent handoff](docs/AGENT_HANDOFF.md) covers the project state, module map, build and test commands, phase history and recovery.
- [Repository protocol](AGENTS.md), [owner decision index](docs/DECISIONS.md) and [ADRs](docs/adr/README.md) identify authority and scope. D270 authorizes Phase 08 analysis, design and planning. Implementation requires further express approval from Renato.
- [Development standards](docs/DEVELOPMENT_STANDARDS.md), [Windows setup](docs/WINDOWS_DEVELOPMENT.md), [testing](docs/TESTING.md) and [evidence policy](docs/EVIDENCE_POLICY.md) cover day-to-day development and verification.
- [Project context](docs/PROJECT_CONTEXT.md) links the requirements, architecture, research dossier, roadmap and historical records.

Development is recorded locally on `main`. D12 governs public development and requires specific authorization for publication and visibility changes. The existing [MIT license file](LICENSE) is tracked. Distribution terms, artwork and name review are covered by the [licensing study](docs/LICENSING.md).
