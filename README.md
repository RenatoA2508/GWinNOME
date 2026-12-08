# GWinNOME

GWinNOME is an independent C++ project to bring the Fedora 44 GNOME Shell experience to real Windows 11 x86-64 applications. The planned companion shell keeps Explorer and Desktop Window Manager active while providing Activities Overview, a top bar, Dash, application grid, search and workspace-aware interaction. The priorities are fidelity, low idle overhead, responsiveness and reliable recovery.

**Status · Phase 00, research and architecture proposal.** There is no executable, installer or benchmark result. Fedora reference packages and upstream source revisions were verified. Windows behavior, hardware limits and workspace strategy await authorized experiments.

| Start here | Contents |
|---|---|
| [Informe ejecutivo en español](docs/RESUMEN_FASE_00.md) | Viabilidad, decisiones del propietario y primera prueba propuesta. |
| [Scope](docs/PROJECT_SCOPE.md) · [Requirements](docs/REQUIREMENTS.md) · [Feasibility](docs/FEASIBILITY.md) | Long-term feature register, limits and acceptance. |
| [GNOME and Mutter](docs/GNOME_ANALYSIS.md) · [Design system](docs/DESIGN_SYSTEM.md) · [Seelen code study](docs/SEELEN_ANALYSIS.md) · [Sources](docs/SOURCES.md) | Reference behavior and provenance. |
| [Windows APIs](docs/WINDOWS_APIS.md) · [Compatibility](docs/COMPATIBILITY.md) · [Workspaces](docs/WORKSPACE_MANAGER.md) | Supported integration, private contracts and fallbacks. |
| [Stack](docs/TECH_STACK.md) · [Architecture](docs/ARCHITECTURE.md) · [Rendering](docs/RENDERING.md) · [Extensions](docs/EXTENSIBILITY.md) | Technical options, module and event boundaries. |
| [Performance](docs/PERFORMANCE.md) · [Security and recovery](docs/SECURITY.md) · [Testing](docs/TESTING.md) · [Risks](docs/RISKS.md) | Budgets, measurements and release gates. |
| [Development](docs/DEVELOPMENT.md) · [Licensing](docs/LICENSING.md) · [ADRs](docs/adr/README.md) · [Roadmap](docs/ROADMAP.md) | Proposed toolchain, publication review and next decisions. |

Phase 01 requires explicit owner approval. The existing MIT license text is tracked in the repository; publication terms, artwork and name review are documented in the licensing study.
