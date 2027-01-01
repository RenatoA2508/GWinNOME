# Fase 08.1 · Resultados y evidencia

**REVIEW.** La implementación está lista para auditoría independiente. El recorrido físico y la aceptación expresa de Renato siguen pendientes. [Mandato](PHASE_08_01_OWNER_MANDATE.md) · [Matriz y oráculos](PHASE_08_01_VALIDATION.md) · [Guía G16](PHASE_08_01_MANUAL.md)

## Revisiones y entorno

Las ejecuciones se realizaron el 31 de diciembre de 2026 en la G16, Windows 11 Pro x64 `26300.10251`, sesión estándar, MSBuild 17.14.60, MSVC 19.44.35230, SDK 10.0.26100.0 y CMake/CTest 3.31.6-msvc6. Se usó la configuración ordinaria `GWIN_CONTROLLED_LAUNCH=OFF`. Se compilaron Release y Debug. La base comparable procede del archivo Git de `aee97e7925b43b5d75d48283c68f7de7492fe1cc`, con árbol idéntico a `d912b6ba8779bfbec5178de9327b799e1ff1daba`.

Los binarios de producción de REVIEW se configuraron desde `150346c6fb831c3d04e4c491514b3afe3ceec4a7`. La repetición dirigida recompiló el ejecutable de pruebas nativas desde `cf14d7c5daf3ff19dba6e1d4d510a06c4cccc360`. La diferencia de código entre ambas revisiones está en `tests/windows/inspector_tests.cpp`. Se conservaron los ensayos amplios con el harness previo y sus propios estados.

El entorno portable fue Ubuntu 24.04.4 LTS sobre WSL2, kernel `6.18.58.1-microsoft-standard-WSL2`, GCC/G++ 13.3.0 y CMake/CTest 3.28.6. CMake/CTest faltaban en PATH. La extracción de los paquetes de Ubuntu encontró bibliotecas ausentes, por lo que se usó el binario oficial autónomo de Kitware en el perfil del usuario. Fedora nativo queda **NOT MEASURED** para 08.1.

## Ejecuciones registradas

| Ejecución | Resultado observado |
|---|---|
| Base Windows Release, primer subconjunto | 15 PASS de 16. `overview.windows.displays` falló esperando el primer plano. |
| Cambios de Core y luego de modelo | 25/25 y 27/27 en cada ejecución dirigida de Windows Release y WSL2. Se incluyeron las regresiones de pertenencia y generaciones de Fase 03. |
| Primer incremento completo `2f1c0ae` | Build Release y Debug satisfactorio. Pasadas amplias con 53/62 y 51/62. Tres casos de Dash fallaron por IDs de control compartidos con el selector. Se asignó al selector un rango independiente y se conservaron los registros originales. |
| Producción `150346c`, pasadas amplias | Release 52/62 y Debug 55/62 con el harness previo a la corrección final de interfaz de prueba. Hubo fallos de primer plano, lectura de diagnósticos, plazos y una invocación de idioma incorrecta en el caso nuevo. El warning C5279 del harness intermedio se corrigió a sintaxis C++20. |
| Comparación Windows Release de nueve casos en la base | 6 PASS. La base reprodujo `overview.windows.displays` y `overview.windows.preview-lifecycle` por primer plano, y `overview.windows.recovery` en la espera de Pending. |
| `overview.windows.workspaces`, harness final | **PASS Release y Debug**. Se comprobaron el grupo actual de la publicación real, el estado marcado compartido entre hosts, la selección con teclado y comando de botón, los nombres UIA ES/EN, Inicio, F5, Escape y reapertura. El fixture era actual en la consulta independiente. Ambas pasadas registraron `fixture_current_in_product_publication=0` y comprobaron el filtro con la cobertura parcial de la aplicación. |
| Repeticiones de regresión con harness final | Primera repetición 5/7 en Release y 5/7 en Debug. Pasada posterior 3/3 en ambos. Search lento e indisponible pasaron en ambos, al igual que las repeticiones específicas de recuperación en Release y Top Bar en Debug. Dash, Dash con proveedor indisponible, vida de Dash, Grid, barreras de barra y AppBar off obtuvieron cobertura favorable en las ejecuciones dirigidas o amplias aplicables. |
| Métricas Release | PASS en la base y en la repetición de REVIEW. La tentativa amplia de REVIEW terminó con un error de lectura numérica en el perfil Win32. Debug completó el caso de métricas en la pasada amplia. |
| WSL2 GCC portable | **39/39** en el subconjunto Core, Overview, interacción, catálogo, lanzamiento portable, AppBar portable y los dos contratos de Fase 03. Se repitió tras la corrección de IDs, con las mismas fuentes y binarios portables. |

La primera prueba nativa del selector registró intentos fallidos o sin lectura pública suficiente. La producción llegó a publicar un grupo activo real en los ensayos posteriores. El harness final verifica la pertenencia según la publicación disponible y exige los rótulos correctos desde el control de idioma del Inspector. La consulta directa del fixture, la proyección del producto y el paso físico quedan registrados por separado.

## Repetición controlada de multimonitor y miniaturas

Renato informó que durante la campaña anterior utilizaba un videojuego en pantalla completa y autorizó una repetición sin su intervención, limitada a `overview.windows.displays` y `overview.windows.preview-lifecycle` en Release y Debug. La autorización incluyó la comparación con la base si se repetía un fallo. El uso del videojuego queda como posible interferencia de la campaña anterior.

La repetición del 31 de diciembre de 2026 usó la G16 con Windows 11 Pro x64 `26300.10251`, sesión interactiva 1 sin elevación, Explorer y DWM activos y dos pantallas lógicas de 1536 × 960 y 1920 × 1080. CTest 3.31.6-msvc6 ejecutó un caso por invocación con `-j 1`, primero `displays` y luego `preview-lifecycle`, en Release y después en Debug. Se registró la geometría de la ventana en primer plano antes y después de cada ejecución. El control comprueba si una ventana ajena al Shell cubre los límites de un monitor en esos instantes.

Los ejecutables de REVIEW coincidieron con las cuatro huellas históricas de aplicación y harness. Se usaron la aplicación de `150346c` y el harness de `cf14d7c`. Se conservó el código y la espera de 1.500 ms de `open_preview_test`, así como el timeout de 90 s de CTest. La rama local, `origin/main` y la punta oficial coincidían en `1547a16dbcfcdd5bed4adb8b0498ac63a99f21f5` al comenzar.

La comparación repitió los cuatro casos con el mismo procedimiento en la base `aee97e7`, equivalente a `d912b6b`. Se cotejaron los 544 archivos de la fuente extraída con el archivo Git original. Se reutilizó Release y se compiló Debug con MSVC 19.44.35230 y Windows SDK 10.0.26100.0. La pasada REVIEW transcurrió entre las 21:20:56 y las 21:21:05. La pasada de la base, entre las 21:22:08 y las 21:22:20. Las horas corresponden a UTC−05:00.

| Caso | Configuración | REVIEW | Base |
|---|---|---|---|
| `overview.windows.displays` | Release | FAIL · 2,31 s | FAIL · 2,36 s |
| `overview.windows.preview-lifecycle` | Release | FAIL · 1,97 s | FAIL · 1,95 s |
| `overview.windows.displays` | Debug | FAIL · 2,44 s | FAIL · 4,45 s |
| `overview.windows.preview-lifecycle` | Debug | FAIL · 1,95 s | FAIL · 1,93 s |

Los tiempos son las duraciones de caso reportadas por CTest. Las ocho invocaciones devolvieron código 8. Todas se detuvieron esperando que el host propio adquiriera el primer plano, antes de verificar asignación multimonitor o ciclo de vida de miniaturas. Ninguna de las observaciones anterior y posterior detectó una ventana ajena al Shell que cubriera su monitor. La reproducción en ambas revisiones muestra que el fallo también ocurre en la base en esta sesión. La causa exacta de la denegación de primer plano queda sin acreditar.

WM04, WM06 y WM09 conservan sus dictámenes y pendientes físicos. D22 y D44 siguen vigentes. ADR 0030 sigue Proposed y 08.1 sigue en REVIEW. Se conservan los registros históricos y se añadieron las huellas de la repetición. Los originales nuevos están en `out/phase08-codex/controlled-retest`. [Huellas de la repetición](evidence/08.1/controlled-retest.sha256)

## Dictamen por caso

| Caso | Resultado acreditado | Pendiente |
|---|---|---|
| WM01 | **PASS WITH LIMITATIONS.** Identidad, grupo actual y filtro verificados; Windows acreditó un grupo real con lectura parcial. | Corroboración por ventana en la sesión física. |
| WM02 | **PASS** para ausencia de GUID, duplicados, generaciones descartadas y publicación obsoleta en los bancos portables. | Alcance de lecturas intermitentes en Task View. |
| WM03 | **PASS WITH LIMITATIONS.** Selector nativo, teclado y comando de botón, más modelo probado a capacidad máxima. | Legibilidad y navegación física en una franja llena. |
| WM04 | **PASS WITH LIMITATIONS** del oráculo portable de tarjeta estática, acceso, dueño, visibilidad, identidad y protección. | Tarjeta real de otro escritorio y regresión física de previews. La repetición del ciclo nativo se detuvo en el primer plano en ambas revisiones y configuraciones. |
| WM05 | **REVIEW.** Cambio observado simulado en Core y F5 nativo acreditados. | Cambios manuales en Task View. |
| WM06 | **REVIEW.** Filtro compartido y asignación automatizada acreditados. La repetición controlada de `overview.windows.displays` reprodujo el fallo de primer plano en REVIEW y en la base, tanto en Release como en Debug. | DPI y navegación física entre monitores. |
| WM07 | **PASS WITH LIMITATIONS.** Se comprobaron los estados del proveedor, la cuarentena lógica y la salida. En la repetición de Release se midieron 25 ms para retirar Overview mientras el STA seguía pendiente. | Efecto de un bloqueo COM físico indefinido. |
| WM08 | **PASS** en la inspección y los bancos de autoridad. El proveedor público, `workspace_reading.hpp`, el código de Fase 03 y los ejecutores de aplicación quedan fuera del diff frente a la base. El selector opera sobre el filtro local. | Confirmación física de Task View y recuperación en el recorrido. |
| WM09 | **PASS WITH LIMITATIONS.** Regresiones dirigidas 03–07 y repeticiones de búsqueda, Top Bar, Dash y recuperación pasaron con las incidencias conservadas. | `overview.windows.displays` y `overview.windows.preview-lifecycle` quedan en REVIEW. En la repetición controlada, ambos fallaron en REVIEW y en la base en Release y Debug. |
| WM10 | **REVIEW.** Nombres UIA ES/EN, selección marcada y muestra comparable de rendimiento acreditados. | Narrador, escalado físico, GPU y comportamiento prolongado. |

## Muestra de rendimiento

Se usó el caso histórico `overview.windows.metrics` con proveedor indisponible inducido, una y cinco ventanas de prueba añadidas, y 8 y 12 tarjetas visibles respectivamente en las pasadas comparadas. La unidad es microsegundos. `layout_us` de REVIEW incluye la franja nueva.

| Perfil y ventanas añadidas | Proyección base → REVIEW | Layout base → REVIEW | Preparación de Overview base → REVIEW |
|---|---:|---:|---:|
| Normal, 1 | 45 → 49 | 10 → 2083 | 60501 → 71902 |
| Normal, 5 | 45 → 60 | 9 → 2373 | 67122 → 72359 |
| Win32, 1 | 52 → 62 | 12 → 2011 | 29923 → 43922 |
| Win32, 5 | 37 → 56 | 7 → 2309 | 34498 → 50632 |

Los intervalos cortos de reposo tras el cierre registraron cero incremento de CPU en ambas configuraciones del comparativo Release. En el perfil normal con una ventana de prueba, los objetos USER pasaron de 81 a 98 y el compromiso privado de 101.7 a 99.6 MB. Tras tres segundos cerrado, se registraron 95.9 y 105.0 MB de compromiso privado respectivamente. Son muestras de sesión completa. La latencia física, la separación del coste de DWM/GPU y la retención prolongada siguen **NOT MEASURED**.

## Reproducción e integridad

```powershell
cmake -S . -B out/phase08-codex -G 'Visual Studio 17 2022' -A x64
foreach ($config in 'Release','Debug') {
    cmake --build out/phase08-codex --config $config
    ctest --test-dir out/phase08-codex -C $config -R '^(core\.workspace-groups|overview\.workspaces|overview\.windows\.(workspaces|integration|recovery)|workspace\.(membership|generations))$' --output-on-failure
}
```

Para reproducir el binario con el identificador acreditado, usa la revisión de producción señalada arriba. El manifiesto de fuente coteja los bytes de los blobs Git de la entrega, sin depender del final de línea del checkout. Los originales y binarios se conservan localmente en `out/phase08-codex`. El manifiesto GCC es relativo a `~/gwinnome-08-gcc` en WSL2. Se cotejaron las entradas SHA-256 de los tres conjuntos. [Fuentes](evidence/08.1/source.sha256) · [Ejecutables y registros Windows/WSL2](evidence/08.1/build.sha256) · [Ejecutables GCC](evidence/08.1/gcc.sha256)
