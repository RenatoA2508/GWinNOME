# 05.2 · demostración física en la ASUS ROG Strix G16

Desde PowerShell x64 como usuario estándar. Elige una sesión de prueba y fuentes sin contenido sensible para el recorrido óptico. El binario de uso ordinario conserva placeholders. La opción experimental habilita una ventana de observación de hasta 60 s por apertura y requiere primer plano, inventario vigente y afinidad conocida.

```powershell
Set-Location C:\Users\renat\GWinNOME
git status --short --branch
git rev-parse HEAD
. .\scripts\Enter-GWinNOMEDev.ps1
cmake -S . -B out/overview052 -G "Visual Studio 17 2022" -A x64 -DBUILD_TESTING=ON
cmake --build out/overview052 --config Release --target gwinnome gwin-core-tests gwin-overview-tests gwin-core-native-tests gwin-counter --parallel
ctest --test-dir out/overview052 -C Release -R '^(core|overview)\.' --output-on-failure
```

## Abrir y observar

1. Abre dos aplicaciones que hayas elegido para la prueba. Arranca también un contador sintético de 01A para distinguir un patrón que cambia y otra instancia protegida. Cierra ambos fixtures mediante sus ventanas al terminar. Si falla la configuración de afinidad del fixture, anota ese resultado y usa el caso automatizado protegido de `overview.windows.preview-lifecycle`.

   ```powershell
   Start-Process .\out\overview052\bin\gwin-counter.exe -ArgumentList '--id','1'
   Start-Process .\out\overview052\bin\gwin-counter.exe -ArgumentList '--id','2','--protected'
   & .\out\overview052\app\Release\gwinnome.exe --es --experimental-dwm-previews
   ```

2. Pulsa **Actividades**. Comprueba si los ticks y la franja del contador cambian, si la proporción se conserva, y si las etiquetas, el borde de selección y los botones quedan visibles. Verifica que el fixture protegido muestra un placeholder. Una tarjeta con estado de afinidad desconocida también conserva su placeholder. El contador **DWM active** indica enlaces aceptados por el compositor. Anota por separado si se vio una imagen útil.
3. Selecciona con clic en la zona central, Tab, Enter o las flechas. Comprueba que la selección permanece local. Redimensiona el Overview y, si aparecen varias páginas, cambia de página y vuelve. Para DPI mixto registra el DPI o escala y la retirada del Overview al invalidar la topología.
4. Mediante Windows minimiza una fuente. Vuelve al Overview y comprueba su placeholder. Restaura la fuente mediante la barra de tareas y después vuelve al Overview dentro del intervalo de prueba. Confirma el enlace renovado si sigue siendo elegible. Cierra una de las fuentes y comprueba su retirada. Si agotaste el intervalo, cierra y vuelve a abrir Actividades.
5. Pulsa Escape. En **Diagnóstico** comprueba **DWM active 0 uncertain 0** y el balance de registros, retiradas e invalidaciones. Repite la prueba con el contador sintético y bloquea Windows. Comprueba tras volver que el Overview desapareció y que requiere apertura explícita. D44 y Modern Standby real conservan su validación pendiente.
6. Cierra la instancia experimental y verifica el modo habitual y el fallback en lanzamientos separados.

   ```powershell
   & .\out\overview052\app\Release\gwinnome.exe --es
   & .\out\overview052\app\Release\gwinnome.exe --es --experimental-dwm-previews --simulate-renderer-failure
   ```

7. Si el proceso requiere recuperación, localiza el PID de la instancia de prueba en Diagnóstico y finaliza solo ese `gwinnome.exe` desde Administrador de tareas. Comprueba Explorer, Task View y el arranque habitual.

Basta compartir la revisión, configuración, build de Windows, DPI, si el contador fue visible y cambió, resultado resumido por paso, y contadores de retirada sin PID, capturas ni títulos.

## Fedora 45 nativo

```bash
cd ~/GWinNOME
git rev-parse HEAD
cmake -S . -B out/overview052-fedora -DBUILD_TESTING=ON -DCMAKE_BUILD_TYPE=Release
cmake --build out/overview052-fedora --target gwin-core-tests gwin-overview-tests --parallel
ctest --test-dir out/overview052-fedora -L portable -R '^(core|overview)\.' --output-on-failure
```

Esta suite cubre el contrato portable de elegibilidad, correlación, proporciones y revocación lógica. La verificación de DWM corresponde a Windows.
