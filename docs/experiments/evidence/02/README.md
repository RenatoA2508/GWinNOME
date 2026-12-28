# 02 · Índice de evidencias

[Protocolo G01–G12](../../PHASE_02_TEST_PROTOCOL.md) · [Resultados](../../PHASE_02_RESULTS.md) · [Reproducción](../../PHASE_02_WINDOWS.md).

## Expediente para auditoría independiente

El [informe de validación final](../../PHASE_02_FINAL_VALIDATION.md) identifica la matriz consolidada y el bloqueo de sesión. Los originales de la sesión de Renato se conservan localmente en `out/02/owner-final-60hz` y `out/02/pilot-asus-only-20261228T1620167808217Z`.

| Serie en el expediente ZIP | Archivos clave |
|---|---|
| `windows-60hz-multimonitor/` | Trazas y marcas de 14/18 casos, preflight de energía rechazado, intentos DWM, TSV parcial y dispersión. |
| `windows-60hz-monomonitor/` | Base propia y B, 2/2. Inventario de topología, lecturas DWM y hashes del piloto. |
| `windows-physical/` | Cuatro notas humanas, trazas y verificaciones de salida. Originales de sesión, extracto System, revisión suplementaria y manifiesto físico. |
| `published/` | Los cuatro ZIP anteriores y el registro de preflight PresentMon portable. Se preservan sus hashes originales. |
| `report/` | Dictamen, protocolo e instrucciones para reproducir la prueba portable. |
| `fedora45/` | `phase02-fedora45.txt` original, Fedora 45 Workstation x86_64 nativo, 3/3 pruebas, revisión `b5db533b6a60c6a2fdbb5e019f9153a6f58a851b`. SHA-256 `396ec8db8e31a19b8b4ee558bc0f00013b19530545d3f9d8dcfa4166b38ef12d`. D46 y su evidencia se conservan en 01C. |

El paquete definitivo de auditoría queda en `out/02` con su SHA-256 externo y `SHA256SUMS` interno. El original de Fedora conserva las rutas locales que imprimió CMake y se entrega en el expediente local. El informe registra el resultado del contraste de huellas.

La [validación dirigida posterior de G12](../../PHASE_02_G12_DISPLAY_VALIDATION.md) se entrega como suplemento separado, con su propia lista SHA-256 y un enlace al digest del expediente original. El ZIP original conserva la observación adversa y sus trazas.

## Custodia y verificación de cierre

Los dos ZIP definitivos y sus archivos contiguos `.zip.sha256` se conservan en `out/02/` de la copia local de la G16, ruta ignorada por Git. El expediente contiene originales con rutas locales. Para revisar en otra copia, trasladar los ZIP y sus archivos de huellas originales por un canal autorizado a la misma ruta relativa. Una clonación de Git contiene los cuatro ZIP publicados y el preflight PresentMon.

| ZIP en `out/02/` | Archivos cubiertos por `SHA256SUMS` | SHA-256 externo |
|---|---:|---|
| `phase02-audit-final-20261228T1747209648075Z.zip` | 135 | `2173371C66484A3BF94D97E5F8C715606565238981DF360466C8715841A9BFA2` |
| `g12-display-validation-20261228T1808525054524Z.zip` | 11 | `5EA41722EA362973B65FF50091DA7EB56472B898904A6EAF0B1EDA9DFCAF0F7E` |

Cada ZIP definitivo contiene además su propio `SHA256SUMS`, para 136 y 12 entradas respectivamente. Para reproducir la comprobación en Windows, ejecutar `Get-FileHash -Algorithm SHA256 -LiteralPath <ruta-del-ZIP>` y cotejar con la tabla y el archivo contiguo. Abrir el ZIP con `System.IO.Compression.ZipFile.OpenRead` y calcular SHA-256 sobre el stream descomprimido de cada ruta registrada en `SHA256SUMS`. Comprobar que cada ruta aparece una vez, que ninguna entrada queda fuera salvo el propio manifiesto y que el digest del expediente coincide con `originalAdverse` en `directed-review.json` del suplemento.

Codex comprobó 135/135 y 11/11 hashes internos, ambas huellas externas, el enlace entre paquetes y las huellas de traza, eventos y observación humana del suplemento. Verificó 539/539 hashes internos de los cuatro ZIP publicados y la coincidencia de sus copias y los archivos PresentMon con el repositorio. El registro Fedora dentro del ZIP coincide con el hash comunicado por ChatGPT. La evidencia contiene 14 marcas multimonitor, dos del piloto y cuatro notas humanas del recorrido original. Las notas preservan sus propios textos y etiquetas, incluido el resultado agrupado del bloque de sesión que contiene la observación adversa. El [cierre](../../PHASE_02_CLOSURE.md#revisión-y-verificación) distingue estas comprobaciones de la revisión independiente.

## Windows nativo · G16

[windows-short-g16.zip](windows-short-g16.zip) contiene 360 archivos, incluidos manifiestos, trazas originales, verificaciones por caso, intentos fallidos, salidas de CTest y UIA con rutas saneadas y un TSV de datos derivados. SHA-256 `E1618594F46749BEF6FE8DCACF778B90671B8A8DF679D787CB15C237E95FD80B`. Se cotejaron todos los bytes descomprimidos con SHA-256 y se inspeccionó el conjunto textual para excluir rutas de usuario y campos sensibles. El ZIP incluye `SHA256SUMS` de los archivos internos. Los logs de compilación con rutas de instalación se conservan localmente en `out/02/build`.

| Carpeta interna | Contenido |
|---|---|
| `verified-smoke`, `verified-matrix`, `verified-cycles` | 19 oráculos del smoke, 45 corridas de matriz y 320 ciclos en seis lotes. Revisión de ejecución `43eac4d6a3a12eb5eaad0e16a716d2422e9e6e73`. |
| `delivery-smoke` | 20 oráculos de regresión en la revisión `fc57b0b11aa14c1aac4e74e2e3a201f5fa1d057f`. Incluye movimiento reducido. |
| `final-smoke`, `fixed-check` | Intento que se bloqueó al cerrar una fuente en G06 y repetición tras coordinar el cierre. |
| `exploratory`, `reduced-check` | Denegaciones WGC bajo sandbox, ejecución normal de dos fuentes y prueba de movimiento reducido. |
| `tests` | CTest Release y Debug, C04 de 01C repetida, y UIA ES/EN antes y después del proveedor de botones. |
| `matrix.tsv` | Ventanas de muestreo cortas, contadores diferenciados y SHA-256 de cada traza. Se regenera con `Export-Measurements.ps1`. |

Los `.pass` son comprobaciones de máquina, vinculadas al hash y la traza de un intento. Los manifiestos identifican fuente, entorno y binario. La CPU normalizada usa los deltas de tiempo de proceso, duración QPC y 32 procesadores lógicos. El cambio de recurso antes/después se conserva separado de las cifras de uso y presupuesto DXGI. Las observaciones físicas pendientes figuran en los resultados. No se registraron píxeles en disco.

[windows-idle-g16.zip](windows-idle-g16.zip) conserva 12 archivos de la primera pareja estabilizada, con 120 s de estabilización y 300 s de observación de base instrumentada y B. SHA-256 `F74806134A8C210EBB76B2C5826E7A0E9EE736B8E10995AFD2BB1E5407814A1E`. La repetición `hardware-tools-retry.log` aclara el error de acceso ACPI y confirma que el contador de motores GPU está disponible. El inventario preliminar de herramientas permanece en la misma carpeta.

[windows-stability-g16.zip](windows-stability-g16.zip) conserva 84 archivos. SHA-256 `22BCDA0EEE763807BF69C46D8CEE33C3DFC05485E0472CB1F64158B4C5F33314`. Incluye 1.800,047 s con 20 miniaturas, el punto medio y la baja, muestreos CIM de motores y PerfProc, temporización de escritorio DWM, hash e importaciones x64 del binario de estabilidad y los 20 casos de humo, CTest y UIA/Escape del binario de entrega. Los tamaños, revisiones y hashes de cada ventana se registran por separado. El código Release de entrega corresponde a `9c94dc00cc879cb87ee38d4905b51b3ace1f724f`, SHA-256 `47BC76B907D15085E01526386D985B5B0CEE2207BF18415B04EA56C44148894A`. Los tres ZIP incluyen `SHA256SUMS` interno y se cotejaron byte a byte tras descompresión.

Los antecedentes se conservan en [01A](../01a/README.md), [01B](../01b/README.md), [01C y D46](../01c/README.md) y [01D](../01d/README.md).

## Auditoría complementaria · 28 de diciembre de 2026

[windows-complement-g16.zip](windows-complement-g16.zip) contiene 87 archivos. SHA-256 `EF7B5BA603311CA2F93F2010A93C3A230A60F1181A69F71BD89A152D810373C5`. Se cotejaron los bytes de cada entrada con su copia de preparación, se incluyó `SHA256SUMS` y se comprobaron los oráculos finales de ambas trazas nuevas de memoria. Los tres archivos publicados anteriormente se preservan.

- `complement-memory` conserva las trazas, manifiesto y dos marcas de B/C con 100 ciclos y 120 s de reposo por variante. Binario `674864C1DB880613152819C8C7E340C6B9A5B80D9579064AB324BF54277A4AD1`.
- `complement-evidence-info` contiene las cuatro series completas TSV, C04 aislada y la sonda nativa, la disponibilidad de capa de depuración, las negativas a calificar 180 Hz, el ensayo breve Windows sin lab y un ejemplo sintético del resumen de cadencia. El ensayo breve y el ejemplo sintético acreditan el flujo de herramientas. No califican G09 ni G10.
- `complement-smoke-final` contiene 20 marcas con sus trazas y manifiesto. Binario `C1DEDAAD131A5649B86B91304A907DBB31BC7061229911846352D21BF16A06FB`. Los manifiestos conservan el HEAD base y los cambios de trabajo en cada compilación. El humo ejercitó el código registrado en `17c350e`. Los dos lotes de memoria se corrieron durante el desarrollo sobre el código de instrumentación previo a finalizar la puerta de 60 Hz.

[Diagnóstico y matriz](../../PHASE_02_COMPLEMENT.md) · [Campaña para el propietario](../../PHASE_02_VALIDATION_60HZ.md).

## PresentMon CLI · 28 de diciembre de 2026

Renato autorizó el ejecutable portable oficial exclusivamente como instrumento externo de 02. En la G16 se verificó **2.6.1 estable, PE AMD64**, etiqueta `v2.6.1` de `95d0312ab564d89f4b98278a3501ba347259f6cb`, SHA-256 `809C339627136CB618B1C702A330045614D90BED42A9A4C74F0D817D8142845A` coincidente con el digest de GitHub y firma Authenticode válida de Intel. El binario queda en la carpeta local ignorada `out/02/tools/PresentMon-2.6.1`. [Publicación oficial](https://github.com/GameTechDev/PresentMon/releases/tag/v2.6.1) · [Ejecutable x64](https://github.com/GameTechDev/PresentMon/releases/download/v2.6.1/PresentMon-2.6.1-x64.exe).

El preflight se hizo con GWinNOME en `a0b5843fbc1b25c00694913e31bdb472627bf27c`, con un único hijo B de ocho ciclos y una sesión ETW propia de hasta ocho segundos. Se filtró por el PID de ese hijo, con entrada y duración de trabajo GPU desactivadas y seguimiento de pantalla solicitado. La CLI intentó abrir ETW desde un token sin elevación, sin `SeDebugPrivilege` y sin el grupo Performance Log Users. Windows denegó el inicio. **PresentMon terminó con código 6, cero filas y sin CSV**. El hijo cerró con código 0 y registró 16 llamadas propias a Present. Así se comprobó que el objetivo generó trabajo, sin confundir esas llamadas con salida visible. El resultado ETW es **NOT MEASURED** para eventos perdidos, Presents descartados, intervalos y fotogramas mostrados, porque la sesión nunca arrancó. [StartTraceW](https://learn.microsoft.com/en-us/windows/win32/api/evntrace/nf-evntrace-starttracew) · [Código de inicio y diagnóstico de PresentMon](https://github.com/GameTechDev/PresentMon/blob/v2.6.1/PresentMon/MainThread.cpp).

Se usó el ejecutable independiente, sin elevación, cambio de permisos ni servicios. El [manifiesto](presentmon-2.6.1/manifest.json) conserva versión, huellas y argumentos exactos. [Salida del instrumento](presentmon-2.6.1/presentmon.log) · [Traza propia](presentmon-2.6.1/lab.trace) · [Hash por archivo](presentmon-2.6.1/SHA256SUMS). La consulta del contrato oficial, el código y los permisos se hizo el 28-12-2026.
