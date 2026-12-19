# Windows · laboratorio 01D

Desde la raíz del árbol experimental, en PowerShell x64 con VS 2022 Build Tools y SDK instalado:

```powershell
. ./scripts/Enter-GWinNOMEDev.ps1
cmake --preset windows-x64-release
if ($LASTEXITCODE) { throw 'configure' }
cmake --build --preset windows-x64-release --target explorer_tests explorer_storage_tests gwin-explorer-lab gwin-explorer-observer gwin-explorer-fixture
if ($LASTEXITCODE) { throw 'build' }
ctest --preset windows-x64-release -N -R '^explorer\.'
ctest --preset windows-x64-release -R '^explorer\.' --no-tests=error
if ($LASTEXITCODE) { throw 'test' }
$b = (Resolve-Path out/windows-x64-release/experiments/01d/Release).Path
& "$b/gwin-explorer-lab.exe" --es --safe-mode
```

En Fedora 35 bajo WSL funcionaron los mismos destinos portables del preset Linux:

```bash
cmake --preset fedora-release &&
cmake --build --preset fedora-release --target explorer_tests &&
ctest --preset fedora-release -R '^explorer\.' --no-tests=error
```

El binario portable está en `out/fedora-release/experiments/01d/explorer_tests`. La compilación Win32 produce cinco ejecutables en el directorio `$b`. CTest solo realiza comprobaciones sin reserva. Para repetir las comprobaciones independientes y bilingües:

```powershell
& "$b/gwin-explorer-observer.exe" safe-channel
./experiments/01d/Test-Panel.ps1 -Bin $b
& "$b/gwin-explorer-observer.exe" idle-panel
```

## Sesión desechable

Prepare los binarios y el árbol limpio de la misma revisión en una cuenta estándar desechable de Windows 11 x64, preferiblemente una VM con instantánea. Mantenga el Administrador de tareas accesible. Inicie una sola campaña desde la raíz:

```powershell
./experiments/01d/Invoke-Campaign.ps1
```

El asistente muestra la ruta completa de rescate, exige confirmación local, comprueba el canal sin reserva y ejecuta las pruebas automáticas antes del reinicio guiado. Maximizar ventanas propias permite medir el reajuste indirecto de Windows. En la prueba de pantalla completa la demo debe conservar el foco y la franja debe conservar la reserva. Espere la indicación de reinicio con la reserva activa. Reinicie Explorer manualmente una vez. Compruebe los accesos solicitados y pulse Escape en el panel cuando se indique. Las observaciones humanas se conservan por paso. Ctrl+C puede interrumpir al observador; compruebe el escritorio y el proceso de prueba antes de reanudar.

Los intentos se escriben en `out/01d-campaign/`. La misma orden comprueba entorno, revisión, hashes, limpieza y marcas de casos anteriores. Use una carpeta nueva con `-Evidence` para un ensayo distinto. Conserve el intento interrumpido, especialmente si ya se pidió el reinicio. Un fallo detiene el lote. Antes de cualquier repetición determine su causa y documente el estado previo al rescate.

Para usar el panel fuera del lote en esa cuenta, inicie primero el observador, que comprueba el canal con el panel seguro. Deje abierto `& "$b/gwin-explorer-observer.exe" watch` en una consola. Desde otra ejecute `& "$b/gwin-explorer-lab.exe" --es` o `--en`. Pulse **Reservar**, confirme el entorno, abra **Demostración** y use F11 en la demo. **Liberar**, Escape en el panel o **Salir** solicitan la baja. Una negativa deja disponible el panel. Cierre el observador al terminar.

## Rescate independiente

Desde Administrador de tareas → Ejecutar nueva tarea, escriba la ruta completa entre comillas seguida de `--recover`. Desde PowerShell:

```powershell
& "$b/gwin-explorer-lab.exe" --recover
```

La ventana muestra el resultado. En uso instrumental `--recover --quiet` devuelve 0 si hay base comprobada, 2 sin base registrada, 3 ante error, colisión o conflicto y 4 al agotar el plazo. Un resultado 2 en la prueba previa es compatible con una instalación nueva. Tras una reserva, exige investigación.

Si vence el plazo, conserve área, tiempos y resultado. Termine manualmente **solo el laboratorio o su fixture** desde Administrador de tareas y vuelva a medir con el recuperador. Si persiste un hueco o falta acceso nativo, deténgase. Reinicie Explorer manualmente o cierre la sesión desechable desde Windows. Registre el rescate por separado. El archivo privado `GWinNOME-01D-v1.bin` en LocalAppData contiene la última base técnica y su estado. Un registro conflictivo bloquea el alta; consérvelo para el diagnóstico. No imponga sus coordenadas al escritorio.
