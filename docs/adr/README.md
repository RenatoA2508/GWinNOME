# Architectural decision records

Accepted records reflect explicit owner instructions. Proposed records guide experiments and require owner approval before becoming project commitments. Rejected records retain the reason an alternative was declined. Superseded records link the replacement and preserve the original decision history.

Use the [owner decision index](../DECISIONS.md) for the mandate behind each approval and the [agent handoff](../AGENT_HANDOFF.md) for current authorization.

| ID | Topic | Status |
|---|---|---|
| 0001 | [Primary implementation language](0001-language.md) | Accepted |
| 0002 | [C++ language standard](0002-standard.md) | Accepted · 01A–03, Core under D109 and Phase 05 extension under D144 |
| 0003 | [Presentation framework](0003-graphics-framework.md) | Proposed |
| 0004 | [Retained graphics composition](0004-composition.md) | Proposed |
| 0005 | [Preview transport](0005-previews.md) | Accepted · eligible sources in [tested 01A scope](../experiments/PHASE_01A_CLOSURE.md) |
| 0006 | [Workspace backend](0006-workspaces.md) | Accepted · [Phase 03 public observation and synthetic policy only](../experiments/PHASE_03_CLOSURE.md#adr-y-reutilización) |
| 0007 | [Process boundaries](0007-processes.md) | Proposed |
| 0008 | [Concurrency and event ownership](0008-concurrency.md) | Proposed · [01B trial authorized](../experiments/PHASE_01B_OWNER_APPROVAL.md), [initial results](../experiments/PHASE_01B_RESULTS.md) · [R2](../experiments/PHASE_01B_R2_RESULTS.md) |
| 0009 | [Companion before alternate shell](0009-windows-integration.md) | Accepted |
| 0010 | [Undocumented Windows contracts](0010-private-apis.md) | Accepted |
| 0011 | [Build system](0011-build.md) | Accepted · 01A–03, Core under D109 and Phase 05 extension under D144 |
| 0012 | [Dependency sourcing](0012-dependencies.md) | Accepted · 01A–03, Core under D109 and Phase 05 extension under D144 |
| 0013 | [Extensibility boundary](0013-extensions.md) | Proposed |
| 0014 | [Publication license](0014-licensing.md) | Proposed |
| 0015 | [Performance budgets](0015-performance.md) | Proposed |
| 0016 | [Incremental window observation](0016-incremental-observation.md) | Accepted · validated read-only [01B experiment](../experiments/PHASE_01B_CLOSURE.md) only |
| 0017 | [Keyboard and gestures](0017-keyboard-gestures.md) | Accepted · validated [01C experimental architecture](../experiments/PHASE_01C_CLOSURE.md) only |
| 0018 | [Reversible Explorer Integration](0018-reversible-explorer-integration.md) | Accepted · validated [01D experimental architecture](../experiments/PHASE_01D_CLOSURE.md) only |
| 0019 | [Core integration boundaries](0019-core-integration.md) | Accepted · integrated observational architecture validated in [Phase 04](../experiments/PHASE_04_CLOSURE.md) |
| 0020 | [Activities Overview integration](0020-activities-overview.md) | Accepted · accredited Phase 05 and private D168 boundary only |
| 0021 | [Current-user application catalog](0021-application-catalog.md) | Accepted under D176, with the accredited search extension in D188 |
| 0022 | [Controlled fixture launch](0022-controlled-fixture-launch.md) | Accepted · 06.2-A under D196 |
| 0023 | [Controlled direct Win32 launch](0023-controlled-win32-launch.md) | Accepted · accredited 06.2-B scope under D199 |
| 0024 | [Controlled packaged application launch](0024-controlled-packaged-launch.md) | Accepted · accredited 06.2-C scope under D209 |
| 0025 | [Declarative launch registry and bounded providers](0025-declarative-launch-registry.md) | Accepted · accredited 06.2-D scope under D220 |
| 0026 | [Local application organization](0026-local-application-organization.md) | Accepted · accredited 06.3 scope under D232 |
| 0027 | [Local search and grid interaction](0027-local-search-and-grid-interaction.md) | Accepted · accredited 06.4 scope under D242 |
| 0028 | [Companion Top Bar and Dash](0028-companion-top-bar-and-dash.md) | Accepted · accredited 07.1 and 07.1-B scope under D259 |
| 0029 | [Integrated AppBar and Native Tray](0029-integrated-appbar-and-native-tray.md) | Accepted · accredited 07.2 scope under D268 |
| 0030 | [Integrated Workspace Overview](0030-integrated-workspace-overview.md) | Accepted under D288 within the accredited observational scope |
| 0031 | [Native Workspace Capability Qualification](0031-native-workspace-capability-qualification.md) | Proposed under D289 |

[Phase 02 formal closure](../experiments/PHASE_02_CLOSURE.md#orientaciones-experimentales-y-estado-de-adr) records the experimental graphics priorities and maintains the status and scope in this index.

[01B final review](../experiments/PHASE_01B_FINAL_VALIDATION.md) · [Owner decisions](../experiments/PHASE_01B_OWNER_APPROVAL.md). On 2026-12-13 D23 accepted 0016 within 01B only. Records 0007, 0008 and 0015 remain Proposed. The scope of 0005 is unchanged.

## Dictamen de Fase 04

D132 acepta ADR 0019 en el alcance observacional acreditado. D133 mantiene
Proposed los ADR generales 0007, 0008, 0013 y 0015 y respeta los alcances
históricos. D109 conserva la extensión a Core de los ADR 0002, 0011 y 0012. [Matriz K01–K14](../experiments/PHASE_04_VALIDATION.md#cobertura-consolidada-de-la-revisión-corregida) ·
[Resultados y riesgos](../experiments/PHASE_04_RESULTS.md#límites-riesgos-y-resultados-abiertos).

| ADR y estado | Evidencia favorable | Límite y condición de reutilización |
|---|---|---|
| 0007 · Proposed | Monoproceso modular de Nivel 1. K07 muestra aislamiento funcional y K12 respalda una ruta de terminación externa. | El proceso comparte el destino del STA al salir si la llamada no retorna. La recuperación acreditada basta para el alcance observacional. Cualquier propuesta de proceso auxiliar requiere evidencia específica según D107. |
| 0008 · Proposed | Escritura única, replay, coalescencia acotada, revocación, descarte y mejora dirigida de 24 eventos en K01–K07. | Plazos lógicos, posible cuarentena repetida y recursos bajo carga prolongada abiertos. La aceptación se circunscribe a la concurrencia ensayada. Las rutas que dependan del STA necesitan evidencia dirigida proporcional a su riesgo. |
| 0013 · Proposed | Contratos internos tipados, snapshots y separación observación/autoridad. | D123 difiere ABI y runtime. Mantener Proposed hasta que exista un consumidor y se evalúen permisos, versiones y cuotas. |
| 0015 · Proposed | Mediciones de arranque, costes de reconciliación y muestras cortas de CPU, memoria y objetos. | K14 sigue REVIEW. Mantener los presupuestos de D126. Validar mediciones prolongadas y costes atribuibles antes de convertirlas en un dictamen de producto. |
| 0019 · Accepted en Fase 04 | Límites Core portable, adaptadores, aplicación e Inspector probados por replay, integración nativa y recorrido con recuperación. | Aceptación exclusivamente de la arquitectura integrada y observacional acreditada. Persisten las brechas COM, energía, compatibilidad y duración del cierre. |
| 0002, 0011 y 0012 · Accepted en su alcance | D109 extiende C++20, MSVC x64, SDK Windows, CMake/CTest y la política de dependencias a Core. Windows Release/Debug y GCC nativo Fedora respaldan el alcance ensayado. Los CMake de Core enlazan bibliotecas internas, estándar y del SDK. | Conservar la extensión aprobada y delimitar el dictamen a los entornos probados. Fedora acredita el objetivo portable; la interfaz y los adaptadores Windows tienen sus propias pruebas. |

D22, D44, D79, D103 y REVIEW general de G12 siguen vigentes. ADR 0006
permanece limitado por D98 a la observación pública y la política sintética
experimental de 03. Windows conserva la autoridad sobre escritorios reales.

[ADR 0020 · Activities Overview Integration](0020-activities-overview.md) · Accepted within the accredited Phase 05 and D168 scope under [D169](../experiments/PHASE_06_01_OWNER_MANDATE.md). D144 extiende el alcance de 0002, 0011 y 0012 a Fase 05. [Mandato](../experiments/PHASE_05_OWNER_APPROVAL.md) · [Cierre y límites de 05.4](../experiments/PHASE_05_04_CLOSURE.md) · [Cierre 05.5-A y D168](../experiments/PHASE_05_05_A_CLOSURE.md) · [Mandato operativo 05.5-B](../experiments/PHASE_05_05_B_OWNER_MANDATE.md) · [Resultados 05.5-B](../experiments/PHASE_05_05_B_RESULTS.md) · [Recomendación de alcance](../experiments/PHASE_05_CLOSURE.md#recomendación-para-decisión-expresa-sobre-adr-0020).

[ADR 0021 · Current-user application catalog](0021-application-catalog.md) · Accepted in the observational scopes defined by [D176](../experiments/PHASE_06_01_CLOSURE.md) and [D188](../experiments/PHASE_06_01_B_CLOSURE.md). [Mandate](../experiments/PHASE_06_01_OWNER_MANDATE.md) · [Verification](../experiments/PHASE_06_01_RESULTS.md).

[ADR 0022 · Controlled fixture launch](0022-controlled-fixture-launch.md) · Accepted for 06.2-A only under [D196](../experiments/PHASE_06_02_A_CLOSURE.md). [D182–D187](../experiments/PHASE_06_02_A_OWNER_MANDATE.md) authorize the experiment. [Results](../experiments/PHASE_06_02_A_RESULTS.md).

[ADR 0023 · Controlled direct Win32 launch](0023-controlled-win32-launch.md) · Accepted in the accredited scope under [D199](../experiments/PHASE_06_02_B_CLOSURE.md).

[ADR 0024 · Controlled packaged application launch](0024-controlled-packaged-launch.md) · Accepted within [D209](../experiments/PHASE_06_02_C_CLOSURE.md).

[ADR 0025 · Declarative launch registry and bounded providers](0025-declarative-launch-registry.md) · Accepted within the [06.2-D closure](../experiments/PHASE_06_02_D_CLOSURE.md).

[ADR 0026 · Local application organization](0026-local-application-organization.md) · Accepted within the [06.3 closure](../experiments/PHASE_06_03_CLOSURE.md).

[ADR 0027 · Local search and grid interaction](0027-local-search-and-grid-interaction.md) · Accepted within the [06.4 closure](../experiments/PHASE_06_04_CLOSURE.md).

[ADR 0028 · Companion Top Bar and Dash](0028-companion-top-bar-and-dash.md) · Accepted under D259 within the [accredited 07.1 and 07.1-B scope](../experiments/PHASE_07_01_CLOSURE.md).

[ADR 0029 · Integrated AppBar and Native Tray](0029-integrated-appbar-and-native-tray.md) · Accepted under D268 within the [accredited 07.2 scope](../experiments/PHASE_07_02_CLOSURE.md).

[ADR 0030 · Integrated Workspace Overview](0030-integrated-workspace-overview.md) · Accepted under D288 within the accredited observational scope. [08.1 design](../experiments/PHASE_08_01_DESIGN.md) · [08.1 closure](../experiments/PHASE_08_01_CLOSURE.md)
