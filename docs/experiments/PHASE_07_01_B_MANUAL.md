# 07.1-B · Recorrido físico en la G16

Duración estimada de 5 a 10 minutos con los binarios compilados. Usar PowerShell x64 de usuario estándar y la G16 acreditada. Para reconfigurar `out/phase071b`, reutilizar el vínculo local del build previo. El digest permanece en las cachés locales ignoradas. [Referencia de vinculación G16](../WINDOWS_DEVELOPMENT.md#compilación-local-del-piloto-055-b).

```powershell
. .\scripts\Enter-GWinNOMEDev.ps1
$binding = (Select-String -Path out/phase071-lifetime-controlled/CMakeCache.txt -Pattern '^GWIN_PILOT_DEVICE_DIGEST:STRING=[0-9A-Fa-f]{64}$').Line
if (-not $binding) { throw 'Falta un vínculo G16 previamente cualificado.' }
cmake -S . -B out/phase071b -G 'Visual Studio 17 2022' -A x64 -DGWIN_CONTROLLED_LAUNCH=ON "-DGWIN_PILOT_DEVICE_DIGEST=$($binding.Split('=',2)[1])"
cmake --build out/phase071b --config Release --target gwinnome
cmake --build out/phase071b --config Debug --target gwinnome
$app071b = Start-Process .\out\phase071b\app\Release\gwinnome.exe -ArgumentList '--es' -PassThru
```

1. Abre **Barra superior**, luego **Actividades** y **Aplicaciones**. Anota las preferencias iniciales y elige dos favoritas de prueba. Vuelve de Grid a Overview con Escape. Observa el centrado, cambia el tamaño de la ventana y pasa el puntero sobre los iconos para leer sus nombres. Recorre el Dash con Tab, flechas y Narrador si está disponible.
2. Arrastra una favorita sobre otra y comprueba el indicador de inserción y el orden. Repite cancelando con Escape y soltando fuera. Prueba Ctrl+Izquierda o Ctrl+Derecha. Comprueba el orden en **Aplicaciones → Favoritos**, al volver a Overview y al reiniciar. En el arranque ordinario, Intro o doble clic sobre una favorita debe mostrar que la apertura experimental está deshabilitada. Cambia el idioma desde el Inspector y comprueba el mensaje inglés.
3. Para el recorrido de apertura, cierra la instancia ordinaria e inicia la compilación Release vinculada con `--experimental-application-launch --es`. Usa una favorita previamente acreditada como Calculadora, si el proveedor la marca autorizada. Prueba un solo gesto de Intro o doble clic y comprueba que se abre la aplicación sin pasar por Grid. Prueba una favorita sin perfil para observar el rechazo. Para un destino sujeto a revisión, F9 es un gesto separado y la revisión se retira al pasar al Grid y regresar. Cierra únicamente las aplicaciones de prueba que acabas de abrir.
4. Restaura las preferencias iniciales. Comprueba el cierre de Overview, la disponibilidad del Inspector y el acceso a los controles nativos de Windows. Registra el entorno y los resultados observados. [Guía de recuperación de 07.1](PHASE_07_01_MANUAL.md).

La fase queda abierta para auditoría y decisión expresa de Renato.
