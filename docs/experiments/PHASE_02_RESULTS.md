# 02 · Resultados del laboratorio gráfico

**Resultados históricos de entrega.** El [cierre formal](PHASE_02_CLOSURE.md) registra la aceptación de Renato y la matriz definitiva. [Mandato D59–D74](PHASE_02_OWNER_APPROVAL.md) · [Protocolo previo](PHASE_02_TEST_PROTOCOL.md) · [Evidencia](evidence/02/README.md).

La [auditoría complementaria](PHASE_02_COMPLEMENT.md) actualiza el diagnóstico y el alcance de G01–G12, con una [campaña de validación preparada](PHASE_02_VALIDATION_60HZ.md).

El [informe para auditoría independiente](PHASE_02_FINAL_VALIDATION.md) consolida la campaña a 60 Hz, el recorrido físico y el dictamen vigente. Las tablas de este archivo conservan los resultados originales de entrega.

## Entorno

ASUS ROG Strix G16 G614PM_G614PM, Windows 11 Pro 26H2 x64 build 26300.10251, cuenta interactiva de integridad media (RID 8192), AMD Ryzen 9 8940HX de 16 núcleos y 32 procesadores lógicos, 33.511.686.144 bytes de RAM. VS 2022, MSVC 19.44.35230, SDK 10.0.26100.0, CMake y CTest 3.31.6-msvc6. Plan Equilibrado. Controladores NVIDIA 32.0.16.2147 y AMD 32.0.21036.11002.

DXGI enumeró NVIDIA RTX 5060 Laptop (8.282.701.824 bytes dedicados), AMD Radeon 610M (506.920.960 bytes dedicados) y el adaptador de software de Microsoft. Principal 1920×1080 a 96 DPI y 180 Hz configurados en NVIDIA. Secundario 1920×1200 desde (−1920, 0), a 120 DPI y 165 Hz configurados en AMD. DXGI informó 8 bpc y espacio RGB completo G22 P709 en ambas salidas. Sin caracterización de frecuencia efectiva, VRR, HDR o temperatura. El dispositivo D3D11 se pidió por defecto al sistema. La traza conserva su LUID para contrastarlo con salidas y adaptadores. Los presupuestos corresponden al nodo 0 del adaptador usado por el proceso. Dumpbin confirmó x64 e importaciones del sistema y del runtime MSVC. El ejecutable Release de la campaña larga tiene 118.784 bytes.

Fecha local del 27-12-2026, UTC−05. Los manifiestos conservan las marcas UTC del 28. La matriz corta de Release mide el código de `43eac4d6a3a12eb5eaad0e16a716d2422e9e6e73` y cambios documentales de trabajo listados. D46 en Fedora 44 nativo ya acredita 01C y carece de alcance sobre el nuevo código.

El binario de entrega de `9c94dc00cc879cb87ee38d4905b51b3ace1f724f` volvió a pasar 20/20 casos de humo, 3/3 CTest de 02 por configuración y los recorridos automatizados UIA ES/EN y Escape. Su cambio respecto al binario de la prueba larga serializa la invocación UIA con la retirada del HWND. Los resultados largos conservan su binario original.

## Comparación

| Variante | Ruta ejecutada y evidencia | Límite |
|---|---|---|
| A | Direct2D HWND y DirectWrite. Dibujo y temporizador de 16 ms mientras hay animación. Escena propia y salida Win32. | Fondo de HWND opaco. El alfa de elementos se mezcla dentro del destino. Los contadores propios omiten presentación interna de Direct2D. |
| B | DirectComposition, alfa premultiplicado en una swap chain DXGI, opacidad y transformaciones retenidas. Una inversión envía cambios al compositor y la escena puede conservar sus píxeles. | Los commits de propiedad acreditan envío. Su latencia visual y su cadencia requieren instrumentación de salida. |
| C | B y hasta 20 relaciones DWM sobre destino top-level ordinario. Tamaño y recorte de origen, opacidad y cambio de rectángulo de destino. Alta minimizada se excluye y la restauración recupera la relación. | Las transformaciones de un visual DirectComposition tienen alcance sobre ese visual. Las miniaturas DWM requieren su actualización rectangular y el orden frente al texto necesita observación. Chrome externo disponible. |
| D | B e incorporación de una o dos fuentes WGC propias y dos buffers por fuente. Recorte redondeado por geometría de capa Direct2D, textura, texto y escala en la escena propia. | Copia en GPU por fuente y recursos adicionales. Atribución de memoria residente exige DXGI y el controlador. Cobertura de protección limitada a la afinidad aplicada al fixture y al rechazo previo del lab. |

Windows.UI.Composition queda como alternativa documental. La prueba no identificó un requisito capaz de justificar su microprueba frente a la ruta B. Compilar otro framework completo queda fuera del experimento.

## Dictamen por caso

| Caso | Resultado | Alcance |
|---|---|---|
| G01 | REVIEW | 3/3 nuevas en Release y Debug. Batería completa Release 33/34, Debug 31/31. C04, C06_native y C06_provider se definen solo para Release. Fedora 44 nativo pendiente para 02. |
| G02 | PASS | A, B, C y D iniciaron. La inicialización inyectada falló con el panel Win32 superviviente. |
| G03 | REVIEW | BGRA8 PBGRA sintético verificado en Direct2D/WIC con tolerancia ±2 por canal. Pendiente orden visual, halos, opacidad de grupo y observación comparativa de DWM y WGC. |
| G04 | PASS WITH LIMITATIONS | UIA encontró 17 botones con nombre y foco disponible en cada idioma e invocó la salida con código 0. Escape sintético al panel comprobó el cierre cooperativo. Texto DirectWrite con elipsis. Pendiente legibilidad física y recorrido completo de teclado/Narrador. |
| G05 | PASS WITH LIMITATIONS | 1/5/10/20 relaciones verificadas, alta minimizada, restauraciones y baja. Primer frame reconocible y layering/crop visual pendientes. |
| G06 | PASS WITH LIMITATIONS | Una y dos fuentes con fotogramas recibidos, identidad inválida rechazada, recreación por resize, vuelta a cero sesiones al cerrar y rechazo de fixture protegido. Se conserva el bloqueo previo y el alcance de la corrección. Falta validación física de sesión e indicadores. |
| G07 | REVIEW | Prueba temporal portable e inversión en A–D por comandos. El modo reducido B se verificó como cambio inmediato sin animación activa. El dibujo propio y los commits se contaron. Cadencia, continuidad visual y resize durante movimiento requieren recorrido dedicado. |
| G08 | PASS WITH LIMITATIONS | Conversión a 96/120/144/192 DPI probada como política. B se movió físicamente de 96 a 120 DPI con origen negativo y siguió dibujando. Topología por desconexión y 150/200 % físicos pendientes. |
| G09 | NOT MEASURED | QPC, draws, Present/Commit y número de recepciones sirven como telemetría interna. Faltan observación de frames, tiempos visibles, percentiles y pérdida de refrescos. Los contadores propios de A, DComp y DWM tienen distinta atribución. |
| G10 | REVIEW | Matriz corta nativa, instrumentación de CPU/memoria/handles/USER/GDI/hilos, tiempo de pintado de fixtures, uso y presupuesto DXGI. Cobertura de escenarios y ventanas abajo. Percentiles de frame y atribución de motores GPU y DWM por intervalo estabilizado pendientes. |
| G11 | PASS WITH LIMITATIONS | Ocho inyecciones, una cancelación de inicialización y recuperación acotada. Ensayo comprobado mediante condiciones internas. Sin pérdida real de adaptador ni TDR inducidos. |
| G12 | PASS WITH LIMITATIONS | 320 ciclos con baja lógica verificada, salida, caída y bloqueo controlados del hijo, más 30 minutos de estabilidad C con 20 miniaturas. Verificaciones físicas de sesión, acceso al escritorio y Modern Standby pendientes. D44 vigente. |

## Matriz corta y recursos

45 ejecuciones de cardinalidad, incluidas 3 de control con los fixtures de C sin relaciones. La tabla toma los extremos por variante en la muestra activa de 0,55–0,65 s aproximadamente. La CPU se calcula en la ventana entre las muestras visible y activa. Esta ventana incluye comandos y animación, y en ocasiones parte de la carga de inicialización de Windows. WS privado en MB decimales. El registro TSV conserva cada ejecución.

| Variante | Ejecuciones | WS privado activo (MB) | Core-ms/s en ventana activa |
|---|---:|---:|---:|
| A | 12 | 12,85–13,05 | 50,79–155,69 |
| B | 12 | 13,57–14,41 | 50,16–139,24 |
| C | 12 | 13,39–14,66 | 27,50–162,67 |
| D | 6 | 14,45–15,39 | 51,75–108,52 |
| Fixtures C sin relaciones | 3 | 14,01–14,20 | 50,37–82,81 |

El máximo nominal observado de los pools WGC de dos fuentes fue 842.208 bytes (0,803 MiB). Excluye las texturas propias, la swap chain, el alineamiento y la retención del controlador. Los límites de residencia se evalúan aparte con las muestras DXGI local/no local. El tiempo de pintado acumulado de los fixtures mide el cuerpo de WM_PAINT con reloj de pared y forma parte del proceso del laboratorio. El supervisor dispone de muestras externas antes y después. La matriz corta aporta magnitudes ilustrativas, con muy pocas muestras por configuración para sacar conclusiones de cola o de causalidad entre backends.

## Primera pareja estabilizada

En la revisión `fc57b0b11aa14c1aac4e74e2e3a201f5fa1d057f`, la base mantuvo el panel oculto sin escena ni fixtures. B mostró cinco tarjetas propias estáticas en la pantalla principal. Cada escenario estabilizó 120 s y se midió durante 300 s, con las pantallas a 180/165 Hz configurados.

| Escenario | Intervalo (s) | CPU del equipo | Core-ms/s | WS privado final (MB) | Private bytes finales (MB) | Presents propios en intervalo |
|---|---:|---:|---:|---:|---:|---:|
| Base instrumentada | 300,040 | 0,000325 % | 0,104153 | 1,75 | 2,65 | 0 |
| B visible estática | 300,044 | 0,003580 % | 1,145664 | 13,86 | 58,42 | 0 |

B quedó 0,003255 puntos porcentuales y 12,11 MB de WS privado por encima de la base en esta pareja. Los dos Presents iniciales de B precedieron al intervalo. DXGI identificó como dispositivo por defecto el LUID `00000000:000154f7` de NVIDIA. El uso local se mantuvo en 9.539.584 bytes con presupuesto de 7.477.395.456 bytes. El uso no local se mantuvo en 258.048 bytes con presupuesto de 15.950.536.704 bytes. Los handles fueron 396 → 386 y los hilos 24 → 22. Se alcanzaron los objetivos de CPU y WS privado en este intervalo. Falta repetir con la configuración primaria de 60 Hz y medir otros backends de manera comparable.

## Caracterización GPU aparte

Diez consultas del contador CIM de motores durante C con 20 miniaturas aportaron 580 filas de DWM y 140 del laboratorio. El mayor valor por instancia fue 2 % en DWM y 0 % en el laboratorio a la resolución del contador. La serie tardó hasta 383,56 ms por consulta y consumió 484,375 ms de CPU del observador dentro de las consultas. Estas muestras caracterizan actividad por motor y proceso sin una base GPU pareada. Las cifras acumuladas de DWM antes/después del reposo de B incluyen memoria. El campo CPU de DWM por Get-Process quedó vacío por acceso insuficiente al contador de ese proceso.

En un intervalo aparte de 30,13 s durante C, PerfProc registró 56,00 core-ms/s en DWM, 18,67 en el laboratorio que mantiene los fixtures, y 17,11 en el observador de PerfProc. Equivalen aproximadamente a 0,175 %, 0,058 % y 0,053 % del equipo, respectivamente. Los deltas usan CPU y reloj PerfProc en ticks de 100 ns. Son magnitudes absolutas en la sesión observada y no estiman el incremento de DWM atribuible a 20 miniaturas.

Cuatro lecturas con `DwmGetCompositionTimingInfo(nullptr, …)` durante C devolvieron periodos de refresco de 55.528–55.570 ticks QPC a 10 MHz. La tasa de refresco y composición que declaró DWM está alrededor de 180 Hz a nivel de escritorio. La prueba no identifica el refresco efectivo de cada panel ni la cadencia visible del laboratorio.

La consulta ACPI devolvió falta de acceso y no hay temperatura verificada. WPR 10.0.26100.10068 está disponible. WPA, GPUView y PresentMon no se localizaron en PATH durante la comprobación. La investigación de presentación y latencia requiere una fuente de eventos u observación apropiada.

## Estabilidad de C

C mantuvo 20 relaciones DWM en ambos extremos tras 120 s de estabilización. Durante los 1.800,047 s medidos hubo cero dibujos, Presents o commits adicionales propios de la escena, con los fixtures sintéticos activos. Registró 12,882 core-ms/s (0,04026 % del equipo) y WS privado de 14,12 a 14,39 MB. Los handles del proceso pasaron de 395 a 422 y los GDI de 2 a 9. El cierre registró 280 handles, 9 GDI y 6,68 MB de WS privado antes de terminar el proceso. La prueba confirmó cero relaciones, sesiones, buffers y animaciones en la baja. Las variaciones de handles y GDI necesitan caracterización adicional antes de atribuirlas a retención del controlador, caché o fuga.

El proceso respondió a la comprobación nativa en el punto medio, después de unos 15,5 min de la ventana estabilizada. El supervisor verificó salida cooperativa y fin de la prueba. Se conservaron muestras externas y comprobaciones de Explorer y DWM. El test acredita estabilidad del recorrido sintético con la configuración alta observada; la legibilidad y los límites a 60 Hz requieren la campaña física.

Al comparar primera y última baja de los 100 ciclos adicionales, B retuvo de 6,36 a 23,85 MB de WS privado y C de 6,18 a 25,79 MB. Cada lote mostró un handle adicional y mantuvo 2 GDI en ambas muestras. La contabilidad lógica de ambas variantes quedó en cero en cada baja. La tendencia de memoria residente merece seguimiento y los dos extremos no establecen una meseta.

## Incidentes y propuesta

- WGC devolvió `0x80070057` en CreateForWindow dentro del sandbox de herramientas. Se repitió la misma selección de fixtures mediante la misma API en usuario estándar, fuera del sandbox. Los ítems, dos sesiones y los fotogramas se verificaron.
- En `3e6303f`, G06 se bloqueó tras confirmar la recreación por resize al destruir la fuente con su sesión aún activa. El supervisor conservó la traza y terminó exclusivamente el hijo. `43eac4d` coordina el cierre por generación y retira sesión y buffers antes de destruir el HWND. La repetición verificó resize, cierre y denegación ante protección. El incidente original permanece FAIL.
- C04 de 01C falló en Release en la comprobación de un atajo secundario del proceso hijo. La repetición aislada reprodujo el resultado. Las fuentes y el protocolo de 01C conservan su alcance y su historial. El registro de regresión incluye ambos resultados.
- La primera comprobación UIA devolvió cero roles Button. Se añadió un proveedor para los botones Win32, con la acción entregada en el hilo propietario. La prueba de la revisión corregida comprobó 17 roles con foco por idioma y salida invocada en los dos.

## Propuesta original para el propietario

Mantener A como referencia de dibujo y diagnóstico, B como candidato para superficies propias retenidas, C como transporte prioritario dentro de ADR 0005 y D como complemento de laboratorio cuando se necesiten píxeles propios recortables o texto en la capa.

Conservar la fase pendiente de auditoría y dictamen. Completar una campaña física acotada con lectura visual, 60 Hz, atribución de GPU, sesión y recuperación. Revisar las brechas restantes antes de aceptar excepciones. Las decisiones de producción y el cierre requieren aprobación del propietario. [Instrucciones](PHASE_02_WINDOWS.md).
