# Resultados · 06.1 Application Grid

**Ámbito** Banco dirigido de 06.1. [Cierre aceptado con limitaciones](PHASE_06_01_CLOSURE.md). [Mandato](PHASE_06_01_OWNER_MANDATE.md) · [Handoff](GWinNOME-FASE-06-01-HANDOFF.md).

## Entorno y reproducción

ASUS ROG Strix G16 G614PM, Windows 11 Pro x64 26300.10251, sesión interactiva de usuario estándar, host observado a 96 DPI con contexto Per Monitor V2. Visual Studio 2022 Build Tools 17.14, MSVC 19.44.35230, SDK 10.0.26100.0. Ejecución portable adicional con Ubuntu 24.04 en WSL2, GCC 13.3 y C++20. La base oficial fue `d195522ac23a85902363d4881ad7d1d87f8d9128`. La implementación base quedó en `22e7f653223c` y el contador de caché de la entrega en `2d4889395109`. Los logs locales del barrido están en `out/phase061-d168/06-01-Release.log` y `06-01-Debug.log`. Los de los ejecutables de entrega están en `06-01-final-Release.log` y `06-01-final-Debug.log` del mismo directorio.

```powershell
. .\scripts\Enter-GWinNOMEDev.ps1
ctest --test-dir out/phase061-d168 -C Release -R '^catalog\.' -V
ctest --test-dir out/phase061-d168 -C Debug -R '^catalog\.' -V
```

Las pruebas de D168 que requieren un fixture utilizan el vínculo de compilación local ya acreditado en la G16 y el binario `gwinnome-activation-check.exe`, que sustituye el efecto externo para los casos seleccionados. La aplicación del catálogo se probó sin activar ese piloto.

## Cobertura dirigida

| Área | Oráculo |
|---|---|
| Modelo portable | Identidad tipada, homónimos, duplicados, límite y parcialidad, catálogo vacío, actualización con cambio sintético, favoritos, eliminación, selección y correlación de generaciones. |
| Origen Windows | AppsFolder real, AppUserModelID de una entrada Win32 conocida, paquetes registrados comprobados por familia para el usuario actual, iconos de ambas clases y un slot sin icono, nueva enumeración y rechazo de solicitud de iconos de la generación anterior. |
| Cuadrícula Windows | Controles nativos ES/EN, tabulación, retroceso en el orden nativo, flechas, selección con Enter y ratón, doble clic local, nombre accesible de Buscar y de una entrada mediante UI Automation, ausencia de resultados, favoritos, consulta durante F5, paginado, Escape y foco de retorno, Per Monitor V2 a 96 DPI y retirada por señal de bloqueo simulada. |
| Recuperación Windows | Proveedor no disponible, cierre y reapertura durante una latencia simulada, vencimiento lógico, nueva actualización, salida ordinaria, recuperación por PID de la instancia propia y modo seguro. |
| Operaciones | La prueba observa supervivencia de Explorer y del fixture ajeno a la cuadrícula. La revisión de código y de importaciones comprueba la frontera de lectura. Las interacciones de cuadrícula solo modifican organización y selección locales. |

## Resultado del banco de regresión

El build local con el vínculo D168 preexistente obtuvo **43/44 en Windows Release y 43/44 en Debug**. Pasaron los seis casos de catálogo y los siete controles D168 dirigidos en ambos. En Ubuntu sobre WSL2 pasaron **3/3** casos del modelo. La prueba `overview.windows.preview-lifecycle` quedó **REVIEW**. Windows no concedió el primer plano al host dentro del plazo de 1.5 s y el banco falló antes del oráculo de miniaturas. El mismo punto falló con los binarios Release y Debug preexistentes de 05.5-B ejecutados como control de base. Los intentos iniciales sin el vínculo local D168 tampoco podían iniciar el fixture de seis casos. Los siete controles pasaron al reutilizar el vínculo del build acreditado.

En los ejecutables de entrega, la repetición de los **43 casos con oráculo disponible dio 43/43 en Release y 43/43 en Debug**. Este recuento excluye el caso DWM que permanece REVIEW.

La inspección de código y `dumpbin /imports` confirmó las importaciones de AppsFolder, PIDL y NLS. `CreateProcessW` y `SetForegroundWindow` pertenecen a las rutas existentes del piloto. Los módulos de cuadrícula y catálogo carecen de rutas de lanzamiento o activación de otra aplicación.

## Caracterización G16

La fuente devolvió **143 entradas**, con 143 identificadores AppUserModelID y **45** entradas correlacionadas con un paquete instalado para el usuario actual. Se observó una entrada Win32 conocida y una empaquetada con icono legible. La primera publicación mide el trabajo del proveedor en el STA. La aparición del listado se comprobó por el número de elementos en el control nativo. Los tiempos de filtro incluyen la normalización de la consulta en 101 muestras sobre la instantánea real.

| Medición de la entrega | Release | Debug |
|---|---:|---:|
| Primera publicación Shell | 322.6 ms | 350.5 ms |
| Primeras filas visibles en la prueba nativa | 424 ms | 345 ms |
| Filtro p95 / máximo | 2 / 10 µs | 18 / 43 µs |
| Tamaño estimado del snapshot, entradas y capacidad de cadenas | 44,704 B | 48,136 B |
| Lote de dos iconos disponibles y un slot ausente | 56.8 ms | 41.9 ms |
| Payload de los dos iconos de 60 px solicitados | 28,800 B | 28,800 B |
| Caché de iconos en la cuadrícula, registros y capacidad de píxeles | 206,080 B | 206,336 B |
| Escape durante latencia simulada | 19 ms | 23 ms |

| Muestra del proceso | Release | Debug |
|---|---:|---:|
| Bytes privados, Overview → cuadrícula → 0.5 s después de volver | 96,456,704 → 103,464,960 → 102,424,576 | 96,382,976 → 103,559,168 → 103,235,584 |
| Handles, en los mismos puntos | 521 → 817 → 776 | 521 → 818 → 777 |
| Hilos, en los mismos puntos | 32 → 37 → 36 | 32 → 37 → 36 |
| Objetos GDI / USER con cuadrícula | 81 / 77 | 81 / 77 |
| Tiempo de CPU en muestra de reposo de 1.5 s | 0 ms registrados | 0 ms registrados |

El barrido anterior registró 46.9 ms y 109.4 ms de CPU en muestras de la misma duración. La dispersión y la resolución del contador impiden extrapolar el cero de la entrega a reposos prolongados. El contador de caché excluye la lista de imágenes nativa y el administrador de memoria. La medición de proceso incluye las asignaciones de Windows. El cierre devolvió el hilo que aloja el STA de catálogo y parte de los recursos en la ventana de muestreo. Quedaron recursos de proceso por encima de la muestra anterior a la apertura. No se atribuyeron individualmente. El examen de la ruta de ejecución encontró espera por señales en ambos hilos y un temporizador de vencimiento solo mientras hay trabajo o refresco pendiente. La cuadrícula tiene un máximo de 64 resultados de iconos en caché a un solo tamaño, más las imágenes nativas de la página.

## Huellas de los ejecutables locales

| Configuración | Bytes | SHA-256 |
|---|---:|---|
| Release | 367,104 | `e4355d4f4329c7d84dea68d7b8aa5f609c39c3bf293bfa99c3b2ec3331d15b08` |
| Debug | 1,871,872 | `9274f1f589097744a8edfdd66e18c2cf8e7e7eb35024e72720882f2b6db05f25` |

## Límites

- AppsFolder en la cuenta ensayada devolvió AUMID para todas las filas. La identidad Shell alternativa, la parcialidad, las altas y bajas tienen casos sintéticos. La actualización consulta la fuente real en una nueva generación. No se cometieron cambios de instalación o accesos directos para forzar un cambio real durante esta prueba.
- El caso de iconos confirma payload BGRA y fallback para una ausencia. La herramienta de revisión visual de escritorio no abrió su canal nativo tras reintento y reinicio (`os error 2`). La observación humana del diseño, Narrador, alto contraste y DPI mixto sigue abierta. Se verificaron los controles nativos y sus oráculos de accesibilidad a 96 DPI.
- La simulación de latencia es finita. La retirada es lógica. No hubo suspensiones físicas ni peticiones reales del piloto D168 en esta validación. Las métricas de reposo son muestras cortas de proceso. No miden wakeups, GPU ni fugas prolongadas.
