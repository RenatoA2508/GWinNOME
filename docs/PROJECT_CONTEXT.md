# GWinNOME · Contexto e índice del proyecto

GWinNOME busca llevar la experiencia de Fedora 44 GNOME Shell a aplicaciones reales de Windows 11 x86-64. Nivel 1 usa C++ nativo, mantiene Explorer y DWM y prioriza reversibilidad, bajo consumo, respuesta, ES/EN y accesibilidad. [Alcance del propietario](PROJECT_SCOPE.md) · [Brief original](PROJECT_BRIEF.md) · [Requisitos](REQUIREMENTS.md).

Para comenzar o reanudar trabajo, seguir [AGENTS.md](../AGENTS.md) y el [handoff actual](AGENT_HANDOFF.md). El [índice maestro](DECISIONS.md) conduce a las aprobaciones originales. El [roadmap](ROADMAP.md) organiza el desarrollo incremental y las puertas, y el [índice de ADR](adr/README.md) registra las decisiones técnicas y sus estados.

| Tema | Referencias |
|---|---|
| Investigación de Fase 00 | [Informe ejecutivo](RESUMEN_FASE_00.md) · [Viabilidad](FEASIBILITY.md) · [GNOME y Mutter](GNOME_ANALYSIS.md) · [Estudio de Seelen UI](SEELEN_ANALYSIS.md) · [Fuentes fijadas](SOURCES.md). |
| Diseño y mecanismos Windows | [Diseño visual](DESIGN_SYSTEM.md) · [Arquitectura](ARCHITECTURE.md) · [Stack](TECH_STACK.md) · [APIs](WINDOWS_APIS.md) · [Compatibilidad](COMPATIBILITY.md) · [Render](RENDERING.md) · [Workspaces](WORKSPACE_MANAGER.md) · [Extensiones](EXTENSIBILITY.md). |
| Desarrollo y verificación | [Estándares](DEVELOPMENT_STANDARDS.md) · [Entorno Windows](WINDOWS_DEVELOPMENT.md) · [Estrategia de pruebas](TESTING.md) · [Rendimiento](PERFORMANCE.md) · [Evidencia y auditoría](EVIDENCE_POLICY.md). |
| Seguridad, riesgos y distribución | [Seguridad y recuperación](SECURITY.md) · [Riesgos](RISKS.md) · [Licencias](LICENSING.md). |

## Expedientes históricos

| Tramo | Ruta de consulta |
|---|---|
| 01A | [Cierre y revisiones](experiments/PHASE_01A_CLOSURE.md) · [Protocolo inicial](experiments/PHASE_01A_NATIVE_PREVIEWS.md) · [Escalado R2](experiments/PHASE_01A_SCALING.md) · [Evidencia](experiments/evidence/01a/README.md). |
| 01B | [Cierre](experiments/PHASE_01B_CLOSURE.md) · [Resultados R1](experiments/PHASE_01B_RESULTS.md) · [R2](experiments/PHASE_01B_R2_RESULTS.md) · [Validación final](experiments/PHASE_01B_FINAL_VALIDATION.md). |
| 01C–01D | [Handoff 01C y D46](experiments/GWinNOME-FASE-01C-HANDOFF.md) · [Handoff 01D y recuperación](experiments/GWinNOME-FASE-01D-HANDOFF.md). |
| 02–04 | [Handoff 02, composición y G12](experiments/GWinNOME-FASE-02-HANDOFF.md) · [Handoff 03, observación de workspaces](experiments/GWinNOME-FASE-03-HANDOFF.md) · [Handoff 04, Core](experiments/GWinNOME-FASE-04-HANDOFF.md). |
| 05–07 | Cierres, mandatos y validación por incremento desde los cierres [05](experiments/PHASE_05_CLOSURE.md), [06](experiments/PHASE_06_CLOSURE.md) y [07](experiments/PHASE_07_CLOSURE.md). |
| 08 | [Integrated Workspace Overview (08.1) en REVIEW](experiments/GWinNOME-FASE-08-01-HANDOFF.md) · [Validación WM01–WM10](experiments/PHASE_08_01_VALIDATION.md) · [Recorrido físico G16](experiments/PHASE_08_01_MANUAL.md). Implementación autorizada exclusivamente para 08.1 por D271–D285; sin cierre formal ni inicio de 08.2. |
| Continuidad documental | [Auditoría de incorporación](CONTINUITY_AUDIT.md) y [registro de cambios](../CHANGELOG.md). |
