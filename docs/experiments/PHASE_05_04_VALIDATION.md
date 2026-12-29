# 05.4 · matriz O01–O12

La matriz amplía [05.3](PHASE_05_03_VALIDATION.md) sin cambiar su dictamen. [Protocolo previo](PHASE_05_04_TEST_PROTOCOL.md) · [Resultados](PHASE_05_04_RESULTS.md) · [Guía de verificación física](PHASE_05_04_MANUAL.md).

| Caso | Cobertura dirigida de 05.4 | Límite conservado |
|---|---|---|
| O01 · Integración | Inicio convencional, indicador de selección y opción experimental en el mismo ejecutable. | Recorrido global satisfactorio comunicado por Renato, con cobertura individual sin desglose. |
| O02 · Identidad | Token obsoleto, contexto de generaciones, continuidad y cierre de fixture. Se exige nueva evaluación y selección. | Destrucción y reuso indistinguibles pueden eludir la huella. D22 sigue vigente. |
| O03 · Presentación | Layout y paginación regresados. El control opt-in usa el pie por monitor. | Óptica, texto ampliado y escalas físicas sin acreditar en 05.4. |
| O04 · Ciclo de vida | Intención de consumo único en pruebas. Caducidad, revocación, salida visible y rollback. | La expiración lógica no termina operaciones externas inexistentes en este incremento. |
| O05 · DWM | Presupuestos, destino propio, transferencia y retirada regresados con el banco Windows. En ambos perfiles, F8 conservó un vínculo, el total de registros y el foreground durante el suplemento. Evaluación separada del proveedor y su plazo. | Cobertura física y retiradas inciertas conservan oráculos propios. |
| O06 · Topología | Sello de topología, cierre coordinado con señal simulada y rescaneo. | Hot-plug, orientación, clonación y DPI físicos se conservan en REVIEW donde falte evidencia. |
| O07 · Entrada | Enter conserva selección local. F8 y el botón experimental emiten una solicitud distinta. Escape y navegación existentes. | Recorrido global satisfactorio, sin desglose de foco cruzado ni teclado. |
| O08 · Accesibilidad | Botón Win32 y nombre UIA en ES/EN. | Narrador, foco anunciado, contrastes y texto ampliado requieren recorrido humano. |
| O09 · Escritorio | El proveedor no disponible y STA ocupado conservan selección, evaluación informativa y salida. Resultados inciertos deniegan la capacidad. | Cambio físico de escritorio y fallos reales tardíos del proveedor requieren evidencia dirigida si se usan operacionalmente. |
| O10 · Autoridad | Política fija de denegación, adaptador sintético separado, comprobación nativa de foco, geometría, visibilidad y estado de fixture, y revisión de binarios. | D22, D153 y D154 vigentes. |
| O11 · Barreras y recuperación | Revocación conjunta con WTS y energía simuladas. Modo seguro, cierre sin esperar STA y recuperación independiente. | **REVIEW** para atribución causal de D44 y K09. Renato comunicó 1→0 durante bloqueo y suspensión. Windows corroboró Sleep. La traza de GWinNOME no se conservó. G12 general REVIEW. |
| O12 · Rendimiento | Muestras monotónicas de intención, política, lectura nativa, revocación, trazado, navegación y cierre. | **REVIEW**. Costes sostenidos, wakeups, latencia física y costes completos de instrumentación sin acreditar. D25 y D26 abiertos. |

El [informe de autoridad](PHASE_05_04_AUTHORITY.md) delimita la revisión futura. Renato [aceptó 05.4 con limitaciones](PHASE_05_04_CLOSURE.md). ADR 0020 sigue Proposed. La comprobación causal de D44 pasa a [05.5-A](PHASE_05_05_OWNER_MANDATE.md).
