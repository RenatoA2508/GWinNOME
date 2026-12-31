# Entorno de desarrollo Windows x64

Los [comandos de incorporación](AGENT_HANDOFF.md#compilar-y-comprobar) describen la compilación ordinaria actual. Esta guía conserva la preparación de herramientas y las rutas específicas de cada experimento. Los pilotos y las pruebas físicas siguen sus propios mandatos.

## 07.1 · Top Bar y Dash

La [guía física](experiments/PHASE_07_01_MANUAL.md) compila Release y Debug de `gwinnome.exe` y usa el Inspector como punto de entrada. Los casos `companion.windows.*` reutilizan `gwin-core-native-tests` en una sesión estándar e interactiva. La [matriz de resultados](experiments/PHASE_07_01_RESULTS.md) indica los subconjuntos dirigidos y la reproducción portable.

## Compilación local del piloto 05.5-B

En la única G16 autorizada, con PowerShell 7 y CMake del entorno MSVC x64, configurar el build local con el UUID de sistema en orden de bytes SMBIOS. El digest permanece en la caché ignorada de CMake y en los ejecutables locales. Una configuración ordinaria sin ese valor deja el piloto fuera de ámbito.

```powershell
$root = 'out/overview055/windows-b'
$systemId = [Guid]::Parse((Get-CimInstance Win32_ComputerSystemProduct -ErrorAction Stop).UUID)
$digest = [Convert]::ToHexString([Security.Cryptography.SHA256]::HashData($systemId.ToByteArray()))
cmake -S . -B $root -G 'Visual Studio 17 2022' -A x64 "-DGWIN_PILOT_DEVICE_DIGEST=$digest"
foreach ($profile in @('Release', 'Debug')) {
    cmake --build $root --config $profile --target gwinnome gwinnome-activation-check gwin-core-native-tests gwin-core-tests gwin-overview-tests gwin-interaction-tests
    if ($LASTEXITCODE) { break }
    ctest --test-dir $root -C $profile --output-on-failure -R '^(activation\.windows\.|(core|interaction|overview)\.[^.]+$|overview\.windows\.(integration|recovery)$|core\.windows\.(startup|recovery)$)'
    if ($LASTEXITCODE) { break }
}
```

[Mandato y condiciones](experiments/PHASE_05_05_B_OWNER_MANDATE.md) · [Resultados](experiments/PHASE_05_05_B_RESULTS.md) · [Demostración física](experiments/PHASE_05_05_B_MANUAL.md).

## 05.4 · Evaluación de activación

Usa el mismo objetivo `gwinnome` y `--experimental-activation-assessment`. El banco dirigido incorpora `gwin-interaction-tests` y los casos nativos de Overview. La [guía 05.4](experiments/PHASE_05_04_MANUAL.md) incluye comandos Release y Debug, correlación D44 y una ruta independiente de recuperación.

## 05.3 · Activities Overview multimonitor

El objetivo `gwinnome` sigue siendo el único ejecutable integrado. Usa el Inspector o `--overview` para abrir superficies coordinadas y `--experimental-dwm-previews` para la variante de primer plano. Consulta compilación Release y Debug, verificación dirigida y recorrido físico. [Guía 05.3](experiments/PHASE_05_03_MANUAL.md).

## Fase 04 · GWinNOME Core

Desde PowerShell estándar, con MSVC x64, SDK y CMake ya instalados:

```powershell
cmake -S . -B out/core04 -G 'Visual Studio 17 2022' -A x64
cmake --build out/core04 --config Release
ctest --test-dir out/core04 -C Release -L core --output-on-failure
cmake --build out/core04 --config Debug
ctest --test-dir out/core04 -C Debug -L core --output-on-failure
./out/core04/app/Release/gwinnome.exe --es
./out/core04/app/Release/gwinnome.exe --safe-mode --es
```

Si CMake está presente solo en Build Tools, localiza `cmake.exe` con
`vswhere.exe -products '*' -find '**\cmake.exe'` y usa `ctest.exe` del mismo directorio.
Reconfigura tras cambiar la revisión para actualizar el identificador en Diagnóstico.
El ejecutable usa arquitectura x64 en el build acreditado, manifiesto asInvoker
y PerMonitorV2. Los tests Windows requieren sesión estándar desbloqueada y crean
solo ventanas de prueba. [Recorrido, fallos simulados y recuperación](experiments/PHASE_04_MANUAL.md).

En **Fedora 45 nativo** desde el checkout de la revisión auditada:

```sh
cat /etc/os-release
g++ --version
cmake -S . -B out/core04-fedora -DCMAKE_BUILD_TYPE=Release
cmake --build out/core04-fedora --target gwin-core-tests window_state_tests workspace_tests
ctest --test-dir out/core04-fedora -R '^(core\.|state\.|workspace\.)' --output-on-failure
```

Guarda stdout original, código de salida, revisión y SHA-256. La validación
Fedora de fases cerradas conserva su alcance histórico.

## Fase 03 · Workspace Explorer

En PowerShell de usuario estándar, desde la raíz, con MSVC x64 y CMake disponibles:

```powershell
& .\scripts\Enter-GWinNOMEDev.ps1
cmake --preset windows-x64-release
cmake --build --preset windows-x64-release --target gwin-workspace-explorer workspace_tests workspace_native_tests
ctest --preset windows-x64-release -R '^workspace\.'
& .\out\windows-x64-release\experiments\03\Release\gwin-workspace-explorer.exe --es
```

`--en` elige inglés, `--fixture` abre una ventana desechable con botón de diálogo y `--fallback` fuerza dibujo GDI. `--report <ruta-nueva>` guarda agregados y tiempos locales a pedido. El panel puede abrirse explícitamente en otro escritorio. Tab y Shift+Tab recorren controles, F5 actualiza la observación y Escape cierra. [Recorrido del propietario](experiments/PHASE_03_MANUAL.md).

El preset `windows-x64-release` usa Visual Studio 17 2022 y MSBuild. Requiere Windows 11 x86-64, Git, PowerShell x64, MSVC v143, el SDK de Windows 11 10.0.26100 o superior compatible y CMake/CTest 3.21 o posterior. El visor usa Win32, eventos de ventana y miniaturas DWM. El contador usa User32 y GDI. El código y sus pruebas solo requieren la biblioteca estándar y el SDK. [Presets](../CMakePresets.json) · [Destinos y bibliotecas](../experiments/01a/CMakeLists.txt)

## Preparar otro equipo

1. Desde una sesión normal, ejecute `git --version`. Si falta Git, compruebe el editor, la URL y el hash con `winget show --id Git.Git --exact --source winget` antes de usar `winget install --id Git.Git --exact --source winget`. Abra una sesión nueva después de instalar Git.
2. Compruebe las instalaciones completas y parciales con el bloque siguiente. Una instancia de VS 2022 que ya compile con v143 y el SDK sirve para este proyecto. Si faltan componentes en una instancia existente, utilice **Visual Studio Installer → Modificar** y elija únicamente los componentes que falten.

```powershell
$locator = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
if (Test-Path $locator) { & $locator -all -prerelease -products '*' -format json }
winget show --id Microsoft.VisualStudio.2022.BuildTools --exact --source winget
```

3. En un equipo sin VS 2022, compruebe que el paquete sea de Microsoft Corporation, proceda de Microsoft y tenga SHA-256. El siguiente comando reproduce la selección del laboratorio. WinGet verifica el hash y VS Installer valida los paquetes. Autorice el instalador si Windows muestra UAC. Para una revisión concreta disponible en la fuente, añada `--version 17.14.45` al comando de WinGet.

```powershell
$components = '--wait --passive --norestart --add Microsoft.VisualStudio.Workload.VCTools --add Microsoft.VisualStudio.Component.VC.Tools.x86.x64 --add Microsoft.VisualStudio.Component.Windows11SDK.26100 --add Microsoft.VisualStudio.Component.VC.CMake.Project'
winget install --id Microsoft.VisualStudio.2022.BuildTools --exact --source winget --override $components
```

4. Para depurar, compruebe primero si dispone de WinDbg. Para añadir el paquete usado en el laboratorio, ejecute `winget show --id Microsoft.WinDbg --exact --source winget`, compruebe editor Microsoft, origen y SHA-256 y ejecute `winget install --id Microsoft.WinDbg --exact --source winget`. El ADK y Sysinternals son opcionales. PerfMon y el Administrador de tareas permiten recoger las medidas ordinarias. WPR/WPA y GPUView sirven para investigar anomalías.
5. Para retirar lo añadido, use **Visual Studio Installer → Build Tools 2022 → Más → Desinstalar** o **Modificar** para componentes individuales. WinDbg se puede quitar desde **Aplicaciones instaladas**. Conserve las instancias y componentes compartidos que utilicen otros proyectos.

## Compilar y probar

Para la segunda iteración de 01A se conserva el preset x64 y se recomienda el árbol separado `out/01a-r2` para poder comparar ejecutables. CTest incluye pruebas con ventanas interactivas y requiere una sesión de escritorio estándar. [Comandos de la iteración y pruebas físicas](experiments/PHASE_01A_SCALING.md) · [Resultados por versión de Windows](experiments/PHASE_01A_RESULTS.md)

Desde la raíz, ejecute estos comandos en PowerShell x64. El script selecciona el host y destino x64, preserva el directorio actual y limita los cambios de entorno al proceso. Cerrar la sesión descarta esos cambios.

```powershell
& .\scripts\Enter-GWinNOMEDev.ps1
Get-Command git,cmake,ctest,ninja,cl,link,rc,msbuild,dumpbin | Select-Object Name,Source
git --version
cmake --version
ctest --version
ninja --version
cl
cmake --list-presets
cmake --build --list-presets
ctest --list-presets
cmake --preset windows-x64-release
cmake --build --preset windows-x64-release
ctest --preset windows-x64-release
$bin = Resolve-Path .\out\windows-x64-release\bin
dumpbin /headers "$bin\gwin-preview.exe" | Select-String '8664'
Start-Process "$bin\gwin-counter.exe"
Start-Process "$bin\gwin-preview.exe"
```

El ejecutable de las tres pruebas está en `out/windows-x64-release/experiments/01a/Release/preview_tests.exe`. Para usar puntos de interrupción y símbolos, configure un árbol independiente con `cmake -S . -B out/debug-x64 -G "Visual Studio 17 2022" -A x64`, compile con `cmake --build out/debug-x64 --config Debug` y abra el ejecutable de `out/debug-x64/bin` en WinDbg. Use Release sin depurador para medir.

**Alternativa Ninja.** En este Windows con MSVC en español, la página de códigos 850 produjo un prefijo de inclusiones mal decodificado al configurar Ninja. Use UTF-8 desde la primera configuración de su árbol Ninja y durante las compilaciones posteriores. La comprobación de dependencias debe mostrar `policy.hpp` y `native.hpp`.

```powershell
& .\scripts\Enter-GWinNOMEDev.ps1
$previousCodePage = [Console]::OutputEncoding.CodePage
try {
    chcp.com 65001 | Out-Null
    cmake -S . -B out/ninja-x64 -G Ninja -DCMAKE_CXX_COMPILER=cl -DCMAKE_BUILD_TYPE=Release
    if ($LASTEXITCODE) { throw 'Ninja configure failed' }
    cmake --build out/ninja-x64
    if ($LASTEXITCODE) { throw 'Ninja build failed' }
    ctest --test-dir out/ninja-x64 --output-on-failure
    if ($LASTEXITCODE) { throw 'CTest failed' }
    ninja -C out/ninja-x64 -t deps | Select-String 'policy.hpp|native.hpp'
} finally {
    chcp.com $previousCodePage | Out-Null
}
```

## Verificación del 8 de diciembre de 2026

Código probado en `4cd2d3b`, Windows 11 Home 25H2 x64, compilación 26200.9711, Core i7-11370H (4 núcleos, 8 hilos), 15,70 GiB de RAM. Windows enumeró Intel Iris Xe 31.0.101.5333, GeForce RTX 3060 Laptop 32.0.15.9649 y el adaptador virtual Parsec 0.45.0.0. La GPU de presentación de cada ensayo se debe registrar durante su ejecución.

| Componente | Versión y comprobación local |
|---|---|
| Git / WinGet / vswhere | Existentes. Git 2.45.2.windows.1, WinGet 1.29.380 y vswhere 3.1.7. VS Installer enumeró SSMS 21 y 22 antes de instalar Build Tools. |
| Build Tools / MSBuild | Instalados. VS 2022 17.14.45, MSBuild amd64 17.14.60.43110. Instancia completa, sin reinicio pendiente según vswhere. |
| MSVC / SDK | Instalados. Toolset v143 14.44.35207, cl 19.44.35230 y link 14.44.35230, host y destino x64. SDK 10.0.26100.0. El compilador de recursos rc x64 10.0.26100.9457 generó un archivo .res de prueba. |
| CMake / CTest / Ninja | Instalados con el componente CMake de VS. CMake y CTest 3.31.6-msvc6, Ninja 1.12.1. Ambos generadores compilaron el proyecto. |
| WinDbg | Instalado para el usuario, paquete Microsoft 1.2612.1001.0. CDB AMD64 10.0.29708.1000 ejecutó la prueba temporal. Con los símbolos Debug del proyecto, detuvo la prueba de geometría en `preview_tests!main`. CDB avisó que no pudo verificar el checksum del ejecutable local. |
| Rendimiento | WPR del sistema 10.0.26100.9711 enumeró perfiles CPU, GPU y DesktopComposition. WPT preexistente 10.0.19041.1, con WPA y GPUView localizados y ayuda de WPAExporter y xperf ejecutada. La lectura de una traza real queda pendiente. Windows expuso contadores de proceso y motor GPU. |
| Sysinternals | Process Explorer, Process Monitor y DebugView no se detectaron en PATH, paquetes ni ubicaciones habituales consultadas. Son opcionales para este protocolo. |

- La prueba temporal con Ninja compiló, enlazó y ejecutó C++20 x64 fuera del repositorio. Se inspeccionaron las importaciones de Win32/WinEvent, miniaturas DWM, COM, C++/WinRT y WGC, D3D11, DXGI, DirectComposition, PDH y ETW. No se inició captura. Un cambio de encabezado local también provocó la recompilación esperada en UTF-8.
- El primer intento del preset en la sesión aislada recibió MSB4184 por acceso denegado al consultar la carpeta de SDK del perfil. El mismo preset funcionó en la sesión del propietario sin elevación. El visor, el contador y las pruebas Release son PE32+ AMD64 (0x8664). `dumpbin /dependents` mostró DLL de Windows y del runtime de MSVC.
- CTest aprobó `preview.geometry`, `preview.eligibility` y `preview.lifecycle` con MSBuild Release (3/3), Ninja Release (3/3) y MSBuild Debug (3/3). Visor y contador del preset abrieron ventanas que respondieron y cerraron normalmente con código 0 como usuario estándar.
- **Entorno READY.** Consulte el [dictamen 01A](experiments/PHASE_01A_CLOSURE.md) antes de repetir ensayos. El propietario [autorizó 01B](experiments/PHASE_01B_OWNER_APPROVAL.md) el 12 de diciembre.

Fuentes consultadas el 8 de diciembre de 2026 para VS 2022 17.14.45. Se usaron los identificadores del workload `VCTools`, los componentes `VC.Tools.x86.x64`, `Windows11SDK.26100`, `VC.CMake.Project` y el punto de entrada `Common7/Tools/Launch-VsDevShell.ps1`. [Componentes de Build Tools](https://learn.microsoft.com/en-us/visualstudio/install/workload-component-id-vs-build-tools?view=vs-2022) · [Parámetros del instalador](https://learn.microsoft.com/en-us/visualstudio/install/use-command-line-parameters-to-install-visual-studio?view=vs-2022) · [Developer PowerShell](https://learn.microsoft.com/en-us/visualstudio/ide/reference/command-prompt-powershell?view=vs-2022)

## Fase 01B · Compilar y verificar

Usar la sesión x64 normal de Windows 11 desde la raíz. No ejecutar dos bancos a la vez. El caso nativo crea y destruye ventanas de ensayo y termina abruptamente solo un observador nuevo de la prueba. Mantener la sesión desbloqueada. Conservar los directorios de evidencia antes de volver a compilar. CMake no agrega paquetes externos ni altera los presets.

```powershell
& .\scripts\Enter-GWinNOMEDev.ps1
foreach ($c in 'Release','Debug') {
    $b = "out/01b-final-$c"
    cmake --preset windows-x64-release -B $b
    if ($LASTEXITCODE) { throw 'configure' }
    cmake --build $b --config $c --parallel
    if ($LASTEXITCODE) { throw 'build' }
    ctest --test-dir $b -C $c --output-on-failure
    if ($LASTEXITCODE) { throw 'CTest' }
}
$bin = (Resolve-Path .\out\01b-final-Release\bin).Path
& "$bin\window_state_tests.exe"
```

Para Fedora en el árbol de trabajo, `cmake --preset fedora-release`, `cmake --build --preset fedora-release` y `ctest --preset fedora-release`. Las suites de estado no usan Windows. En Windows, `window_state_tests.exe` sin argumentos ejecuta todas las suites portables de 01B. Puede indicarse una de `identity`, `lifecycle`, `overflow`, `recovery` o `silent`.

### Comprobación física del propietario

1. Crear un directorio por caso. No reutilizar nombres de salida. Ejecutar el bloque desde la misma consola después de definir `$bin`. Para B01 repetir invirtiendo el orden de los dos lanzamientos. Para B cambiar `$mode` a `'--health 5'`. Repetir en inglés sustituyendo `--es` por `--en`.

```powershell
$case = Join-Path (Resolve-Path .\out) ([guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $case
$mode = ''
$o = Start-Process "$bin\gwin-window-observer.exe" -PassThru -ArgumentList "--es $mode --audit --log `"$case\observer.csv`""
$f = Start-Process "$bin\gwin-window-fixture.exe" -PassThru -ArgumentList "--mode mixed --count 8 --seconds 180 --log `"$case\fixture.csv`""
```

2. Revisar #1 normal, #2 estática, #3 oculta, #4 minimizada, #5 maximizada, #6 con propietario #1, #7 diálogo de #1 y #8 herramienta. Confirmar en el control de solo lectura que las ocultas y excluidas permanecen en inventario. Usar flechas, Inicio, Fin y Ctrl+Inicio. Probar Narrador si está disponible. F5 solicita lectura manual, reservarlo hasta registrar el resultado reactivo. Esc cierra el monitor cuando tiene foco. El asterisco marca primer plano. La primera línea indica si el propio monitor lo tiene. El valor ? indica dato desconocido. #0 corresponde a una ventana sin etiqueta de prueba.
3. Ejecutar las tres repeticiones por modo del [protocolo](experiments/PHASE_01B_TEST_PROTOCOL.md). Alternar #1 y monitor, minimizar, restaurar, maximizar, restaurar, arrastrar y redimensionar #1 dejando un segundo entre acciones. Cerrar una fuente del grupo manual indica al fixture que termine el grupo. Para hide/show y las transiciones programadas repetir con `--mode lifecycle` en lugar de `--mode mixed`. En cada apertura/cierre comparar filas con la auditoría. Esperar 6 s antes de comprobar la variante de salud. Para B18, con ambas instancias vivas y después de un cierre normal de control, terminar solo el proceso conservado en `$o` mediante `if (!$o.HasExited) { $o.Kill(); $o.WaitForExit() }`. Relanzar en otro CSV y comprobar teclado, barra, Inicio y Alt+Tab. No reiniciar Explorer.
4. Abrir manualmente las seis aplicaciones de la tabla B, sin elevación ni datos privados. Ejecutar `.\scripts\Test-GWinNOME01BApps.ps1` para una lectura pasiva. Para las transiciones manuales identificar la fila que adquiere el asterisco y seguir su ID. No registrar títulos ni capturas. El operador anota en `manual.csv` las columnas `caso,modo,repeticion,aplicacion,accion,esperado,observado,resultado,limite`. Documentar el caso si una aplicación no está disponible. No cambiar políticas, escritorios virtuales ni propiedades de ventanas externas desde el banco.
5. Para medición directa sin UI, el siguiente bloque usa archivos nuevos y una cola de una entrada. Fuera de B14 el valor predeterminado es 1024. La salida 0 señala fin normal, 1 error de ejecución, 2 argumentos inválidos y 3 cancelación del fixture. El modo de medición exige duración y archivo. `--summary` omite eventos y estados detallados.

```powershell
$o = Start-Process "$bin\gwin-window-observer.exe" -PassThru -WindowStyle Hidden -ArgumentList "--measure --seconds 12 --capacity 1 --audit --log `"$case\burst.csv`""
Start-Sleep -Milliseconds 500
Start-Process "$bin\gwin-window-fixture.exe" -Wait -WindowStyle Hidden -ArgumentList "--mode matrix --count 20 --settle 1 --idle 0 --active 0 --log `"$case\moves.csv`""
$o.WaitForExit()
$o.ExitCode
```

### Series automatizadas

Cada invocación genera un directorio único en `out/01b-trials`, lo imprime y conserva allí los archivos originales. Ejecutar secuencialmente. El modo Hidden del lanzador evita una consola adicional. El fixture sí crea ventanas de escritorio. No interactuar con ellas durante una serie. Interrumpir ante problemas y conservar los ensayos incompletos aparte. El script solo gestiona los objetos Process recién creados.

```powershell
.\scripts\Measure-GWinNOME01B.ps1 -Trial Smoke
.\scripts\Measure-GWinNOME01B.ps1 -Trial Lifecycle
.\scripts\Measure-GWinNOME01B.ps1 -Trial Overflow
.\scripts\Measure-GWinNOME01B.ps1 -Trial Cycles
.\scripts\Measure-GWinNOME01B.ps1 -Trial Matrix -Counts 1,5,10,20,50,100
.\scripts\Measure-GWinNOME01B.ps1 -Trial Idle
.\scripts\Measure-GWinNOME01B.ps1 -Trial Soak
Get-ChildItem .\out\01b-trials -Directory | Where-Object {
    Test-Path (Join-Path $_.FullName 'complete.txt')
} | ForEach-Object { .\scripts\Read-GWinNOME01B.ps1 -Run $_.FullName }
```

Conservar los archivos descritos en el [inventario de evidencia](experiments/evidence/01b/README.md). No compartir directamente el directorio de compilación ni los registros locales. Revisar solo derivados y las notas manuales antes de entregar al propietario.

## 01B-R2

Revisión medida `26ed340e10f6c5db0e44e9ba003ee162b6bcbe5d`. Trabajar desde la raíz en la sesión x64 normal del propietario. Si se parte de una revisión posterior, comprobar que `git diff 26ed340e10f6c5db0e44e9ba003ee162b6bcbe5d -- experiments scripts/Measure-GWinNOME01B.ps1` está vacío. El manifiesto usa HEAD del árbol actual. Para reproducir exactamente la procedencia usar un worktree limpio en esa revisión. Conservar los binarios de cada serie. Los directorios siguientes deben ser nuevos para una reproducción.

```powershell
$ErrorActionPreference='Stop'
& .\scripts\Enter-GWinNOMEDev.ps1
$ref='5470d7d3ea7afe8a127585c973e2e6788d7e72bc'
New-Item -ItemType Directory out/01b-r1-source
git archive -o out/01b-r1.tar $ref
tar -xf out/01b-r1.tar -C out/01b-r1-source
cmake -S out/01b-r1-source --preset windows-x64-release -B out/01b-r1-control
cmake --build out/01b-r1-control --config Release --parallel --target gwin-window-observer gwin-window-fixture
if ($LASTEXITCODE) { throw 'R1' }
foreach ($c in 'Release','Debug') {
    $b="out/01b-r2-$c"
    cmake --preset windows-x64-release -B $b
    if ($LASTEXITCODE) { throw 'configure' }
    cmake --build $b --config $c --parallel
    if ($LASTEXITCODE) { throw 'build' }
    ctest --test-dir $b -C $c --output-on-failure
    if ($LASTEXITCODE) { throw 'CTest' }
    & ".\$b\bin\window_state_tests.exe"
    Get-ChildItem "$b/bin/*window*.exe" | ForEach-Object {
        Get-FileHash $_
        dumpbin /headers $_.FullName | Select-String '8664'
    }
}
```

No compilar ni lanzar trabajos pesados durante las mediciones. Prever varias horas, mantener el equipo disponible y sin manipular las fuentes. No cambiar la configuración de seguridad, cerrar aplicaciones ni evitar el bloqueo de sesión por software. Ante presión de memoria o interrupción revisar la carpeta incompleta y anotar el motivo. Cada invocación genera un subdirectorio único. La opción ControlBin se reserva a la compilación intacta de 5470d7d. Se comparte stock y se alternan ambos observadores con sus fixtures respectivos.

```powershell
$root="out/01b-r2-final"
$bin="out/01b-r2-Release/bin"
foreach ($trial in 'Lifecycle','Brief','Cycles','Overflow','Profile','Health') {
    .\scripts\Measure-GWinNOME01B.ps1 -Trial $trial -Bin $bin -OutputRoot $root
}
.\scripts\Test-GWinNOME01BApps.ps1 -Bin $bin -OutputRoot $root
foreach ($trial in 'Matrix','Idle') {
    .\scripts\Measure-GWinNOME01B.ps1 -Trial $trial -Bin $bin -OutputRoot $root -ControlBin out/01b-r1-control/bin
}
.\scripts\Measure-GWinNOME01B.ps1 -Trial Soak -Bin $bin -OutputRoot $root
```

El perfil inicial usa el mismo comando Profile sobre el árbol 429e37a compilado aparte en out/01b-instrumented. Para recalcular con la biblioteca estándar de Python 3.14 del laboratorio, usar el [lector R2](../scripts/Read-GWinNOME01BR2.py) desde la revisión documental. Seleccionar una única serie completa de cada tipo. Para incluir los intentos detenidos junto con las series completas, añadir las carpetas con manifiesto sin complete.txt e indicar --partial. El lector rechaza destinos existentes. Añadir la carpeta Profile de 429e37a al conjunto para el contraste instrumentado. Los CSV no incluyen trazas crudas. Revisar antes de compartir.

```powershell
$dirs=Get-ChildItem $root -Directory | Where-Object {
    Test-Path (Join-Path $_.FullName complete.txt)
} | ForEach-Object FullName
python scripts/Read-GWinNOME01BR2.py out/recalculo-r2 $dirs
```

[Guía física y ejecución directa A/B](experiments/PHASE_01B_R2_MANUAL.md) · [Evidencia y resultados](experiments/evidence/01b/r2/README.md). Se verificaron 13/13 en Fedora 35 bajo WSL (GCC 11.3.1, CMake 3.28.3). Para repetir en un host Linux con C++20, CMake y Make, desde la raíz ejecutar `cmake --preset fedora-release && cmake --build --preset fedora-release && ctest --preset fedora-release`. Las pruebas Win32 requieren Windows.

El recolector usa [SetThreadExecutionState](https://learn.microsoft.com/en-us/windows/win32/api/winbase/nf-winbase-setthreadexecutionstate) de winbase.h, Microsoft Learn revisión 2021-10-13, consulta 2026-12-13. En scripts/Measure-GWinNOME01B.ps1, Matrix, Idle y Soak solicitan ES_CONTINUOUS, ES_SYSTEM_REQUIRED y ES_DISPLAY_REQUIRED durante la serie. El laboratorio tenía inactividad de 3600 s. Al terminar se restaura el estado previo del hilo incluso si hay excepción. La comprobación directa devolvió 2147483648 al solicitar y 2147483651 al restituir. El esquema permanece intacto. El protector y la suspensión solicitada por el operador siguen disponibles. Supervisar el escritorio y conservar cualquier interrupción.

### Evidencia física ya consolidada

Consultar la [validación final](experiments/PHASE_01B_FINAL_VALIDATION.md) y el [mapa de archivos y marcadores](experiments/evidence/01b/r2/README.md). Las seis invocaciones del asistente local se auditaron sobre registros cerrados. Las instrucciones de ejecución anteriores son históricas. La hoja manual.csv contiene resultados y la plantilla original está en a846125. Conservar las carpetas originales bajo out. El propietario también comunicó Fedora 44 nativo 13/13. La revisión no requiere repetir las baterías.

## 01C

En la raíz con PowerShell estándar x64. Para usar los binarios existentes o continuar pruebas físicas, ir directamente a la [guía](experiments/PHASE_01C_MANUAL.md). Para compilar únicamente 01C con VS 2022 y el SDK instalado, sin ejecutar pruebas, usar

```powershell
& .\scripts\Enter-GWinNOMEDev.ps1
cmake --preset windows-x64-release -B out/01c
if ($LASTEXITCODE) { throw 'CMake' }
cmake --build out/01c --config Release --target gwin-input-lab input_tests --parallel
if ($LASTEXITCODE) { throw 'MSBuild' }
```

Los ejecutables se generan en `out/01c/experiments/01c/Release`. Para omitir la detección opcional usar `-DGWIN_ENABLE_TOUCHPAD=OFF` al configurar en un árbol separado. [Test-GWinNOME01C.ps1](../scripts/Test-GWinNOME01C.ps1) compila ambos perfiles y ejecuta solo CTest `-R '^input\.'`, incluidos los 30 ciclos en Release. Reservar para una nueva verificación pertinente. La [auditoría física](experiments/PHASE_01C_FINAL_VALIDATION.md) reutiliza los binarios y resultados existentes. [Evidencia](experiments/evidence/01c/README.md).

## 01D

[Build the isolated x64 lab, run the filtered tests, start the disposable-session assistant and invoke independent recovery](experiments/PHASE_01D_WINDOWS.md).
