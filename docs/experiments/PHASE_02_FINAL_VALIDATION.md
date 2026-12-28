# 02 · Validación final para auditoría independiente

**[PHASE 02 — ACCEPTED WITH LIMITATIONS](PHASE_02_CLOSURE.md).** Renato aprobó el cierre. El [índice de evidencias](evidence/02/README.md#custodia-y-verificación-de-cierre) registra el cotejo de Codex y el alcance de la revisión independiente. Evidencia Windows de cierre de recopilación referida a `60e25af447b03f1306eb3fcbf2dc10f4eda8082f`. Los manifiestos de campañas anteriores identifican sus propias revisiones y binarios. [Mandato D59–D74](PHASE_02_OWNER_APPROVAL.md) · [Protocolo](PHASE_02_TEST_PROTOCOL.md) · [Índice de evidencia](evidence/02/README.md).

## Matriz G01–G12

Los estados de la tabla corresponden a cada objetivo. Un intento adverso conserva su clasificación aunque una repetición posterior acredite el caso. Las observaciones humanas y los oráculos automáticos se conservan por separado.

| Caso | Dictamen | Evidencia y límites |
|---|---|---|
| G01 | PASS WITH LIMITATIONS | MSVC x64 Release y Debug dieron 3/3 pruebas de 02 por configuración. Fedora 45 Workstation nativo dio **PASS 3/3**. La batería histórica Release dio 33/34 y Debug 31/31. C04 de 01C conserva **FAIL** en esa sesión por Ctrl+Mayús+F5 ya registrado, error Win32 1409, titular sin identificar. [Diagnóstico C04](PHASE_02_COMPLEMENT.md#c04-de-01c--diagnóstico-acotado). |
| G02 | PASS | A–D iniciaron. La inyección de fallo de inicialización dejó operativo el panel Win32 y se comprobó el cierre. |
| G03 | REVIEW | D2D/WIC verificó el patrón BGRA8 premultiplicado con tolerancia ±2 por canal. La nota A/B se refiere a la inversión. El orden, los halos, el recorte y la opacidad de grupo en pantalla carecen de un registro específico. |
| G04 | PASS WITH LIMITATIONS | UIA verificó 17 botones con nombre y foco por idioma, cierre por UIA y prueba sintética de Escape. La observación física agrupada carece de detalle sobre legibilidad, Tab/Mayús+Tab y Narrador ES/EN. |
| G05 | PASS WITH LIMITATIONS | Cardinalidades 1/5/10/20, alta ya minimizada, restauración y baja acreditadas. Renato comunicó conformidad general. El orden, las etiquetas y el recorte visibles carecen de observaciones individuales. Primera imagen fría/caliente **NOT MEASURED**. |
| G06 | PASS WITH LIMITATIONS | Fixtures propios, dos fuentes como máximo, dos buffers por fuente, resize, cierre y rechazo de identidad/fixture protegido ejercitados. El intento WGC original que se bloqueó conserva **FAIL** y la repetición corregida está registrada. En el recorrido D hubo conformidad general, dos inicios, una denegación y cero recursos lógicos de captura al cierre. Indicadores y protección visual carecen de verificación individual. La barrera durante suspensión se evalúa en G12. |
| G07 | PASS WITH LIMITATIONS | Reversión, tiempo y movimiento reducido tienen oráculos internos. Renato observó una inversión fluida en A/B. La nota carece de detalle de interrupción, resize y cancelación, y la cadencia visible es **NOT MEASURED**. |
| G08 | PASS WITH LIMITATIONS | Política portable 96/120/144/192 DPI y traslado anterior de B entre 96 y 120 DPI con origen negativo acreditados. La última traza acredita la topología de dos salidas a 96/120 DPI. Traslado en ese bloque, desconexión y 150/200 % físicos carecen de verificación específica. |
| G09 | NOT MEASURED | QPC, Present, Commit y recepciones son señales internas. ETW de PresentMon no arrancó en usuario estándar y no se obtuvo una toma óptica calificada. Cadencia visible, p50/p95/p99, refrescos perdidos, Presents descartados, primera respuesta, primera imagen e input-to-photon quedan **NOT MEASURED**. |
| G10 | REVIEW | Multimonitor 14/18, con dos repeticiones calificadas de A–D y tres bases de cada tipo. Piloto monomonitor separado 2/2. Los cuatro casos A–D de r3 quedan **NOT MEASURED**. Actividad GPU periódica atribuible a 60 Hz **NOT MEASURED**. Véanse dispersión y límites abajo. |
| G11 | PASS WITH LIMITATIONS | Inyecciones controladas, una reconstrucción por incidente, fallback y supervisión del hijo acreditados. Pérdida física de adaptador o TDR fuera del ensayo. |
| G12 | REVIEW | La [prueba dirigida posterior](PHASE_02_G12_DISPLAY_VALIDATION.md#recorrido-físico-dirigido) dio **PASS** con la señal Off en el modo experimental optativo y un fixture. Conserva el **FAIL** de retirada del intento original y la incertidumbre sobre sus recursos durante la transición. La ruta original y las transiciones sin cobertura siguen en **REVIEW**. D44 sigue pendiente. |

## G12 · Escena y recursos en Modern Standby

La nota original del propietario conserva su marca `PASS` y documenta dos resultados distintos. Durante el bloqueo desapareció la escena y el contador volvió a cero. Durante la suspensión, la escena y el estado observado se mantuvieron. Se conserva esa observación literalmente en `G08-G12-session.human.json`.

| Evidencia | Hecho acreditado |
|---|---|
| Traza, reloj monotónico del laboratorio | Primer inicio WGC del fixture 0 en `21957.247645`. Barreras de generación 2 y 3 en `21975.920491` y `21975.928001`. El siguiente inicio WGC aparece en `22020.751519`, tras órdenes explícitas de mostrar y activar captura. |
| Registro System, UTC | Kernel-Power 506 a las 17:23:18.6401448, entrada en Modern Standby por `Screen Off Request`. Kernel-Power 507 a las 17:23:22.3322145, salida por `Input Keyboard`. Registros 7453 y 7456. Son eventos contemporáneos de Windows. La traza no contiene un anclaje UTC por fotograma ni un muestreo de recursos en ambos extremos de esa transición. |
| Traza tras el segundo inicio | No aparece otra barrera antes de cerrar. Hay una entrada `model_ready=7` y la muestra de salida en `22086.697625` acredita `wgc=0`, `dwm=0`, `pool_nominal_bytes=0` y `animations=0`. Los contadores de recepción y Present de esa muestra son acumulados. |

**Bloqueo observado en el intento original.** No se acreditó la retirada segura de la escena y la captura ante esa transición. La escena permaneció según el propietario y la traza carece de la barrera posterior al segundo inicio. Los originales no permiten afirmar que hubo entrega de fotogramas, una sesión activa con escena oculta, retención de píxeles o reanudación automática durante Modern Standby. El cero lógico al salir acredita el cierre cooperativo. Tampoco se acreditó que el proceso recibiera o perdiera un mensaje concreto de energía. [Manejador y barrera](../../experiments/02/lab.cpp).

En los escenarios probados no hay evidencia de captura de una fuente ajena, efectos sobre ventanas de terceros, pérdida del escritorio, pérdida de la ruta independiente de recuperación ni dependencia de elevación del laboratorio. La denegación de ETW afecta a G09. La falta de retirada durante la suspensión es una desviación de seguridad con efecto observado en la escena. El estado de captura y recursos durante la transición sigue sin resolver. D22 mantiene la prohibición de operar sobre ventanas reales usando tokens experimentales. D44 conserva su barrera independiente.

### Opciones de intervención para revisión del propietario

Renato autorizó una única intervención sobre la notificación de pantalla de la sesión. [Validación dirigida de G12](PHASE_02_G12_DISPLAY_VALIDATION.md).

En `b5db533`, el manejador `WM_POWERBROADCAST` en `experiments/02/lab.cpp` llama a `Lab::session_barrier` para `PBT_APMSUSPEND` y `PBT_APMRESUMEAUTOMATIC`. La barrera avanza la generación y usa `Lab::teardown` en el hilo propietario. Microsoft distingue las fases Screen Off y Sleep de una sesión Modern Standby. Los eventos 506/507 de este intento acreditan la sesión del sistema y dejan sin establecer la fase Sleep, el mensaje entregado a la aplicación y el momento de cualquier liberación. Contratos consultados el 28-12-2026. [Fases de Modern Standby](https://learn.microsoft.com/en-us/windows-hardware/design/device-experiences/modern-standby-states).

| Opción | Alcance e impacto |
|---|---|
| Diagnóstico acotado | Proponer telemetría de registro y recepción de señales de energía en el HWND propio, con UTC y QPC correlacionados, motivo de barrera, generación y recuentos antes y después de retirar recursos. La captura sigue limitada a un fixture, sin registrar píxeles. Permite distinguir lo que entregó Windows de lo que ejecutó la aplicación. Por sí sola no cambia el resultado G12. |
| Retirada conservadora por estado de pantalla de la sesión | Proponer `RegisterPowerSettingNotification` para `GUID_SESSION_DISPLAY_STATUS` en el panel. Estado Off retira la escena y los recursos por la barrera existente. Estado desconocido o fallo de registro impide habilitar WGC en esa sesión hasta contar con una señal válida. Si llega On, solo restablece elegibilidad para una acción explícita en sesión activa. La retirada también se aplicaría al apagado normal de pantalla. Verificar primero que el HWND recibe la señal en la G16 y en qué momento. [Registro de notificaciones](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-registerpowersettingnotification) · [Estados de pantalla en sesión interactiva](https://learn.microsoft.com/en-us/windows/win32/power/power-setting-guids). |
| Suscripción explícita a suspensión y reanudación | Considerar `RegisterSuspendResumeNotification` en el mismo HWND si la telemetría muestra una brecha de señal que esta suscripción pueda cubrir. Mantener una única barrera idempotente con estado de sesión y retirada de recursos en el hilo propietario. Es una señal complementaria. Su entrega durante la transición concreta debe comprobarse. [Registro de suspensión y reanudación](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-registersuspendresumenotification). |
| Aislamiento operativo inmediato | Terminar el laboratorio antes de suspender o dejar fuera WGC en sesiones destinadas a transiciones de energía. Conserva el acceso a la evidencia y limita la exposición, con pérdida de cobertura durante la transición. G12 y D44 siguen abiertos. |

La intervención mínima recomendada, si Renato la autoriza, es instrumentar y validar la señal de apagado de pantalla en el mismo HWND y reutilizar la barrera existente. Basta un recorrido dirigido de G12 con un fixture, un bloqueo de control y una transición Modern Standby corroborada en Windows. El criterio es registrar la retirada de la escena y cero recursos lógicos al ejecutar la barrera, ausencia de entregas de una generación anterior, escritorio accesible y captura únicamente tras una nueva acción explícita. Si las señales o la correlación son insuficientes, conservar `REVIEW` y el aislamiento. El alcance se limita al laboratorio de Nivel 1 y deja D44 pendiente. Esta entrega contiene solo documentación y empaquetado.

## Campaña a 60 Hz y diagnóstico previo

La serie multimonitor conservó la pantalla ASUS VG249QL3A como principal a 1920×1080, 96 DPI y 60 Hz configurados, y la integrada a 1920×1200, 120 DPI, 60 Hz configurados y origen horizontal negativo. Cada caso acreditado usó 120 s de estabilización y 300 s de medida. El criterio DWM de 59–61 Hz se mantuvo. El diagnóstico previo a la reanudación dio 32/32 lecturas dentro del intervalo (59,734–60,000 Hz). Entre 68 lecturas previas a casos se conservaron dos fuera, 55,535 y 49,962 Hz. La última impidió iniciar A r3. El preflight de energía rechazado y el intento fallido de Windows r3 también se conservan. Los extremos DWM describen el escritorio.

| Escenario multimonitor | n | CPU lab % equipo, mín.–máx. | WS privado lab, MB decimales | CPU DWM % equipo, mín.–máx. | Presents propios |
|---|---:|---:|---:|---:|---|
| Windows sin lab | 3 | — | — | 0,129221–0,134267 | — |
| Panel oculto | 3 | 0,000163–0,000325 | 1,68–1,73 | 0,116624–0,127782 | 0/0/0 |
| A, cinco tarjetas | 2 | 0,002116–0,002929 | 12,09–12,21 | 0,124098–0,125620 | 0/0 instrumentados |
| B, cinco tarjetas | 2 | 0,002604–0,004069 | 13,75–13,84 | 0,126472–0,128983 | 0/0 |
| C, cinco miniaturas | 2 | 0,022133–0,025551 | 13,65–13,88 | 0,164212–0,167472 | 0/0 |
| D, dos fuentes | 2 | 0,057446–0,058260 | 17,89–17,95 | 0,162936–0,171082 | 3308/3321 |

Las ventanas medidas quedaron por debajo de 0,5 % de CPU normalizada y de 100 MB de WS privado, incluido el panel oculto. Los 200 MB de WS privado activo se cumplen en las muestras disponibles de la matriz corta y las ventanas con escena visible. Las cifras de D incluyen captura activa de fixtures en movimiento. Se cuentan llamadas propias a Present. A no instrumenta los Presents internos de Direct2D y C puede actualizar miniaturas en DWM sin una llamada propia. Frente a la base Windows de la misma repetición, el delta descriptivo de CPU DWM fue A −0,007583/−0,003601 puntos porcentuales, B −0,002698/−0,002749, C +0,032531/+0,038251 y D +0,031255/+0,041861. Estos deltas incluyen la variación de la sesión. Los componentes y ventanas de instrumentación se identifican en los TSV. Las metas de 16,67 ms de mediana, 95 % de intervalos dentro de 25 ms y p95 visible inferior a 100 ms quedan **NOT MEASURED**.

El piloto ASUS solamente preserva su propia base Windows y B. Sus 56 lecturas DWM quedaron dentro de 59–61 Hz. B registró 0,002441 % de CPU, 14,03 MB de WS privado y cero Presents propios en la ventana. Ambas topologías tienen series separadas. En memoria B/C se observó recuperación parcial después de ocultar y estabilización aparente en el último minuto medido. La tendencia entre series, los handles/GDI de la sesión larga de C y el diagnóstico de objetos vivos D3D11 quedaron abiertos. [Caracterización anterior](PHASE_02_COMPLEMENT.md#memoria-bc).

## Fedora 45 nativo

**PASS 3/3.** Renato ejecutó el procedimiento en Fedora 45 Workstation x86_64 nativo (`virtualization=none`), en `b5db533b6a60c6a2fdbb5e019f9153a6f58a851b` y con árbol limpio según el registro. Con GCC 16.2.1 y CMake/CTest 4.3.0, compiló `render_policy_tests` y aprobó `render.geometry`, `render.generations` y `render.motion`. Se cotejó el archivo original, byte por byte mediante SHA-256, con el digest comunicado por la auditoría independiente: `396ec8db8e31a19b8b4ee558bc0f00013b19530545d3f9d8dcfa4166b38ef12d`. El ZIP conserva el archivo original en `fedora45/phase02-fedora45.txt`. Fedora Workstation 44 con GNOME Shell y Mutter 50.6 permanece como referencia original. D46 acredita exclusivamente la campaña de 01C sobre Fedora 44 nativo. [Procedimiento](PHASE_02_VALIDATION_60HZ.md#4-fedora-45-nativo-y-entrega) · [D46](evidence/01c/README.md#complemento-fedora-44-nativo-d46).

## Propuesta experimental previa al cierre

La propuesta siguiente se conserva como antecedente. El [dictamen de Renato](PHASE_02_CLOSURE.md) y D75–D80 establecen el estado vigente.

Remitir el expediente completo y el suplemento G12 a auditoría independiente. Considerar acreditada la retirada en el intento dirigido con la ruta optativa. Mantener aislada la ruta original durante transiciones de energía y aplazar cualquier aceptación general de G12. Los resultados justifican conservar A como referencia diagnóstica, B como candidato de escena propia retenida, C como transporte prioritario en el alcance de ADR 0005 y D como técnica complementaria de laboratorio con fuentes sintéticas. Una eventual propuesta de cierre debe conservar las limitaciones de atribución visual, cobertura a 60 Hz, accesibilidad, memoria y transiciones de sesión. La aceptación queda reservada a Renato.

D01–D74 conservan sus alcances. ADR 0005 conserva su alcance histórico Accepted. ADR 0016–0018 siguen Accepted exclusivamente para 01B/01C/01D respectivamente. ADR 0002/0011/0012 cubren las herramientas de 02 según D60. ADR 0003/0004/0007/0008/0015 siguen Proposed. La Fase 03 continúa sin autorización.
