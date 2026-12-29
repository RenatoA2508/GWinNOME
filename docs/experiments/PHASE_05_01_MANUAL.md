# 05.1 · demostración en la ASUS ROG Strix G16

## Compilar y arrancar

Desde PowerShell x64 en una sesión interactiva estándar. La revisión de implementación ensayada consta en [resultados](PHASE_05_01_RESULTS.md). Registra el HEAD que utilices y conserva cualquier trabajo local.

```powershell
Set-Location C:\Users\renat\GWinNOME
git status --short --branch
git rev-parse HEAD
. .\scripts\Enter-GWinNOMEDev.ps1
cmake -S . -B out/overview05 -G "Visual Studio 17 2022" -A x64 -DBUILD_TESTING=ON
cmake --build out/overview05 --config Release --target gwinnome gwin-core-tests gwin-overview-tests gwin-core-native-tests --parallel
ctest --test-dir out/overview05 -C Release -R '^(core|overview)\.' --output-on-failure
& .\out\overview05\app\Release\gwinnome.exe --es
```

En **Diagnóstico** comprueba la revisión, Release y el SDK. Después de la primera apertura registra el renderizador del Overview si quieres comparar con el fallback.

## Recorrido

1. Abre dos o más aplicaciones reales, por ejemplo Firefox o Edge, VS Code, Explorador, PowerShell y Calculadora. En el Inspector, espera al inventario vigente y elige **Actividades**. Verifica que se agrupan tarjetas y que corresponden al inventario. Las etiquetas son números lógicos y estados. Las superficies propias se excluyen.
2. Haz clic en una tarjeta. Usa Tab, Shift+Tab, flechas y Enter. Comprueba la selección local con foco visible y que Enter conserva la aplicación externa intacta. Si hay varias páginas, usa los botones de página. Prueba en español e inglés y con Narrador. Anota qué nombres, foco, selección y salida anunció.
3. Con los controles nativos de Windows, minimiza y después cierra una aplicación de prueba. Vuelve por Alt+Tab a Actividades para observar el estado y la retirada de la tarjeta. F5 solicita el refresco integrado. Abre un diálogo modal de una aplicación de prueba, por ejemplo un selector de archivo sin datos sensibles. Comprueba la relación cuando Core pueda observarla. Un escritorio desconocido, restringido u obsoleto debe figurar como tal.
4. Escape, **Salir de actividades** y la X de la ventana deben devolver el control al Inspector. Comprueba F5, cambio de idioma y exportación a un archivo local nuevo en la carpeta temporal. El diagnóstico puede incluir el PID propio. Registra el resultado y elimina ese archivo de prueba cuando termines.
5. Con el Overview abierto, bloquea la sesión desde Windows y desbloquéala. Comprueba que se retiró y exige una nueva apertura. Si dispones de otro monitor, abre desde el Inspector en cada pantalla y cambia la topología mediante desconexión de una pantalla de prueba. Anota escala por pantalla, posición y si el host se retiró. La suspensión y reanudación son observaciones separadas.
6. Cierra la instancia convencional y ejecuta estas variantes por separado. En la primera verifica apertura directa y Win32. En la segunda abre desde el botón, pulsa F5 y verifica el inventario manual y la salida.

```powershell
& .\out\overview05\app\Release\gwinnome.exe --es --overview --simulate-renderer-failure
& .\out\overview05\app\Release\gwinnome.exe --es --safe-mode
```

7. Si corresponde probar recuperación, identifica solo la instancia de prueba por el PID propio mostrado en **Diagnóstico** y por `gwinnome.exe` en **Administrador de tareas → Detalles**. Finaliza esa instancia y comprueba Explorer, Task View, las aplicaciones de prueba y un arranque convencional posterior. Esta ruta también sirve si el cierre general queda esperando COM.

Basta informar revisión, configuración, build de Windows, escala y número de pantallas, resultado breve por paso y anomalías. Evita enviar títulos, capturas de aplicaciones, GUID, el PID o el diagnóstico completo. Se conserva el recorrido como evidencia humana separada de CTest.

## Fedora 45 nativo

```bash
cd ~/GWinNOME
git rev-parse HEAD
cmake -S . -B out/overview05-fedora -DBUILD_TESTING=ON -DCMAKE_BUILD_TYPE=Release
cmake --build out/overview05-fedora --target gwin-core-tests gwin-overview-tests --parallel
ctest --test-dir out/overview05-fedora -L portable -R '^(core|overview)\.' --output-on-failure
```
