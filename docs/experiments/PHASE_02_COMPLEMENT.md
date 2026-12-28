# 02 · Preparación de validación complementaria

**Registro histórico del complemento.** El [cierre formal](PHASE_02_CLOSURE.md) registra la aceptación de Renato y los resultados consolidados posteriores. D59–D74 conservan su alcance. Este trabajo se inició en `6d72a066d35abcce9fb0a8d31847ca1b288c0771` con main, origin/main, punta oficial, índice y árbol concordantes. Sin cambios en 01C ni en el alcance de los ADR.

## Auditoría preliminar recibida

ChatGPT comunicó 3/3 ZIP y 453/453 hashes internos coincidentes en 456 entradas, incluidas las tres listas SHA256SUMS, así como 133/133 marcas .pass coherentes con hashes y oráculos. Confirmó la conservación del bloqueo WGC inicial y las dos ejecuciones fallidas de C04. Estos son resultados comunicados de la auditoría independiente. Para este complemento se reutilizaron trazas de memoria y se verifican los archivos nuevos. [Índice y originales](evidence/02/README.md).

## C04 de 01C · Diagnóstico acotado

El fallo original y la repetición aislada se conservan. En una tercera ejecución aislada de Release, CTest volvió a señalar `experiments/01c/tests.cpp:122`, `CHECK(!h.change(0, {modifiers, firstKey}))` en el hijo `conflict`. La aserción de la línea 140 informa el retorno fallido del hijo. `firstKey=0x74` es F5 y los modificadores 0x0006 son Ctrl+Mayús. `Hotkeys::change` añade MOD_NOREPEAT, llama a RegisterHotKey y devuelve GetLastError si el registro falla.

Una sonda separada llamó a RegisterHotKey para el hilo actual, con los mismos modificadores 0x4006, e inmediatamente liberó cada registro que logró adquirir. En tres rondas **Ctrl+Mayús+F5 devolvió 1409 (0x581, ERROR_HOTKEY_ALREADY_REGISTERED)**. Los otros seis acordes de Ctrl+Mayús+F6 a F11 devolvieron 0 en las tres rondas. Se confirma una combinación ocupada en esa sesión antes de ejecutar C04. La API documentada comunica el conflicto y carece de identidad del titular. Una aplicación o configuración de la sesión puede haberla reservado. La atribución concreta queda pendiente. La prueba presupone que F5 está disponible. La evidencia acredita el fallo ambiental de esa precondición. [RegisterHotKey](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-registerhotkey) · [Error 1409](https://learn.microsoft.com/en-us/windows/win32/debug/system-error-codes--1300-1699-).

Ambos entornos son Windows 11 26H2 compilación 26300.10251, en consola sin elevación. El historial documenta la ASUS TUF Dash F15, Windows Home y 8 lógicos. La sonda complementaria se hizo en la ROG Strix G16, Windows Pro y 32 lógicos. Los procesos y las reservas de atajos del escritorio son variables ambientales. El diff de `hotkeys.cpp`, `input.hpp` y `tests.cpp` frente a `ce5b690` está vacío. El registro histórico de C04 permanece válido en su entorno. [Historial](PHASE_01C_RESULTS.md) · [Evidencia complementaria](evidence/02/README.md).

## Memoria B/C

La caracterización usa la serie histórica completa y dos lotes nuevos de 100 ciclos a cinco tarjetas con los mismos pasos visibles, seguidos de 15, 60 y 120 s con escena oculta. Exporta las muestras visibles, activas, ocultas y de reposo, con contabilidad lógica, WS y WS privado, private bytes, handles, USER/GDI e hilos. En las trazas nuevas, se conserva una referencia al adaptador DXGI para consultar uso y presupuesto local/no local después de liberar el dispositivo de escena. El adaptador es una referencia de observación acotada, aparte de los recursos de escena. Las celdas sin contador permanecen vacías.

La prueba de creación con `D3D11_CREATE_DEVICE_DEBUG` devolvió `0x887A002D (DXGI_ERROR_SDK_COMPONENT_MISSING)`. Por tanto, no se dispuso de `ReportLiveDeviceObjects`. Los lotes de rendimiento usan el dispositivo ordinario. [Capas D3D11](https://learn.microsoft.com/windows/win32/direct3d11/overviews-direct3d-11-devices-layers).

Los 200 ciclos nuevos y ambas esperas pasaron los oráculos de cierre y quiescencia en la G16 a la configuración previa de alta frecuencia. Todos los valores de memoria siguientes están en MB decimales. Los TSV de evidencia incluyen cada muestra histórica y nueva, con valores originales en bytes. [Datos y hashes](evidence/02/README.md).

| Muestra | B WS privado | B private bytes | C WS privado | C private bytes |
|---|---:|---:|---:|---:|
| Histórica, primera baja | 6,36 | 20,79 | 6,18 | 22,07 |
| Histórica, baja 100 | 23,85 | 35,03 | 25,79 | 40,97 |
| Nueva, antes del primer ciclo | 1,81 | 2,75 | 1,77 | 2,72 |
| Nueva, baja 1 | 6,41 | 21,36 | 6,40 | 22,23 |
| Nueva, baja 25 | 17,47 | 29,16 | 17,92 | 28,82 |
| Nueva, baja 50 | 22,75 | 36,86 | 18,59 | 30,38 |
| Nueva, baja 75 | 25,89 | 37,77 | 22,90 | 34,83 |
| Nueva, baja 100 | 26,94 | 38,73 | 22,19 | 37,95 |
| 15 s después de ocultar | 19,12 | 24,91 | 12,51 | 17,96 |
| 60 s después de ocultar | 19,00 | 24,70 | 11,89 | 17,31 |
| 120 s después de ocultar | 18,98 | 24,67 | 11,88 | 17,29 |

**Diagnóstico.** El compromiso privado subió durante ambos lotes, incluso en el tramo 75→100. El WS privado bajó en ese mismo tramo de C. Tras ocultar, los primeros 15 s recuperaron la mayor parte de la reducción observada en ambos contadores. Entre 60 y 120 s el WS privado bajó solo 16 KiB en cada caso y el compromiso bajó 32 KiB en B y 24 KiB en C. Es evidencia de retención parcial transitoria y de estabilización aparente durante el minuto final. A los 120 s quedan 24,67 MB comprometidos en B y 17,29 MB en C, por encima de las primeras bajas. Un solo lote adicional por variante no establece una meseta entre series ni confirma crecimiento persistente después del reposo o una fuga.

En las últimas muestras activas, DXGI atribuyó 12.034.048 bytes locales en los dos casos y 1.859.584 / 1.744.896 no locales en B/C. Después de cada baja y durante el reposo, ambos segmentos reportaron cero bytes de uso atribuido al proceso en el nodo observado. Los presupuestos se conservan aparte. No quedan relaciones DWM de la escena, sesiones WGC ni animaciones en el recuento lógico, y los contadores de dibujo, Present y Commit no avanzan en el reposo. En primera y última baja de B hubo 253→254 handles y en C 254→255. Cayeron a 248 y 249, respectivamente, a 60 s. GDI permaneció en 2 en todas las bajas y el reposo. El cambio histórico de 395→422 handles y 2→9 GDI en la sesión larga de C sigue abierto, porque la carga de ciclos y la sesión visible continua son escenarios distintos.

## Preparación verificada

Release y Debug compilaron con MSVC/CMake. CTest de 02 dio 3/3 en ambas configuraciones y Release verificó 20/20 casos de humo. Se comprobaron el plan de 18 casos, la pausa asistida sin observaciones humanas, la lectura de DWM sin instancias del lab durante una comprobación breve, el resumen estadístico con datos sintéticos y la negativa automática de los dos niveles de control a iniciar una medición a 60 Hz sobre la pantalla configurada a 180 Hz. La comprobación breve y los datos sintéticos quedan fuera de la calificación de rendimiento. Documentación de Microsoft e Intel consultada el 28-12-2026. [Preparación, oráculos y fuentes](PHASE_02_VALIDATION_60HZ.md).

## Matriz de auditoría

Se conservan las clasificaciones del informe original. El complemento acota el motivo o prepara la evidencia pendiente.

| Caso | Estado actual | Alcance complementario |
|---|---|---|
| G01 | REVIEW | C04 atribuida a F5 ocupado en la sesión. Fedora 45 nativo pendiente. |
| G02 | PASS | Humo y recuperación de la entrega se conservan. |
| G03 | REVIEW | Píxeles WIC acreditados. Composición final visible agrupada. |
| G04 | PASS WITH LIMITATIONS | UIA y Escape sintético acreditados. Narrador y recorrido físico ES/EN en un bloque. |
| G05 | PASS WITH LIMITATIONS | DWM local acreditado. Orden visual y primeras imágenes fría/caliente pendientes. |
| G06 | PASS WITH LIMITATIONS | WGC propio, resize, cierre y protección acreditados en Windows. Indicadores y barrera de sesión con observación física pendiente. |
| G07 | REVIEW | Reversión y modo reducido tienen oráculos internos. Primer intervalo visible, continuidad y cancelación física pendientes. |
| G08 | PASS WITH LIMITATIONS | 96→120 DPI acreditado. Traslado, 150/200 % físicos y cambios de topología según disponibilidad. |
| G09 | NOT MEASURED | El reloj DWM caracteriza el escritorio. El preflight del PresentMon CLI 2.6.1 x64 quedó bloqueado al abrir ETW en la sesión estándar. Verificar cadencia y latencias visibles con una toma óptica adecuada durante el recorrido físico. [Preflight](evidence/02/README.md#presentmon-cli--28-de-diciembre-de-2026). |
| G10 | REVIEW | Caracterización en alta frecuencia y primera pareja B. Preparadas tres repeticiones comparables a 60 Hz. |
| G11 | PASS WITH LIMITATIONS | Fallos inyectados y recuperación acotada acreditados. Cambios reales del dispositivo fuera de la cobertura. |
| G12 | PASS WITH LIMITATIONS | Liberación automatizada y estabilidad histórica acreditadas. Reposo complementario tras cerrar escena y verificación física de sesión/escritorio. D44 vigente. |

[Campaña de 60 Hz y secuencia física](PHASE_02_VALIDATION_60HZ.md).
