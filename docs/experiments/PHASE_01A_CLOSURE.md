# Fase 01A · Dictamen experimental del 12 de diciembre de 2026

**ACCEPTED WITH DOCUMENTED EXCEPTIONS · 12 de diciembre de 2026**

El propietario cierra 01A por [D01–D03](PHASE_01B_OWNER_APPROVAL.md). D01 admite R2 sintética pese al FAIL del protocolo individual y sus series NOT MEASURED. D02 acepta la cobertura visual parcial sin medición óptica absoluta ni percentiles de primera imagen. Se traslada el seguimiento temporal a 02. La decisión conserva cada resultado original, las diferencias de build, la atribución limitada de DWM y las restricciones de minimización, protección, afinidad desconocida y aplicaciones reales. Siguen vigentes las validaciones de 02, 05 y 12. [ADR 0005](../adr/0005-previews.md) queda aceptado con alcance limitado. D11 autoriza aparte el PoC 01B.

## Dictamen previo a la decisión del propietario · registro histórico

**ACCEPTANCE PENDING OWNER APPROVAL**

El PoC demostró que una ventana propia puede presentar contenido externo dinámico de fuentes elegibles, conservar la proporción, retirar relaciones y convivir con Explorer. La evidencia respalda la recomendación de usar **DWM Thumbnails como vía principal en el alcance sintético probado**. Queda por resolver la cobertura del protocolo original y de primera imagen. [ADR 0005](../adr/0005-previews.md) conserva la propuesta condicionada. Este dictamen no autoriza 01B.

## Qué se probó y cuándo

- **8 de diciembre.** Tras la investigación de 00, `4cd2d3b` introdujo el visor individual Win32, contador independiente y pruebas de política. `19ba84786dad3b6c3693aa3bce31d45d002e7d14` preparó Windows x64. El [protocolo original](PHASE_01A_NATIVE_PREVIEWS.md) pide enumerar, seleccionar y ajustar una miniatura en un HWND propio.
- **11 de diciembre.** El desarrollador informó la primera serie en Windows 11 Home 25H2, 26200.9711. [Resultados históricos](PHASE_01A_RESULTS.md) separa observación de diagnóstico. Hay una discrepancia de procedencia específica de A08. Su metadata.json dice NT 10.0.26300.0 y carece de UBR y commit. No atribuir A08 con certeza a 26200 ni mezclar las dos series como condiciones idénticas.
- **11 de diciembre, R2.** `c9607674abb93c675c37e557d2e7b0b0da43e650` incorporó la cuadrícula, fuentes layered, verificación de afinidad, pruebas nativas y colector. Codex ensayó fallos, carga abreviada y estabilidad. El desarrollador comprobó A04.2, A05.2, A07.2 y A09.1. `6b6673a500313f4ddce674ebd0bddf58362d777d` consolidó la documentación y el [protocolo R2](PHASE_01A_SCALING.md), sin modificar código ni scripts.
- **12 de diciembre.** A09.2 física identifica esa última revisión, estado COMPLETE, live, Smoke=false y ningún prototipo de fondo. Los SHA-256 de grid y counter de `out/01a-r2/bin` coinciden con GridSHA256 y CounterSHA256 del original. Windows 11 Home 26H2 26300.10251, i7-11370H 4C/8T, 15,70 GiB, Iris Xe 31.0.101.5333, RTX 3060 Laptop 32.0.15.9649 y Parsec virtual detectado. Sesión local, corriente alterna, Turbo, dos pantallas, fuentes a 96 DPI. Los modos de controlador de 144 y 179 Hz no certifican cadencia efectiva.

El [inventario de evidencia](evidence/01a/README.md) identifica originales, hashes, derivados de ChatGPT, automatización de Codex y método de recálculo. Las observaciones visuales corresponden al desarrollador. Codex no recibió vídeos originales en el paquete. Los identificadores A01–A11 de aquí son ensayos, distintos del catálogo de aplicaciones de [FEASIBILITY](../FEASIBILITY.md).

## Matriz de trazabilidad

Se contrastaron los criterios de [ROADMAP](../ROADMAP.md), el apartado final del protocolo inicial, la aceptación R2 y los [requisitos N](../REQUIREMENTS.md). Cada resultado se limita a la fila indicada.

| Requisito | Criterio | Evidencia | Resultado | Limitación | Decisión |
|---|---|---|---|---|---|
| O02, A01 | Contenido externo visible y vivo | Desarrollador, número y franja sin parpadeo ni demora relevante | PASS | Contador a 500 ms | Admitir movimiento sintético |
| O02, A02 | Ajuste proporcional | Horizontal, vertical, maximizar, restaurar, cambiar visor y CTest geometry | PASS | Ampliación algo borrosa | Mantener aspect-fit |
| O02, A03 | Continuidad bajo oclusión | Actualizaciones con cobertura parcial y total | PASS | Fuente de prueba | Admitir oclusión observada |
| O02, A04 | Retirada segura y restauración | R1 liberaba al detectar minimización. R2 normal muestra placeholder. Con ObserveMinimized la relación previa conserva imagen congelada y recupera movimiento al restaurar | PASS WITH LIMITATIONS | Sin alta ya minimizada ni retención larga | Mantener suspensión normal |
| N02/N03, I03, A05 | Respetar restricción y elegibilidad | R2 física 5/5 y Fixtures. Afinidad 0x11 sin imagen, herramienta WS_EX_TOOLWINDOW excluida, normal y estática visibles. Política bloquea afinidad desconocida | PASS WITH LIMITATIONS | Discrepancia R1 sin causa probada, posibles falsos negativos en apps ordinarias | No eludir ni prometer DRM universal |
| N05, A06 | Cerrar fuente y cambiar selección | Físico 1→0 pendientes y nueva selección. [Visor R2](evidence/01a/codex/viewer30.csv) cambia entre dos válidas y protegida, Refresh deja cero | PASS | Conteos de la secuencia automática, sin juicio óptico de cada cambio | Conservar invalidación |
| N01, A07 | Sincronía en movimiento | CSV original a unos 60 FPS, 20/21 en mismo fotograma (95,2 %), mediana 0, máximo absoluto 1 | PASS WITH LIMITATIONS | Un −1, resolución nominal 16,67 ms | Sin garantía temporal |
| A07.2 | Primera imagen reconocible | Seis apariciones y cinco ocultamientos sin bloqueo ni demora perceptible | PASS WITH LIMITATIONS | Observación funcional | Someter alcance a revisión |
| A07.2 | Tiempo desde pulsación, frío/caliente, percentiles | Contacto eléctrico indeterminado | NOT MEASURED | Sin input-to-photon ni p95 | Resolver cobertura óptica antes del cierre |
| N01, A08 | Coste directo y compartido | Serie única E0/E1/E2 corregida desde muestras | PASS WITH LIMITATIONS | CPU DWM ausente y build incierta | Referencia preliminar |
| Protocolo individual | ≥5 series pareadas de seis estados, alternar estática/viva | A08 solo tres estados una vez, R2 usa otro visor | FAIL | Cobertura insuficiente, sin referencia stock separada acreditada | Completar o aprobar excepción |
| Protocolo individual | Inventario elegible e Init por 1/5/10/20, selección por grupo | Un Init comunicado de 10 626 µs | NOT MEASURED | Falta serie comparable | Incluir en resolución del protocolo individual |
| O02, A09.1 | Cardinalidad, movimiento, ajuste y aislamiento | 10/10 físicos, 20 números y franjas, redimensionar y maximizar, al cerrar la 18 quedan 19 vivas y placeholder | PASS WITH LIMITATIONS | Sin planilla de tres ticks por plaza para cada N | Acreditar N=20 visualmente, resto por instrumentación |
| N01, A09.2 | 4 cantidades × 3 estados × 3 repeticiones de 30+60 s | 36 completas, 108 altas y bajas | PASS | Ocho intervalos ausentes | Aceptar matriz R2 |
| N05, A10 | 30 ciclos con recursos acotados y sin deuda | Visor individual R2 y cuadrícula de 20, series 30/100/1000 | PASS | R1 manual incompleta, duración acotada | Acreditar R2 por separado |
| N04, A11 | Terminación forzada, escritorio operativo y relanzamiento | 13/13 físicos, aplicaciones, Inicio, barra, Alt+Tab, archivos, reinicio de Explorer y recuperación sin reiniciar Windows. R2 automatizó relanzar y perder una fuente | PASS WITH LIMITATIONS | Sin repetir control físico completo de escritorio con grid | Admitir recuperación probada |
| Composición R2 | Presentación conjunta en destino Win32 | 20 celdas observadas, 19 tras cierre | PASS WITH LIMITATIONS | Sin capas avanzadas | Comparar en 02 |
| N01/N07, ADR 0015 | Presupuesto de shell y Overview finales | [PERFORMANCE](../PERFORMANCE.md), [TESTING](../TESTING.md) | NOT APPLICABLE | Sin producto completo | Mantener objetivos sin calificarlos |

## Recursos y escalabilidad

**A08.** Las 179 muestras temporales se distribuyen 59/60/60. El resumen histórico confundió comas decimales con separadores de miles. Al recalcular, el visor activo registra 15,5898 MiB residentes, 1,9688 MiB comprometidos privados y 0,000 % CPU. E2−E1 de DWM da +0,1235 MiB residentes y +1,20 puntos porcentuales del motor GPU más ocupado. E1−E0 da +108,50 MiB residentes en un compositor compartido. No hay base para imputar todo el cambio al visor.

**A09.2.** E0 mantiene N fuentes, E1 añade una cuadrícula con vistas previas ocultas y E2 activa N relaciones. Se rotó el orden con destinos frescos y las mismas fuentes por bloque. Se contaron 25 135 filas de procesos y 75 320 de motores GPU. Cobertura 2 152/2 160 (99,63 %), con 56, 58, 59 y 59 intervalos en los órdenes 1, 7, 11 y 22. No se imputaron huecos.

| N | Visor residente MiB | Visor compromiso privado MiB | CPU DWM % | Motor GPU DWM % | Registro acumulado medio ms |
|---:|---:|---:|---:|---:|---:|
| 1 | 14,63 | 1,92 | 0,069 | 0,000 | 0,131 |
| 5 | 13,95 | 1,86 | 0,202 | 0,072 | 0,364 |
| 10 | 13,97 | 1,85 | 0,312 | 0,503 | 0,596 |
| 20 | 13,30 | 1,80 | 0,470 | 0,978 | 1,058 |

Medias de E2 por ensayo. RegisterUs mide llamadas internas acumuladas, sin confirmación de presentación. Los 24 cierres E1/E2 suman 108 registros, 108 bajas, cero invalidaciones, pendientes y fallos declarados. La CPU se normaliza al equipo. El motor más ocupado por PID no representa la suma de las GPU.

| N=20, E2 | CPU % | Residente MiB | Residente privado MiB | Compromiso privado MiB |
|---|---:|---:|---:|---:|
| Visor | 0,000 | 13,30 | 1,33 | 1,80 |
| 20 fuentes agregadas | 0,211 | 262,14 | 27,27 | 36,61 |
| DWM | 0,470 | 270,39 | 188,01 | 483,37 |
| Medidor PowerShell | 0,763 | 179,51 | 116,75 | 141,10 |

El medidor tiene coste propio y la suma residente de fuentes puede contar páginas compartidas varias veces. [Contrastes por cantidad, escenario y rol](evidence/01a/A09-contrasts.csv).

| DWM con 20, E2−E1 | Media | Mediana | Rango entre tres pares |
|---|---:|---:|---:|
| CPU, puntos porcentuales | +0,168 | +0,179 | +0,134 a +0,190 |
| Motor GPU, puntos porcentuales | +0,950 | +0,867 | +0,767 a +1,216 |
| Residente MiB | +0,957 | +1,111 | +0,483 a +1,276 |
| Compromiso privado MiB | +2,014 | +0,645 | +0,518 a +4,878 |

Los máximos instantáneos de DWM en E2 con 20 fueron 1,57 % CPU y 2 % de motor GPU. En el visor no se detectó incremento de CPU. La diferencia residente de −0,50 MiB puede deberse a variabilidad, sin demostrar ahorro.

**A10.** R1 manual añadió 29 altas y bajas, handles y compromiso constantes, unos +12 KiB residentes y cero pendientes al ocultar. En la revisión R2 del visor individual, tras Refresh y selección oculta se pasó de 3/3 a 33/33. Las 30 ocultaciones dejaron cero pendientes e invalidaciones, con 150 handles, 9 GDI, 22 USER y 1 941 504 bytes privados. El residente pasó de 14 295 040 a 14 299 136 bytes. En la serie anterior de cuadrícula, 30/100/1000 ciclos dieron 600/2000/20 000 pares equilibrados. Las 1000 filas hide, incluidos ciclos 1, 10, 500 y 1000, conservaron 161 handles, 9 GDI, 18 USER, 14 082 048 bytes residentes y 1 945 600 privados. Tras perder una fuente en otro ensayo hubo 19 bajas y una invalidación sobre 20. La estabilidad observada no descarta fugas en sesiones largas.

## Verificación de cierre

Codex compiló el 12 de diciembre el árbol de `6b6673a` en Windows 11 Home 26H2 26300.10251 x64, VS 2022, MSVC 19.44.35230 y SDK 10.0.26100.0. Se siguió [SCALING](PHASE_01A_SCALING.md) con preset `windows-x64-release` y directorios separados `out/closure-01a-Release` y `out/closure-01a-Debug`. CTest pasó **8/8 Release y 8/8 Debug** en geometry, eligibility, lifecycle, partial, native_faults, Fixtures, Stability y Metrics. Stability ejecutó su configuración estándar de cinco fuentes. No se repitieron la serie larga de veinte, la matriz física ni el reinicio de Explorer.

Revisión de código a esa fecha en [policy.cpp](../../experiments/01a/policy.cpp) (evaluate, Session::sync), [viewer.cpp](../../experiments/01a/viewer.cpp) (select, refresh, sync), [windows.cpp](../../experiments/01a/windows.cpp) (inspect), [thumbnail.cpp](../../experiments/01a/thumbnail.cpp) (DwmRegisterThumbnail y DwmUnregisterThumbnail) y [grid.cpp](../../experiments/01a/grid.cpp) (MinimizeProbe y telemetría). Se contrastaron [A09](../../scripts/Measure-GWinNOME-A09.ps1), [agregación](../../scripts/Trial-Metrics.ps1) y [estabilidad](../../scripts/Test-GWinNOMEStability.ps1). No se detectó regresión en las pruebas ejecutadas.

## Resolución requerida y riesgos abiertos

El mínimo funcional del [roadmap](../ROADMAP.md) está cubierto. El protocolo R2 fija formalmente **tres repeticiones de E0/E1/E2 para la cuadrícula**. El encabezado del protocolo inicial lo conserva como histórico. Ningún texto sustituye expresamente los cinco pares de seis estados del visor individual ni equipara ambos instrumentos. La aceptación R2 pide primera imagen satisfactoria y su sección óptica pide medición. No hay umbral numérico específico aprobado para el banco. La observación visual favorable no completa esa medición.

Para cerrar, el propietario debe resolver dos puntos, mediante evidencia complementaria o excepción expresa registrada en este expediente.

1. Completar el protocolo individual pendiente o aceptar el alcance R2 en su lugar, dejando identificadas las omisiones de inventario, estados y repeticiones.
2. Aportar medición óptica trazable y desglose visual pendiente por cantidad o aceptar la aparición funcional y la cobertura visual disponible como suficientes para 01A. En ese caso registrar el seguimiento temporal en 02. No se ha concedido ninguna excepción.

Los objetivos ideales de <100/<200 MB privados residentes, <0,5 % de CPU en reposo, respuesta visual <100 ms y 60 Hz siguen propuestos para el producto. No son umbrales de aprobación automática del PoC. Se mantienen abiertos los [riesgos](../RISKS.md) 2, 3, 4 y 6.

- **01B** puede estudiar orden, identidad y reconciliación. [Transición](PHASE_01B_TRANSITION.md) sujeta a autorización independiente.
- **02** compara capas, clipping, animación, transformaciones, DComp y WGC permitida. Incluir alta ya minimizada, retención prolongada y restauración, DPI mixto, monitores, frecuencia efectiva, latencia y memoria gráfica/VRAM. La GPU directa del visor quedó ausente y USER/GDI de DWM devolvieron acceso denegado (Win32 5). No sustituir ausentes por cero.
- **05** contrasta aplicaciones reales, empaquetadas y varios mecanismos gráficos, incluidos falsos negativos por afinidad desconocida. Una exposición de contenido restringido obliga a detener esa vía.
- **12** amplía duración, hardware, versiones, carga y recuperación. Un equipo, fuentes sintéticas de 2 Hz y DWM compartido limitan la extrapolación. Mantener separadas las builds y repetir casos críticos en los extremos soportados.
