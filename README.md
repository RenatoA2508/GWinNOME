# GWinNOME

**[07.2 · AppBar and Native Tray](docs/experiments/GWinNOME-FASE-07-02-HANDOFF.md)** adds an explicit primary-monitor reservation and an optional native tray icon in Session Inspector. Ordinary startup uses no reservation. Independent recovery runs with `gwinnome.exe --recover`. The independent audit accredited the 42 DIP reservation and exact restoration of both monitor work areas. The remaining critical cases and owner acceptance stay open. [Manual walkthrough](docs/experiments/PHASE_07_02_MANUAL_DIRECT.md) · [Recovery guide](docs/experiments/PHASE_07_02_RECOVERY.md).

**[07.1 · Integrated Top Bar and Dash](docs/experiments/GWinNOME-FASE-07-01-HANDOFF.md)** is [Accepted with Limitations](docs/experiments/PHASE_07_01_CLOSURE.md), including 07.1-B. It adds an opt-in Top Bar from Session Inspector and ordered favorites in Activities Overview. The centered Dash supports drag or Ctrl+arrow reordering and direct launch in the qualified 06.2 opt-in mode. The Top Bar opens without reserving desktop space. [G16 walkthrough](docs/experiments/PHASE_07_01_B_MANUAL.md).

**[06.4 · Search Expansion and Consolidation](docs/experiments/GWinNOME-FASE-06-04-HANDOFF.md)** adds direct Activities search, indexed files and settings topics, visible folders and internal drag. [06.4 and Phase 06 are Accepted with Limitations](docs/experiments/PHASE_06_CLOSURE.md). [G16 walkthrough](docs/experiments/PHASE_06_04_MANUAL.md).

**[06.3 · Application Organization](docs/experiments/GWinNOME-FASE-06-03-HANDOFF.md)** is [Accepted with Limitations](docs/experiments/PHASE_06_03_CLOSURE.md) and adds persistent favorites, local folders, manual ordering and native plain-text editing. [Owner walkthrough](docs/experiments/PHASE_06_03_MANUAL.md) · [Consolidated 06.2 closure](docs/experiments/PHASE_06_02_CLOSURE.md).

GWinNOME is an independent C++ project to bring the Fedora 44 GNOME Shell experience to real Windows 11 x86-64 applications. The planned companion shell keeps Explorer and Desktop Window Manager active while providing Activities Overview, a top bar, Dash, application grid, search and workspace-aware interaction. The priorities are fidelity, low idle overhead, responsiveness and reliable recovery.

**[Phase 05 · ACCEPTED WITH LIMITATIONS](docs/experiments/PHASE_05_CLOSURE.md).** The consolidated closure covers the accredited Activities Overview capabilities and the fixture-only Release pilot. D169 accepts ADR 0020 within that accredited scope.

**[06.1 · Application Grid](docs/experiments/GWinNOME-FASE-06-01-HANDOFF.md)** is integrated in the Windows executable and [Accepted with Limitations](docs/experiments/PHASE_06_01_CLOSURE.md). Open **Activities → Applications** for current-user AppsFolder entries, search, icons and session favorites. [G16 demonstration](docs/experiments/PHASE_06_01_MANUAL.md) · [Verification](docs/experiments/PHASE_06_01_RESULTS.md).

**[06.1-B · Enhanced Application Search](docs/experiments/GWinNOME-FASE-06-01-B-HANDOFF.md)** is [Accepted with Limitations](docs/experiments/PHASE_06_01_B_CLOSURE.md). The grid ranks names, identity-bound aliases, acronyms and ordered word prefixes. [G16 demonstration](docs/experiments/PHASE_06_01_B_MANUAL.md).

**[06.2-D · Application Launch Coverage and Consolidation](docs/experiments/GWinNOME-FASE-06-02-D-HANDOFF.md)** consolidates a declarative launch registry, explicit session approval and separate bounded resolvers. [Results and coverage](docs/experiments/PHASE_06_02_D_RESULTS.md) · [G16 walkthrough](docs/experiments/PHASE_06_02_D_MANUAL.md).

**[06.2-C · Controlled Packaged Application Launch](docs/experiments/GWinNOME-FASE-06-02-C-HANDOFF.md)** integrates packaged candidates and the accredited Edge route in one experimental Application Grid mode. [Accepted with Limitations](docs/experiments/PHASE_06_02_C_CLOSURE.md) · [G16 walkthrough](docs/experiments/PHASE_06_02_C_MANUAL.md).

**[06.2-B · Controlled Win32 Application Launch](docs/experiments/GWinNOME-FASE-06-02-B-HANDOFF.md)** adds experimental direct opening for Microsoft Edge on the qualified G16. The observed VS Code user installation remains searchable and launch-disabled. [Accepted with Limitations](docs/experiments/PHASE_06_02_B_CLOSURE.md) · [G16 walkthrough](docs/experiments/PHASE_06_02_B_MANUAL.md).

**[06.2-A · Controlled Launch Foundation](docs/experiments/GWinNOME-FASE-06-02-A-HANDOFF.md)** adds an experimental **Open** button for the G16-bound Win32 fixture. Release recorded one real automated launch and observed its fixture window. Ordinary startup keeps launch disabled. [G16 demonstration](docs/experiments/PHASE_06_02_A_MANUAL.md) · [Accepted with Limitations](docs/experiments/PHASE_06_02_A_CLOSURE.md) · [06.2-B mandate](docs/experiments/PHASE_06_02_B_OWNER_MANDATE.md).

**[05.5-B · Controlled Window Activation](docs/experiments/PHASE_05_05_B_CLOSURE.md)** adds an experimental **Activate window** action for two synthetic fixtures on the qualified G16. Use the locally bound build and the [physical demonstration guide](docs/experiments/PHASE_05_05_B_MANUAL.md). **[05.4 · Activation Readiness and Interaction Gate](docs/experiments/GWinNOME-FASE-05-04-HANDOFF.md)** remains an observational assessment. Select a card locally and use **Assess activation (F8)** with `--experimental-activation-assessment`. [05.5-A closure and D168](docs/experiments/PHASE_05_05_A_CLOSURE.md).

**[05.3 · Multi-Monitor Activities Overview](docs/experiments/GWinNOME-FASE-05-03-HANDOFF.md)** is [accepted with limitations](docs/experiments/PHASE_05_03_CLOSURE.md). Activities and `gwinnome.exe --overview` open coordinated surfaces across observed monitors with shared local selection. Escape dismisses the session. Experimental DWM follows the eligible foreground host. [Build and G16 walkthrough](docs/experiments/PHASE_05_03_MANUAL.md).

**[05.2 · Dynamic Window Previews](docs/experiments/PHASE_05_02_VALIDATION.md)** is [accepted with limitations](docs/experiments/PHASE_05_02_CLOSURE.md). `gwinnome.exe --experimental-dwm-previews` tries DWM thumbnails for eligible windows in Activities Overview. The regular startup uses placeholders. Preview lifetime and protection checks remain experimental with specific physical checks open. See the 05.3 closure for the coordinated monitor implementation. [Build and G16 walkthrough](docs/experiments/PHASE_05_02_MANUAL.md) · [Handoff](docs/experiments/GWinNOME-FASE-05-02-HANDOFF.md).

**[05.1 · Integrated Activities Overview](docs/experiments/PHASE_05_01_VALIDATION.md)** is accepted with limitations after the owner walkthrough and independent audit. Use **Activities** or **Actividades** in Session Inspector, or start `gwinnome.exe --overview`. Observe real windows as proportional cards with placeholders, select with the mouse or keyboard, and return to the Inspector with Escape. Requires standard-user Windows 11 x64. [Results](docs/experiments/PHASE_05_01_RESULTS.md) · [Handoff](docs/experiments/GWinNOME-FASE-05-01-HANDOFF.md).

**[Phase 04 — ACCEPTED WITH LIMITATIONS](docs/experiments/PHASE_04_CLOSURE.md)** delivers `gwinnome.exe` with a bilingual Session Inspector for live window inventory, displays, observed virtual desktop membership, capabilities and diagnostics. Standard-user Windows 11 x64. Use F5 to refresh, Escape to close and `--safe-mode` for manual observation. Independent audit and explicit owner approval closed the observational Core. Corrected Windows passed 24/24 in Release and Debug, native Fedora 45 passed 11/11 portable tests, and Renato’s G16 walkthrough received PASS WITH LIMITATIONS. ADR 0019 is accepted for this architecture only. D22 and D44 remain in force. [Build and run](docs/WINDOWS_DEVELOPMENT.md#fase-04--gwinnome-core) · [Validation](docs/experiments/PHASE_04_VALIDATION.md) · [Handoff](docs/experiments/GWinNOME-FASE-04-HANDOFF.md).

**[Phase 03 — ACCEPTED WITH LIMITATIONS](docs/experiments/PHASE_03_CLOSURE.md)** · Workspace Explorer. Read-only observation of eligible Windows windows and their virtual desktop membership, plus a separate synthetic dynamic-workspace demo. Available in English and Spanish. ADR 0006 is accepted for this experimental scope only. D22, D44 and D79 remain in effect. [Run and build](docs/WINDOWS_DEVELOPMENT.md#fase-03--workspace-explorer) · [Validation](docs/experiments/PHASE_03_VALIDATION.md) · [Handoff](docs/experiments/GWinNOME-FASE-03-HANDOFF.md).

**[Phase 02 — ACCEPTED WITH LIMITATIONS](docs/experiments/PHASE_02_CLOSURE.md)** · Render and Composition Experiment. Renato approved the experimental closure. D22 and D44 remain in effect. Each subsequent phase requires its own owner authorization. [Handoff](docs/experiments/GWinNOME-FASE-02-HANDOFF.md) · [Evidence](docs/experiments/evidence/02/README.md).

**[01D — ACCEPTED WITH LIMITATIONS](docs/experiments/PHASE_01D_CLOSURE.md)** · Reversible Explorer Integration, 2026-12-27. The G16 campaign verified exact work-area restoration in ten cycles, recovery after the tested failures, and native desktop access across one Explorer restart. [Final validation](docs/experiments/PHASE_01D_FINAL_VALIDATION.md) · [Handoff](docs/experiments/GWinNOME-FASE-01D-HANDOFF.md) · [ADR 0018](docs/adr/0018-reversible-explorer-integration.md).

**[Phase 01B — ACCEPTED WITH LIMITATIONS](docs/experiments/PHASE_01B_CLOSURE.md)** · Window Events and State, 2026-12-13. Phase 00 is complete. The owner accepted 01A with exceptions and closed 01B with 4 PASS, 14 PASS WITH LIMITATIONS and no confirmed blockers. [ADR 0016](docs/adr/0016-incremental-observation.md) applies only to the validated read-only experiment.

**[01C — ACCEPTED WITH LIMITATIONS](docs/experiments/PHASE_01C_CLOSURE.md)** · Keyboard and Gesture Integration. [Owner decisions](docs/experiments/PHASE_01C_OWNER_APPROVAL.md) · [Handoff and completed Fedora 44 validation](docs/experiments/GWinNOME-FASE-01C-HANDOFF.md) · [ADR 0017](docs/adr/0017-keyboard-gestures.md).

From the repository root in standard Windows PowerShell launch the built lab with `./out/01c/experiments/01c/Release/gwin-input-lab.exe --es`. Ctrl+Shift+F9 toggles the picker, Ctrl+Shift+F10 suspends integration when registered. Use the panel to resume or exit. Add `--safe-mode` for local input only.

B15 R1 remains FAIL. D20 assigns **PASS WITH LIMITATIONS** to B15 R2. All ten long idle runs qualified. The short CPU overruns and partial physical coverage remain documented. Windows R2 passed 18/18 CTest in Release and Debug. The owner reported 13/13 portable tests on native Fedora 44.

[Historical R2 results](docs/experiments/PHASE_01B_R2_RESULTS.md) · [Final audit](docs/experiments/PHASE_01B_FINAL_VALIDATION.md) · [Original proposal](docs/experiments/PHASE_01B_CLOSURE_PROPOSAL.md) · [Evidence](docs/experiments/evidence/01b/r2/README.md) · [Owner checks](docs/experiments/PHASE_01B_R2_MANUAL.md) · [Build and repeat](docs/WINDOWS_DEVELOPMENT.md#01b-r2)

[01B design](docs/experiments/PHASE_01B_WINDOW_EVENTS.md) · [Protocol](docs/experiments/PHASE_01B_TEST_PROTOCOL.md) · [Historical R1 results](docs/experiments/PHASE_01B_RESULTS.md) · [Evidence](docs/experiments/evidence/01b/README.md) · [Run on Windows](docs/WINDOWS_DEVELOPMENT.md#fase-01b--compilar-y-verificar)

[Session context](docs/PROJECT_CONTEXT.md) · [Acceptance and results](docs/experiments/PHASE_01A_CLOSURE.md) · [Evidence](docs/experiments/evidence/01a/README.md) · [Lab protocol](docs/experiments/PHASE_01A_SCALING.md) · [Windows toolchain](docs/WINDOWS_DEVELOPMENT.md)

| Start here | Contents |
|---|---|
| [Informe ejecutivo en español](docs/RESUMEN_FASE_00.md) | Viabilidad, decisiones del propietario y primera prueba propuesta. |
| [Scope](docs/PROJECT_SCOPE.md) · [Requirements](docs/REQUIREMENTS.md) · [Feasibility](docs/FEASIBILITY.md) | Long-term feature register, limits and acceptance. |
| [GNOME and Mutter](docs/GNOME_ANALYSIS.md) · [Design system](docs/DESIGN_SYSTEM.md) · [Seelen code study](docs/SEELEN_ANALYSIS.md) · [Sources](docs/SOURCES.md) | Reference behavior and provenance. |
| [Windows APIs](docs/WINDOWS_APIS.md) · [Compatibility](docs/COMPATIBILITY.md) · [Workspaces](docs/WORKSPACE_MANAGER.md) | Supported integration, private contracts and fallbacks. |
| [Stack](docs/TECH_STACK.md) · [Architecture](docs/ARCHITECTURE.md) · [Rendering](docs/RENDERING.md) · [Extensions](docs/EXTENSIBILITY.md) | Technical options, module and event boundaries. |
| [Performance](docs/PERFORMANCE.md) · [Security and recovery](docs/SECURITY.md) · [Testing](docs/TESTING.md) · [Risks](docs/RISKS.md) | Budgets, measurements and release gates. |
| [Development](docs/DEVELOPMENT.md) · [Licensing](docs/LICENSING.md) · [ADRs](docs/adr/README.md) · [Roadmap](docs/ROADMAP.md) | Proposed toolchain, publication review and next decisions. |

Development remains public. Pushes and releases require explicit authorization. The existing MIT license text is tracked in the repository; publication terms, artwork and name review are documented in the licensing study.
