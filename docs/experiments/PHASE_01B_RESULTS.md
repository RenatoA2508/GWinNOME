# 01B · Resultados de la implementación inicial

**13 de diciembre de 2026 · PoC abierto. B15 FAIL.** El escritor recuperó el inventario sintético tras las ráfagas controladas. No se demostró continuidad universal de identidad ni cumplimiento sistemático de CPU y latencia. Se necesita revisión física y decisión expresa del propietario. [Autorización](PHASE_01B_OWNER_APPROVAL.md) · [Diseño y contratos](PHASE_01B_WINDOW_EVENTS.md) · [Protocolo](PHASE_01B_TEST_PROTOCOL.md) · [Evidencia](evidence/01b/README.md) · [Comandos](../WINDOWS_DEVELOPMENT.md)

## Procedencia y verificación

Árbol limpio inicial, main y remoto `1e10c8688715a779c958f229919290f4dc8810f5`. Cierre documental `bdc51f3`. Protocolo previo `1395281`. Primera serie `c8b30f3`, corrección `ebe52df`, sonda y lector `310871a`. Las seis series finales usan `5470d7d3ea7afe8a127585c973e2e6788d7e72bc`. Las compilaciones y CTest se ejecutaron sobre esos mismos archivos de código y pruebas antes de registrar sus commits. Cambios documentales separados. Series locales del 12 al 13 de diciembre, hora de Ecuador.

Windows 11 Home x64 26H2 26300.10251, usuario interactivo sin elevación. Core i7-11370H, 8 procesadores lógicos, RAM visible 15,70 GiB. Al inicio, alimentación de red, Turbo, batería al 99 %. Intel Iris Xe 31.0.101.5333 y RTX 3060 Laptop 32.0.15.9649, modos 1920 × 1080 a 144 y 179 Hz informados por controlador, adaptador virtual Parsec detectado. PMv2 en los procesos. Sin certificación física de DPI, refresco, temperatura, alimentación continua, aislamiento de carga o versiones de aplicaciones. No extrapolar a otros equipos. WPR, WPA y Get-Counter disponibles. Sin ETW, medición de wakeups ni elevación. Las variaciones de actividad de escritorio afectan la comparación.

- VS 2022 v143 14.44.35207, MSVC 19.44.35230 x64, SDK 10.0.26100.0, CMake y CTest 3.31.6-msvc6. Compilación Release y Debug con preset windows-x64-release en árboles separados `out/01b-final-Release` y `out/01b-final-Debug`. [Comandos exactos](../WINDOWS_DEVELOPMENT.md#fase-01b--compilar-y-verificar). Primera versión en `out/01b-Release`. dumpbin /headers y /dependents comprobaron AMD64 en ambos programas Release y dependencias del sistema y runtime de MSVC.
- CTest Release **14/14** en 29,73 s y Debug **14/14** en 30,18 s. Las ocho de 01A pasaron en ambos casos (geometry, eligibility, lifecycle, partial, native_faults, Fixtures, Stability, Metrics). Las seis de 01B cubren identity, lifecycle, overflow, recovery, silent y windows. También se ejecutó window_state_tests.exe sin argumentos en ambas configuraciones. No se detectaron regresiones en las suites ejecutadas. Fedora físico pendiente. No se repitió la matriz óptica de 01A.
- Se ejecutaron Smoke, Lifecycle, Overflow, Cycles, Matrix, Idle y Soak con el [lanzador](../../scripts/Measure-GWinNOME01B.ps1). Se contrastaron sus CSV con el [lector](../../scripts/Read-GWinNOME01B.ps1) y recálculos locales de control. La [sonda](../../scripts/Test-GWinNOME01BApps.ps1) comparó Explorer, Configuración, Windows Terminal y Edge en 11 lecturas por destino, 44 coincidencias sin diferencias ni campos requeridos desconocidos en esas sondas. Bloc de notas y Administrador de tareas sin ventana abierta en la consulta. Pendientes operaciones humanas en las seis aplicaciones, foco propio, comprobación accesible/visual y sesión real.

## Incidencias conservadas

El primer lanzamiento Lifecycle se detuvo antes de arrancar las aplicaciones al validar 8 contra los tamaños de rendimiento. `c8b30f3` separó ambas listas. En la serie inicial, 8-A-3 perdió continuidad en la segunda restauración pese a coincidir el estado. La versión 14 había marcado las 421 filas desconocidas ante una lectura inestable. El escritor posterior conserva las huellas revalidadas no afectadas cuando la enumeración completa permite aislar una fila. La prueba recovery reproduce el fallo de una fila ajena. Se repitieron los seis casos en Windows.

En la primera serie de 1000 pares con baja inmediata no se publicó ninguna etiqueta durante su vida. Esa serie produjo 992 lecturas degradadas y terminó sin fuentes. En la primera matriz de 90 ensayos se confirmaron 38 880 operaciones y se emparejaron 3600 movimientos normales. Hubo trabajo concurrente de desarrollo y compilación en parte de esa matriz. No se combina con la serie final. B14 preliminar dio 1,8022–6,3305 ms en diez ensayos. Se repitieron ciclos, desbordamiento y matriz con la revisión final. No se relajaron los objetivos.

## Matriz de aceptación experimental

El dictamen por fila se limita a la evidencia indicada. T identifica replay determinista, F el fixture, E registros, V auditoría independiente y R muestras de recursos. Los resultados simulados no certifican comportamiento físico. [Resumen por ejecución](evidence/01b/runs.csv).

| ID | Estado | Evidencia y límite |
|---|---|---|
| B01 | PASS WITH LIMITATIONS | T inyecta llegada durante la lectura. CTest windows compara cinco fuentes preexistentes tras relanzar y altas posteriores en otra secuencia. Sin prueba de atomicidad. |
| B02 | PASS | F/E/V, 6 grupos de 8, presentes tras estabilización sin duplicados activos. |
| B03 | PASS | F/E/V, al terminar los seis grupos, cero fuentes y cero diferencias en la última auditoría. T rechaza referencias retiradas. |
| B04 | PASS | F/E/V, minimizar y restaurar con la misma instancia en 6/6. |
| B05 | PASS | F/E/V, maximizar y restaurar con continuidad 6/6 después de corregir la regresión. |
| B06 | PASS WITH LIMITATIONS | 14 señales FOREGROUND en Lifecycle, contraste global y NULL inyectado. Los arranques EN/ES y un lanzamiento interactivo adicional registraron ownForeground=0. Alternancia con foco propio NOT MEASURED. |
| B07 | PASS | F/E/V, hide/show 6/6, fila oculta conservada. |
| B08 | PASS WITH LIMITATIONS | T con 1/2/4, cero y desconocido. E registró 21 CLOAKED y 12 UNCLOAKED en Matrix, sin atribuirlos a la fuente de prueba. Transición física controlada NOT MEASURED. |
| B09 | PASS WITH LIMITATIONS | F/E, geometría final de ráfaga coincidente en 60/60 ejecuciones con observador. Sin MOVESIZESTART/END en el movimiento programático. Arrastre manual pendiente. |
| B10 | PASS WITH LIMITATIONS | F/E/V, normales, estática, oculta, icónica, maximizada, propiedad, diálogo y herramienta. CTest verifica propietario y motivo de herramienta. Sin política definitiva de agrupación. |
| B11 | PASS WITH LIMITATIONS | F/E, 1000/1000 altas y bajas confirmadas y etiquetas publicadas en la repetición con permanencia. 398 renovaciones conservadoras adicionales. T ejercita 1000 reutilizaciones de la misma huella. Reutilización física idéntica no acreditada. |
| B12 | PASS | T, duplicados, orden inverso, baja tardía, cambios de huella y resultados obsoletos rechazados. |
| B13 | PASS WITH LIMITATIONS | T, un desvío tras omitir geometría, A sin trabajo hasta otra señal, B corrige a 5 s de reloj inyectado. Recreación idéntica sin señales indetectable. Pérdida silenciosa real no cuantificable con estos datos. |
| B14 | PASS | F/E/V, 10/10 con capacidad 1 y desbordamiento real, todos por debajo de 500 ms. T con desbordamientos durante reconciliación. |
| B15 | **FAIL** | Una ejecución A excedió p95 y p99 normales y dos A superaron CPU de reposo prolongado. Memoria dentro del objetivo. Véanse las series inferiores. |
| B16 | PASS | F/E/R, 7200,017 s de carga, 7200 movimientos, sin caída ni crecimiento sostenido en la segunda mitad. Un equipo y modo B. |
| B17 | PASS WITH LIMITATIONS | T y CTest windows, fallo simulado en el quinto hook tras cuatro altas reales, código de prueba 1223 y deuda cero. Denegaciones reales de identidad. Otros fallos y cambio de sesión simulados. |
| B18 | PASS WITH LIMITATIONS | CTest windows terminó abruptamente un observador de prueba y recuperó cinco fuentes en otro. Cero deuda en cierres normales. Falta verificación manual del escritorio. |

## Consistencia y latencia

En Lifecycle, 138 operaciones confirmadas y 48 puntos de control (estado inicial más siete cambios por ejecución) sin diferencias a partir de 500 ms. Se observaron tres auditorías con diferencias transitorias entre 276. Se comprobó la misma instancia de la primera fuente en los ocho puntos de cada serie. En Cycles, 99 de 293 auditorías detectaron diferencias sintéticas durante el cambio rápido. No hay intervalo de estabilización por alta de 25 ms. Al final hubo cero diferencias. Se publicaron **1398 instancias sucesivas para 1000 etiquetas**. En 398 etiquetas la primera publicación precedió a un CREATE recibido para esa fuente. La barrera renovó la identidad una vez. No se transfirió una instancia lógica entre etiquetas ni se publicaron dos filas para una etiqueta en la misma versión. Esta pérdida de continuidad impide recomendar selección persistente sin revisión. No equiparar ausencia de transferencias detectadas a garantía universal.

La cola de B14 descartó 2870 eventos en 98 lotes desbordados. En 5 repeticiones A el tiempo desde la última confirmación hasta publicación coincidente tuvo mínimo/mediana/máximo de 2,129/3,189/4,190 ms. En 5 B fue 2,320/3,200/3,710 ms. Verificación sintética independiente a partir de 500 ms. Hubo 11 auditorías con diferencia sintética transitoria entre 300. Las columnas before/after del proveedor no sustituyen esa segunda lectura.

En Matrix (N de 1 a 100, cinco lanzamientos por condición) hubo 38 880 operaciones confirmadas incluidas las de stock, 34 813 eventos admitidos, 1372 agrupaciones, pico 186 de 1024, cero descartes detectados y 119 lecturas degradadas. De 3600 operaciones normales con observador se emparejaron 3599. En 10-A-3 la décima operación recibió LOCATIONCHANGE pero la versión 48 fue degradada. Quedaron además 527 recepciones de geometría sin pareja en los intervalos normales, incluidas otras fuentes. No contarlas como operaciones perdidas. Las 60 ejecuciones con observador terminaron sin deuda y con última diferencia interna cero. En las seis series finales hubo 88 cierres normales del observador con hooks y WTS liberados. Entre 29 y 31 filas denegadas en los cortes finales. Estas filas siguen en inventario sin token fiable.

[Latencias por cantidad](evidence/01b/latency.csv) · [Percentiles internos por ejecución](evidence/01b/internal-by-run.csv). N=20 en Matrix, 300 parejas por modo, ms QPC desde solicitud, percentil de rango superior. T3 señala publicación del modelo, sin equivalencia óptica.

| Intervalo | A p50 / p95 / p99 / máx | B p50 / p95 / p99 / máx |
|---|---|---|
| T1−T0 entrega | 2,110 / 15,417 / 56,892 / 193,988 | 1,926 / 3,338 / 8,506 / 51,529 |
| T2−T1 cola | 0,097 / 0,304 / 0,695 / 0,735 | 0,105 / 0,300 / 0,705 / 1,343 |
| T3−T2 procesamiento | 6,265 / 29,086 / 74,884 / 116,482 | 5,801 / 10,563 / 15,296 / 21,844 |
| T3−T1 interna | 6,431 / 29,390 / 75,579 / 116,492 | 5,925 / 10,651 / 15,348 / 21,872 |
| T3−T0 observable | 8,557 / 46,086 / 119,386 / 269,567 | 7,818 / 14,144 / 21,519 / 61,977 |

Los agregados internos de las parejas cumplen, pero en 20-A-1 (60 muestras) p95 **75,579** y p99 **116,492** exceden 50 y 100 ms. El peor intervalo se concentró en el procesamiento. La causa exacta permanece abierta. El dictamen conservador retiene el incumplimiento por ejecución. No se deduce superioridad causal de B.

Al ampliar la comprobación a [todos los eventos admitidos](evidence/01b/all-events.csv) en los tramos normales de Matrix a N=20, incluso sin etiqueta, el incumplimiento también aparece en el agregado A. Por grupo de evento se usa la primera recepción. A recibió 616 eventos en 551 grupos, 5 con publicación degradada. Los 546 válidos dieron p50/p95/p99/máximo de 7,562/**67,049**/79,653/301,299 ms. B recibió 434 en 412 grupos, 12 degradados. Los 400 válidos dieron 6,495/13,727/19,173/55,661 ms. No asignar T0 del fixture a eventos ajenos.

## Coste y estabilidad

[Resumen por rol y tramo](evidence/01b/resources.csv) · [Cuartos de estabilidad](evidence/01b/plateau.csv). En Idle hubo cinco ejecuciones de 20 ventanas por condición, 120 s de estabilización y 300 s de muestreo. 300 muestras de observador por ejecución y entre 298,807 y 299,138 s efectivos entre extremos. CPU normalizada al equipo. Medianas por rol en %.

| Condición de reposo largo | Sistema | Fixture | Recolector | Observador | Observador core-ms/s |
|---|---:|---:|---:|---:|---:|
| Stock | 14,295 | 0,000 | 0,1224 | N/A | N/A |
| A | 16,253 | 0,000 | 0,1678 | 0,0620 | 4,962 |
| B | 14,395 | 0,000 | 0,1691 | 0,0379 | 3,030 |

- A registró 0,06203 / **0,13842** / 0,00914 / 0,01045 / **0,10971** %. En las dos excepciones al límite de 0,1 % entraron 609 y 499 eventos durante el reposo del fixture. B dio 0,04245 / 0,02090 / 0,02677 / 0,03788 / 0,08497 %. La actividad de otras ventanas difirió. El tiempo de CPU del sistema incluye otros procesos. Un cero a la resolución del contador no demuestra coste nulo.
- En la matriz corta N=20, las medianas A/B fueron 0,2742/0,2722 % en reposo, 1,0171/0,9358 % en actividad y 1,5623/1,1819 % en el intervalo que rodea la ráfaga. La resolución de un segundo incluye actividad adyacente. Los tramos de reposo y actividad configurados a cero en Overflow carecen de medición de CPU.
- Máximos muestreados del observador entre series de 01B finales, 1 576 960 bytes privados residentes (1,504 MiB) y 2 154 496 comprometidos (2,055 MiB), inferiores a 20 y 32 MiB. Working set total máximo 11 370 496 bytes. Hasta 129 handles y 5 hilos de proceso, sin trabajadores de aplicación adicionales.
- B16, 1441 muestras de observador, 127 handles constantes, 1–4 hilos. Medianas privadas residentes por cuarto de 1 081 344, 1 110 016, 1 110 016 y 1 110 016 bytes. Compromiso mediano estable en 2 039 808 bytes en los tres últimos cuartos. CPU media 0,11675 % durante actividad de un movimiento/s. F y E coincidieron en posición, modo y visibilidad a 500 ms para 7200 operaciones. Una identidad por fuente, 7 lecturas degradadas, sin pérdidas detectadas ni caídas. No se ejecutó auditoría periódica en esta medición de recursos.

## Handoff al propietario

Mantener 01B abierta. Conservar los fallos de B15, la renovación conservadora de B11 y las diferencias de cobertura. Revisar el coste de releer todo el inventario por lote y definir si se autoriza otra iteración experimental para reducirlo y estudiar continuidad. Antes de aceptar quedan la [hoja física](../WINDOWS_DEVELOPMENT.md#comprobación-física-del-propietario), controles EN/ES por teclado y accesibilidad, foco propio, aplicaciones restantes, cloak cuando sea observable, fronteras de sesión y Fedora. No activar más permisos ni integrar el proveedor de 01A. Los objetivos originales permanecen vigentes. No se autorizó 01C ni ninguna fase posterior.
