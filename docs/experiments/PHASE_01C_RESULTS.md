# 01C · Resultados de Keyboard and Gesture Integration

**01C — ACCEPTED WITH LIMITATIONS** · 13 de diciembre de 2026 · actualización del 17 de diciembre

[Decisiones D29–D38](PHASE_01C_OWNER_APPROVAL.md) · [Contratos, fuentes y diseño](PHASE_01C_KEYBOARD_GESTURES.md) · [Protocolo previo](PHASE_01C_TEST_PROTOCOL.md) · [Hashes y expediente](evidence/01c/README.md) · [Continuar](PHASE_01C_MANUAL.md).

La campaña física reanudada completó los 31 pasos y el proceso salió normalmente. Renato aprobó la matriz consolidada mediante D39–D48. [Cierre formal](PHASE_01C_CLOSURE.md). [Auditoría por intervalo](PHASE_01C_FINAL_VALIDATION.md) · [Propuesta](PHASE_01C_CLOSURE_PROPOSAL.md).

## Entorno observado

La comprobación previa encontró main limpio, HEAD, origin/main y ls-remote en `f839b44cfda8cc67da0b247ca03f804baada810d`. Sin revisiones posteriores en el remoto consultado. Sesión local Console, integridad media S-1-16-8192 y sin elevación. El equipo ASUS TUF Dash F15 informa hipervisor presente, dato insuficiente para afirmar ejecución en VM. Windows 11 Home 26H2 x64 10.0.26300.10251. Intel Core i7-11370H, 8 lógicos, 16 461 136 KiB visibles (15,70 GiB). Iris Xe 31.0.101.5333, RTX 3060 Laptop 32.0.15.9649 y adaptador virtual Parsec 0.45.0.0 enumerados. Sin atribución a una GPU concreta. Teclados configurados es-EC latinoamericano 300A:0000080A y en-US 0409:00000409. Sin determinar distribución efectiva de cada aplicación.

PowerShell 5.1 x64, VS 2022 Build Tools 17.14.45, MSBuild 17.14.60, MSVC x64 19.44.35230 v143 14.44.35207, SDK 10.0.26100.0, CMake y CTest 3.31.6-msvc6, Ninja 1.12.1 disponible. Preset windows-x64-release con generador VS y árbol out/01c, destinos gwin-input-lab e input_tests. No se instaló ni actualizó nada. Fedora 44 nativo quedó diferido en esa sesión. La ejecución posterior figura en el [complemento de D46](#validación-portable-en-fedora-44-nativo).

## Capacidad y observaciones anteriores a la continuación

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

## Matriz consolidada

| Criterio | Resultado propuesto | Evidencia y alcance |
|---|---|---|
| C01 Configuración | PASS | Validación y modo seguro Windows. Configuración en memoria. |
| C02 Comandos | PASS | Modelo, contexto y navegación propia corroborada en C10. |
| C03 Repetición | PASS WITH LIMITATIONS | Generación, ID obsoleto y repetición sintéticos. La pulsación física mantenida de C07 quedó ambigua. |
| C04 Colisiones | PASS | Colisión entre procesos, alta parcial, alternativa local y recuperación. |
| C05 Reconocimiento | PASS | Política portable con datos sintéticos, inversión, cancelación y doble fin. |
| C06 Recursos | PASS WITH LIMITATIONS | 30 ciclos, cierre y revocación. Ruta SDK ausente y retirada física sin medir. |
| C07 Atajos | PASS WITH LIMITATIONS | 17/20 intervalos con apertura única y cancelación. Panel 1, 2 y 5 ambiguos. |
| C08 Coexistencia | PASS WITH LIMITATIONS | Observación humana agrupada y suspensión/reactivación instrumentadas. |
| C09 Touchpad | PASS WITH LIMITATIONS | Ruta directa enfocada y alternativa nativa funcionales. Fallo histórico y ocho REVIEW conservados. |
| C10 Accesibilidad | PASS WITH LIMITATIONS | Navegación instrumentada ES/EN y cuatro observaciones humanas de Narrador. Casilla UIA con cobertura parcial. |
| C11 Recuperación | PASS WITH LIMITATIONS | Pausa, bloqueo, reactivación, dos relanzamientos históricos y cierre. Barrera interna durante Modern Standby sin acreditar. |
| C12 Rendimiento | PASS WITH LIMITATIONS | Reposo y latencia históricos dentro de objetivos en las muestras disponibles. Granularidad, tamaño muestral y revisión del binario limitan su alcance. |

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

El complemento de D46 figura a continuación. D44 mantiene pendiente la barrera interna de energía de Modern Standby antes de operaciones sobre ventanas reales. [Handoff](GWinNOME-FASE-01C-HANDOFF.md).

## Validación portable en Fedora 44 nativo

**PASS · D46 completada el 17-12-2026 a las 21:13 (UTC−05).** Fedora Linux 44 Workstation x86_64, kernel `7.3.8-200.fc44.x86_64`. `systemd-detect-virt` devolvió `none`. GCC/G++ 16.2.1 (Red Hat 16.2.1-3), CMake 4.3.0 y CTest 4.3.0.

`main` limpio al inicio. HEAD y la referencia local `origin/main` apuntaban a `e67675f20421bc3103e82f2addfd84260becd99c`. `experiments/01c`, `CMakeLists.txt` y `CMakePresets.json` coinciden con la auditoría `ed5f31d28f4168334b16f6162996b9771d89a657` y con `ce5b6904b243455a5c97cbd3b5e714f2ecfcc8f5`, último cambio del código 01C.

```bash
cmake --preset fedora-release &&
cmake --build --preset fedora-release --target input_tests &&
ctest --preset fedora-release -R '^input\.' --no-tests=error
```

Se reutilizó el directorio del preset con `BUILD_TESTING=ON`, perfil Release y generador Unix Makefiles. La compilación reconstruyó `input_policy` e `input_tests`. La cadena salió con código 0 y CTest informó **5/5 PASS** en 0,02 s de tiempo total.

| Prueba | Resultado | Cobertura portable |
|---|---|---|
| `input.C01` | PASS | Validación de atajos y modo seguro del modelo. |
| `input.C02` | PASS | Aceptación de comandos y navegación propia. |
| `input.C03` | PASS | Repetición sintética y rechazo de generaciones anteriores. |
| `input.C05` | PASS | Política gestual sintética, incluida inversión y cancelación. |
| `input.C06` | PASS | Transiciones sintéticas de sesión y disponibilidad de entrada global. |

El resultado cubre la lógica portable del laboratorio. La matriz de aceptación, la evidencia física de Windows y las condiciones de D44 y D45 se consultan en el cierre formal. [Evidencia Fedora y SHA-256](evidence/01c/README.md#complemento-fedora-44-nativo-d46).
