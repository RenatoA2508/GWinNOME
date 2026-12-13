# GWinNOME

GWinNOME is an independent C++ project to bring the Fedora 44 GNOME Shell experience to real Windows 11 x86-64 applications. The planned companion shell keeps Explorer and Desktop Window Manager active while providing Activities Overview, a top bar, Dash, application grid, search and workspace-aware interaction. The priorities are fidelity, low idle overhead, responsiveness and reliable recovery.

**Phase 01B · Window Events and State.** [Owner approval](docs/experiments/PHASE_01B_OWNER_APPROVAL.md) closes 01A with individual-protocol and optical exceptions. DWM Thumbnails is accepted for eligible sources within the tested scope. 01B remains open after [experimental R2](docs/experiments/PHASE_01B_R2_RESULTS.md). Windows CTest passed 18/18 in Release and Debug. Normal latency and long idle trials met their targets. B15 remains FAIL pending review of short idle CPU misses. The owner reported 13/13 portable tests on native Fedora 44. The [final audit](docs/experiments/PHASE_01B_FINAL_VALIDATION.md) records partial physical coverage and a [closure proposal awaiting owner approval](docs/experiments/PHASE_01B_CLOSURE_PROPOSAL.md). [Evidence](docs/experiments/evidence/01b/r2/README.md) · [Owner checks](docs/experiments/PHASE_01B_R2_MANUAL.md) · [Build and repeat](docs/WINDOWS_DEVELOPMENT.md#01b-r2)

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

Development remains public. Pushes and releases require explicit authorization. Later experiments require separate owner approval. The existing MIT license text is tracked in the repository; publication terms, artwork and name review are documented in the licensing study.
