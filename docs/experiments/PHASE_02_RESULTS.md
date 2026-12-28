# 02 · Resultados del laboratorio gráfico

**Pendiente de auditoría y aceptación final de Renato.** [Mandato D59–D74](PHASE_02_OWNER_APPROVAL.md) · [Protocolo previo](PHASE_02_TEST_PROTOCOL.md) · [Evidencia](evidence/02/README.md).

## Entorno

ASUS ROG Strix G16 G614PM_G614PM, Windows 11 Pro 26H2 x64 build 26300.10251, cuenta interactiva de integridad media (RID 8192), AMD Ryzen 9 8940HX de 16 núcleos y 32 procesadores lógicos, 33.511.686.144 bytes de RAM. VS 2022, MSVC 19.44.35230, SDK 10.0.26100.0, CMake y CTest 3.31.6-msvc6. Plan Equilibrado. Controladores NVIDIA 32.0.16.2147 y AMD 32.0.21036.11002.

DXGI enumeró NVIDIA RTX 5060 Laptop (8.282.701.824 bytes dedicados), AMD Radeon 610M (506.920.960 bytes dedicados) y el adaptador de software de Microsoft. Principal 1920×1080 a 96 DPI y 180 Hz configurados en NVIDIA. Secundario 1920×1200 desde (−1920, 0), a 120 DPI y 165 Hz configurados en AMD. DXGI informó 8 bpc y espacio RGB completo G22 P709 en ambas salidas. Sin caracterización de frecuencia efectiva, VRR, HDR o temperatura. El dispositivo D3D11 se pidió por defecto al sistema. La traza conserva su LUID para contrastarlo con salidas y adaptadores.

Fecha local del 27-12-2026, UTC−05. Los manifiestos conservan las marcas UTC del 28. La matriz corta de Release mide el código de `43eac4d6a3a12eb5eaad0e16a716d2422e9e6e73` y cambios documentales de trabajo listados. D46 en Fedora 44 nativo ya acredita 01C y carece de alcance sobre el nuevo código.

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
| G04 | PASS WITH LIMITATIONS | UIA encontró 17 botones con foco disponible en cada idioma e invocó la salida con código 0. Texto DirectWrite con elipsis. Pendiente legibilidad física y recorrido completo de teclado/Narrador. |
| G05 | PASS WITH LIMITATIONS | 1/5/10/20 relaciones verificadas, alta minimizada, restauraciones y baja. Primer frame reconocible y layering/crop visual pendientes. |
| G06 | PASS WITH LIMITATIONS | Una y dos fuentes con fotogramas recibidos, identidad inválida rechazada, recreación por resize, vuelta a cero sesiones al cerrar y rechazo de fixture protegido. Se conserva el bloqueo previo y el alcance de la corrección. Falta validación física de sesión e indicadores. |
| G07 | REVIEW | Prueba temporal portable e inversión en A–D por comandos. El modo reducido B se verificó como cambio inmediato sin animación activa. El dibujo propio y los commits se contaron. Cadencia, continuidad visual y resize durante movimiento requieren recorrido dedicado. |
| G08 | PASS WITH LIMITATIONS | Conversión a 96/120/144/192 DPI probada como política. B se movió físicamente de 96 a 120 DPI con origen negativo y siguió dibujando. Topología por desconexión y 150/200 % físicos pendientes. |
| G09 | NOT MEASURED | QPC, draws, Present/Commit y número de recepciones sirven como telemetría interna. Faltan observación de frames, tiempos visibles, percentiles y pérdida de refrescos. Los contadores propios de A, DComp y DWM tienen distinta atribución. |
| G10 | REVIEW | Matriz corta nativa, instrumentación de CPU/memoria/handles/USER/GDI/hilos, tiempo de pintado de fixtures, uso y presupuesto DXGI. Cobertura de escenarios y ventanas abajo. Percentiles de frame y atribución de motores GPU y DWM por intervalo estabilizado pendientes. |
| G11 | PASS WITH LIMITATIONS | Ocho inyecciones, una cancelación de inicialización y recuperación acotada. Ensayo comprobado mediante condiciones internas. Sin pérdida real de adaptador ni TDR inducidos. |
| G12 | PASS WITH LIMITATIONS | 320 ciclos con baja lógica verificada, salida, caída y bloqueo controlados del hijo. Verificaciones físicas de sesión, acceso al escritorio y Modern Standby pendientes. D44 vigente. |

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

## Incidentes y propuesta

- WGC devolvió `0x80070057` en CreateForWindow dentro del sandbox de herramientas. Se repitió la misma selección de fixtures mediante la misma API en usuario estándar, fuera del sandbox. Los ítems, dos sesiones y los fotogramas se verificaron.
- En `3e6303f`, G06 se bloqueó tras confirmar la recreación por resize al destruir la fuente con su sesión aún activa. El supervisor conservó la traza y terminó exclusivamente el hijo. `43eac4d` coordina el cierre por generación y retira sesión y buffers antes de destruir el HWND. La repetición verificó resize, cierre y denegación ante protección. El incidente original permanece FAIL.
- C04 de 01C falló en Release en la comprobación de un atajo secundario del proceso hijo. La repetición aislada reprodujo el resultado. Las fuentes y el protocolo de 01C conservan su alcance y su historial. El registro de regresión incluye ambos resultados.
- La primera comprobación UIA devolvió cero roles Button. Se añadió un proveedor para los botones Win32, con la acción entregada en el hilo propietario. La prueba de la revisión corregida comprobó 17 roles con foco por idioma y salida invocada en los dos.

Propuesta técnica para auditoría: mantener A como referencia de dibujo y diagnóstico, B como candidato para superficies propias retenidas, C como transporte prioritario dentro de ADR 0005 y D como complemento de laboratorio cuando se necesiten píxeles propios recortables o texto en la capa. Mantener como condición de aceptación una campaña física acotada antes del dictamen, incluyendo lectura visual, 60 Hz, atribución de GPU, sesión y recuperación, más revisión de cualquier brecha restante. Las decisiones de producción y el cierre requieren aprobación del propietario. [Instrucciones](PHASE_02_WINDOWS.md).
