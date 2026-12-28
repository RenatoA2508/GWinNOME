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

Entrega las observaciones por número de paso y, si procede, el fichero `03-owner-*.txt`.

## Reproducción de las pruebas portables en Fedora 45 nativo

Renato completó este bloque con 3/3 PASS. [Registro original](evidence/03/03-fedora45-20261228-173353.txt).

Arranca Fedora 45 en la G16 y abre Bash en la raíz del repositorio. El bloque comprueba que el código de Fase 03 coincide con el validado en Windows, configura Release con GCC y compila solo `workspace_tests`. Requiere `git`, `g++`, `make`, `cmake` y `ctest` disponibles.

```bash
mkdir -p out
trace="out/03-fedora45-$(date +%Y%m%d-%H%M%S).txt"
build=out/fedora45-phase03
set -o pipefail
(
  set -e
  date -Is
  cat /etc/fedora-release
  uname -m
  systemd-detect-virt || true
  git rev-parse HEAD
  git status --short --branch
  git diff --exit-code 949944ec64c200ddce08fffa378905965c9b8ffc -- CMakeLists.txt CMakePresets.json experiments/03
  g++ --version
  cmake --version
  ctest --version
  cmake --preset fedora-release -B "$build" -DCMAKE_CXX_COMPILER=g++
  cmake --build "$build" --target workspace_tests
  ctest --test-dir "$build" --output-on-failure -R '^workspace\.(policy|membership|generations)$'
) 2>&1 | tee "$trace"
result=$?
printf 'Exit status: %s\nTrace: %s\n' "$result" "$trace" | tee -a "$trace"
```

Confirma que el entorno indica Fedora 45 nativo y que CTest ejecuta exactamente `workspace.policy`, `workspace.membership` y `workspace.generations`. El resultado esperado es **3/3 PASS**. Comparte el fichero de salida, también si hay un fallo o falta una herramienta. El resultado queda adscrito a Fase 03.
