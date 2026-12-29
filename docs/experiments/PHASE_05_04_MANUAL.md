# 05.4 · guía física dirigida en la G16

El [cierre de 05.4](PHASE_05_04_CLOSURE.md) conserva el recorrido satisfactorio y los dos intervalos Sleep corroborados. La comprobación causal que quedó pendiente pasa al [mandato 05.5-A](PHASE_05_05_OWNER_MANDATE.md), que reutiliza la exportación de Diagnósticos de esta guía.

Usa una sesión local de usuario estándar, Explorer y DWM activos y dos ventanas sintéticas con datos de prueba. Guarda tu trabajo personal antes de la campaña. Anota la revisión, la configuración, si estás en batería o corriente y si usas un monitor externo. Mantén las preferencias existentes de suspensión, bloqueo, pantalla y foreground.

```powershell
git rev-parse HEAD
. .\scripts\Enter-GWinNOMEDev.ps1
cmake -S . -B out/overview054 -G "Visual Studio 17 2022" -A x64 -DBUILD_TESTING=ON
cmake --build out/overview054 --config Release --target gwinnome gwin-core-tests gwin-overview-tests gwin-interaction-tests gwin-core-native-tests
ctest --test-dir out/overview054 -C Release -R '^(core|overview|interaction)\.' --output-on-failure
powercfg /a
.\out\overview054\app\Release\gwinnome.exe --es --experimental-activation-assessment
```

Para Debug cambia `--config Release` y `-C Release` por Debug y usa el ejecutable Debug. La G16 consultada ofrece **S0 Low Power Idle con red desconectada**. S3 no está disponible. Hibernar e Inicio rápido son capacidades separadas.

## Recorrido de la evaluación

1. Abre **Diagnósticos** en el Inspector y luego **Actividades**. Comprueba que las tarjetas y el estado previo a la evaluación son normales. Usa Enter o clic sobre una tarjeta. Debe aparecer solo selección local, y el contador `evaluations` no debe avanzar.
2. Usa **Evaluar activación (F8)**. Comprueba el resultado en el Overview y el detalle en el Inspector después de salir. Verifica el estado «Autoridad bloqueada · Ejecución ninguna». Si una comprobación de protección, modalidad, energía o escritorio resulta incierta, anota la denegación y conserva la selección local. Para los ensayos de barrera el dato necesario es `pending=1`, incluso si el candidato permanece denegado. La intención de diagnóstico caduca a los 60 s.
3. Cierra una ventana sintética mediante Windows. Reabre si procede y confirma que la identidad o selección anterior ya no está vigente. Repite con un movimiento de la ventana sintética a otro monitor mediante Windows. En una prueba aparte, desconecta el monitor externo y comprueba que cierran juntos los hosts. Tras revalidar, combina reapertura explícita, nueva selección y nueva evaluación. Restituye la conexión inicial al terminar.
4. Con una intención pendiente nueva, bloquea con Win+L. Al desbloquear, verifica que el Overview sigue cerrado y que la traza WTS muestra una transición de pendientes a cero. Anota si el contexto ya se revocó por otro evento antes de WTS. Solo marca evidencia de revocación por bloqueo cuando la señal encuentre una intención pendiente.
5. Usa Escape y el control visible de salida en pasos separados. Prueba F5, Tab, Shift+Tab, flechas y selección entre superficies. Repite con `--safe-mode` y confirma el diagnóstico conservador y la recuperación. Si hay un problema, termina únicamente el PID exacto y previamente comprobado de `gwinnome.exe` desde Administrador de tareas. Confirma que Explorer y tus fixtures siguen disponibles.

## Campaña D44

Prepara una intención pendiente nueva por intento y registra la hora UTC de comienzo. Usa el apagado por inactividad si ya está configurado y puede ocurrir dentro del intervalo de la intención o usa un control nativo ya configurado. No cambies preferencias para forzar la transición. Si la intención caduca o si otro evento la revoca antes de la señal, conserva la traza y clasifica el intento como no concluyente para la atribución causal a D44.

1. **Apagado de pantalla como control.** Deja que Windows apague la pantalla bajo la configuración existente. Al regresar, verifica señal `WM_POWERBROADCAST/PBT_POWERSETTINGCHANGE` (536/32787), `display=0` para Off, `2` para Dim, `1` para On, o valor desconocido. La señal de apagado debe revocar si había una intención y retirar las superficies. Anota si On llegó y si el inventario quedó vigente por sí solo o mediante F5.
2. **Modern Standby.** Usa Suspender de Windows o el botón físico solo si ya está configurado para suspender. Permite que Windows alcance Sleep y vuelve. Comprueba aparte las señales de inicio y salida de suspensión, el apagado de pantalla y el estado Sleep de Windows. Si la vía con menú invalida antes la intención, regístralo y utiliza otro intento solo si existe una vía nativa que deje la intención pendiente. Observa `pending=0`, `simulated=0`, generaciones, superficies y DWM. On y Resume jamás deben reconstruir una intención. Reabre, selecciona y evalúa otra vez solo después de que haya información vigente. Si On falta o llega tarde, registra la denegación.
3. **DWM opcional.** Repite una transición con `--experimental-dwm-previews` y una fuente sintética elegible en el host propio en primer plano. Anota si existía una relación antes de la señal. Si se retiró antes por pérdida de foreground, esa muestra aporta evidencia de intención únicamente si seguía pendiente. Separa cero relaciones confirmadas de retiradas inciertas y conserva cualquier incidencia.
4. **Controles negativos.** Una inyección de mensaje automatizada solo acredita la ruta integrada del software. Hibernación, pantalla apagada, bloqueo, S0 y S3 no son intercambiables. Omite S3 cuando `powercfg /a` lo excluya. No repitas una campaña histórica completa.

Si el acceso está disponible, correlaciona con los eventos **System** de `Microsoft-Windows-Kernel-Power` y `Microsoft-Windows-Power-Troubleshooter`, y con una captura SleepStudy del mismo intervalo autorizada por Renato. SleepStudy puede requerir elevación **solo para la herramienta de consulta**. La aplicación permanece en usuario estándar.

```powershell
$from = (Get-Date).AddMinutes(-30)
Get-WinEvent -FilterHashtable @{LogName='System'; StartTime=$from;
    ProviderName=@('Microsoft-Windows-Kernel-Power','Microsoft-Windows-Power-Troubleshooter')} |
    Select-Object @{n='UTC';e={$_.TimeCreated.ToUniversalTime().ToString('o')}},ProviderName,Id
# En terminal elevada solo si Renato decide obtener el informe local:
# powercfg /sleepstudy /duration 1 /output "$env:TEMP\gwinnome-054-sleepstudy.html"
```

Registra, por transición, fecha UTC, método, revisión, estado esperado, estado real, pendientes antes/después, revocadas, generaciones, DWM activas/inciertas, nuevas acciones y corroboración de Windows. Exporta diagnósticos solo a una ruta local. Comparte únicamente extractos saneados y aprobados. Si falta evidencia para ubicar la revocación en la transición física, el resultado de D44 permanece abierto. [Microsoft SleepStudy](https://learn.microsoft.com/en-us/windows-hardware/design/device-experiences/modern-standby-sleepstudy).

## Fedora 45 nativo

```bash
git rev-parse HEAD
c++ --version
cmake --preset fedora-release
cmake --build --preset fedora-release --target gwin-core-tests gwin-overview-tests gwin-interaction-tests
ctest --preset fedora-release -L portable --output-on-failure
```

El filtro selecciona 22 casos. Comunica revisión, compilador, conteo y fallos reales. Win32 y la campaña física tienen sus propios oráculos.
