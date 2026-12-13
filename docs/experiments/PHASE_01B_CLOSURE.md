# 01B · Cierre formal de Window Events and State

**Aprobación del propietario · 13 de diciembre de 2026**

## Resumen ejecutivo

**Phase 01B — ACCEPTED WITH LIMITATIONS.** El propietario acepta el experimento de observación de ventanas de solo lectura. De los 18 criterios, 4 reciben PASS y 14 PASS WITH LIMITATIONS. Hay 0 bloqueantes confirmados en el alcance evaluado. La aceptación conserva los excesos breves de CPU, la cobertura física parcial y los límites de identidad.

**Phase 01C — AUTHORIZED, NOT STARTED.** D28 reserva el inicio efectivo para un prompt independiente del propietario en otro chat. Las fases posteriores carecen de autorización.

Este es el registro histórico permanente del cierre y el punto de referencia para futuras conversaciones. El mandato se limita a documentar la decisión sobre la [auditoría publicada](PHASE_01B_FINAL_VALIDATION.md) y la [propuesta original](PHASE_01B_CLOSURE_PROPOSAL.md). Se conservan los protocolos, las muestras y los dictámenes emitidos en cada entrega. No se repitieron ensayos ni se modificó el código.

## Decisiones del propietario

El [registro D01–D28](PHASE_01B_OWNER_APPROVAL.md) conserva D01–D19. El propietario aprobó expresamente las nueve decisiones siguientes.

| ID | Estado | Resolución y alcance |
|---|---|---|
| D20 | APROBADO | B15 R2 recibe PASS WITH LIMITATIONS al calificar CPU con Idle prolongado según el protocolo previo. Se mantienen D10, D16 y el FAIL de R1. |
| D21 | APROBADO | La cobertura parcial de D19 basta para 01B. Se aceptan las excepciones físicas detalladas abajo y se mantienen las filas NOT MEASURED. |
| D22 | APROBADO | Aceptar en observación de solo lectura la reconciliación por grupos afectados, recuperación autoritativa, escritor único, versión global, barreras e invalidación de referencias obsoletas. A y B siguen siendo variantes experimentales. |
| D23 | APROBADO | Aceptar ADR 0016 exclusivamente para el alcance validado de 01B. Se mantienen abiertas las decisiones de producción. |
| D24 | APROBADO | Aceptar los límites de observabilidad e identidad. Ante incertidumbre se conserva la invalidación conservadora, incluida la caducidad por sesión. |
| D25 | APROBADO | Trasladar a integración el seguimiento de handles, publicaciones degradadas y renovaciones adicionales. |
| D26 | APROBADO | Diferir el estudio del renderizado del monitor, auditoría, telemetría, interferencia con el bucle de mensajes y wakeups físicos. |
| D27 | APROBADO | Cerrar formalmente 01B con sus limitaciones y excepciones de cobertura. Sin 01B-R3. |
| D28 | APROBADO | Autorizar la futura investigación, diseño, implementación y validación experimental de 01C — Keyboard and Gesture Integration. Ejecución pendiente del prompt independiente. |

## Revisiones y procedencia

| Registro | Revisión | Uso |
|---|---|---|
| [R1 histórica](PHASE_01B_RESULTS.md) | `5470d7d3ea7afe8a127585c973e2e6788d7e72bc` | Código de las seis series finales de R1. |
| [R2 medida](PHASE_01B_R2_RESULTS.md) | `26ed340e10f6c5db0e44e9ba003ee162b6bcbe5d` | Código de la candidata y mediciones finales de R2. |
| Base de la auditoría | `a84612523dcb75c62bdc3c5bb40be2dc1cede94c` | Revisión de los manifiestos guiados y de Fedora 44. Mismo código experimental y pruebas que la candidata. |
| [Auditoría publicada](https://github.com/RenatoA2508/GWinNOME/commit/f54bd56a5cbbde6fdb137b7e44e7c7b1e3f65fe2) | `f54bd56a5cbbde6fdb137b7e44e7c7b1e3f65fe2` | Validación final y propuesta. HEAD de main local y remoto al comenzar este cierre. |

El modo A es reactivo. El modo B añade una comprobación periódica de salud, cada 5 s en las series de referencia. H identifica la primera ronda física de observación y A2 la segunda invocación guiada en modo A.

Las mediciones de Windows se realizaron en Windows 11 Home x64 26300.10251, sesión estándar, i7-11370H, ocho procesadores lógicos y 15,70 GiB visibles. Los resultados se limitan a las cargas y al equipo documentados.

## Comparación R1 y R2

| Indicador | R1 | R2 | Base de comparación |
|---|---:|---:|---|
| CTest Windows Release | 14/14 | 18/18 | Incluye las ocho regresiones de 01A. |
| CTest Windows Debug | 14/14 | 18/18 | Mismas suites que Release en cada revisión. |
| Inspecciones de ventanas | 69 009 | 3253 | Reducción aproximada del 95,3 %. |
| Consultas y operaciones nativas contadas | 1 162 936 | 56 117 | Reducción aproximada del 95,2 %. |
| Renovaciones adicionales de identidad | 398 | 2 | Reducción aproximada del 99,5 % en 1000 fuentes publicadas con permanencia por revisión. |
| p95 interno A, N=20 | 13,7851 ms | 0,7473 ms | Control contemporáneo, parejas agrupadas. |
| p95 interno B, N=20 | 11,6776 ms | 0,8390 ms | Control contemporáneo, parejas agrupadas. |

Las inspecciones y consultas corresponden a [perfiles instrumentados](evidence/01b/r2/stages.csv) en A con N=20 y cargas distintas. El [recuento nativo](evidence/01b/r2/queries.csv) cubre operaciones seleccionadas. La comparación de continuidad usa [R1 histórica](PHASE_01B_RESULTS.md) y las [etiquetas de R2](evidence/01b/r2/continuity.csv). Los [p95 contemporáneos](evidence/01b/r2/comparison.csv) comparan controles R1 recompilados con R2, cinco procesos y 300 parejas por modo. Miden T3−T1 hasta la publicación del modelo. La latencia visual queda fuera de esa medida.

### Fedora 44 nativo y antecedente bajo WSL

El propietario comunicó **13/13** pruebas portables en Fedora 44 nativo, GCC 16.2.1, CMake 4.3.0, preset `fedora-release`, 0,04 s. La [transcripción auditada](PHASE_01B_FINAL_VALIDATION.md#fedora-44-nativo) es la fuente. No se localizó un log nativo en el árbol de Windows. Fedora 35 bajo WSL registró por separado **13/13** en 0,28 s sobre R2. Ambas ejecuciones califican lógica portable. La validación de Win32 corresponde a Windows.

## Matriz definitiva B01–B18

Dictamen experimental aprobado por el propietario. La [matriz de revisión](PHASE_01B_FINAL_VALIDATION.md#matriz-de-revisión-b01b18) distingue los resultados históricos, la evidencia por plataforma y la recomendación previa.

| ID | Criterio | Dictamen definitivo | Evidencia o límite determinante |
|---|---|---|---|
| B01 | Arranque | PASS WITH LIMITATIONS | Ambos órdenes comprobados. El inventario carece de atomicidad. |
| B02 | Altas | PASS WITH LIMITATIONS | Seis grupos de ocho estabilizados. Hubo renovación temprana de identidad. |
| B03 | Bajas | PASS | Retirada del lote y rechazo de referencias caducadas en los controles aplicables. |
| B04 | Minimización | PASS WITH LIMITATIONS | Continuidad en 6/6 automáticas. Secuencias humanas incompletas. |
| B05 | Maximización | PASS WITH LIMITATIONS | Continuidad en 6/6 automáticas. Faltan transiciones manuales de vuelta. |
| B06 | Foco | PASS WITH LIMITATIONS | Foco propio corroborado en H y A2, sin acreditación en todas las marcas. |
| B07 | Ocultación | PASS | Ocultar y mostrar conservó la fila del fixture. |
| B08 | Cloaking | PASS WITH LIMITATIONS | Señales y simulación disponibles. Atribución externa individual NOT MEASURED. |
| B09 | Geometría | PASS WITH LIMITATIONS | 60/60 finales de ráfaga coincidentes. Arrastre manual parcial. |
| B10 | Propiedad | PASS WITH LIMITATIONS | Relaciones observadas en la mezcla y transiciones parciales de dependientes. |
| B11 | Identidad | PASS WITH LIMITATIONS | 1000/1000 con permanencia, dos renovaciones y 0/1000 de vida breve. |
| B12 | Eventos desordenados | PASS | El replay rechazó referencias obsoletas ante duplicados y reordenación. |
| B13 | Pérdida silenciosa | PASS WITH LIMITATIONS | Recuperación limitada a cambios observables. Reloj inyectado. |
| B14 | Desbordamiento | PASS | 10/10 con pérdida procesada. Máximo 14,6075 ms dentro de 500 ms. |
| B15 | Rendimiento | PASS WITH LIMITATIONS | D20 califica los diez reposos prolongados y conserva los excesos breves. |
| B16 | Estabilidad | PASS WITH LIMITATIONS | 7200/7200 posiciones coincidentes. Recursos y degradación en seguimiento. |
| B17 | Recuperación | PASS WITH LIMITATIONS | Denegaciones reales, fallos inyectados y sesión acreditada solo en A. |
| B18 | Cierre y reinicio | PASS WITH LIMITATIONS | Cierres normales sin deuda y reinicio en ambos modos. Escritorio valorado por el propietario. |

**4 PASS · 14 PASS WITH LIMITATIONS · 0 bloqueantes confirmados.**

## B15 · Resolución metodológica D20

**R1 permanece FAIL.** En 20-A-1 se registraron p95/p99 de 75,579/116,492 ms. El p95 agregado A de grupos fue 67,049 ms y hubo dos excesos de CPU en reposo prolongado. Los controles contemporáneos conservan su propia serie.

**R2 recibe PASS WITH LIMITATIONS.** La entrega y la auditoría conservan su FAIL histórico bajo la lectura de cumplimiento en todo tramo. El propietario aplica la distinción entre calificación prolongada y caracterización ya fijada en el [protocolo original](PHASE_01B_TEST_PROTOCOL.md) y la [extensión previa R2](PHASE_01B_R2_TEST_PROTOCOL.md). D20 mantiene íntegros los presupuestos y todas las muestras.

| Presupuesto del observador | Resultado R2 |
|---|---|
| CPU en reposo ≤0,1 % de la máquina | Idle a N=20, 120 s de estabilización y 300 s de reposo. Cumplieron 10/10, cinco por modo. |
| Latencia interna normal p95 ≤50 ms y p99 ≤100 ms | Cumplimiento por ejecución y agregado a N=20. Peores p95/p99 individuales de todos los grupos válidos de 1,1208/12,1267 ms. |
| Memoria privada residente ≤20 MiB | Máximo de 1,609 MiB en series principales y 2,184 MiB incluyendo diagnóstico. |
| Compromiso privado ≤32 MiB | Máximo de 2,191 MiB en series principales y 2,875 MiB incluyendo diagnóstico. |

Superaron el límite de CPU **9/60** intervalos cortos de Matrix y **3/4** de Health exploratorio. Se conservan como riesgo y caracterización en los [recursos individuales](evidence/01b/r2/resources.csv), junto con las [latencias](evidence/01b/r2/latency.csv) y los [resultados por ejecución](evidence/01b/r2/runs.csv). El reposo del fixture puede coincidir con actividad del observador.

## Cobertura física y excepciones D21

La auditoría localizó seis ejecuciones guiadas, cinco extendidas y una de inventario, con doce hashes de binarios coincidentes. Incluida la primera ronda, analizó **27 trazas físicas, 8256 publicaciones y 28 392 auditorías independientes**. Coincidieron **56/56** [controles físicos de lifecycle](evidence/01b/r2/physical-lifecycle.csv). Los **21/21** cierres normales físicos terminaron sin deuda de hooks ni WTS. Los seis finales forzados se contabilizaron aparte.

- No se acreditaron tres secuencias humanas completas por modo. Las primeras pruebas manuales carecen de manifiestos y hashes individuales.
- El cambio de sesión quedó acreditado físicamente en A. En B sigue NOT MEASURED. El reinicio se comprobó en ambos modos.
- Se conserva la cobertura individual incompleta de operaciones en aplicaciones reales, teclado y Narrador. El propietario confirmó lectura con navegación explícita tras una primera lectura limitada al título. El cloaking externo individual sigue NOT MEASURED.
- Las respuestas humanas y los registros instrumentados difieren en algunos intervalos. Cada fuente conserva su alcance. Una valoración agrupada no acredita las acciones individuales.

| Clasificación de [manual.csv](evidence/01b/r2/manual.csv) | Filas |
|---|---:|
| PASS | 33 |
| PASS WITH LIMITATIONS | 55 |
| NOT MEASURED | 156 |
| Total | 244 |

La hoja combina grupos y acciones individuales. Su distribución describe la cobertura y no permite calcular una tasa de éxito funcional. D21 acepta estas brechas sin repetir la batería física.

## Arquitectura, identidad y observabilidad

D22 y D23 aceptan el [modelo de observación](PHASE_01B_WINDOW_EVENTS.md) probado en 01B. Un escritor publica una versión global, reconcilia los grupos afectados y recupera el inventario mediante lecturas autoritativas ante incertidumbre. Las barreras de identidad invalidan referencias obsoletas. Los tokens experimentales no autorizan operaciones sobre ventanas reales.

D24 reconoce que una vida extremadamente breve puede escapar a la observación y que una identidad inaccesible queda sin token fiable. Las consultas concurrentes pueden reflejar instantes distintos. Se mantienen las renovaciones conservadoras. Ante pérdida silenciosa, A puede permanecer divergente hasta otra señal y B solo recupera cambios observables. Una recreación idéntica sin señales es indistinguible en ambos modos. No hay garantía universal de identidad.

En A2 se recuperaron las ocho fuentes tras la transición de sesión. Quedaron **235 admisiones sin detalle exportado** durante la suspensión. La reconstrucción del inventario no recupera ese detalle ni determina la causa individual de cada ausencia.

### Estado de los ADR

| ADR | Estado al cierre |
|---|---|
| [0005](../adr/0005-previews.md) | Accepted, limitado a las fuentes elegibles probadas en 01A. |
| [0007](../adr/0007-processes.md) | Proposed. Topología de procesos abierta. |
| [0008](../adr/0008-concurrency.md) | Proposed. Topología de hilos abierta. |
| [0015](../adr/0015-performance.md) | Proposed. Los umbrales experimentales se mantienen separados de los de producto. |
| [0016](../adr/0016-incremental-observation.md) | Accepted, limitado al experimento de solo lectura validado en 01B. |

Quedan sin seleccionar la arquitectura de producción, la política de reconciliación, la variante A/B, el intervalo de salud y la integración con consumidores de producción. Se conserva el resto del [índice de ADR](../adr/README.md).

## Riesgos y seguimiento posterior

| Seguimiento condicionado a la autorización de cada fase | Hallazgo conservado |
|---|---|
| Integración del núcleo y estabilidad, 04 y 12 | D25. En las dos horas de B16 las [medianas de handles por cuartos](evidence/01b/r2/plateau.csv) fueron 128/128/131/131. La causa del aumento de tres handles sigue sin confirmar. La evidencia no confirma ni descarta fugas. Revisar por tipo si reaparece. |
| Integración del núcleo, 04 | D25. B16 registró 23 publicaciones degradadas y una renovación de identidad. Vigilar duración, recuperación, divergencias y renovaciones adicionales. Mantener las barreras ante incertidumbre y revisar la contabilidad de sesión. |
| Integración y presentación, 04 y 05 | D26. Separar el coste del modelo del renderizado del monitor experimental, la auditoría y la telemetría. Su interferencia con el bucle de mensajes queda pendiente. Sin trabajadores u optimizaciones adicionales. |
| Aplicaciones y accesibilidad, 05 y 11 | Conservar las brechas de D19 al valorar operaciones reales, teclado y Narrador en los consumidores futuros. |
| Rendimiento y energía, 04 y 12 | Conservar los picos de CPU. Wakeups físicos **NOT MEASURED**. Los plazos programados solo acreditan actividad lógica. |

El [registro de riesgos](../RISKS.md) y la [validación final](PHASE_01B_FINAL_VALIDATION.md#clasificación-para-decidir) conservan los límites de estas conclusiones. D12 mantiene público el repositorio. Los originales quedan locales y solo se incorporan derivados anonimizados y revisados según la [custodia de evidencia](evidence/01b/r2/README.md). Cada push y publicación requiere autorización independiente.

## Dictamen formal y continuidad

El propietario cierra 01B por D27. La [hoja de ruta](../ROADMAP.md) conserva 00 completada y [01A aceptada con excepciones](PHASE_01A_CLOSURE.md). D28 queda pendiente de ejecución en otro chat. No se autoriza ninguna fase posterior a 01C. [Contexto del proyecto](../PROJECT_CONTEXT.md).

**Phase 01B — ACCEPTED WITH LIMITATIONS.**

**Phase 01C — AUTHORIZED, NOT STARTED.**
