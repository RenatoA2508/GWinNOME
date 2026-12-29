# Fase 04 · autorización de Renato

Mandato expreso del propietario, 28 de diciembre de 2026. Base oficial
`c263ff38ad52c4c12075a124e845c600d0cb2e3b`. Antes del primer cambio coincidían
HEAD, main, origin/main y main de GitHub. Árbol e índice limpios.

| Decisión | Alcance aprobado |
|---|---|
| D105 | Primer Core integrado bajo D79 y D103. |
| D106 | Nivel 1, usuario estándar, Explorer y DWM activos, sin mutaciones externas. |
| D107 | Monoproceso modular. Aislamiento físico solo por necesidad demostrada. |
| D108 | Dominio portable, plataforma Windows, aplicación y presentación con dependencias dirigidas. |
| D109 | Extender C++20, MSVC x64, Windows SDK, CMake y CTest a Core, sin dependencias externas adicionales injustificadas. |
| D110 | Escritor lógico único integrado en la aplicación. |
| D111 | IDs observacionales, generaciones y barreras conservadoras, bajo D22. |
| D112 | Snapshots inmutables con revisión, vigencia, incertidumbre y degradación. |
| D113 | Cola acotada y reconciliación incremental de 01B, con resync autoritativo ante pérdida o ambigüedad. Sin sondeo periódico permanente inicial. |
| D114 | Inventario independiente de COM, trabajos acotados, invalidación y plazos lógicos. |
| D115 | Separar observación, intención, autorización y ejecución. Sin ejecutores de mutación externa. |
| D116 | Preservar D22, D44 y REVIEW general de G12. Reanudación sin restablecimiento de capacidades bloqueadas. |
| D117 | Adaptar observación pública de 03 con Windows como autoridad, GUID parciales, incertidumbre explícita y política sintética separada. |
| D118 | Ejecutable principal gwinnome.exe con Inspector de sesión bilingüe y accesible. |
| D119 | Win32, Direct2D y DirectWrite con fallback nativo en el Inspector. Renderer de Overview pendiente. |
| D120 | Reutilización selectiva 01A–03. Gestos directos, atajos globales, AppBar, WGC, mutaciones y API privadas excluidos. |
| D121 | Diagnóstico acotado, inicio y modo seguros, salida convencional y recuperación independiente, sin procesos residentes. |
| D122 | Preservar experimentos y regresiones. Extracción solo en límites reales. |
| D123 | Contratos tipados internos. ABI pública y runtime de plugins pendientes. |
| D124 | Incrementos integrados en el mismo ejecutable. |
| D125 | K01–K14, replay portable, pruebas Windows dirigidas y recorrido físico compacto. |
| D126 | Presupuestos históricos intactos. Medir el incremento antes de optimizaciones complejas. |
| D127 | ADR 0007, 0008, 0013 y 0015 Proposed durante 04. |
| D128 | Documentación, evidencias y commits locales descriptivos en main bajo D12. |
| D129 | Autorización expresa e independiente para implementar y validar 04, satisfecha por el mandato. |

[D01–D104](../PROJECT_CONTEXT.md) conservan sus alcances. Este mandato inicial autorizó diseño,
implementación, integración, compilación, pruebas y documentación de 04 y
commits locales en main. El mandato exigió auditoría independiente de ChatGPT
y aprobación expresa de Renato para el cierre. Push, release, cambios de licencia/visibilidad,
ramas/worktrees, mutaciones externas y fases posteriores quedan fuera del mandato.

## Cierre formal del 28 de diciembre de 2026

Tras la auditoría independiente de ChatGPT sobre
`7c8165dc2b527ab29ded269d609c70a532bad56d`, Renato comunicó la siguiente autorización.

> POr el momento apruebo y autorizo TODO para cerrar fase 04

La tabla formaliza el [cierre](PHASE_04_CLOSURE.md) bajo esa autorización
general. Los identificadores registran el alcance del dictamen y de esta
formalización. D01–D129 conservan su alcance.

| Decisión | Alcance de formalización |
|---|---|
| D130 | Cerrar **PHASE 04 — ACCEPTED WITH LIMITATIONS** en su alcance integrado y observacional. |
| D131 | Registrar K01–K14 definitivos, 5 PASS, 7 PASS WITH LIMITATIONS, 2 REVIEW y 0 FAIL. Preservar oráculos, matriz histórica y límites. K09 y K14 conservan REVIEW. |
| D132 | Aceptar ADR 0019 exclusivamente para la arquitectura integrada y observacional de Fase 04 acreditada. |
| D133 | Mantener 0007, 0008, 0013 y 0015 Proposed. Conservar 0002, 0011 y 0012 bajo D109, ADR 0006 en el alcance experimental de 03 y los demás Accepted en su alcance histórico. |
| D134 | Aceptar de forma limitada el aislamiento funcional del proveedor y la recuperación independiente observada. Conservar la diferencia entre plazo lógico, cancelación física, terminación de emergencia y salida limpia. El bloqueo COM nativo indefinido sigue NOT MEASURED. |
| D135 | Preservar D22, D44, D25, D26, REVIEW general de G12, FAIL histórico de C04, W02/W08 y los riesgos, pendientes y límites de compatibilidad del dictamen. Mantener Nivel 1, usuario estándar, Explorer y DWM activos, autoridad de Windows e identidades observacionales. |
| D136 | Conservar Core y `gwinnome.exe` como fundamento reutilizable para incrementos expresamente autorizados, dentro de sus capacidades acreditadas y con sus barreras vigentes. |
| D137 | Mantener el desarrollo incremental y la validación proporcionada bajo D79 y D103. Reutilizar evidencia pertinente y reservar nuevas mediciones para necesidades demostradas de incrementos autorizados. |
| D138 | Formalizar exclusivamente el cierre documental mediante commit local en `main`. Fase 05 y posteriores, cambios de código, pushes y releases quedan fuera de esta autorización. |
