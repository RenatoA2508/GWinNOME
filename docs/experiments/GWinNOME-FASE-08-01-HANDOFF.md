# GWinNOME · 08.1 y 08.1-R · ACCEPTED WITH LIMITATIONS

La implementación local integra el Workspace Manager observacional en Activities Overview de `gwinnome.exe`. El selector sincroniza el filtro en los hosts, distingue la selección local del grupo actual y representa las ventanas elegibles de otros escritorios mediante tarjetas estáticas. Windows conserva Task View y las operaciones reales. [Diseño técnico](PHASE_08_01_DESIGN.md) · [ADR 0030 Accepted](../adr/0030-integrated-workspace-overview.md)

| Hito | Revisión o expediente |
|---|---|
| Punta oficial al reiniciar y fin del incremento descartado | `ce356fac2e793e3fe71fb76e34830dbad37aea1b` |
| Punta oficial comprobada antes de la repetición controlada | `1547a16dbcfcdd5bed4adb8b0498ac63a99f21f5` |
| Base aprobada | `d912b6ba8779bfbec5178de9327b799e1ff1daba` |
| Reversión local con árbol equivalente | `aee97e7925b43b5d75d48283c68f7de7492fe1cc` |
| Fuente de producción y revisión de compilación de `gwinnome.exe` | `150346c6fb831c3d04e4c491514b3afe3ceec4a7` |
| Fuente del ensayo nativo dirigido | `cf14d7c5daf3ff19dba6e1d4d510a06c4cccc360` |
| Base oficial comprobada de 08.1-R | `ceb98cd029f0bc21df36c8310a244e5f9b3fa775` |
| Revisión de código de 08.1-R | `00eca86025121e1a33294ca96a74e32ae47be6d2` |
| Autoridad y condiciones | [Aprobación literal D271–D285](PHASE_08_01_OWNER_APPROVAL.md) · [Mandato de reinicio](PHASE_08_01_OWNER_MANDATE.md) |
| Ejecución y pendientes | [Matriz WM01–WM10](PHASE_08_01_VALIDATION.md) · [Resultados y custodia](PHASE_08_01_RESULTS.md) · [Recorrido físico](PHASE_08_01_MANUAL.md) |

Para la auditoría independiente de ChatGPT, revisar primero la equivalencia de árboles y el diff desde `aee97e7`, la trazabilidad literal de D271–D285 y los límites del proveedor. Revisar después los oráculos, huellas, intentos negativos y alcance de la evidencia. La navegación física mediante Task View, la corroboración visual de tarjetas de otros escritorios y la accesibilidad asistida permanecen a cargo del recorrido compacto de Renato.

La repetición controlada se limitó a `overview.windows.displays` y `overview.windows.preview-lifecycle`. Los dos quedaron en REVIEW tras reproducirse el fallo de primer plano en ambas revisiones y configuraciones. La causa exacta sigue abierta. D22 y D44 conservan su alcance. [Resultados y tiempos](PHASE_08_01_RESULTS.md#repetición-controlada-de-multimonitor-y-miniaturas) · [Huellas](evidence/08.1/controlled-retest.sha256)

08.1-R corrige la retirada coordinada tras foco externo, la prioridad de observación, los rótulos, la composición del Dash y la separación de las tarjetas. Renato confirmó el recorrido físico general en G16. La evidencia por transición, pertenencia remota y condición óptica conserva los límites del cierre. [Informe 08.1-R](PHASE_08_01_RESULTS.md#correcciones-081-r) · [Recorrido final](PHASE_08_01_MANUAL.md)

El [cierre consolidado](PHASE_08_01_CLOSURE.md) formaliza la auditoría, el recorrido y la aceptación de Renato. D289–D292 delimitan la continuación de 08.2. La ejecución de nuevos contratos y las fases posteriores requieren autorización propia.
