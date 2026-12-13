# 01B-R2 · Reconciliación incremental y continuidad de identidad

> **Nota del 13 de diciembre de 2026.** Informe histórico de la entrega. El propietario publicó la [validación final](PHASE_01B_FINAL_VALIDATION.md) en `f54bd56`. El [cierre definitivo](PHASE_01B_CLOSURE.md) recoge B15 R2 PASS WITH LIMITATIONS por D20, R1 FAIL y ADR 0016 Accepted solo para 01B. Las referencias a decisiones pendientes y al estado remoto corresponden al momento del informe.

**13 de diciembre de 2026 · 01B abierta.** La versión medida reduce consultas y renovaciones, y cumple la latencia a N=20 y el reposo prolongado en cada ejecución de referencia. **B15 sigue sin aprobación por los excesos individuales de CPU en reposos cortos.** B15 histórico de R1 permanece FAIL. No hay excepción, política definitiva de salud ni autorización para avanzar.

[Decisiones](PHASE_01B_OWNER_APPROVAL.md) · [Plan](PHASE_01B_R2_PLAN.md) · [Protocolo previo](PHASE_01B_R2_TEST_PROTOCOL.md) · [R1](PHASE_01B_RESULTS.md) · [Diseño](PHASE_01B_WINDOW_EVENTS.md) · [Inventario](evidence/01b/r2/README.md) · [Guía física](PHASE_01B_R2_MANUAL.md)

## Procedencia

Inicio limpio en main con HEAD local, origin/main y ls-remote de GitHub en `a06dee2193cb0b3fc8b198ff1ae5d62ff67c77e1`. El propietario ya había subido R1. Verificados los seis digest históricos y 123 ejecuciones con 55 158 operaciones confirmadas. Se extrajo con git archive el control `5470d7d3ea7afe8a127585c973e2e6788d7e72bc` en un árbol independiente. Las compilaciones nuevas tienen sus propios hashes. El control intacto, la variante instrumentada y los datos históricos se distinguen en las tablas.

| Revisión | Trabajo |
|---|---|
| 0e6419f | D13–D19 y protocolo previo |
| 429e37a | Medición de la ruta completa original antes de optimizar |
| 5c487f9 | Lectura local y escalamiento |
| 57fb884, d873d49 | Evidencia de identidad, V independiente, coalescencia y replay |
| 281dced, 4d360a2 | Corrección de activación y dos pruebas del momento de recibir CREATE |
| **26ed340e10f6c5db0e44e9ba003ee162b6bcbe5d** | Bomba acotada, compilación, CTest y todas las mediciones finales |
| f4d5cf1 | Derivados y lector reproducible |

El commit 9aa2349 introdujo este informe y la guía física. La verificación de cierre con git ls-remote encontró main y HEAD de GitHub en 26ed340. El reflog de origin/main registra una actualización por push a las 11:52:20 UTC−5 durante B16. El agente no ejecutó el push y el registro consultado no identifica al operador. Conservar ese intervalo como posible actividad externa durante estabilidad. Los commits de derivados, informe y esta aclaración quedaron locales al verificarlos. Obtener la punta de entrega con `git log -1 --format=%H -- docs/experiments/PHASE_01B_R2_RESULTS.md`. [Comandos de construcción y repetición](../WINDOWS_DEVELOPMENT.md#01b-r2).

Windows 11 Home 26300.10251 x64, sesión interactiva estándar, i7-11370H, ocho procesadores lógicos y 15,70 GiB visibles. Intel Iris Xe 31.0.101.5333, RTX 3060 Laptop 32.0.15.9649 y adaptador virtual Parsec. Controladores informaron 1920 × 1080 a 144 y 179 Hz, alimentación de red y batería al 99 % al comenzar las series. RAM inicial, horas locales UTC−5, versiones y SHA-256 por [manifiesto](evidence/01b/r2/manifests.csv). PMv2, DPI físico, actividad ajena, temperatura, uso continuo de red eléctrica y panel efectivo sin control experimental. Sin elevar, sin ETW ni medición de wakeups. Se conservaron aplicaciones y políticas del equipo.

MSVC 19.44.35230 v143 14.44.35207, CMake/CTest 3.31.6-msvc6, SDK 10.0.26100.0, C++20, preset windows-x64-release. Dumpbin confirmó AMD64. Release **18/18** en 31,32 s y Debug **18/18** en 32,37 s, incluidas las ocho pruebas previas de 01A, las seis de 01B y cuatro adicionales. También se ejecutó window_state_tests sin filtro. El mismo código de 26ed340 pasó 13/13 pruebas portables en 0,28 s con el preset fedora-release en Fedora Linux 35 (imagen de contenedor en WSL), GCC 11.3.1 y CMake/CTest 3.28.3. No hubo prueba en Fedora físico. SHA-256 Release del observador `DD48DC5578E9C52E4656EC73B5FC971A7B8502C91AF9538282232EABE11D213F` y fixture `8B898B432EEB9461A40C0CA7EE117085D469C58FE2DBF3F91EA761800E48EA3C`.

Las siete series principales completas de R2 suman 124 ejecuciones incluidas 35 stock y 57 158 operaciones confirmadas. Se añaden 20 controles R1 contemporáneos, 6 perfiles R1 instrumentados, 6 perfiles R2, 4 intervalos exploratorios y 2 ejecuciones terminadas de una serie parcial. [Resultados individuales](evidence/01b/r2/runs.csv). El lector histórico y el nuevo coincidieron en los campos contrastados de 143 lanzamientos de Matrix, Idle, Lifecycle, Overflow, Cycles y Soak, incluidos emparejamiento, CPU, percentiles de parejas y convergencia. No se excluyeron extremos por su valor.

## Investigación y correcciones

En R1, las primeras publicaciones de las 398 etiquetas renovadas se produjeron en lotes de CREATE sin etiqueta y la renovación coincidió con CREATE de la fila ya publicada. El dato no identifica la ventana que provocó el primer evento. Identidad y correlación permanecen separadas. La coincidencia de HWND, PID, TID, nacimiento del proceso y clase no permite descartar una recreación.

| Serie de 1000 ciclos con permanencia | Etiquetas publicadas | Identidades sucesivas | Renovaciones | Observación |
|---|---:|---:|---:|---|
| R1 histórica | 1000 | 1398 | 398 | Barrera posterior a una publicación |
| [d873d49](evidence/01b/r2/preliminary/d873d49/runs.csv) | 1000 | 1983 | 983 | La ruta local por sí sola empeoró continuidad |
| [281dced](evidence/01b/r2/preliminary/281dced/runs.csv) | 1000 | 1985 | 985 | 998 consultas PM_NOREMOVE antes del recorrido, cero grupos unidos |
| [4d360a2](evidence/01b/r2/preliminary/4d360a2/runs.csv) | 990 | 1905 | 915 | 990 consultas al final, cero grupos unidos. Diez vidas sin publicación |
| [26ed340](evidence/01b/r2/continuity.csv) | 1000 | 1002 | 2 | 998 oportunidades y 985 grupos unidos por bomba PM_REMOVE |

La última revisión permite procesar hasta ocho mensajes pendientes una vez tras descubrir altas por escalamiento. Las señales admitidas antes del commit fuerzan otra lectura autoritativa. Conserva todas las barreras, incluidas las recibidas tras publicar. Las dos renovaciones coincidieron con CREATE. La reducción fue de 396 (99,5 %) con igual cobertura en la serie de permanencia. Ninguna etiqueta compartió token ni tuvo dos filas simultáneas. No se observó reutilización física idéntica controlada. No se usaron tiempos para autorizar continuidad. La diferencia entre ejecuciones no prueba una garantía de entrega de Windows.

En d873d49 hubo 24 de 48 controles de Lifecycle con diferencia global pese a coincidencia sintética, tras la restauración y activación. La primera V carecía de desglose para atribuir el campo exacto. Se amplió la lectura a activación, cambio de foco y minimización/restauración. En 26ed340 los [48 controles](evidence/01b/r2/lifecycle.csv) dieron cero diferencias globales observables. Persisten incógnitas. El modelo conserva una fila por clave y una versión global. El coste de invalidar respuestas ajenas se acepta solo en el PoC. [Matriz de señales y restricciones](PHASE_01B_WINDOW_EVENTS.md) · [ADR 0016, Proposed](../adr/0016-incremental-observation.md).

### Coste de las etapas

Dos perfiles A por revisión con trazas detalladas y N=20, sin V ni presentación. Totales en ms QPC inclusivos de todo el proceso, incluida ráfaga. No sumar etapas anidadas. [Llamadas, distribuciones y máximos](evidence/01b/r2/stages.csv) · [Consultas por atributo](evidence/01b/r2/queries.csv).

| Medida | R1 instrumentada | R2 |
|---|---:|---:|
| Lotes / recorridos completos / pertenencia | 157 / 157 / 0 | 593 / 6 / 72 |
| Filas inspeccionadas / consultas y operaciones nativas contadas | 69 009 / 1 162 936 | 3253 / 56 117 |
| Recepción y filtro / bomba | 15,664 / 57,520 | 41,532 / 166,791 |
| Cola acumulada por grupo / clasificación | 466,780 / 0,520 | 189,489 / 15,486 |
| Reconciliación / media por lote | 2079,736 / 13,247 | 789,990 / 1,332 |
| inspectDesktop / EnumWindows completo / pertenencia | 2030,257 / 85,026 / 0 | 379,596 / 4,164 / 28,277 |
| inspect / identidad inicial | 1932,137 / 635,589 | 726,584 / 65,288 |
| OpenProcess / GetProcessTimes / cierre | 418,440 / 160,547 / 27,657 | 44,738 / 14,374 / 3,032 |
| DWM / diferencias / apply | 5,810 / 23,739 / 17,396 | 0,888 / 0,801 / 1,731 |
| Commit de versión / record / flush | 0,009 / 30,666 / 10,860 | 0,054 / 152,469 / 36,511 |
| Desde T3 hasta terminar trabajo del lote antes de exportar perfil | 37,275 | 153,412 |

En R1 inspect acumuló 92,9 % del tiempo de reconcile. Abrir procesos fue la mayor subconsulta cronometrada. El mapa y DWM tuvieron participaciones inferiores. No puede atribuirse el pico histórico 20-A-1 a una API individual. Las inspecciones bajaron 95,3 % y las consultas contadas 95,2 %. El coste medio por inspección subió de 28 a 223 µs en estos perfiles con cargas distintas. La reconciliación más larga R2 alcanzó 209,773 ms en la versión 2 del segundo perfil, fuera de la carga normal correlacionada. La telemetría acumulada aumentó al publicar más veces. Se mantuvo el registro síncrono detallado para comparar. La modalidad mínima R2 consumió 24,696 ms en 310 llamadas a record. No hay evidencia que justifique un trabajador permanente.

Con el perfil temporal apagado y encendido, 120 parejas por condición, p50/p95 internos R1 de 6,8051/9,7284 y 6,8281/9,7937 ms. R2 dio 0,2509/0,5800 y 0,2575/0,6985 ms. El incremento observado de p95 R2 fue 0,1185 ms. Los contadores básicos permanecen activos. Dos repeticiones no aíslan el coste causal. En diagnóstico interactivo R2, render acumuló 1690,232 ms en 159 llamadas y V 2493,506 ms en 75, con máximo de 1410,562 ms en V. Se emitieron 50 operaciones normales de las 60 nominales, 49 emparejadas. En R1 instrumentada fueron 60/60, 463,333 ms de render y 181,409 ms de V. Cambiaron el oráculo y la actividad externa. Este retroceso exige seguimiento. No se midió realimentación atribuible al EDIT ni se observó foco propio automático.

## B15 · Comparación de referencia

Matrix conserva 90 ejecuciones R2 y 10 controles adicionales de R1 a N=20. Idle conserva 15 ejecuciones R2 y 10 controles R1. Stock compartido. Orden impar R1A, A, stock, R1B y B, invertido en las pares. El resto de tamaños rota stock/A/B. Mismo colector, trazas detalladas y sin V. Valores históricos siempre separados. [Distribuciones completas](evidence/01b/r2/latency.csv) · [Diferencias absolutas y relativas](evidence/01b/r2/comparison.csv).

| N=20, cinco procesos por celda | R1 control A | R2 A | R1 control B | R2 B |
|---|---:|---:|---:|---:|
| Lecturas completas | 402 | 22 | 413 | 37 |
| Recorridos adicionales de pertenencia | 0 | 206 | 0 | 158 |
| Lotes incrementales / escalamientos | 0 / 0 | 1522 / 9 | 0 / 0 | 1286 / 7 |
| Filas inspeccionadas / consultas contadas | sin sonda | 11 285 / 193 552 | sin sonda | 17 870 / 304 177 |
| Eventos admitidos, ensayo completo | 1828 | 1864 | 1830 | 1836 |
| Parejas válidas / operaciones normales | 300/300 | 300/300 | 300/300 | 300/300 |
| Grupos válidos / recibidos en actividad | 308/308 | 315/315 | 307/307 | 306/306 |
| p95 interno parejas, ms | 13,7851 | 0,7473 | 11,6776 | 0,8390 |
| CPU activa mediana, % | 0,93818 | 0,15613 | 1,05414 | 0,07832 |
| CPU Idle mediana / máxima, % | 0,01371 / 0,02484 | 0,00196 / 0,01046 | 0,03329 / 0,03595 | 0,02026 / 0,02611 |

Incluyendo pertenencia, las llamadas EnumWindows del modelo bajaron 43,3 % en A y 52,8 % en B. El p95 de parejas se redujo 13,0378 ms (94,6 %) y 10,8386 ms (92,8 %). CPU activa mediana bajó 0,78205 y 0,97582 puntos. En Idle la reducción mediana fue de 0,01175 y 0,01303 puntos. Los controles R1 también cumplieron en esta sesión. No reproducir el fallo de R1 no invalida su resultado histórico.

### Percentiles QPC a N=20

Cada celda contiene p50 / p95 / p99 / máximo en ms. 300 parejas por modo. T0 solicitud, confirmación aparte. En grupos se conserva T1 inicial. T3 corresponde al modelo publicado. La UI, el almacenamiento posterior y la presentación física no están incluidos en T3.

| Métrica | R1 control A | R2 A | R1 control B | R2 B |
|---|---|---|---|---|
| T1−T0 | 3,041 / 4,426 / 5,884 / 8,200 | 3,026 / 4,466 / 5,469 / 6,299 | 2,663 / 4,472 / 5,611 / 24,857 | 2,946 / 4,979 / 5,812 / 31,307 |
| T2−T1 | 0,123 / 0,386 / 0,725 / 0,860 | 0,135 / 0,394 / 0,772 / 0,884 | 0,113 / 0,281 / 0,672 / 0,867 | 0,126 / 0,341 / 0,702 / 0,924 |
| T3−T2 | 8,672 / 13,313 / 16,821 / 22,345 | 0,138 / 0,372 / 0,562 / 0,742 | 8,521 / 11,641 / 14,532 / 16,955 | 0,139 / 0,460 / 0,878 / 11,844 |
| T3−T1 | 8,842 / 13,785 / 17,094 / 22,533 | 0,282 / 0,747 / 0,962 / 1,104 | 8,651 / 11,678 / 14,780 / 17,153 | 0,277 / 0,839 / 1,087 / 12,127 |
| T3−T0 | 11,822 / 17,549 / 23,407 / 26,540 | 3,377 / 5,018 / 6,260 / 6,488 | 11,430 / 15,435 / 18,999 / 31,251 | 3,264 / 5,662 / 9,361 / 31,456 |
| T3−T1 todos los grupos válidos | 8,843 / 14,284 / 20,659 / 28,277 | 0,291 / 0,832 / 1,121 / 2,792 | 8,661 / 12,034 / 15,682 / 20,314 | 0,281 / 0,839 / 1,087 / 12,127 |

| R2 | Parejas p95 / p99 | Todos n | Todos p95 / p99 | Idle CPU % | Idle core-ms/s |
|---|---|---:|---|---:|---:|
| A1 | 0,6772 / 0,9617 | 72 | 1,1208 / 2,7924 | 0,010459 | 0,8367 |
| A2 | 0,7917 / 1,1039 | 61 | 0,9588 / 1,1039 | 0,001961 | 0,1569 |
| A3 | 0,6152 / 0,8461 | 60 | 0,6152 / 0,8461 | 0,005223 | 0,4178 |
| A4 | 0,7473 / 0,9340 | 60 | 0,7473 / 0,9340 | 0,001959 | 0,1567 |
| A5 | 0,6566 / 1,0009 | 62 | 0,6712 / 1,0009 | 0,001307 | 0,1046 |
| B1 | 0,6946 / 12,1267 | 63 | 0,6946 / 12,1267 | 0,017627 | 1,4101 |
| B2 | 0,8732 / 10,0334 | 61 | 0,8732 / 10,0334 | 0,020264 | 1,6211 |
| B3 | 0,7821 / 1,0529 | 60 | 0,7821 / 1,0529 | 0,026113 | 2,0890 |
| B4 | 0,8798 / 1,1042 | 60 | 0,8798 / 1,1042 | 0,024808 | 1,9846 |
| B5 | 0,3997 / 0,8547 | 62 | 0,5250 / 0,8547 | 0,020183 | 1,6147 |

Las latencias corresponden a Matrix y las últimas columnas a procesos Idle independientes del mismo índice. Cada fila tiene 60 parejas. De los 621 grupos admitidos a N=20, 21 sin etiqueta y ninguno degradado en el tramo normal. Siete recepciones LOCATIONCHANGE sin pareja en A y dos en B. Hubo dos publicaciones degradadas fuera de actividad en A y cero en B. Ningún descarte. En Matrix completa R2 se confirmaron 38 880 operaciones, 3599/3600 parejas, 32 655 admisiones, 368 fusiones y 23 publicaciones degradadas. De las 4110 admisiones en actividad hubo 63 grupos inválidos. La recepción de 5-A-1, etiqueta 1, versión 204, quedó degradada. Conservar 167 recepciones de geometría sin pareja. Ningún outlier excluido.

**CPU y límites.** Idle usó 120+300 s, 300–301 muestras R2 y 298,785–299,984 s entre extremos. Todas las ejecuciones largas cumplieron 0,1 %. CPU de sistema mediana stock/A/B de 16,573/16,254/15,418 %. En el tramo corto de seis segundos, nueve de 60 observadores superaron 0,1 %, entre ellos 20-A-2 con 0,1170633 %, seis muestras, 17 eventos y una lectura completa de recuperación en el intervalo. El máximo corto fue 1,05521 % en 5-A-1 con 322 eventos. La resolución y la actividad externa importan. El reposo de calificación prolongado cumple. Para el objetivo de cumplimiento sistemático se conserva el dictamen conservador FAIL por los excesos cortos, sin convertirlos en resultados de 300 s ni conceder excepciones. [Recursos por ejecución](evidence/01b/r2/resources.csv) · [Medianas, mínimos y máximos](evidence/01b/r2/summary.csv).

| Máximos del observador | R1 histórica | R2 series principales | R2 incluyendo diagnóstico |
|---|---:|---:|---:|
| Privado residente, MiB | 1,504 | 1,609 | 2,184 |
| Compromiso privado, MiB | 2,055 | 2,191 | 2,875 |
| Working set, MiB | 10,844 | 11,043 | 16,113 |
| Handles / hilos de proceso | 129 / 5 | 131 / 5 | 182 / 5 |

### Salud exploratoria

Una ejecución por intervalo, N=20, 62 s de reposo con perfil activado. CPU, core-ms/s y admisiones en ese tramo. Resto de contadores del proceso completo. Memoria privada residente y compromiso en bytes.

| B, s | CPU % / core-ms/s | Eventos | Plazos atendidos | Completas / pertenencia | Consultas | Degradadas | Residente / compromiso |
|---:|---|---:|---:|---:|---:|---:|---:|
| 1 | 0,11526 / 9,221 | 12 | 78 | 83 / 41 | 660 085 | 0 | 1 650 688 / 2 260 992 |
| 5 | 0,22093 / 17,674 | 397 | 15 | 76 / 134 | 581 353 | 3 | 1 597 440 / 2 215 936 |
| 10 | 0,04483 / 3,586 | 60 | 7 | 16 / 87 | 131 061 | 0 | 1 597 440 / 2 191 360 |
| 30 | 0,18250 / 14,600 | 374 | 2 | 61 / 191 | 480 640 | 9 | 1 515 520 / 2 117 632 |

Solo 10 s quedó por debajo de 0,1 % en esta exploración. La carga externa desigual impide elegir intervalo. En replay una alteración inmediatamente tras armar salud seguía divergente un ms antes de 1, 5, 10 o 30 s y la lectura completa a vencimiento corrigió la diferencia. La suite interleaved incluye otra señal al vencer y silent prueba por separado pérdida sin más señales a 5 s. Tiempo de recuperación de pérdidas reales, wakeups físicos y garantía ante recreación idéntica silenciosa siguen sin determinar.

## Recuperación y estabilidad

- **B11.** En Brief se confirmaron 1000 altas y 1000 bajas en 25,840 s. Mediana observada de 0,0404 ms de alta confirmada a solicitud de baja y 21,395 ms a la siguiente alta. Cero etiquetas publicadas y 22 lecturas degradadas. Igual falta de cobertura que la serie breve de R1. Cycles duró 49,904 s, con medianas de 28,367 y 13,578 ms frente a las esperas solicitadas de 25 y 10 ms. Hubo diez lecturas degradadas y 49 de 296 controles con diferencia sintética durante el cambio rápido. El control final coincidió. Sin intervalo estable de 500 ms por vida. CPU de observador con auditoría de 6,027 y 3,279 % respectivamente. Pico de 130 handles en ambas. [Cobertura por etiqueta](evidence/01b/r2/continuity.csv).
- **B14.** Capacidad 1, 20 fuentes, 2349 pérdidas, 108 lotes desbordados frente a 2870 y 98 de R1. Desde la última confirmación hasta la primera publicación válida con pérdida procesada y geometría coincidente se midieron en A 6,1304 / 3,1516 / 10,1207 / 7,5304 / 14,6075 ms y en B 8,6004 / 8,5969 / 4,6019 / 5,2677 / 3,6113 ms. Se verificó de forma independiente desde 500 ms, sin diferencias observables ni desconocidos sintéticos en esos diez controles. Máximo peor que los 4,190 ms de R1 y dentro de 500 ms. La pérdida revoca el trabajo pendiente y fuerza lectura completa. La publicación posterior puede haber recuperado ya la validez.
- **Interrupciones.** Dos intentos previos de B14 se detuvieron por el control de RAM libre de 2 GiB. El primero antes de lanzar fuentes y el segundo tras A1 y B1 con convergencias de 11,5839 y 8,2945 ms. Se esperó recuperación de memoria y se inició una serie completa aparte. No se cerraron aplicaciones. Para Matrix, Idle y Soak el recolector solicitó temporalmente actividad de sistema y pantalla al detectar un plan con suspensión a una hora. Se probó la restitución de flags y se conservó el plan.
- **B16.** Carga efectiva 7200,009 s frente a 7200,017 s de R1. B5, 20 fuentes, 7200 movimientos. La última publicación hasta confirmación + 500 ms coincidió con F en los 7200 casos, sin omisiones. Sin V periódica durante recursos. 10 444 admisiones, pico de cola 35/1024, 175 fusiones, 23 lecturas degradadas frente a siete de R1, 1439 plazos de salud, 1774 lecturas completas, 9512 locales, sin desbordamiento, caída ni cambio de sesión. 21 identidades para 20 etiquetas frente a 20 en R1. Una renovación por CREATE, sin transferencia. CPU media de 0,04598 % frente a 0,11675 %. 1441 muestras, separación máxima 5,3254 s.
- **Tendencia.** [Medianas por cuartos](evidence/01b/r2/plateau.csv) de handles 128/128/131/131, hilos 1/1/1/1, residente privado 1 024 000 / 831 488 / 688 128 / 696 320 bytes y compromiso 2 011 136 / 1 990 656 / 2 011 136 / 2 052 096. Última muestra 131 handles, un hilo y 524 288 / 1 986 560 bytes. La cola y los histogramas tienen límites fijos. Sin medición directa de capacidad de los buffers internos de la biblioteca. Tres handles más en la segunda mitad requieren seguimiento. Una ejecución no descarta fugas lentas.
- **B17.** Las 89 ejecuciones principales con observador terminaron con 29 o 31 identidades denegadas en inventario. Se contaron 194 379 denegaciones reiteradas de OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION), código 5, y cero de GetProcessTimes. Falta la hora de creación del proceso. Se conserva la fila con sus atributos observables, sin token fiable ni elegibilidad positiva. Un fallo aislado de acceso no degrada las demás filas. Una lectura inestable o pertenencia incierta sí limita la publicación. En los 89 cierres hubo cero deuda de hooks y WTS, sin errores de muestreo ni pérdidas de traza detectadas por balance de eventos.

## Dictamen por criterio

El estado describe el alcance comprobado del PoC. La participación del propietario en D19 sigue pendiente incluso en casos con evidencia sintética satisfactoria. [Auditoría](evidence/01b/r2/audit.csv) · [Aplicaciones](evidence/01b/r2/apps.csv) · [Datos por ensayo](evidence/01b/r2/runs.csv).

| ID | Estado | Evidencia y límite |
|---|---|---|
| B01 | PASS WITH LIMITATIONS | Replay de carreras y reinicio con cinco fuentes preexistentes en CTest. Verificar ambos órdenes manualmente. |
| B02 | PASS | Seis grupos de ocho, inventario estabilizado sin duplicados. |
| B03 | PASS | Cero fuentes finales, revocación y baja tardía en replay. |
| B04 | PASS | Minimización y restauración con continuidad en 6/6. |
| B05 | PASS | Maximización y restauración en 6/6 con misma instancia. |
| B06 | PASS WITH LIMITATIONS | Replay de foco propio, filtro y NULL. Alt+Tab y ownForeground=1 físicos NOT MEASURED. |
| B07 | PASS | Hide/show conservan la fila y coinciden en 6/6. |
| B08 | PASS WITH LIMITATIONS | Replay 1/2/4, cero y error. Cloaking natural controlado NOT MEASURED. |
| B09 | PASS WITH LIMITATIONS | Ráfagas finales coincidentes en 60/60 con observador, replay intercalado. Arrastre pendiente. |
| B10 | PASS WITH LIMITATIONS | Mezcla real y dependencias en CTest. Agrupación de producto sin decidir. |
| B11 | PASS WITH LIMITATIONS | 1000/1000 con permanencia, 2 renovaciones, cero cruces y duplicados detectados. 0/1000 de vida breve. |
| B12 | PASS | Replay de duplicados, desorden, múltiples recreaciones, cola llena y trabajo antiguo. Cero referencias obsoletas aceptadas en las aserciones. |
| B13 | PASS WITH LIMITATIONS | Reloj inyectado. A puede quedar divergente. La pérdida completa de una recreación idéntica es indistinguible. |
| B14 | PASS | 10/10 con pérdida real procesada, verificación desde 500 ms y máximo de 14,6075 ms. |
| B15 | **FAIL** | Dictamen conservador de cumplimiento sistemático. Latencias normales, memoria y las diez mediciones largas del observador cumplen. Nueve tramos breves de Matrix y tres de Health superan 0,1 %. Sin excepción. |
| B16 | PASS WITH LIMITATIONS | Dos horas efectivas y 7200 coincidencias. Seguimiento de handles, degradaciones y una renovación. |
| B17 | PASS WITH LIMITATIONS | Denegaciones reales, fallo de quinta suscripción con liberación y fallos simulados. |
| B18 | PASS WITH LIMITATIONS | Cierre normal y terminación aislada seguida de relanzamiento en CTest. Sesión y escritorio físicos pendientes. |

## Entrega y puerta siguiente

Las sondas pasivas coincidieron 11/11 en Explorador, Configuración, Terminal, Edge y Administrador de tareas. Bloc de notas, Chrome y Firefox no ofrecieron ventana en esa consulta. No se ejecutaron acciones en aplicaciones personales. No se presume validación de Narrador, teclado, EN/ES, foco propio, cambio de sesión, Inicio o barra de tareas. Ejecutar la [batería física](PHASE_01B_R2_MANUAL.md) sobre la revisión indicada y conservar [manual.csv](evidence/01b/r2/manual.csv). Las verificaciones humanas y la ejecución en Fedora físico quedan pendientes.

Recomiendo conservar la ruta local y las barreras para revisión, investigar los episodios cortos de CPU con cargas externas comparables, el coste del diagnóstico y el escalón de handles antes de adoptar una política. Mantener A y B. Sin aceptación de 01B, sin integración de 01A, sin aprobación de arquitectura de producción ni comienzo de 01C. Cualquier nueva iteración o avance requiere autorización expresa.
