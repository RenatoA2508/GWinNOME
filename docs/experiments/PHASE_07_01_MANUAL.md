# 07.1 · Recorrido físico en la G16

Duración estimada de 5 a 10 minutos. Ejecutar desde PowerShell x64 de usuario estándar en la raíz del repositorio. Elegir dos aplicaciones de prueba para favoritas y anotar su estado inicial para restituirlo al final. No hacen falta parámetros experimentales de lanzamiento.

```powershell
. .\scripts\Enter-GWinNOMEDev.ps1
cmake -S . -B out/phase071 -G 'Visual Studio 17 2022' -A x64 -DGWIN_CONTROLLED_LAUNCH=OFF
cmake --build out/phase071 --config Release --target gwinnome
cmake --build out/phase071 --config Debug --target gwinnome gwinnome-activation-check gwin-core-native-tests gwin-catalog-tests
$gwin071 = Start-Process .\out\phase071\app\Release\gwinnome.exe -ArgumentList '--es' -PassThru
$gwin071.Id
```

1. **Arranque y barra.** Comprueba que aparece el Inspector. Selecciona **Barra superior**. Comprueba fecha, hora y estado. El Inspector conserva el foco inicial. Pulsa el botón del Inspector de nuevo, recorre la barra con Tab y Mayús+Tab y prueba **Inspector de sesión** con Intro. En otra apertura, pulsa **Actividades** con Intro o con el ratón. Comprueba que se abre Overview en el monitor de la barra.
2. **Favoritas.** Pulsa **Aplicaciones**, elige dos aplicaciones, agrégalas a favoritas y cambia su orden en la vista **Favoritos**. Vuelve con Escape. Comprueba el orden y la imagen de cada entrada. Usa flechas e Intro para abrir una ficha, o elige la segunda con doble clic. Comprueba la selección exacta en el Grid y el botón **Abrir** deshabilitado. Retira una favorita y verifica la actualización al volver. Elimina los cambios de prueba en la organización.
3. **Escritorio y barreras.** Comprueba que Inicio, barra de tareas, bandeja y desbordamiento siguen disponibles, también con Win+B. Comprueba una ventana normal maximizada y una aplicación de prueba a pantalla completa en primer plano. La franja debe quedar detrás de una ventana normal en primer plano cuando se superponen y retirarse ante pantalla completa observada. Al salir de ella, ábrela de nuevo desde el Inspector. Si ya dispones de una segunda pantalla, cambia la pantalla principal o su escala y verifica que la barra se retira. Restaura el ajuste original de Windows.
4. **Idioma, reloj y salida.** Cambia a English desde Inspector. Repite Tab y Escape y comprueba los nombres con Narrador si está disponible. Deja pasar un cambio de minuto y verifica que el reloj avanza. Cierra con **Close bar** o Escape desde la franja. Comprueba que el Inspector sigue disponible.
5. **Modo seguro.** Cierra el proceso anterior. Ejecuta `Start-Process .\out\phase071\app\Debug\gwinnome.exe -ArgumentList '--safe-mode','--en'`. Comprueba el botón **Top Bar** deshabilitado, Overview observacional y cierre normal. Registra PASS, REVIEW o FAIL por paso, con configuración, escala y causa observada.

Para comprobar recuperación independiente, conserva el objeto del proceso Release iniciado arriba. Con la barra abierta, confirma su nombre y PID y termina solo esa instancia desde Administrador de tareas o con el comando siguiente. Comprueba que desaparecen las superficies de GWinNOME y que la geometría y controles nativos siguen utilizables.

```powershell
if (-not $gwin071.HasExited -and $gwin071.ProcessName -eq 'gwinnome') {
    Stop-Process -InputObject $gwin071
    Wait-Process -Id $gwin071.Id -Timeout 5 -ErrorAction SilentlyContinue
}
```

[Resultados y límites](PHASE_07_01_RESULTS.md) · [Handoff](GWinNOME-FASE-07-01-HANDOFF.md).
