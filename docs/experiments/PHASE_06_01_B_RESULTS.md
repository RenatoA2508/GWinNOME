# 06.1-B · Enhanced Application Search

Resultados contemporáneos del incremento. [Accepted with Limitations bajo D188](PHASE_06_01_B_CLOSURE.md). [Mandato D175–D181](PHASE_06_01_B_OWNER_MANDATE.md) · [Guía G16](PHASE_06_01_B_MANUAL.md) · [Handoff](GWinNOME-FASE-06-01-B-HANDOFF.md).

## Algoritmo

El productor prepara una sola instantánea. Cada fila incorpora offsets de palabras sobre su nombre normalizado, hasta dos siglas y una referencia a alias estáticos. La variante simplificada omite conectores ES/EN como `de`, `del`, `of` y `the`. Conserva caracteres de otros alfabetos y pares UTF-16. Los separadores incluyen espacios Unicode, puntuación común y signos de nombres ES/EN. La división de palabras es deliberadamente simple y carece de segmentación por diccionario para textos sin separadores.

La consulta reutiliza NLS, con minúsculas invariantes y tratamiento de diacríticos latinos según la política de 06.1. Con texto, el orden es nombre exacto, alias o sigla exactos, prefijo de nombre, prefijo de palabra, combinación ordenada de prefijos, prefijo de alias o sigla de al menos dos caracteres, y coincidencia interna. La combinación puede saltar palabras del nombre. El desempate usa longitud normalizada en puntos de código, orden alfabético de la clave sin distinción de mayúsculas ni acentos para ES/EN e identidad. Una consulta vacía conserva favoritos primero y el orden previo de publicación. Con consulta activa se conserva el marcador de favorito y manda la relevancia. La cuadrícula restaura selección por identidad en el conjunto visible, usa índices de la generación vigente y mantiene la consulta al refrescar.

Los alias requieren un AppUserModelID exacto comprobado, incluso cuando la etiqueta cambia de idioma. La tabla cubre diez identidades observadas con `Get-StartApps` en la G16. Los nombres homónimos y las coincidencias compartidas conservan filas distintas. Los alias de YouTube, Telegram e Instagram esperan identidades acreditadas. Las variantes de otras instalaciones conservan búsqueda por nombre y siglas aunque carezcan del identificador exacto de la tabla. El límite sigue en 1,024 filas y 128 unidades de entrada en la cuadrícula. El motor admite claves normalizadas hasta 4,096 unidades.

## Fuentes y procedencia

Se consultó el 2026-12-29 `AppSearchEngine.kt` de Android Launcher de Renato. El blob remoto coincide con `5d5920f8318380c56016ce47f28a85027745b49c`. Se tomó como referencia conceptual el preprocesamiento, puntuación, palabras, siglas y alias. La implementación C++ es independiente y el checkout local consultado carece de un archivo de licencia versionado. [Android Launcher · AppSearchEngine.kt](https://github.com/RenatoA2508/android-launcher/blob/bca6543ecccda104e3f695840e1721cd830db232/app/src/main/java/com/renato/launcher/search/AppSearchEngine.kt) · [Get-StartApps](https://learn.microsoft.com/en-us/powershell/module/startlayout/get-startapps?view=windowsserver2025-ps).

## Validación y mediciones

Implementación `6bb5a0e4bfb320fda3d07001fb37a04a1c80c9e1`. G16, Windows 11 x64 26300.10251, MSVC 19.44.35230, SDK 10.0.26100.0. El build de entrega reutiliza el vínculo local D168 preexistente. La validación de 06.1-B no usa su autoridad. En Ubuntu 24.04 sobre WSL2 con GCC 13.3 y C++20, pasaron 4/4 casos portables.

Windows Release obtuvo **37/37** y Debug **36/37**. Ambos aprobaron **7/7 de catálogo**, incluidos ranking portable, AppsFolder real, cuadrícula y recuperación. El caso `overview.windows.interaction` de Debug falló en la cuarta evaluación observacional, con inventario o continuidad no vigente. El rerun de 06.1-B y el control con los ejecutables Debug de 06.1 reprodujeron el mismo punto. Conservar el resultado original y el diagnóstico del control. El caso DWM previo y la campaña física D168 quedaron fuera de esta ejecución. La revisión de los módulos y de las importaciones confirmó la frontera de solo lectura de la cuadrícula.

La fuente entregó 143 filas, 45 empaquetadas y 10 identidades con alias reconocidos en los dos builds. Los tiempos de preparación miden deduplicación, orden de publicación y términos derivados a partir de claves ya normalizadas. El total de consulta incluye normalización, búsqueda, orden y materialización de resultados. Cada muestra usa 225 consultas sobre el catálogo o una réplica con 1,024 filas. Los p95 de las etapas se calculan por separado. El sondeo de UI mide desde el cambio de texto hasta la observación del recuento en el control nativo, con el coste del sondeo incluido. La presentación del fotograma queda fuera de ese oráculo.

| Medición | Release | Debug |
|---|---:|---:|
| Preparación real / 1,024 filas | 0.191 / 0.720 ms | 1.178 / 16.740 ms |
| Catálogo real, p95 total / coincidencias / orden | 15.8 / 14.0 / 1.7 µs | 101.1 / 53.1 / 59.2 µs |
| 1,024 filas, p95 total / coincidencias / orden | 132.9 / 41.3 / 105.9 µs | 1,884.3 / 464.8 / 1,466.1 µs |
| Sondeo de actualización del control | 7.8 ms | 7.1 ms |
| Primera publicación de AppsFolder | 336.4 ms | 344.9 ms |

La referencia 06.1 es p95 de 2 µs Release y 18 µs Debug. Aquella prueba usó otras consultas y un filtro sin ranking. Los resultados describen muestras del banco, sin extrapolación a otros equipos. [Resultados 06.1](PHASE_06_01_RESULTS.md).

## Registros originales y huellas

Archivos locales bajo `out/phase061b`. Los ejecutables están en `app/Release` y `app/Debug`.

| Archivo | SHA-256 |
|---|---|
| gwinnome.exe Release | `d8bfb857c2331c43ad4189e38b3f21dd692687cc7ee934ee69d397c975803496` |
| gwinnome.exe Debug | `1b95eee7df2a4c0a10c68ae5a830627fe4defc51ce6b9e189621e23bd92917c9` |
| 06-01-b-Release.log | `30cf33900b49d1fde8ac05ca5ecb31ab37a8067c1359cdbcfb7b108d9550e5aa` |
| 06-01-b-Debug.log | `9ced2d918a1f0fab4ea76b1980196a521189f1e59ebfab9751ef7aa6a35b422b` |
| 06-01-b-Debug-interaction-rerun.log | `cd3ed7ebac436c750759e46bccc1b65cdcd40d3ffb3327f78e8f941ca3ef8605` |
| 06-01-b-Debug-interaction-baseline-061.log | `47c7dc449bd04b6010ac649f4843e96d11fe48fbaa380738cc257b28d7c16a41` |


### Reproducción del banco

Ejecutar en la sesión estándar de Windows desde la raíz del repositorio. Repetir con `Debug` para la segunda configuración.

```powershell
. .\scripts\Enter-GWinNOMEDev.ps1
ctest --test-dir out/phase061b -C Release -R '^(catalog\.|core\.|overview\.|interaction\.)' -E '^(core\.windows\.(churn|quiet)|overview\.windows\.(metrics|preview-lifecycle|preview-resources|displays))$' -V
```

## Pendientes

Se conservan los [límites del cierre 06.1](PHASE_06_01_CLOSURE.md). El cierre registra el recorrido físico satisfactorio comunicado por Renato y la revisión independiente favorable. La retirada de aplicaciones se verificó con publicaciones sintéticas y la actualización explícita con el proveedor Windows real. El resultado de Debug de interacción queda abierto con su control de base contemporáneo. [Propuesta 06.2](PHASE_06_02_PROPOSAL.md).
