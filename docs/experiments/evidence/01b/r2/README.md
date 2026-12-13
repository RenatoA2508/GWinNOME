# Evidencia de 01B-R2

[Resultados y dictamen](../../../PHASE_01B_R2_RESULTS.md) · [Protocolo](../../../PHASE_01B_R2_TEST_PROTOCOL.md) · [Guía física](../../../PHASE_01B_R2_MANUAL.md) · [Comandos](../../../../WINDOWS_DEVELOPMENT.md#01b-r2) · [R1](../README.md)

Originales locales en out/01b-r2-final del 13 de diciembre de 2026. Candidata de pruebas `26ed340e10f6c5db0e44e9ba003ee162b6bcbe5d`. Cada nombre de carpeta empieza por el ensayo y el prefijo siguiente. Cycles d307af, Lifecycle 9cf3cd, Brief e43a41, Overflow b6b803, Apps d1bd06, Profile 800995, Health 56c0b0, Matrix a56369, Idle eea50b y Soak af3eee. Los dos intentos Overflow 9c82f9 y 7e745a quedaron incompletos por presión de memoria, con cero y dos ejecuciones terminadas. Se conservan en los manifiestos y se distinguen con partial. Las diez ejecuciones completas no incluyen esos dos controles adicionales.

## Tablas revisadas

| Archivo | Interpretación |
|---|---|
| [manifests.csv](manifests.csv) | Revisión, SHA-256 de observador, fixture y recolector, inicio, plataforma, QPC, energía y RAM libre inicial. Los roles r1A/r1B usan controlRevision y sus hashes. Digest por carpeta según [algoritmo R1](../README.md), excluidos los cuatro derivados locales del lector histórico. |
| [runs.csv](runs.csv) | Resultados por proceso de ensayo. Stock solo fixture. full cuenta lecturas autoritativas, incluso repetidas antes del commit. membership cuenta recorridos de pertenencia, incremental cuenta lotes locales, escalations intentos locales derivados a completa. R1 intacta estima full por publicaciones sin stop. No sumar columnas como lotes disjuntos. joined son grupos incorporados antes de publicar. failed y degraded cuentan lecturas fallidas y publicaciones degradadas. processedLoss exige pérdida consumida. untraced compara admisiones con multiplicidad exportada y descartes. |
| [queries.csv](queries.csv) | Consultas por atributo del modelo y operaciones de handle. native suma esas columnas, excluye enumeraciones, QPC, auditor y consultas de infraestructura. No representa el total de llamadas al SO. |
| [latency.csv](latency.csv) | Milisegundos por ejecución y pool por tamaño y modo, orden superior. internal usa parejas, allInternal todos los grupos válidos por primera recepción. batch usa una entrada por versión de los grupos del tramo. life y gap proceden de intención y confirmación del fixture. |
| [comparison.csv](comparison.csv) | Diferencias R2 menos R1 contemporánea por índice y percentiles agrupados en N=20. El porcentaje se omite con base cero. CPU en puntos de máquina. |
| [resources.csv](resources.csv) · [summary.csv](summary.csv) | Rol, tramo y tamaño, segundos entre extremos, CPU normalizada, core-ms/s y picos en bytes, handles e hilos. Resumen entre lanzamientos. burstBracket incluye bordes de muestreo. Fragmentos cortos sensibles a resolución. |
| [stages.csv](stages.csv) | Perfil temporal opcional. Totales y máximos QPC inclusivos. Percentiles por límite superior de cubeta de ticks de ancho binario, acotados por máximo. Un cero ocupa la primera cubeta. El resto de percentiles de latencia usa muestras exactas. |
| [audit.csv](audit.csv) · [lifecycle.csv](lifecycle.csv) | Conteos acumulados V incluyendo transitorios y estados desconocidos. Controles por paso a partir de 500 ms. En runs, controlDiff y controlUnknown pertenecen al control de ráfaga. tags cuenta etiquetas publicadas, incluso sin token. |
| [continuity.csv](continuity.csv) · [plateau.csv](plateau.csv) | Por etiqueta sintética y por cuarto de muestras respectivamente. Tokens sucesivos y cobertura, sin HWND o identificadores nativos. |
| [apps.csv](apps.csv) · [manual.csv](manual.csv) | Resultado local de la sonda pasiva en las aplicaciones del protocolo y plantilla sin completar para el operador. Un campo vacío no afirma cero. |

## Reproducción y límites

Aplicar [Read-GWinNOME01BR2.py](../../../../../scripts/Read-GWinNOME01BR2.py) a las carpetas de la serie final excepto Apps, incluyendo --partial para los intentos interrumpidos y añadiendo Profile-cf96 de out/01b-r2-trials para Baseline. El lector no emite trazas crudas. Conserva las de cada proceso bajo out con sus T0, confirmación, T1, último, T2, T3, log de publicaciones, audit, states, events, cost y spans si corresponde. En spans, first y last delimitan los extremos del trabajo de cada etapa entre vaciados y calls y ticks son acumulados. ready llega hasta antes de volcar el propio perfil. between incluye espera bloqueante. Un fallo de escritura o cierre incompleto invalida la serie. Conservar los registros de CTest en cada árbol de compilación.

Los directorios preliminares [d873d49](preliminary/d873d49/runs.csv), [281dced](preliminary/281dced/runs.csv) y [4d360a2](preliminary/4d360a2/runs.csv) proceden de out/01b-r2-trials, out/01b-r2-verified y out/01b-r2-candidate. Incluyen manifiestos y resultados individuales, separados de la calificación. d873d49 contiene además una copia de las filas Baseline de 429e37a para el contraste inicial. Conservar también las sondas preliminares locales. La primera lectura auxiliar de los perfiles encontró que Baseline carecía de las nuevas columnas de duplicados. Se corrigió el lector para dejarlas vacías. No hubo cambio de binario por este ajuste.

No publicar binarios, registros locales, capturas, claves de ventana, identificadores de proceso o usuario ni datos de sesión. No subir estos derivados sin autorización.
