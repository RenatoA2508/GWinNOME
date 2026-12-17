# 01C · Resultados de Keyboard and Gesture Integration

**01C — IMPLEMENTED, PHYSICAL VALIDATION PENDING** · 13 de diciembre de 2026 · actualización del 17 de diciembre

[Decisiones D29–D38](PHASE_01C_OWNER_APPROVAL.md) · [Contratos, fuentes y diseño](PHASE_01C_KEYBOARD_GESTURES.md) · [Protocolo previo](PHASE_01C_TEST_PROTOCOL.md) · [Hashes y expediente](evidence/01c/README.md) · [Continuar](PHASE_01C_MANUAL.md).

**[Incidente C09 y revisión de C07–C08](PHASE_01C_C09_INCIDENT.md).** Se confirmó una infracción de acceso en InputHost.dll al despachar movimiento tras la pérdida de foco. La mitigación de ce5b690 pasó las pruebas selectivas con el controlador deshabilitado. Falta validarla físicamente. [Reanudar desde C09-direct-abajo-1](PHASE_01C_MANUAL.md).

## Entorno observado

La comprobación previa encontró main limpio, HEAD, origin/main y ls-remote en `f839b44cfda8cc67da0b247ca03f804baada810d`. Sin revisiones posteriores en el remoto consultado. Sesión local Console, integridad media S-1-16-8192 y sin elevación. El equipo ASUS TUF Dash F15 informa hipervisor presente, dato insuficiente para afirmar ejecución en VM. Windows 11 Home 26H2 x64 10.0.26300.10251. Intel Core i7-11370H, 8 lógicos, 16 461 136 KiB visibles (15,70 GiB). Iris Xe 31.0.101.5333, RTX 3060 Laptop 32.0.15.9649 y adaptador virtual Parsec 0.45.0.0 enumerados. Sin atribución a una GPU concreta. Teclados configurados es-EC latinoamericano 300A:0000080A y en-US 0409:00000409. Sin determinar distribución efectiva de cada aplicación.

PowerShell 5.1 x64, VS 2022 Build Tools 17.14.45, MSBuild 17.14.60, MSVC x64 19.44.35230 v143 14.44.35207, SDK 10.0.26100.0, CMake y CTest 3.31.6-msvc6, Ninja 1.12.1 disponible. Preset windows-x64-release con generador VS y árbol out/01c, destinos gwin-input-lab e input_tests. No se instaló ni actualizó nada. Fedora 44 nativo no disponible en esta sesión Windows. Pendiente una ejecución del propietario, sin sustituirla por WSL.

## Capacidad frente a observación

| Vía | Evidencia aquí | Límite |
|---|---|---|
| Teclado global | User32 concedió Ctrl+Shift+F9 y F10. Colisión entre procesos y recuperación verificadas. | C07 acredita aperturas físicas. La pulsación mantenida quedó ambigua. La lista de alternativas se limita a Ctrl+Shift+F5–F11. |
| Panel y selección | BM_CLICK sobre controles propios produjo Show, Suspend, reactivación y cambio de etiquetas ES/EN. Show quedó visible sin foco. | C07 muestra activaciones con foco y Escape. Queda C10, incluido Narrador. |
| Headers y metadatos | winuser.h, windows.ui.input.h, proyección C++/WinRT, Windows.winmd y Windows.UI.winmd contienen los símbolos pertinentes. UniversalApiContract 19.0.0.0. User32 exporta RegisterTouchpadCapableWindow y GetPointerTouchpadInfo. | Estas dos funciones no se usan como ruta de captura. Compilación alternativa sin SDK de gestos prevista y sin ejecutar. |
| Capacidad directa | ASUS Precision Touchpad 16.0.0.31, consulta de presencia y actividad positiva. Contrato y clases presentes, IsSupported verdadero. En prueba Win32 sin empaquetar y STA, CreateForProcess, categoría de tres dedos, reconocedor y cinco altas con controlador deshabilitado. Revocación propia a cero. | La sesión física posterior registró 8754 eventos y 58 comandos Gesture antes del fallo. La estabilidad y la correspondencia individual siguen abiertas. |
| Gesto nativo | Hotkey de origen físico indeterminado si Windows permite asociarlo. | Opción sin comprobar. Sin cambios de preferencias y sin restauración iniciada. Sin progreso continuo por este camino. |

## Registro de intentos

La primera compilación falló por colisión del tipo Chord con GDI y una comparación generó advertencia. Se calificó el nombre y corrigió el tipo. En ae1b182 pasaron 6/7 Release y 5/5 Debug. El fallo de C06_native fue una infracción de acceso. CDB con Debug reprodujo la pila de weak_ref al suscribir PointerPressed con auto_revoke y avisó que no pudo verificar el checksum del ejecutable. No se atribuye una causa interna a Windows. El cambio a tokens explícitos y separación de casos en 4554daa dio **8/8 Release y 5/5 Debug**, incluida la revocación. Se conservaron los intentos interrumpidos.

El primer lector concurrente recibió error de archivo en uso. El programa salió con código 0. b0a44d4 permite lectura concurrente y refuerza las barreras temporales. Compiló ambos perfiles y pasaron las repeticiones afectadas 3/3 Release y 2/2 Debug. El asistente automático en 0ce61d6 leyó los CSV en vivo. Solo se aplicaron filtros input. No se ejecutaron baterías anteriores. El recorrido manual del asistente se comprobó aparte con sustitutos y respuestas sin medir.

## Matriz provisional

| ID | Prueba ejecutada | Resultado | Evidencia | Límite y acción pendiente |
|---|---|---|---|---|
| C01 | Validación, duplicados, prohibidas, seguro EN | PASS | CTest y C01 del asistente, cero altas globales | Sin persistencia. Repetir portable en Fedora. |
| C02 | Modelo de comandos y contexto, botones propios | PASS | input.C02 y control ui-a2cc6c42 | Navegación física en C10. |
| C03 | Bit de repetición, generación y mensajes con ID anterior, cambio y fallo | PASS WITH LIMITATIONS | C03 y C04 nativos/portables según destino | El rechazo se ejercitó con mensajes construidos. El primer intervalo físico de C07 no aísla la pulsación mantenida. |
| C04 | Otro proceso retuvo F9, alta parcial, conservación de alternativa y recuperación | PASS | input.C04 Release | Si no se puede recuperar sigue la vía local. No se provocó fallo de UnregisterHotKey. |
| C05 | Inicio, ruido, ambigüedad, ejes, inversión, cancelación, generación y doble fin | PASS | input.C05 con datos sintéticos | Solo política. Ver C09 para el hardware. |
| C06 | 30 ciclos completos, sesión simulada, creación y revocación, cierre real | PASS WITH LIMITATIONS | C06, C06_native, C06_provider y exit | Fallo inicial corregido. No se reprodujo un SDK ausente ni retirada física del dispositivo. |
| C07 | Diez intervalos propios y diez externos | PASS WITH LIMITATIONS | 17 con una apertura enfocada y cancelación, tres ambiguos | Conservar panel 1, 2 y 5. Sin atribuir duplicaciones. |
| C08 | Comprobación agrupada del propietario | PASS WITH LIMITATIONS | Suspensión y reactivación en filas 106–107 | Sin evidencia individual de cada tecla nativa. |
| C09 | Cinco intervalos ascendentes y salida inesperada | FAIL | [Error 1000, WER, volcado y traza](PHASE_01C_C09_INCIDENT.md) | Abajo 1 NOT MEASURED. Continuar desde ahí. Pendientes mitigación física y vía nativa. |
| C10 | Lectura programática parcial de etiquetas | NOT MEASURED | Cliente UIA informó Pane sin Toggle/Invoke para la casilla. El estilo nativo observado fue 0x50010003. | Revisar con Narrador, foco, teclado y ambos idiomas. No asumir accesibilidad. |
| C11 | Dos terminaciones forzadas, dos relanzamientos, cierre normal y pausa desde botón | PASS WITH LIMITATIONS | C11-1/2/3, C12 y traza ui-a2cc6c42 | Ambas altas recuperadas tras cada terminación y cierre. Faltan bloqueo, suspensión física, escritorio y pausa persistente observada. |
| C12 | Una medición de reposo, extremos C06 y latencia C07 | PASS WITH LIMITATIONS | resources.csv, session.txt y CTest | 25 Toggle, incluidos intervalos ambiguos. Duplicación física sin determinar. |

## Rendimiento

Release, panel ES abierto, selección oculta, dos registros, WTS activo, cero suscripciones directas y traza local. Espera de estabilización 30 s y espera de medición 120 s. Las consultas del recolector separaron las lecturas reales **122,355433 s**. CPU normalizada 100 × (0,0625 − 0,0625) / 122,355433 / 8 = **0 %** a la resolución del contador. No demuestra ausencia de actividad. Se excluye el tiempo CPU de PowerShell. WorkingSetPrivate de Win32_PerfRawData_PerfProc_Process por PID, demás valores del objeto Process actualizado. Las consultas no son simultáneas.

| Medida | Inicio | Final | Objetivo |
|---|---:|---:|---|
| Working set MiB | 15,4492 | 15,3633 | Informativo |
| Working set privado MiB | 1,6602 | 1,5703 | ≤20 |
| Private bytes MiB | 2,3711 | 2,1836 | ≤32 |
| Handles | 180 | 178 | Informativo |
| Hilos del proceso | 6 | 1 | Un hilo propio inicial |
| Registros / WTS / suscripciones de gesto | 2 / 1 / 0 | 2 / 1 / 0 | 0 / 0 / 0 al cierre, observado |
| Recibidos / ejecutados / rechazados / repeticiones filtradas / errores | 0 / 0 / 0 / 0 / 0 | 0 / 0 / 0 / 0 / 0 | Reposo, sin activaciones |

En C06 el ejecutable de pruebas pasó de 99 a 99 handles, working set 5 902 336 → 5 963 776 bytes y compromiso privado 1 089 536 → 1 097 728 bytes. Sin deuda de registros al final. No establece ausencia de fugas. En el control programático se registraron dos comandos Panel con T2−T0 de 0,0456 y 0,0649 ms, n=2, p95=p99=máximo 0,0649 ms por rango más próximo. Muestra incidental insuficiente y distinta de C07. El [análisis de C07](PHASE_01C_C09_INCIDENT.md) obtuvo n=25 comandos, p95 0,6072 ms y p99=máximo 0,6764 ms por rango más próximo. Dentro de 10 y 25 ms para esta muestra pequeña. No se mide presentación.

## Continuidad

No hubo cambios automáticos de preferencias, bloqueo, suspensión de Windows, captura de teclado ni interacción programática con aplicaciones externas. La terminación forzada demuestra disponibilidad posterior de las combinaciones en este escenario, sin inferir ejecución de destructores. La alternativa de acceso con foco denegado y la exposición de la casilla en tecnologías de asistencia necesitan especial atención.

Completar solo lo pendiente de la [sesión física y Fedora](PHASE_01C_MANUAL.md). Revisar el incidente antes de recomendar aceptación. Si sigue sin acreditarse ninguna vía de gestos, Renato debe resolver expresamente C09 antes de recomendar cierre. Revisar bloqueantes, excepciones y [ADR 0017](../adr/0017-keyboard-gestures.md) con el propietario. Sin aceptación de fase ni autorización posterior.
