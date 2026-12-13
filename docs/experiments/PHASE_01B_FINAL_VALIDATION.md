# 01B · Validación final de R2

> **Nota del 13 de diciembre de 2026.** Esta auditoría se publicó en `f54bd56`. El [cierre definitivo](PHASE_01B_CLOSURE.md) registra la aceptación de 01B con limitaciones. D20 resuelve B15 R2 como PASS WITH LIMITATIONS y D21 acepta la cobertura física parcial. Se preservan los dictámenes y las recomendaciones de la auditoría tal como se emitieron.

**13 de diciembre de 2026 · 01B abierta · GO recomendado para aceptación experimental con limitaciones, sujeto al propietario.**

El observador recuperó las ocho fuentes después de dos cambios de generación de sesión documentados en A y después de terminarlo de forma aislada en los dos modos. En el ensayo de dos horas las 7200 posiciones comprobadas coincidieron. No encontré una pérdida residual sintética demostrada en los controles estables ni un fallo de seguridad que requiera otra iteración. La observación es de solo lectura. Ningún resultado habilita actuar sobre ventanas externas.

Hay dos decisiones centrales. **B15 oficial continúa FAIL**. Los diez procesos de reposo largo cumplen y los picos breves se conservan. Recomiendo PASS WITH LIMITATIONS bajo la lectura de calificación previa que se detalla abajo. **D19 tiene cobertura parcial**. Participó el propietario, pero las seis invocaciones no prueban tres secuencias humanas completas por modo. La aceptación requiere resolver expresamente ese límite. [Decisiones pendientes](PHASE_01B_CLOSURE_PROPOSAL.md) · [D01–D19](PHASE_01B_OWNER_APPROVAL.md) · [Protocolo original](PHASE_01B_TEST_PROTOCOL.md) · [Extensión previa](PHASE_01B_R2_TEST_PROTOCOL.md)

## Procedencia, binarios y entorno

Se comprobó el árbol limpio en main y la coincidencia de HEAD, origin/main y `git ls-remote origin refs/heads/main` en `a84612523dcb75c62bdc3c5bb40be2dc1cede94c`. Frente a la revisión medida `26ed340e10f6c5db0e44e9ba003ee162b6bcbe5d`, el historial añade derivados, lector Python y documentación. El diff de experiments, CMakeLists.txt, CMakePresets.json y scripts/Measure-GWinNOME01B.ps1 está vacío. Se mantienen los originales de [R1](PHASE_01B_RESULTS.md) y [R2](PHASE_01B_R2_RESULTS.md), incluidos los preliminares desfavorables. No se repitieron las mediciones.

| Archivo local | SHA-256 comprobado |
|---|---|
| out/01b-r2-Release/bin/gwin-window-observer.exe | `DD48DC5578E9C52E4656EC73B5FC971A7B8502C91AF9538282232EABE11D213F` |
| out/01b-r2-Release/bin/gwin-window-fixture.exe | `8B898B432EEB9461A40C0CA7EE117085D469C58FE2DBF3F91EA761800E48EA3C` |
| out/GWinNOME-01B-R2-Lab.ps1 | `6F7B7453CDE502E1B49B176D464831E581D6E51A63248BB4B2DD676EBB348E12` |

Los seis manifest.json registran a846125, la misma revisión medida, Windows 26300.10251 y QPC de 10 MHz. measuredRevision es una constante del asistente. Los doce hashes de hashes.csv coinciden con los ejecutables actuales y los [manifiestos R2](evidence/01b/r2/manifests.csv) de la candidata. El hash del asistente identifica la copia revisada, sin sello por ejecución. Las carpetas anteriores a la guía carecen de manifiesto y hashes propios. Su correspondencia con R2 se apoya en el relato y formato, con menor certeza. Se recalcularon correctamente 6/6 digest históricos y 12/12 de comparación, incluidos Baseline y dos Overflow parciales. El resumen pasivo Apps coincide byte por byte. Se leyeron los LastTest.log locales de Windows, 14/14 R1 y 18/18 R2 tanto en Release como en Debug, incluidas ocho regresiones de 01A.

El entorno registrado de R2 fue Windows 11 Home x64, usuario estándar, i7-11370H, ocho procesadores lógicos, 15,70 GiB, Iris Xe y RTX 3060 Laptop. MSVC 19.44.35230, SDK 10.0.26100.0, CMake 3.31.6-msvc6. Los controladores indicaron 1080p a 144 y 179 Hz en la caracterización. Sin control individual de panel, DPI, energía, temperatura, actividad ajena ni versiones de aplicaciones en la guía. Sin ETW. No extrapolar al producto u otros equipos.

Las referencias técnicas se consultaron el 13 de diciembre en [el código medido](https://github.com/RenatoA2508/GWinNOME/tree/26ed340e10f6c5db0e44e9ba003ee162b6bcbe5d/experiments/01b) y el [registro de contratos, URL y revisiones de API](PHASE_01B_WINDOW_EVENTS.md). Los contratos explican las señales disponibles. Las cifras siguientes son resultados de este laboratorio. Las causas no observadas y las propuestas se identifican por separado.

## Alcance y trazabilidad física

F representa operaciones y lectura propia del fixture, E publicaciones y archivos events/states, V segunda enumeración independiente, M declaración humana. Cada versión es local a un proceso. [Hoja auditada](evidence/01b/r2/manual.csv) · [Controles lifecycle](evidence/01b/r2/physical-lifecycle.csv) · [Custodia y reproducción](evidence/01b/r2/README.md) · [Guía original](PHASE_01B_R2_MANUAL.md).

- **H** corresponde a `out/physical-37e1*/observer.csv` y nueve archivos fixture. **K** corresponde a `out/physical-b18-e03c*/` con observer y restart. **U** incluye `out/physical-ui-41db*/` (es/en) y `out/physical-ui-a19b*/` (es adicional). M-A es la comunicación del propietario del 13 de diciembre. Se asocian a la primera repetición A como evidencia complementaria. La invocación guiada A1 solo cubrió el arranque con fixture primero, su retirada y cierre.
- Cada código guiado identifica una sola carpeta `out/physical-guided-<modo><repetición>-*/`. Se verificaron los resultados por archivo, marcas y orden QPC. Ninguna carpeta duplicada o aborto guiado identificado. Las seis completaron la ruta elegida, cinco la extendida y una el subconjunto InventoryOnly. Los cinco observer-main sin stop son las terminaciones previstas, con observer-restart posterior. No computan como cierres normales.
- En H hay dos secuencias B07 y dos lotes B10. Se retienen ambos intentos por caso. La traza también muestra otro lote sintético desde v1911, retirado en v2245–2246, sin F correlacionable en esa carpeta. No se cuenta como repetición adicional. La comprobación ES extra tampoco acredita una batería bilingüe adicional. Los dos Overflow automáticos interrumpidos por RAM (0 y 2 procesos terminados) se mantienen fuera de los diez de calificación.

### Seis invocaciones y verificación del asistente

El parámetro de A1 fue `-InventoryOnly` y B1 añadió `-Apps`. Las demás usaron solo `-Mode` y `-Repetition`. A es reactivo y B añade salud a 5 s. En las columnas de V se cuentan lecturas completas y lecturas con alguna diferencia global o sintética, que pueden solaparse. Se excluye stop del número de publicaciones. Los contadores de cada proceso se toman una vez.

| Serie y prefijo | Filas guiadas / humanas | Publicaciones / degradadas / resync | V / con diferencia / sintética | Grupos de evento inválidos | stop limpios | Resultado físico comprobable |
|---|---:|---:|---:|---:|---:|---|
| A1 8e53 | 3 / 0 | 5 / 0 / 0 | 70 / 0 / 0 | 0 | 1 | Fixture antes, ocho y luego cero. H aporta el orden inverso |
| A2 5b29 | 24 / 12 | 484 / 14 / 15 | 1364 / 16 / 10 | 49 | 3 | Ambos órdenes, foco, geometría, maximización parcial, sesión y reinicio |
| A3 c017 | 24 / 12 | 64 / 0 / 0 | 439 / 0 / 0 | 0 | 3 | Ambos órdenes, mezcla, lifecycle y reinicio. Sin salto de sesión |
| B1 4758 | 30 / 18 | 96 / 1 / 1 | 482 / 1 / 1 | 16 | 3 | Ambos órdenes, mezcla, lifecycle, reinicio y seis valoraciones de apps |
| B2 fd28 | 24 / 12 | 85 / 0 / 0 | 496 / 1 / 1 | 0 | 3 | Ambos órdenes, mezcla, lifecycle y reinicio. Renovación temprana de #6 |
| B3 9779 | 24 / 12 | 83 / 2 / 2 | 408 / 0 / 0 | 14 | 3 | Ambos órdenes, mezcla, lifecycle y reinicio. Arranque degradado recuperado |
| H | M-A | 5462 / 91 / 92 | 20142 / 123 / 56 | 210 | 1 | Foco, cambios manuales, relaciones y sesión |
| K | M-A | 106 / 3 / 3 | 325 / 4 / 1 | 3 | 1 | Terminación y reinicio independientes |
| U 41db | M-A | 1753 / 24 / 24 | 4361 / 41 / 0 | 188 | 2 | Observadores en español e inglés |
| U a19b | M-A | 118 / 2 / 2 | 305 / 1 / 0 | 2 | 1 | Otra apertura en español |

Los 129 registros guiados incluyen 66 respuestas humanas PASS, 48 PASS de comprobaciones CSV, seis OBSERVED, cinco OBSERVATION y cuatro NOT OBSERVED. Cada Check-Stop se distingue por archivo. Los finales duplicados de B06, B09 y B05 se acotan al primer fin de Prompt-Result. No se suman como ensayos. Inventory-Check cuenta ocho etiquetas e instancias positivas únicas en una lectura puntual. Snapshot y Show-State pueden mezclar versiones durante escritura. Se volvieron a unir los archivos cerrados por proceso, versión y QPC. Se empleó T1 para eventos y T3 para publicaciones, con estado previo a la marca y cambios hasta su fin. Los marcadores delimitan preguntas, no el momento exacto de cada acción.

En las 27 trazas físicas se observaron 21 stop con hooks=0 y wts=0 y seis finales forzados sin stop. No hubo lost ni overflow contabilizados, duplicados de clave, token o etiqueta en V, transferencia entre etiquetas detectada en un mismo proceso ni incógnitas sintéticas en V. Persistieron 29–31 incógnitas globales por lectura. Todas las últimas V completas dieron cero diferencias observables. Hubo diferencias intermedias, por ejemplo de foco y geometría durante A2, de retirada en B1 v7 y de foco en B2 v10 del reinicio. No se puede atribuir cada una a una carrera ni reconstruir cada fila externa. No se demostró un residual estable en los controles evaluables. after compara la propia lectura aplicada. Los after positivos observados corresponden a publicaciones degradadas. Una ausencia de datos queda separada de cero.

**Excepción de trazabilidad A2.** En observer-main, received acaba en 2378 frente a 2143 por suma de count. Entre v367 y la reanudación faltan las secuencias 2040–2274, 235 admisiones sin detalle exportado. Es compatible con el vaciado de queue.events durante suspensión en observer.cpp, run, que conserva received. No se puede identificar cada evento descartado ni demostrar la causa individual. El contador lost solo refleja la pérdida contabilizada por la cola. Se reconstruyó el inventario. No se detectó otro saldo en las 26 trazas restantes hasta su último registro. Las terminaciones abruptas pueden truncar la cola final.

### Acciones, versiones y discrepancias

| Caso | Evidencia contrastada | Límite de la conclusión |
|---|---|---|
| Inicio, B01–B03 | M-A comunicó apertura, estado activo, movimiento, tamaño, foco propio y fluidez sin bloqueos perceptibles. En H, observer antes de fixture.csv, ocho en v274 y estabilización v275. En las seis guiadas con fixture primero y las cinco con monitor primero, F y las ocho filas coincidieron desde 500 ms y se mantuvo el inventario en el control de 6 s. V confirmó retiradas. | En B3 fixture primero, v1 degradada sin filas, v2 válida 16,44 ms después. Al iniciar el monitor primero se ven altas parciales. La baja del lote principal guiado se comprueba en el proceso relanzado. |
| B04–B05 | H fixture-b04-b05, #1 token 464 estable. Maximización y vuelta v561/565 con V v563/568. Minimización y vuelta v678/707 con V coincidente. M-A confirmó las operaciones y fluidez. | Sin marcadores por gesto en H. A2 v331–348 no muestra minimización de #1 y v357 sí maximiza, sin restauración en ese lote. A3 y B1–B3 mantienen show=0 en #1 en ambos pasos. PASS humano conservado, secuencias guiadas completas NOT MEASURED. |
| B06 | M-A confirmó Alt+Tab, alternancia 0/1 y foco propio. H fixture-b06 contiene 89 publicaciones propias. A2 v4–237 contiene diez propias válidas durante la pregunta, además de #1 y #2 en primer plano. | El contador acumulado de A2 decía once. A3 y B1–B3 mostraban 1/2/1/1 acumuladas respectivamente y cero en sus marcas. No hay prueba de cada tecla ni del orden completo a intervalos de 1 s. |
| B07 | M-A comunicó código 0. En H fixture-b07-150154, #1 ID y generación 636, visible 1→0→1. El otro fixture-b07 conservó 606. En las cinco guiadas extendidas y ambos H, F completó ocho altas, ready, minimizar, restaurar, maximizar, restaurar, ocultar, mostrar, mover y ocho bajas. | La comprobación del asistente busca una ocultación y reaparición posteriores a la versión base, un token y ok. El contraste por paso figura debajo. |
| B08 | M-A observó CLOAKED y UNCLOAKED con actividad ordinaria, sin forzar escritorios ni usar API privadas. H registró 257/206 grupos válidos, de ellos 22/21 entre los lotes de B07 y B09, sin marca precisa. Todos con etiqueta 0. | En los cinco intervalos B08 guiados, cero grupos 5/6. Los 21/21 válidos de A2 estaban en B06. Hubo otro UNCLOAKED inválido al cambiar sesión. La atribución por ventana y la reconstrucción de todos sus atributos quedan NOT MEASURED. |
| B09 | M-A confirmó ejes, tamaño, rapidez y posición final. En H #1 conservó 667, 16 MOVESIZEEND de #1 y controles v2972/2975 tras el último. A2 v237–331 cambió ambas coordenadas y dimensiones, ocho finales y V v323/324 coincidente. | A3 y B1–B3 sin cambio del rectángulo de #1 en la marca. La comparación humana del destino carece de coordenadas objetivo instrumentadas. |
| B10 | H fixture-b10-151202 confirma los pares ID/generación 734/734, 738/738 y 740/740 para #1/#6/#7. En v3287/3289/3300, show de #1 fue 0→1→0. Ambas dependientes conservaron ownerTag=1 y pasaron de visible/reason 1/6 a 0/3 y de vuelta a 1/6. | Se registraron transitorios entre dependientes. Las tres capturas las refiere el propietario. La comprobación aquí usa CSV. El lote B10 anterior solo corrobora mezcla. En las cinco guiadas extendidas se confirman #3 oculta, #4 mínima, #5 máxima, #6/#7 propias de #1 y #8 herramienta. Sin transición manual equivalente de #1. |
| B17/B18.1 | H fixture-session-152303 y A2 observer-main pasaron de sesión 1 a 3. Primera publicación degradada v5352/v368, luego ocho tokens nuevos v5353/v369. V sin diferencia a partir de 500 ms y 6 s desde la transición registrada. M-A confirmó escritorio y estado activo. | No se instrumentó la pantalla segura. El cierre accidental posterior en H dejó stop limpio, antes de la baja final del fixture. En A3 y B1–B3 el contador se mantuvo 1→1 pese a PASS humano. Esos intervalos duraron 3,33/4,34/2,65/8,54 s, menos que los 10 s de espera solicitados. Cambio físico en B NOT MEASURED. |
| B18.2 | K conserva el mismo fixture durante ambos procesos. M-A confirmó terminación aislada, Inicio, barra, Alt+Tab, estabilidad y apertura posterior. En K y las cinco guiadas extendidas el proceso previo quedó sin stop y el nuevo recuperó ocho fuentes. Los cinco reinicios guiados mantienen ocho en V a 6 s. | En K variaron rectángulos durante la prueba. El control válido es V contemporánea, no la geometría inicial de F. K terminó antes que el fixture. El escritorio solo tiene valoración humana. |

**Continuidad.** Además de las caducidades esperadas por sesión, H #8 pasó de 446 a 449 en v274–275 y B2 observer-restart #6 de 434 a 438 en v11–12 al iniciar lifecycle. En ambas renovaciones tempranas se registró CREATE para la etiqueta en la segunda versión. No prueban reutilización nativa. Comparar tokens solo dentro del proceso y vida de F. La reutilización de etiquetas en otro lote no es una transferencia.

**Control de B07.** En [56 puntos](evidence/01b/r2/physical-lifecycle.csv) se cruzaron ready y los siete cambios de #1 con E y la primera V desde confirm + 500 ms, antes de la siguiente solicitud. En 51 hubo primera publicación desde confirm y coincidió. En los cinco restantes la versión vigente al confirmar ya coincidía y no hubo otra antes del cambio siguiente (show en H 636, A3, B2, B3 y hide en H 606). Los cinco campos de primera publicación quedan vacíos. En 56/56, ocho filas, estado, propietario y rectángulo de #1 coincidentes en la versión auditada, sin diferencias observables ni degradación en el control. Las bajas posteriores también se comprobaron. No hay 6 s estables por paso. Los cambios de la interfaz manual sin F individual solo permiten aproximar tiempos mediante E y marcas. No se asignan a una acción los resultados de otra.

### Aplicaciones, idiomas y accesibilidad

El propietario comunicó PASS global en A para las seis aplicaciones y operaciones disponibles de apertura, foco, movimiento, tamaño, minimizar, restaurar, maximizar y cerrar. B1 recogió un PASS humano por aplicación. Las marcas interiores Apps delimitan los intervalos siguientes. Los eventos se cuentan por grupo T1, sin identificación de aplicación. [Sonda pasiva R2](evidence/01b/r2/apps.csv).

| Aplicación | A comunicado | B1 humano | Duración B1 en s / grupos | Sonda independiente |
|---|---|---|---:|---|
| Explorador | PASS | PASS | 1,49 / 0 | 11/11 |
| Bloc de notas | PASS | PASS | 6,36 / 0 | Sin destino |
| Configuración | PASS | PASS | 3,58 / 5 | 11/11 |
| Windows Terminal | PASS | PASS | 1,26 / 0 | 11/11 |
| Navegador | PASS | PASS | 0,68 / 0 | Edge 11/11. Chrome y Firefox sin destino |
| Administrador de tareas | PASS | PASS | 0,73 / 0 | 11/11 |

Sin correlación individual de ventana externa, las 96 combinaciones aplicación × modo × operación de la plantilla siguen NOT MEASURED. Las duraciones y los cinco grupos sin atribución no verifican las secuencias. Se conservan doce valoraciones globales con límites. Tampoco se conoce qué navegador usó el propietario, qué operaciones se delegaron o qué diálogos estaban disponibles. R1 tuvo 44 coincidencias pasivas en cuatro destinos. R2 tuvo 55 en cinco. Ninguna sonda sustituye las acciones.

M-A confirmó ambas interfaces, caracteres especiales, flechas, Inicio, Fin, combinaciones Ctrl, F5, Esc y estabilidad. **Al principio Narrador solo leyó el título**. En una comprobación adicional el propietario confirmó lectura del contenido completo mediante navegación explícita. La guía asistida indica enfocar el texto, Ctrl+Inicio y Narrador+R. Se acredita la condición de navegación explícita, sin atribuirle una secuencia exacta no registrada en la primera ronda. No hubo corrección de código ni se demostró lectura automática al abrir.

U incluye foco propio en ambos idiomas y una razón manual en el ES adicional. No se infiere lectura de Narrador por el cierre. Las cinco guías extendidas conservan diez PASS agrupados UI-es/UI-en, con intervalos ES/EN en segundos de A2 19,63/4,20, A3 1,78/12,39, B1 0,72/3,76, B2 1,38/3,04 y B3 1,98/3,71. Sin razón manual de publicación en ellas. F5 puede coincidir con otra causa. El asistente pidió mantener abierta la interfaz y usó CloseMainWindow. No acredita Esc, cada tecla, scroll, lectura completa ni restauración de Narrador por idioma. Los resultados globales no certifican UIA integral.

### Fedora 44 nativo

Transcripción proporcionada por el propietario, quien ejecutó personalmente el preset fedora-release en a84612523dcb75c62bdc3c5bb40be2dc1cede94c. No se localizó un log nativo correspondiente en este árbol de Windows. out/fedora-release registra CMake 3.28 y corresponde al antecedente Fedora 35 bajo WSL (13/13 en 0,28 s). El resultado siguiente procede del propietario y valida lógica portable. Las API Win32 requieren Windows.

```sh
git rev-parse HEAD
cat /etc/fedora-release
g++ --version
cmake --version
cmake --preset fedora-release &&
cmake --build --preset fedora-release --parallel &&
ctest --preset fedora-release
```

Fedora release 44 (Forty Four). g++ (GCC) 16.2.1 20261029 (Red Hat 16.2.1-3). CMake 4.3.0. Configuración y compilación PASS. CTest PASS para cada una, en orden, preview.geometry, preview.eligibility, preview.lifecycle, preview.partial, state.identity, state.lifecycle, state.overflow, state.recovery, state.silent, state.incremental, state.delayed, state.interleaved y state.intake.

```text
100% tests passed, 0 tests failed out of 13

Total Test time (real) = 0.04 sec
```

## Matriz de revisión B01–B18

R1 y R2 conservan sus dictámenes históricos. En la columna determinista se indican las suites state comunes a CTest Windows y al Fedora 44 comunicado, todas PASS en su alcance portable. Un guion significa NOT APPLICABLE a esa fuente. Los ensayos Windows corresponden a la candidata. La columna física remite al detalle por repetición anterior y a [manual.csv](evidence/01b/r2/manual.csv). El dictamen recomendado se limita al criterio experimental observado. Las extensiones individuales de apps permanecen pendientes de aceptación como brecha transversal.

| Criterio | Determinista / Fedora | Windows automatizado R2 | Física y límites | R1 | R2 registrado | Recomendación |
|---|---|---|---|---|---|---|
| B01 Arranque | delayed, intake | Reinicio con cinco y altas concurrentes simuladas | Ambos órdenes en A con H y B1–3. Sin atomicidad | PASS WITH LIMITATIONS | PASS WITH LIMITATIONS | PASS WITH LIMITATIONS |
| B02 Altas | incremental | 6 × 8 estabilizadas | H, A2–3, B1–3. Renovación temprana H #8 | PASS | PASS | PASS WITH LIMITATIONS |
| B03 Bajas | lifecycle, delayed | Seis finales vacíos | A1–B3 cero tras primer lote, también H inicial. Sin baja verificable de H sesión ni K | PASS | PASS | PASS |
| B04 Minimizar | lifecycle | 6/6 con continuidad | H y cinco lifecycle guiados. Sin secuencia manual guiada de #1 | PASS | PASS | PASS WITH LIMITATIONS |
| B05 Maximizar | lifecycle | 6/6 con continuidad | H y cinco lifecycle. A2 manual sin vuelta, resto sin transición | PASS | PASS | PASS WITH LIMITATIONS |
| B06 Foco | incremental, lifecycle | Filtro y contraste de estado | M-A, H y A2. A3 y B1–3 sin foco propio en marca | PASS WITH LIMITATIONS | PASS WITH LIMITATIONS | PASS WITH LIMITATIONS |
| B07 Ocultar | lifecycle | 6/6 conservan fila | H doble, A2–3 y B1–3, hide/show confirmado. Solo fixture | PASS | PASS | PASS |
| B08 Cloak | lifecycle con 1/2/4, cero y error | Sin transición externa controlada | Señales H y A2 fuera de marca, atributos externos NOT MEASURED | PASS WITH LIMITATIONS | PASS WITH LIMITATIONS | PASS WITH LIMITATIONS |
| B09 Geometría | interleaved, overflow | 60/60 ráfagas finales | H y A2. A3 y B1–3 sin cambio de #1 en marca | PASS WITH LIMITATIONS | PASS WITH LIMITATIONS | PASS WITH LIMITATIONS |
| B10 Propiedad | lifecycle, incremental | Mezcla y relaciones | H confirma dependientes. A2–3 y B1–3 confirman clasificación | PASS WITH LIMITATIONS | PASS WITH LIMITATIONS | PASS WITH LIMITATIONS |
| B11 Identidad | identity, delayed | 1000/1000 con espera, 398→2 renovaciones. Breve 0/1000 | —. Sin reutilización física idéntica acreditada | PASS WITH LIMITATIONS | PASS WITH LIMITATIONS | PASS WITH LIMITATIONS |
| B12 Desorden | identity, delayed, intake | Replay en ambas compilaciones, cero referencias antiguas aceptadas | —. Orden inyectado | PASS | PASS | PASS |
| B13 Pérdida silenciosa | silent, interleaved | Reloj inyectado 1/5/10/30 s | —. A puede quedar divergente, B solo recupera cambios observables | PASS WITH LIMITATIONS | PASS WITH LIMITATIONS | PASS WITH LIMITATIONS |
| B14 Desborde | overflow, intake | 5 A + 5 B con pérdida real, máximo 14,6075 ms frente a 500 | —. Dos intentos parciales fuera de la serie completa | PASS | PASS | PASS |
| B15 Presupuestos | — | 10/10 latencia e Idle, memoria dentro de límites | —. 9 + 3 excesos breves. Requiere decisión | FAIL | FAIL | PASS WITH LIMITATIONS |
| B16 Estabilidad | — | B5, 7200/7200 a 500 ms | —. Sin V periódica, +3 handles, 23 degradadas y una renovación | PASS | PASS WITH LIMITATIONS | PASS WITH LIMITATIONS |
| B17 Errores y recuperación | recovery | Fallo de quinto hook y denegaciones reales | H y A2 recuperan sesión. A3 y B1–3 sin cambio verificable | PASS WITH LIMITATIONS | PASS WITH LIMITATIONS | PASS WITH LIMITATIONS |
| B18 Salida y reinicio | recovery, overflow | Terminación aislada, cinco fuentes recuperadas, 89 cierres principales limpios | K, A2–3 y B1–3 con ocho. Escritorio comunicado. A1 cierre normal | PASS WITH LIMITATIONS | PASS WITH LIMITATIONS | PASS WITH LIMITATIONS |

B11–B16 tienen sus propias series. No se fabrican repeticiones manuales para ellas. En B14 se contaron 2349 pérdidas en 108 lotes y verificación V desde 500 ms, sin residual sintético. El máximo empeoró frente a 4,190 ms de R1. Las series de B11 no ofrecieron 500 ms por vida. En los 1000 ciclos con permanencia se publicaron 1002 instancias sucesivas, cero duplicados activos y cero cruces detectados. El replay es la base de la afirmación sobre referencias obsoletas.

## B15 · Qué se calificó y qué se caracterizó

La comparación usa controles R1 intactos recompilados, alternados con R2 a N=20. Cinco procesos por modo y serie, stock compartido, sin V en recursos. Los siguientes p95 son agrupados de parejas T3−T1, latencia interna del modelo. CPU en porcentaje de máquina. [Comparación](evidence/01b/r2/comparison.csv) · [Distribuciones](evidence/01b/r2/latency.csv) · [Recursos individuales](evidence/01b/r2/resources.csv) · [Ejecuciones](evidence/01b/r2/runs.csv).

| N=20 | R1 control A | R2 A | R1 control B | R2 B |
|---|---:|---:|---:|---:|
| p95 interno, ms | 13,7851 | 0,7473 | 11,6776 | 0,8390 |
| CPU activa mediana | 0,93818 | 0,15613 | 1,05414 | 0,07832 |
| CPU Idle mediana | 0,01371 | 0,00196 | 0,03329 | 0,02026 |
| CPU Idle máxima | 0,02484 | 0,01046 | 0,03595 | 0,02611 |

1. **Calificación.** El protocolo original llama caracterización a la serie corta y fija 120 s de estabilización y 300 s de reposo para calificar reposo prolongado. El [protocolo previo R2](PHASE_01B_R2_TEST_PROTOCOL.md) dice «Reposo largo ≤0,1 % por observador. Reportar también tramos cortos, sin sustituir los 300 s». Con N=20 se registraron 300–301 muestras y 298,785–299,984 s entre extremos. Diez de diez cumplen individualmente. Memoria máxima de series principales de 1,609 MiB residentes privados y 2,191 MiB de compromiso. Incluyendo diagnóstico, 2,184 y 2,875 MiB, por debajo de 20 y 32 MiB.
2. **Latencia.** Se comprobaron las diez filas individuales y ambos agregados por cada métrica. Peor p95/p99 individual de parejas 0,8798/12,1267 ms y de todos los grupos válidos 1,1208/12,1267 ms, frente a 50/100 ms. En A/B hubo 300/300 parejas por modo y 315/306 grupos válidos, con p95/p99 de todos los grupos 0,8323/1,1208 y 0,8390/1,0871 ms. No mide presentación física. En el conjunto de tamaños hubo 3599/3600 parejas, incluida la omisión por publicación degradada de 5-A-1 v204. Se mantienen los 63 grupos inválidos de actividad y 167 recepciones de geometría sin pareja.
3. **Caracterización de seis segundos.** Superaron 0,1 % 9/60 observadores de Matrix, en 5-A-1, 5-A-5, 5-B-4, 5-B-5, 10-A-4, 20-A-2, 50-A-1, 100-B-2 y 100-B-5. Con N=20, 20-A-2 dio 0,1170633 %, seis muestras, 5,005 s aproximadamente entre extremos, 17 eventos y una lectura de recuperación. Máximo 1,0552104 % en 5-A-1 con 322 eventos. Unos pocos incrementos de tiempo CPU pesan más entre cinco intervalos que durante 300 s. La resolución limita la interpretación y no invalida los excesos.
4. **Health exploratorio.** Una ejecución por intervalo con perfil y 62 s nominales. B1/5/10/30 s dio 0,11526/0,22093/0,04483/0,18250 % con 12/397/60/374 eventos respectivamente. Tres de cuatro excedieron. El fixture quieto sigue acompañado de actividad ajena, consultas, escrituras y salud. No se aisló reposo efectivo del observador ni se demostró causalidad por evento. La variabilidad importa para el consumo futuro. No elegir intervalo a partir de estas cuatro muestras.

**Lectura recomendada de D10 y D16.** Mantener umbrales, denominadores y todos los resultados individuales. La distinción de finalidad y duración existe desde antes de medir. Es defendible recomendar PASS WITH LIMITATIONS para B15 R2 si se acepta que la calificación de CPU corresponde a Idle y los demás tramos se reportan como caracterización. No se elimina un extremo ni se propone una excepción numérica.

**Lectura conservadora vigente.** El objetivo original de CPU en reposo también puede leerse como universal y se exige conservar todo incumplimiento individual. Bajo esa lectura basta un exceso en Matrix para FAIL, incluso a N=20. Health refuerza el riesgo pese a su diseño exploratorio. Si el propietario exige cumplimiento en todo tramo, mantener FAIL y no declarar satisfecho B15. La decisión sobre cierre con ese resultado sería independiente y no está concedida. R1 histórica permanece FAIL bajo ambas lecturas por 20-A-1 (75,579/116,492 ms), p95 agregado A de grupos 67,049 ms y dos excesos largos. Los controles contemporáneos no sustituyen la historia.

## Revisión acotada de recursos, estabilidad y riesgos

**Handles.** En observer.cpp, Hooks::start/stop y su destructor gestionan las doce altas y WTS, incluidas altas parciales. Se comprueba la deuda al salir antes de destruir el host. En native.hpp, Window y Args gestionan HWND y memoria de argumentos. El EDIT pertenece al host. El token de standardUser y los handles de proceso de snapshot.cpp, inspect y auditoría, usan unique_ptr con cierre. En monitor.hpp, Trace::finish cierra los flujos, también sujetos a RAII. En fixture.cpp se retiran las marcas y se destruyen las ventanas propias. La salida normal registra hooks y WTS, sin certificar cada recurso del proceso.

En [B16](evidence/01b/r2/plateau.csv), 1441 muestras muestran 639 veces 128, una 129 y las últimas 801 en 131. Medianas 128/128/131/131 frente a 127 en R1. Hilos medianos 1/1/1/1. [Consultas](evidence/01b/r2/queries.csv) registra 815 538 aperturas intentadas, 53 202 denegadas y 762 336 llamadas de cierre. Cuadran las llamadas, sin prueba individual de éxito de CloseHandle. No se registraron tipos o pilas del escalón. La meseta no demuestra fuga ni la descarta. Sin causa identificada.

**Degradación.** Recuento directo de publicaciones B16 sin stop, R1 7/9830 y R2 23/11 177. En R2 las 23 tienen after positivo (cinco con 1 y dieciocho con 2). En state.hpp, Model::reconcile deja after vacío al invalidar por trabajo pendiente o lectura incompleta y marca degradación tras aplicar una lectura con fila inestable. Registry::accepts impide consumirla. Es consistente con incertidumbre gestionada, sin identificación de la ventana o carrera causal. Hasta la siguiente publicación válida transcurrieron como máximo 22,7061 ms en R2, mediana 9,419 ms, frente a 13,7331 y 6,0304 ms en R1. Son intervalos entre publicaciones, sin V en B16. Empeoró la frecuencia observada y la duración máxima. No hay evidencia de pérdida residual en los 7200 controles F/E ni de equivalencia global. Queda una renovación por CREATE en B16, sin cruce detectado.

**Coste interactivo.** Los [perfiles de etapas](evidence/01b/r2/stages.csv) detallados sin interfaz redujeron la media de reconciliación de 13,247 a 1,332 ms por lote, con cargas distintas. El tiempo acumulado de record pasó de 30,666 a 152,469 ms al publicar más, incluido flush de 10,860 a 36,511 ms. En el diagnóstico interactivo render acumuló 463,333→1690,232 ms y V 181,409→2493,506 ms, máximo de V en R2 1410,562 ms. R2 emitió 50 de 60 operaciones nominales y emparejó 49, frente a 60/60 en R1 instrumentada. El oráculo cambió y la carga externa también. El propietario percibió fluidez. La regresión medida sigue siendo relevante porque la E/S, V y presentación comparten escritor y pueden retrasar trabajo posterior a T3. Sin perfil temporal físico comparable ni justificación para añadir trabajadores.

### Clasificación para decidir

La gravedad describe el impacto potencial. Las frecuencias son observadas en el ensayo y no estiman probabilidades de producción. **1** bloquea por seguridad o corrección si se confirma. **2** requiere aceptar una limitación experimental. **3** corresponde a seguimiento. No se identificó un incidente confirmado de clase 1 en el alcance leído. Las fases indican revisión futura si se autorizan.

| Clase | Riesgo y alcance | Gravedad y evidencia de ocurrencia | Mitigación y recomendación | Revisión |
|---|---|---|---|---|
| 1 condicional | Transferencia, token obsoleto aceptado, duplicado activo, residual confirmado, deuda normal o escritorio inutilizable | Alta. Cero casos demostrados en los controles aplicables. Probabilidad desconocida | Mantener barreras, lectura independiente y salida reversible. Detener aceptación si aparece un caso confirmado | 01B y antes de cualquier consumidor en 04 |
| 2 | Vidas breves, recreación idéntica sin señales, cambios concurrentes o identidad inaccesible | Alta para comandos. 0/1000 breves publicadas, dos renovaciones con espera y una en B16. 194 379 denegaciones repetidas en las series principales | Inventario conservador, invalidación y rechazo de trabajo antiguo. Sin elevar ni autorizar mutaciones con este ensayo | 04 antes de acciones y 05 |
| 2 | Pérdida silenciosa y salud | Alta para vigencia. Replay demuestra desvío en A y corrección observable al vencer B. Frecuencia real desconocida | Escalamiento, relectura y versión global. Conservar ambas variantes, ninguna detecta recreación idéntica invisible | 04 con consumidores reales |
| 2 | Sesión y trazabilidad | Alta si se reutiliza identidad. H y A2 recuperan, 235 sin detalle en A2 y sin transición comprobada B | Suspensión, caducidad y reconstrucción. Mantener la brecha explícita. Revisar contabilidad al integrar sesión | 04 y 12 |
| 2 | D19 parcial, apps, foco, cloak, idiomas y accesibilidad | Media en PoC. Faltan acciones por modo y repetición, sin tasa extrapolable | Conservar declaraciones y controles separados. Verificar la interfaz efectiva y sus acciones cuando existan | 05 y 11 |
| 2 | Picos de CPU con actividad externa | Media. 9/60 cortos y 3/4 Health. Cero de diez largos | Mantener presupuestos e instrumentación por tramo. Revisar carga comparable del consumidor real | 04 y 12 |
| 3 | Escalón de handles | Media. Un escalón sostenido sin pendiente posterior. Causa desconocida | Conservar RAII y control de deuda. Desglosar por tipo si reaparece crecimiento en integración | 04 y 12 |
| 3 | Publicaciones degradadas | Media. 23 en B16, frente a siete. Disponibilidad reducida transitoriamente | Mantener bloqueo de consumo, reintentos acotados y lectura completa. Vigilar duración y residual | 04 |
| 3 | Demora de diagnóstico síncrono | Media. Máximo V de 1,41 s en un perfil | Mantener diagnóstico opcional. Comparar interfaz, registro y modelo por separado antes de estudiar concurrencia | 04 y 05 |
| 3 | Wakeups físicos y energía | Impacto sin cuantificar. NOT MEASURED | Conservar plazos como contadores lógicos. Medir físicamente solo en una campaña autorizada pertinente | 12 |

## Propuesta

Aceptar la evidencia del escritor único, la reconciliación incremental por grupos y el retorno a lectura autoritativa en el alcance de observación probado. Mantener sin selección A/B, política de producción, procesos, COM, trabajadores, composición o consumidores. [Revisar la propuesta de cierre](PHASE_01B_CLOSURE_PROPOSAL.md) antes de cambiar cualquier estado. No se recomienda otra batería ni una tercera iteración. 01B sigue abierta y toda fase siguiente requiere autorización separada.
