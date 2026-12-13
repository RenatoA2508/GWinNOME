# Fase 01A · Banco físico de DWM

**Matriz física completada.** El [dictamen 01A](PHASE_01A_CLOSURE.md) distingue esta matriz de la cobertura histórica pendiente. El protocolo siguiente conserva las condiciones de R2. Desde la raíz, en PowerShell x64 y sesión interactiva estándar de Windows, compile con el preset existente. Los árboles separados conservan los ejecutables de la primera iteración. [Resultados e investigación](PHASE_01A_RESULTS.md) · [Entorno](../WINDOWS_DEVELOPMENT.md)

```powershell
& .\scripts\Enter-GWinNOMEDev.ps1
cmake --preset windows-x64-release -B out/01a-r2
cmake --build out/01a-r2 --config Release --parallel
ctest --test-dir out/01a-r2 -C Release --output-on-failure
```

CTest abre y cierra ventanas de prueba. Para Debug use otro árbol con `-B out/01a-r2-debug` y cambie la configuración de build y CTest a Debug.

## Comprobación visual

```powershell
.\scripts\Start-GWinNOMESources.ps1 -Count 20 -Grid
.\scripts\Start-GWinNOMESources.ps1 -Count 5 -Mode static -Grid
.\scripts\Start-GWinNOMESources.ps1 -Count 1 -Mode protected -Grid
.\scripts\Start-GWinNOMESources.ps1 -Count 1 -Mode tool -Grid
```

Cada comando mantiene un ensayo independiente hasta pulsar Intro. Cada fuente tiene proceso propio, tamaño de 480 × 300, posición repetible e identificador dentro de la superficie. El lanzador conserva los objetos Process y exporta índice, PID, hora de creación y modo. La limpieza usa finally para Intro, errores y Ctrl+C y un job privado para terminar los hijos asignados si desaparece el lanzador. Hay un intervalo breve entre crear un hijo y asignarlo al job.

Para variar la geometría use, por ejemplo, `-Left 40 -Top 80 -Width 360 -Height 240 -StepX 36 -StepY 36`. El manifiesto guarda las coordenadas y el tamaño solicitados en píxeles. La matriz de rendimiento usa la misma geometría predeterminada en sus tres escenarios.

1. Repetir con 1, 5, 10 y 20. Contar los identificadores únicos. Durante al menos tres ticks de 500 ms por celda comprobar que avanzan el número y la franja. Registrar por índice movimiento, congelación, blanco o fuente equivocada.
2. Espacio oculta o muestra todas. Redimensionar cuadrícula y fuente, maximizar y restaurar. Comparar nitidez de texto a 1:1 y en ampliación, en el mismo monitor y DPI. Comparar SourceW/H con DestW/H. Cubrir una fuente, cerrar otra y revisar las restantes. R reevalúa las fuentes originales. Una plaza destruida permanece vacante.
3. Minimizar manualmente una fuente y restaurarla. Registrar WinEvent, estado icónico, reducción de Outstanding, placeholder, nuevo registro y primer tick visible. Repetir con `.\scripts\Start-GWinNOMESources.ps1 -Count 1 -Grid -ObserveMinimized`. En este modo aislado se intenta mantener la relación ya existente al minimizar el contador. Anotar HRESULT, tamaño y si la imagen desaparece, sigue viva o se congela. La comprobación de identidad y afinidad sigue activa. La restauración la efectúa el operador.
4. Para protegida y herramienta exigir cero registros. La cuadrícula reserva una plaza diagnóstica para cada PID solicitado. Para comprobar la lista, abrir desde otra consola `Start-Process .\out\01a-r2\bin\gwin-preview.exe`, refrescar y contrastar el PID del manifiesto. La protegida debe ofrecer placeholder, la herramienta debe quedar fuera y la estática debe presentar su imagen.
5. Para A11 de esta variante terminar solo el proceso de cuadrícula del ensayo. Comprobar contador, Inicio, Alt+Tab, archivos y barra. Cerrar el lanzador, repetir la apertura y comprobar recuperación. El ensayo automatizado también termina su propia cuadrícula activa y vuelve a vincular las mismas fuentes en un destino nuevo. Registrar por separado las comprobaciones del escritorio. El reinicio de Explorer consta en la evidencia histórica y queda fuera de la automatización.

### Latencia óptica

Para primera imagen arrancar con `-Grid -HiddenGrid`. Colocar fuente y celda a altura similar en la misma pantalla. Filmar con cámara externa la pulsación de Espacio y la aparición del primer contenido reconocible. Medir por separado transiciones posteriores del mismo tick entre fuente y celda. Repetir aperturas en frío y en caliente, registrar frecuencia real, exposición, monitor, refresco, DPI, fotogramas perdidos y variabilidad de la cámara.

Guardar por fila `run,N,slot,cold_or_warm,input_frame,first_image_frame,tick_id,source_frame,grid_frame,camera_fps,notes`. Para primera imagen calcular first_image_frame − input_frame. Para movimiento usar grid_frame − source_frame y conservar el signo. Con FPS constantes multiplicar la diferencia por 1000/FPS para obtener ms nominales. Con frecuencia variable usar timestamps individuales. Informar tamaño de muestra, mediana, p95, máximo observado, coincidencias y descartes con motivo. A 60 FPS la resolución nominal es 16,67 ms más incertidumbre de contacto, exposición y barrido. Un evento ilegible queda ausente. Los tiempos internos proceden de steady_clock (QPC en MSVC) y se expresan en microsegundos.

## Escalabilidad y estabilidad

Cerrar otros prototipos antes de medir. Mantener posición, monitor, escalado, frecuencia, alimentación, sesión y trabajo de fondo constantes. Dejar ejecutar la matriz sin tocar los controles. Verificar movimiento mediante observación externa o una pasada visual separada bajo las mismas condiciones.

```powershell
.\scripts\Measure-GWinNOME-A09.ps1
.\scripts\Measure-GWinNOME-A08.ps1 -Repetitions 3
.\scripts\Test-GWinNOMEStability.ps1 -Count 20 -Cycles 30,100,1000
```

A09 ejecuta 4 cantidades × 3 estados × 3 repeticiones, con 30 s de estabilización y 60 s de muestreo por estado. Son 54 minutos nominales más arranque y recolección. E0 contiene N fuentes activas. E1 añade el visor con previsualizaciones ocultas desde el arranque. E2 presenta N relaciones simultáneas. Se mantienen las fuentes dentro del bloque de tres estados y se recrean en la siguiente repetición. E1 y E2 arrancan visores frescos. El orden rota para que cada estado ocupe cada posición. A08 usa este mismo instrumento con N=1. Al comparar con A08 histórico hay que tener en cuenta el cambio a fuente layered y a la cuadrícula. Para una pasada estática de A09 añadir `-Static`.

Cada ejecución imprime un directorio único bajo `%LOCALAPPDATA%\GWinNOME` por defecto. `-Smoke -StabilizeSeconds 0 -SampleSeconds 1` permite probar la instrumentación con prototipos de fondo y deja constancia de ellos. Separar las series abreviadas, incompletas y estáticas de la matriz dinámica física.

| Archivo | Contenido e interpretación |
|---|---|
| metadata.json | Estado final, Windows, hashes de ejecutables, revisión Git, pantallas, modos expuestos por el controlador, adaptadores, energía y sesión. Anotar también monitor, Hz efectivos, HDR/VRR y cambios ocurridos durante el ensayo. |
| order.jsonl y sources.csv | Orden real, repetición, N, escenario, UTC, DPI de la fuente, bloque e identidades creadas. |
| samples.jsonl | Por proceso y muestra: rol, PID y marca cruda de nacimiento del proveedor, horario, elapsed, CPU, working set, working set privado y commit privado en bytes, handles, hilos, USER/GDI, error Win32, estado de consulta GPU y máximo del motor observado. |
| gpu.jsonl | Por PID y motor: nombre completo de la instancia con LUID y adaptador físico cuando los publica Windows. Solo se crea si hay motores con datos. |
| summary.csv | N, repetición, escenario, rol, métrica, número de instantes y válidos, media, mínimo y máximo. Para fuentes se suma por instante (GPU usa máximo); si una fuente carece del dato se omite ese agregado. Decimales con punto, ausentes vacíos. |
| collection-errors.jsonl | Fallos de consulta GPU o del ensayo. Una identidad perdida o reemplazada invalida la ejecución. Se conserva la parte registrada. |
| E1/E2-internal.csv y .sources.csv | Serie interna de cambios del visor y detalle por plaza. El recolector comprueba cardinalidad, estabilidad del estado y liberación final. |

CPU por proceso = 100 × incremento crudo del tiempo CPU / incremento de tiempo de pared, en unidades de 100 ns del proveedor de rendimiento. Puede exceder 100 % en varios núcleos. La normalización divide por el número de procesadores lógicos. DWM se identifica en la sesión del medidor y se comprueba su marca de inicio. El rol meter registra la carga del propio PowerShell. El trabajo inducido en servicios CIM y el ruido de escritorio son limitaciones adicionales. La cadencia objetivo es de un segundo. Se omiten slots sobrepasados, conservando tiempos efectivos. Una consulta GPU sin motor atribuible deja la utilización ausente.

Para cada N y repetición, comparar E0 entre cantidades para el coste de las fuentes, E1−E0 para abrir el visor y E2−E1 para componer las miniaturas. Calcular diferencias por rol, especialmente DWM y medidor. Para el visor, ausente en E0, usar sus valores absolutos en E1 y E2. Informar mediana y rango de diferencias entre repeticiones y cobertura. El residente agregado de varias fuentes puede duplicar páginas compartidas. Comparar inventario y seguimiento con el número y tiempo de llamadas de representación por separado.

## Indicadores del visor

- Registered, Released e Invalidated acumulan registros correctos, bajas correctas y handles previamente adquiridos que DWM ya desconoce (E_INVALIDARG al liberar). **Outstanding = Registered − Released − Invalidated**. Con fuentes estables se exige Registered = Released al finalizar los ciclos.
- Submitted cuenta relaciones con última colocación visible enviada satisfactoriamente. PendingRelease cuenta los handles que siguen bajo custodia tras una baja fallida. Ambos están acotados por Outstanding. Un fallo de liberación conserva la deuda observada e inicia el cierre del destino. La observación óptica determina la visibilidad efectiva.
- FailedRegister, FailedUpdate y FailedRelease cuentan intentos fallidos. FailedUpdate incluye consultar tamaño, tamaño vacío y enviar propiedades. Invalidated se cuenta por separado de FailedRelease.
- Active cuenta plazas con identidad de fuente comprobada. Protected, Unknown y Minimized son hechos de la última inspección y pueden solaparse en el caso de minimización y protección. Excluded cuenta plazas sin fuente apta para miniatura normal. Ocultar el visor conserva la elegibilidad de las fuentes.
- EnumUs mide enumeración de HWND, InventoryEligibilityUs suma las inspecciones iniciales y TrackingUs acumula comprobaciones posteriores. RegisterUs y PropertyUs acumulan tiempo dentro de cada API, incluidos intentos fallidos. PropertyCalls cuenta envíos. El detalle conserva los últimos tiempos y tamaños por plaza; antes del primer intento los campos se inicializan a cero. Interpretar junto con el número de llamadas.
- El detalle por plaza registra último WinEvent agrupado, motivo, minimización, protección (0 desconocida, 1 sin restricción conocida, 2 detectada), afinidad, código Win32 y error de operación/limpieza. Interpretar el valor de afinidad solo tras una consulta válida. WinEvent cero corresponde a otra causa de sincronización. MinimizeProbe identifica el modo de comparación. Los valores de Reason y Status están definidos en [policy.hpp](../../experiments/01a/policy.hpp).
- La serie de ciclos comienza y termina oculta. Revisar en cada ocultación handles, GDI, USER, working set y memoria privada. Comparar el calentamiento, tramo medio y tramo final en estados equivalentes. Informar rango y tendencia en varias ejecuciones. Un crecimiento sostenido justifica traza y repetición; una meseta aislada solo caracteriza la ejecución observada.

## ETW y aceptación

Consultar `wpr -profiles`. Ante una anomalía, y con autorización específica si el instrumento requiere administración, abrir una traza separada con `wpr -start CPU -start GPU -start DesktopComposition -filemode`, reproducir un intervalo corto y guardar mediante `wpr -stop "$env:TEMP\gwin-a09.etl"`. Si existe una sesión previa, conservarla. En WPA correlacionar CPU Usage (Sampled), actividad GPU por proceso, adaptador y motor, y eventos de composición en el intervalo E1/E2. Mantener el ETL local por su tamaño y posible información de otras aplicaciones. En esta iteración solo se enumeraron los perfiles. [Perfiles WPR, revisión 2022-04-21, consulta 11-12-2026](https://learn.microsoft.com/en-us/windows-hardware/test/wpt/built-in-recording-profiles)

Los objetivos propuestos del proyecto son CPU en reposo <0,5 % del equipo, residente privado ideal <100 MB en reposo y <200 MB en Overview, primera respuesta visual <100 ms y 60 Hz como objetivo primario. Usar MB decimales para estos presupuestos. Primera respuesta, primera imagen y primer tick son medidas distintas. La aplicación de estos objetivos al banco de 20 vistas y un límite GPU requieren revisión del propietario. La aceptación espera cardinalidad y movimiento por fuente, restricciones, composición, primera imagen, matriz repetida, liberación y recuperación satisfactorias en el sistema de destino. [Presupuestos](../PERFORMANCE.md) · [ADR 0015](../adr/0015-performance.md)
