# Workspace Explorer · Recorrido en la G16

Duración prevista de 20–30 minutos. Usa una sesión desbloqueada con usuario estándar. Conecta el monitor secundario. Anota por paso si se completó, la hora, el resultado y cualquier discrepancia. Registra solo agregados y observaciones sin títulos de ventanas, GUID, capturas ni contenido de terceros.

## Inicio y escritorios · 8 minutos

1. En PowerShell desde la raíz del repositorio ejecuta:

   ```powershell
   $exe = (Resolve-Path .\out\windows-x64-release\experiments\03\Release\gwin-workspace-explorer.exe).Path
   $trace = Join-Path (Resolve-Path .\out) ('03-owner-' + (Get-Date -Format 'yyyyMMdd-HHmmss') + '.txt')
   Start-Process $exe -ArgumentList @('--es','--report',('"' + $trace + '"'))
   Start-Process $exe -ArgumentList '--fixture'
   Start-Process $exe -ArgumentList '--fixture'
   ```

2. En el panel pulsa **Actualizar (F5)**. Localiza las dos filas «ventana de prueba» y revisa pertenencia, grupos y monitores. Un GUID o un monitor desconocido merece anotación. Cambia el filtro de grupo y comprueba que sigues en el mismo escritorio.
3. Pulsa **Win+Tab**. Crea un escritorio de prueba y mueve voluntariamente una de las ventanas de prueba a él con Vista de tareas. Regresa al panel del escritorio inicial y pulsa **F5**. Anota qué filas quedan en el activo, en otro escritorio o sin grupo utilizable. Crea otro escritorio de prueba vacío si quieres verificar visualmente que el inventario de grupos sigue siendo parcial.
4. Cambia con **Win+Ctrl+flecha** al escritorio de prueba. Si el panel original queda en el otro escritorio, abre una segunda instancia explícita con `Start-Process $exe -ArgumentList '--en'` desde una terminal del escritorio activo. Evita activar la instancia anterior mediante la barra de tareas para este paso. Actualiza la segunda instancia, compara los dos estados y ciérrala. Regresa al escritorio inicial por el atajo nativo.

## Ventanas controladas y accesibilidad · 7 minutos

5. Minimiza una ventana de prueba con su botón. Vuelve al panel y pulsa **F5**. Comprueba la etiqueta «Minimizada». Restáurala voluntariamente. En la ventana de prueba pulsa **Diálogo de prueba / Test dialog**. Deja el diálogo abierto, vuelve al panel y actualiza. Comprueba si aparecen el diálogo y su propietaria por separado. Anota cualquier dato desconocido. Cierra el diálogo por su botón.
6. En **Demo dinámica**, usa **Tab**, **Mayús+Tab** y **Espacio**. Añade una tarjeta al primer espacio, selecciona el último y añade otra. Aparece una reserva final. Retira la tarjeta del espacio seleccionado, verifica que se conserva mientras esté activo y selecciona la última reserva. Comprueba la poda y el ID del espacio que conserva su tarjeta. Reinicia la demo.
7. Cambia a English y regresa a Español. Recorre los botones y los paneles de lectura con el teclado. Comprueba foco visible y nombres en Narrador si está disponible. Pulsa **Escape** para salir. Vuelve a abrir el panel con `--es`. Anota por separado cualquier fallo del lector o del teclado.

## Pantalla, sesión y salida · 8 minutos

8. Anota la geometría y DPI mostrados en ambas pantallas. Mueve solo el panel propio al secundario y comprueba legibilidad. Desconecta y reconecta el secundario si puedes hacerlo con seguridad durante esta sesión. Actualiza después de cada cambio y comprueba número de monitores, posición, DPI y continuidad del panel. Windows puede gestionar la recolocación nativa tras la desconexión.
9. Con el panel abierto, pulsa **Win+L**, desbloquea y vuelve al panel. Si primero aparece una vista pendiente, pulsa **F5** y verifica que se publica una muestra nueva. Repite una vez con suspensión y reanudación por los controles de Windows si están disponibles. Evalúa solo la recuperación de este panel.
10. Prueba el cierre convencional. Vuelve a abrir y termina únicamente la instancia propia de Workspace Explorer desde el Administrador de tareas. Abre **Win+Tab** y una ventana normal del Explorador de archivos. Verifica que el proceso terminado desapareció. Cierra las ventanas de prueba por sus botones. Retira manualmente solo los escritorios de prueba que creaste si deseas devolver tu configuración al estado anterior.

Entrega las observaciones por número de paso y, si procede, el fichero `03-owner-*.txt`. La validación portátil se puede ejecutar en una sesión de Fedora 45 nativo con `cmake --preset fedora-release`, `cmake --build --preset fedora-release --target workspace_tests` y `ctest --preset fedora-release -R '^workspace\.'`. Registra `g++ --version`, `cmake --version`, revisión y resultado, si la sesión de Fedora está disponible.
