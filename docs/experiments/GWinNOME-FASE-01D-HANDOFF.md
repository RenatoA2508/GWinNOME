# Entrega 01D · ACCEPTED WITH LIMITATIONS

Renato cerró Reversible Explorer Integration el 27 de diciembre de 2026. La revisión validada es `7ca10a0fc1d4e45b91e2b26f77464fc02b52db22`. Al comenzar el cierre, `main` local y remoto coincidían en esa revisión. Los nueve commits de 01D siguen a `0549330`, complemento D46 de 01C para Fedora 44 nativo. [Dictamen formal](PHASE_01D_CLOSURE.md).

La campaña se realizó en la ASUS ROG Strix G16 G614PM_G614PM, Windows 11 Pro 26H2 x64, build 26300.10251, Release y cuenta estándar desechable GWinLab. Fecha local del 27 de diciembre (America/Guayaquil, UTC−05) y registros UTC del 28. El propietario compiló el día anterior en el repositorio principal y transfirió los binarios y una copia de `main` mediante bundle. Trabajar directamente en `main` del repositorio principal. La copia de GWinLab se destinó a la validación.

La TUF F15, Fedora 35 bajo WSL y el árbol `experiment/01d` corresponden a la entrega parcial histórica, con base `0549330` y el `main` de entonces en `e67675f`. D46 en Fedora 44 nativo pertenece a 01C. [Resultados históricos y complemento](PHASE_01D_RESULTS.md).

El ZIP contiene 26 archivos, ocho marcas `.pass` con hash de traza coincidente y ocho registros con salida 0. SHA-256 `62e1fd0e9856ed66b1fb1ca6049fa0ed533086d9e68e6e20093078017d53d1e8`. Se contrastaron los hashes de los tres ejecutables y del asistente conservados en el repositorio principal. El propietario comunicó 5/5 CTest en 2,40 s y las comprobaciones previas de protección y UIA. [Inventario](evidence/01d/README.md) · [Auditoría y herramientas](PHASE_01D_FINAL_VALIDATION.md).

| Caso | Resultado |
|---|---|
| E01 | PASS. Política portable histórica y CTest de la G16 comunicadas. |
| E02 | REVIEW parcial. Comprobaciones previas positivas. Bloqueo o desconexión con reserva activa y barrera interna de Modern Standby pendientes. |
| E03 | PASS. Diez ciclos, 32 DIP en el principal, área secundaria conservada y restitución exacta en 296–328 ms, media 315,5 ms. |
| E04 | PASS funcional. F11 sobre la demo propia, foco en entrada y cambio de orden Z con reserva activa. Trazado incompleto de callbacks reales y llamadas al Shell. |
| E05 | PASS. Caídas verificadas en 359 y 328 ms. Rescate del panel en 563 ms, verificación externa a 829 ms. Timeout del propietario de 5015 ms y restitución en 266 ms tras terminar el hijo. |
| E06 | PASS. Un reinicio manual, 313 ms de indisponibilidad observada, 609 ms hasta reponer la reserva desde la detección del nuevo Shell y 282 ms para verificar la baja por Escape. |
| E07 | PASS en el recorrido ensayado. UIA ES/EN, diez confirmaciones humanas y acceso al recuperador desde Administrador de tareas. |
| E08 | PASS en el intervalo ensayado. CPU acumulada, handles y llamadas al Shell estables durante 60 s. Estabilidad prolongada pendiente. |

## Decisiones y siguiente puerta

[D49–D58 y aceptación final](PHASE_01D_OWNER_APPROVAL.md) aplican al laboratorio. [ADR 0018](../adr/0018-reversible-explorer-integration.md) Accepted solo para la arquitectura experimental de 01D. El [índice ADR](../adr/README.md) conserva 0007, 0008 y 0015 Proposed, 0017 aceptado solo para 01C y 0002, 0011 y 0012 con sus alcances experimentales.

Mantener Nivel 1, panel alternativo, cuenta estándar, recuperación independiente y reversibilidad obligatoria. D01–D58, incluidos D22 y D44, y los límites de 01A–01C siguen vigentes. Se excluyen operaciones directas sobre ventanas ajenas, API privadas no autorizadas, elevación, servicios y arranque automático. Un timeout no cancela una llamada nativa. Cambios externos, bases ambiguas, builds y topologías sin ensayar conservan sus riesgos.

El cierre verificó integridad, cálculos, trazabilidad y enlaces. [Protocolo histórico](PHASE_01D_TEST_PROTOCOL.md) · [Diseño y fuentes](PHASE_01D_DESIGN.md) · [Guía de rescate](PHASE_01D_WINDOWS.md) · [Contexto](../PROJECT_CONTEXT.md). La Fase 02 y las posteriores requieren autorización expresa e independiente de Renato según el [roadmap](../ROADMAP.md).
