# Entorno de desarrollo Windows x64 · Fase 01A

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
- **Entorno READY. Aceptación de 01A pendiente.** Ejecute las observaciones DWM, mediciones, ciclos de liberación y recuperación con contenido sintético. Registre por separado el resultado de API y lo observado en pantalla. La Fase 01B requiere otra autorización. [Matriz de ensayos, formato de registro y cierre seguro](experiments/PHASE_01A_NATIVE_PREVIEWS.md#manual-test-record)

Fuentes consultadas el 8 de diciembre de 2026 para VS 2022 17.14.45. Se usaron los identificadores del workload `VCTools`, los componentes `VC.Tools.x86.x64`, `Windows11SDK.26100`, `VC.CMake.Project` y el punto de entrada `Common7/Tools/Launch-VsDevShell.ps1`. [Componentes de Build Tools](https://learn.microsoft.com/en-us/visualstudio/install/workload-component-id-vs-build-tools?view=vs-2022) · [Parámetros del instalador](https://learn.microsoft.com/en-us/visualstudio/install/use-command-line-parameters-to-install-visual-studio?view=vs-2022) · [Developer PowerShell](https://learn.microsoft.com/en-us/visualstudio/ide/reference/command-prompt-powershell?view=vs-2022)
