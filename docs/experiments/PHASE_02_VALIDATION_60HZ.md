# 02 · Campaña a 60 Hz y recorrido físico

Ejecutar en la G16 con PowerShell y usuario estándar, desde el repositorio principal. D59–D74 se mantienen. El registro previo a 180/165 Hz sigue siendo caracterización.

**Ruta verificada para la sesión actual.** PresentMon CLI 2.6.1 x64 devolvió acceso denegado antes de abrir ETW. Ejecutar la campaña a 60 Hz sin un capturador ETW en paralelo. Integrar la observación óptica disponible en los mismos bloques físicos. [Preflight, versión y evidencia](evidence/02/README.md#presentmon-cli--28-de-diciembre-de-2026).

## 1. Preparar la pantalla y fijar una carpeta

1. Abrir **Configuración → Sistema → Pantalla → Pantalla avanzada**. Elegir una pantalla con modo fijo de 60 Hz. Anotar pantalla, resolución, escala, Hz originales, cuál era la principal y el estado de la frecuencia dinámica si aparece.
2. Elegir manualmente **60 Hz** sin cambiar la resolución. Usar ese monitor como principal durante las mediciones del asistente. Si hace falta, marcar **Convertir esta pantalla en la principal** temporalmente en Pantalla. Elegir frecuencia fija frente a una opción dinámica.
3. Cerrar otras instancias del laboratorio. Mantener resolución, escala, monitor, sesión, plan y carga de escritorio comparables en las tres repeticiones. Restaurar después los Hz y la pantalla principal anotados. [Microsoft Support](https://support.microsoft.com/en-au/windows/hardware/display-graphics/change-the-refresh-rate-on-your-monitor-in-windows).

```powershell
cmake --preset windows-x64-release
cmake --build --preset windows-x64-release --target gwin-render-lab gwin-dwm-timing --parallel 4
$run = 'out/02/owner-final-60hz'
New-Item -ItemType Directory -Force -Path $run | Out-Null
if (!(Test-Path -LiteralPath "$run/display-manual.txt")) {
    ./out/windows-x64-release/experiments/02/Release/gwin-dwm-timing.exe |
        Out-File -LiteralPath "$run/display-manual.txt" -Encoding utf8 -NoClobber
}
& ./experiments/02/Invoke-Campaign.ps1 -Mode Hz60 -Directory "$run/auto" -AllowOwnWgc
if (@(Get-ChildItem "$run/auto" -Filter '*.pass').Count -eq 18 -and
    !(Test-Path -LiteralPath "$run/auto.tsv")) {
    & ./experiments/02/Export-Measurements.ps1 -CampaignDirectory "$run/auto" -Output "$run/auto.tsv"
}
```

El asistente conserva preflight y extremos por caso. Pide 60 Hz en el monitor principal y lecturas DWM cercanas a 60 Hz (59–61) como corroboración del escritorio. Esta última comprobación no mide la cadencia de una ventana ni el refresco óptico de cada panel. Si discrepan en multimonitor, registrar ambas lecturas como REVIEW y coordinar una topología de prueba comprobable. El asistente no cambia la configuración. Reanudar con la **misma** ruta y el mismo binario. `-PlanOnly` enumera el plan y `-Case G10-idle-B-r1` limita a un caso. Los intentos fallidos permanecen.

Son **18 ventanas de 7 minutos** (unas **2 h 06 min** más preparación), con 120 s de estabilización y 300 s de observación cada una. Cada repetición incluye Windows sin laboratorio, panel oculto instrumentado y A/B estáticas con cinco tarjetas, C con cinco miniaturas y D con dos fuentes propias. El panel oculto común cubre el coste del proceso previo a seleccionar A o B. El orden A–D se invierte en r2. Windows sin lab se mide desde el observador, que comprueba periódicamente ausencia de un lab en la sesión. En ese escenario los campos de CPU y memoria del proceso lab quedan vacíos. En el panel oculto hay proceso y contadores propios. El TSV separa CPU del lab, DWM y los intervalos de DWM. Comparar filas r1/r2/r3, informar dispersión e incrementos dentro de cada par. En los hijos, las dos lecturas DWM de PerfProc se intentan hacia los segundos 121 y 419 y reportan su intervalo aparte. Los objetivos y las reglas de medidas ausentes siguen en el [protocolo](PHASE_02_TEST_PROTOCOL.md).

## 2. Una secuencia física de unos 25–35 minutos

```powershell
& ./experiments/02/Invoke-Campaign.ps1 -Mode Physical -Directory "$run/physical"
```

Cada bloque lanza una instancia propia. Completar los pasos, cerrar con **Salir** o Escape y anotar una sola observación por bloque, indicando las comprobaciones fallidas o ausentes. **P** antes de abrir y **X** al registrar permiten pausar. Volver a ejecutar con la misma ruta reusa observaciones con hashes válidos. Los intentos dejaron un registro automático separado de cierre. Los juicios humanos son `.human.json`. Para repetir un bloque ya registrado, usar `-Case` con una subcarpeta nueva y conservar el anterior.

Si hay cámara, preparar la toma antes del bloque correspondiente. Registrar las transiciones de A/B, la primera imagen de C y los cambios de la textura propia de D dentro de este mismo recorrido. Completar después el resumen óptico, sin volver a ejecutar las 18 ventanas de reposo.

| Bloque | Secuencia |
|---|---|
| A/B · G03/G04/G07 | Abrir A y B con las mismas tarjetas. Alternar alfa, recorte, fondo y texto. Observar borde, halo, solapamiento, orden, acentos y elipsis. Invertir a mitad de transición, interrumpir y redimensionar. Recorrer Tab y Mayús+Tab, cambiar el idioma del panel y comprobar Narrador en español e inglés según voces disponibles. El modo reducido está acreditado por el oráculo de B. Para repetir su aspecto abrir el lab con `--es --reduced-motion` y probar **Animar**. |
| C · G05 | Mirar las etiquetas alternativas y el borde sobre miniaturas mientras se mueven tarjetas. Probar recorte, resize, minimizar/restaurar y ocultar/mostrar. Anotar cuándo se distingue la primera imagen. Las cardinalidades 1/5/10/20 y el alta ya minimizada tienen prueba automatizada. Basta observar una configuración representativa para la inspección visual, preferentemente 5. |
| D · G06 | Abrir dos tarjetas y elegir por separado las dos fuentes propias. Confirmar indicadores del sistema, recorte y texto encima. Redimensionar y cerrar la fuente 1. Ocultar/mostrar de nuevo, proteger la fuente y confirmar denegación. Confirmar cero WGC al ocultar. |
| DPI y sesión · G08/G12 | Mover la escena entre monitores y anotar escalas. Volver a la pantalla de prueba. Abrir D, iniciar una fuente propia, bloquear y desbloquear Windows. Observar retirada y ausencia de reanudación automática. Si resulta viable, repetir una vez con suspensión o desconexión. Registrar motivo si se omite. Confirmar que el escritorio sigue accesible y que los contadores vuelven a cero. D22 y D44 permanecen vigentes. |

## 3. Medir la salida visible cuando haya instrumento

Con cámara disponible, seleccionar una toma de alta velocidad (preferiblemente 240 fps o más) y encuadrar solo la escena sintética y, si cabe sin exponer otros contenidos, la señal de entrada. Anotar tasa y base de tiempos del archivo. En tres pasadas por variante relevante usar la parte continua de **Animar**, excluir las pausas entre transiciones y tomar marcas de cuadros de cada actualización visible. Contabilizar retornos o huecos en el segmento atribuido. Para respuesta visible, medir desde una referencia física identificable en la toma hasta primer cambio propio. Registrar resolución temporal y la referencia real empleada. En C, separadamente, volver a abrir tras reiniciar el laboratorio para la serie fría y ocultar/mostrar en el mismo proceso para la cálida. Medir desde la misma clase de referencia hasta el primer cuadro donde se reconoce el patrón o número del fixture. Conservar repeticiones y ausencias por separado.

PresentMon queda como **NOT MEASURED** con los permisos comprobados. Si otra sesión ya autorizada aporta en el futuro una traza válida, usar solo PID y swap chain propios, tramos activos identificados y cobertura acotada. `MsBetweenPresents` mide intervalos de llamada, `Dropped` clasifica Presents sin visualización y `MsBetweenDisplayChange` corresponde al intervalo de pantalla previo a un Present mostrado, bajo el contrato v1. Informar por separado pérdidas de eventos, buffers y desbordamientos del consumidor. Un commit de B/C puede animar visuales retenidos entre Presents propios, por lo que esas filas no cubren por sí solas la cadencia de la escena. [Contrato de PresentMon 2.6.1](https://github.com/GameTechDev/PresentMon/blob/v2.6.1/README-ConsoleApplication.md).

Para datos previamente calificados, guardar `visible.csv` con encabezado `variant,metric,method,observation,ms`. Métricas `display_interval`, `visible_response`, `first_image_cold`, `first_image_warm`. Métodos `optical` o `attributed_etw` (solo intervalos de pantalla). Identificar cada observación por toma y número de cuadro o por fila de traza. Registrar milisegundos con punto decimal y mantener el archivo fuente junto con el CSV.

```powershell
& ./experiments/02/Summarize-VisibleTiming.ps1 -InputCsv "$run/visible.csv" -Output "$run/visible.tsv"
```

El resumen calcula p50/p95/p99 por rango más próximo, porcentaje dentro de 1,5 periodos y una estimación de periodos saltados en intervalos observados. El recuento estimado no mide pérdidas de ETW. La mediana objetivo sigue próxima a 16,67 ms, al menos 95 % dentro de 25 ms, p95 de primera respuesta visible inferior a 100 ms. Etiquetar como **NOT MEASURED** cualquier métrica sin fuente válida, incluida primera imagen o input-to-photon donde falte correlación.

## 4. Fedora 45 nativo y entrega

En Fedora 45, desde la raíz con CMake, Make, GCC o un compilador C++20 disponibles:

```bash
set -o pipefail
mkdir -p out/02
{
  git rev-parse HEAD
  git status --short
  cat /etc/os-release
  uname -m
  . /etc/os-release
  test "$ID" = fedora && test "$VERSION_ID" = 45 || exit 2
  virt=$(systemd-detect-virt) || test "$?" -eq 1 || exit 2
  printf 'virtualization=%s\n' "$virt"
  test "$virt" = none || exit 2
  c++ --version
  cmake --version
  ctest --version
  cmake --preset fedora-release &&
  cmake --build --preset fedora-release --target render_policy_tests &&
  ctest --preset fedora-release -R '^render\.' --no-tests=error
} 2>&1 | tee out/02/phase02-fedora45.txt
```

Una ejecución Fedora 45 acredita ese sistema y esa revisión. Fedora 44 GNOME sigue como referencia histórica. D46 acredita exclusivamente 01C.

Registrar configuración inicial y restaurada en `screen-notes.txt` dentro de `$run`. Incluir `visible.csv`, `visible.tsv` y `visible-method.txt` cuando haya observación, y copiar allí `phase02-fedora45.txt` si se ejecutó. Antes de compartir, revisar rutas y notas. Adjuntar aparte los originales ópticos que muestren solo el laboratorio sintético, con las referencias de toma usadas en el CSV.

```powershell
$archive = "${run}-auditoria-" + (Get-Date -Format 'yyyyMMdd-HHmmss') + '.zip'
& ./experiments/02/Export-OwnerEvidence.ps1 -Directory $run -Output $archive
```

Entregar el ZIP y su SHA-256, más las tomas citadas cuando existan. El ZIP copia las trazas y los intentos registrados, los manifiestos, observaciones humanas separadas, resúmenes disponibles y el preflight de PresentMon. Comprueba los hashes enlazados por las marcas y genera `SHA256SUMS`. Se puede archivar un avance y reanudar después en la misma carpeta. Conservar localmente los originales.

En una prueba sintética se verificaron 12 hashes del ZIP, incluidas las observaciones humanas separadas. El exportador conservó un intento fallido, excluyó un archivo ajeno a la campaña y rechazó una traza modificada. Esta comprobación solo acredita el empaquetado.
