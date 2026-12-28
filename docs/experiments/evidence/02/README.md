# 02 · Índice de evidencias

[Protocolo G01–G12](../../PHASE_02_TEST_PROTOCOL.md) · [Resultados](../../PHASE_02_RESULTS.md) · [Reproducción](../../PHASE_02_WINDOWS.md).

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

Los antecedentes se conservan en [01A](../01a/README.md), [01B](../01b/README.md), [01C y D46](../01c/README.md) y [01D](../01d/README.md).
