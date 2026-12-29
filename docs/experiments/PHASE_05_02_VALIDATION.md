# 05.2 · matriz dirigida y límites

[Oráculos previos](PHASE_05_02_TEST_PROTOCOL.md) · [Resultados](PHASE_05_02_RESULTS.md) · [Guía física](PHASE_05_02_MANUAL.md)

Los resultados corresponden a los subcasos y a sus oráculos. El dictamen de 05.1 y el REVIEW de O12 se conservan.

| Caso | Verificación de 05.2 | Pendiente |
|---|---|---|
| O01 | PASS dirigido. Binario integrado, entrada por Inspector, mismo inventario, modo ordinario con placeholders y vuelta con Escape. Real HWND de fixtures de usuario estándar. | Recorrido de aplicaciones cotidianas y opt-in por Renato. |
| O02 | PASS portable y dirigido. Generaciones, inventario, topología y token rechazados si obsoletos. Destrucción y recreación renuevan la instancia. | Reutilización idéntica sin señal sigue siendo indistinguible durante la ventana de carrera. |
| O03 | PASS para ajuste dentro del destino en píxeles, fuentes horizontales/verticales de política y resize sin registro adicional. | Observación óptica de ambos formatos, texto y composición durante resize. |
| O04 | PASS dirigido para cierre, minimización y restauración de fuente mediante Windows, minimización del Overview y cambio de página. Cero activos e inciertos al cerrar. | La desaparición visual se confirma por separado. |
| O05 | PASS de relación DWM para fuentes fixture, placeholder protegido y fallback ante fallo de registro simulado. Política portable para afinidad desconocida. | REVIEW óptico para imagen actualizada, contenido de terceros y orden de capas. Fallo DWM ajeno al simulado sin medir. |
| O06 | PASS de destino propio, geometría PMv2 y barrera simulada de topología. | DPI mixto, hot-plug y desplazamiento físico pendientes. |
| O07 | PASS dirigido para clic de contenido, selección, salida y regresión de teclado/Tab. | Recorrido óptico y teclado físico de la variante DWM. |
| O08 | PASS de nombres y foco posible mediante UIA en footer y salida. Etiquetas y borde excluidos del rectángulo DWM por diseño. | Narrador, contraste, legibilidad y orden de capas observados permanecen REVIEW. |
| O09 | PASS dirigido con proveedor COM simulado no disponible. Invalidación de desktop switch revisada en código. | Cambio real de escritorio durante DWM pendiente. |
| O10 | PASS de Core authority y del flujo propio de selección. Inspección del adaptador y prueba sin operar las fuentes. | Capacidad externa sigue bloqueada bajo D22 y D44. |
| O11 | PASS de retiro al bloqueo, suspensión y topología simulados, retorno sin reapertura, modo seguro en vivo e inicial y fallback. Regresión de recuperación del proceso hijo y supervivencia de Explorer. | Modern Standby, señales físicas de display y fallo persistente real de retirada siguen sin acreditar. |
| O12 | REVIEW con caracterización de 1/5/10/20 enlaces, paginación de 27 fuentes, tiempo interno y recursos de proceso. | GPU, memoria gráfica, wakeups, primera imagen óptica, latencia física, atribución estable y duración prolongada pendientes. |

## Dictamen consolidado

**05.2 · ACCEPTED WITH LIMITATIONS.** Auditoría independiente 16/16 en Debian y Fedora 45 nativo 16/16 complementan los subcasos dirigidos. Renato comunicó un recorrido físico satisfactorio en términos globales. Se conservan los estados y límites de cada fila, incluido O12 REVIEW, y el opt-in experimental. [Cierre](PHASE_05_02_CLOSURE.md) · [Evidencia por entorno](PHASE_05_02_RESULTS.md#evidencia-consolidada-del-cierre).
