# 02 · Compilar, probar y recuperar en Windows

Desde la raíz en PowerShell de usuario estándar con Windows 11 x64, Visual Studio 2022 Build Tools, SDK 10.0.26100.0 y CMake/CTest. Usar el escritorio interactivo normal para WGC. En la G16, la misma llamada al API rechazó los fixtures bajo el sandbox de herramientas y funcionó como usuario estándar fuera de él.

Para la validación complementaria de Renato, seguir la [campaña a 60 Hz y el recorrido físico reanudable](PHASE_02_VALIDATION_60HZ.md). Los comandos y resultados históricos de esta guía siguen disponibles.

```powershell
cmake --preset windows-x64-release
cmake --build --preset windows-x64-release --parallel 4
ctest --preset windows-x64-release --no-tests=error
cmake --build --preset windows-x64-release --config Debug --parallel 4
ctest --preset windows-x64-release -C Debug -R '^render\.' --no-tests=error
& ./experiments/02/Test-Panel.ps1 -Lab (Resolve-Path ./out/windows-x64-release/experiments/02/Release/gwin-render-lab.exe).Path
$labProcess = Start-Process ./out/windows-x64-release/experiments/02/Release/gwin-render-lab.exe -ArgumentList '--es' -PassThru
```

La prueba UIA abre brevemente cada idioma y comprueba el nombre y la invocación de salida y la capacidad de foco de los botones. También comprueba un Escape sintético dirigido al HWND propio. El último comando devuelve el proceso del lab. Conservar el objeto de proceso si se lanza desde un supervisor propio. La escena tiene una ventana aparte. Alt+Tab devuelve el panel nativo. Ocultar, Escape o **Salir** retiran la escena y sus proveedores. Si el cuadro desplegable tiene foco y está abierto, Escape primero lo cierra. En un bloqueo usar Administrador de tareas para terminar específicamente `gwin-render-lab.exe` identificado como la instancia propia. El supervisor de campaña conserva su handle y solo termina ese hijo.

## Campaña automática

```powershell
$run = "out/02/owner-" + (Get-Date -Format 'yyyyMMdd-HHmmss')
& ./experiments/02/Invoke-Campaign.ps1 -Directory "$run/smoke" -Mode Smoke -AllowOwnWgc
& ./experiments/02/Invoke-Campaign.ps1 -Directory "$run/matrix" -Mode Matrix -AllowOwnWgc
& ./experiments/02/Invoke-Campaign.ps1 -Directory "$run/cycles" -Mode Cycles -AllowOwnWgc
& ./experiments/02/Invoke-Campaign.ps1 -Directory "$run/idle" -Mode Idle -AllowOwnWgc
& ./experiments/02/Invoke-Campaign.ps1 -Directory "$run/soak" -Mode Soak
& ./experiments/02/Export-Measurements.ps1 -CampaignDirectory "$run/matrix" -Output "$run/matrix.tsv"
```

`-AllowOwnWgc` autoriza explícitamente al asistente a elegir los fixtures sintéticos de su propio hijo. Sin ese parámetro los casos que abren WGC quedan fuera. `-Case G06-lifecycle` o `-Case G10-idle-B-r1` limitan una reanudación del modo correspondiente. Repetir con el mismo directorio y parámetros originales para reusar trazas verificadas. Si cambian la revisión, binarios, fuente o modo, abrir otro directorio. Los intentos fallidos permanecen con su marca UTC. Ctrl+C activa la limpieza del hijo mientras se ejecuta el supervisor. Las marcas automatizadas acreditan las condiciones de cada traza, con el alcance de [protocolo](PHASE_02_TEST_PROTOCOL.md).

Idle ejecuta base y escenarios secuenciales y necesita más de una hora. Soak observa C con 20 miniaturas durante 30 minutos después de estabilizar. Las muestras externas de DWM y del observador abarcan el intervalo de vida del hijo. Medir la ventana estabilizada de DWM con un contador externo alineado en QPC si se requiere un incremento estricto. Registrar carga ajena para comparar. La ejecución estándar no instala instrumentos, cambia la frecuencia o solicita privilegios. Para 60 Hz, seleccionar manualmente una topología ya disponible o registrar el caso como pendiente. Preservar la configuración original si se cambia voluntariamente.

`& ./experiments/02/Measure-GpuEngines.ps1 -LabProcessId $labProcess.Id -Output "$run/gpu.tsv"` toma muestras breves del contador CIM de motores con el laboratorio abierto. Conserva filas por motor y rol del proceso, errores, QPC y el coste CPU de cada consulta. El máximo de un motor y la suma de actividad de motores representan métricas distintas. Ejecutar el muestreo como caracterización separada de una comparación de CPU en reposo.

`./out/windows-x64-release/experiments/02/Release/gwin-dwm-timing.exe` consulta cuatro veces la temporización del escritorio. El informe describe la tasa que declara DWM. La cadencia percibida en el lab necesita una observación diferenciada.

## Validación física agrupada

1. Abrir A y B, alternar fondos, alfa y recorte. Revisar solapamiento, bordes, halos, transición, inversión, interrupción y texto con acentos y elipsis. Comprobar contraste ES/EN y Tab, Mayús+Tab, Esc y Narrador. Repetir con movimiento reducido si está configurado. Registrar variante y DPI de cada observación.
2. En C probar 1/5/10/20 y alternar **Probar texto encima**, **Mover tarjetas**, recorte y alfa. Restaurar la fuente 1 tras minimizar, redimensionar, ocultar y confirmar contador DWM cero. Registrar qué elementos se ven y primera imagen reconocible en frío y caliente con instrumento si existe.
3. En D seleccionar fuente propia 1 y pulsar **Iniciar captura propia**. Repetir con la 2 y al menos dos tarjetas. Comprobar indicador, recorte redondeado, texto encima y escalado. Redimensionar fuente 1, cerrar la fuente, mostrar otra vez, proteger fuente 1 y verificar denegación. Ocultar y confirmar WGC cero.
4. Pasar la escena entre pantallas y mover o desconectar solo la pantalla de prueba, por decisión manual. Comprobar arranque de una escena nueva y su DPI. Con la sesión WGC activa, bloquear y desbloquear Windows, repetir con desconexión o suspensión si el entorno lo permite, y verificar escena retirada y ausencia de reanudación sin nueva selección. Registrar el resto de accesos normales del escritorio. Esta prueba no cierra D44.
5. Si se dispone de instrumentación aprobada, obtener eventos de presentación por proceso y DWM y motor GPU, anotar eventos perdidos, refresco efectivo y tiempo de base. Usar observación óptica documentada para input-to-photon o primera respuesta visible. Las capturas de evidencia deben contener exclusivamente superficies sintéticas autorizadas.

Para G01 del complemento, usar los [comandos de Fedora 45 nativo](PHASE_02_VALIDATION_60HZ.md#4-fedora-45-nativo-y-entrega). Fedora 44 GNOME sigue siendo la referencia histórica. D46 acredita exclusivamente 01C.
