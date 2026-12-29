# 05.1 · resultados de implementación y prueba

[Mandato y línea base](PHASE_05_OWNER_APPROVAL.md) · [Protocolo](PHASE_05_01_TEST_PROTOCOL.md) · [Matriz dirigida](PHASE_05_01_VALIDATION.md)

## Compilación y suites

Partida `4d00262e50a5ef8b85cac3f4029d68c9b4b0f897`. Integración `7a737069853c312c29e1a97b7c95a51ba592c7fc`. El control posterior de atribución usa `6b9045252797c028986e8e1dedb68ec9a47b3ed3`, con producción idéntica y prueba ampliada.

Windows 11 Pro 26H2 x64, build **26300.10251**, sesión interactiva de usuario estándar en ASUS ROG Strix G16 G614PM con Ryzen 9 8940HX y 32 procesadores lógicos. VS 2022 Build Tools 17.14, MSVC 19.44.35230.0, SDK 10.0.26100.0, CMake y CTest 3.31.6-msvc6. Compilados `gwinnome`, `gwin-overview-tests`, `gwin-core-tests` y `gwin-core-native-tests` para x64 en ambas configuraciones. Se verificaron el encabezado PE x64 y el manifiesto embebido de Release con `asInvoker`, `uiAccess=false` y `PerMonitorV2`.

| Entorno | Resultado dirigido |
|---|---|
| Windows Release | 23/23, 52,38 s de CTest en el control ampliado. |
| Windows Debug | 23/23, 52,63 s de CTest en el control ampliado. |
| Ubuntu 24.04.4 bajo WSL2, kernel 6.18.58.1, GCC 13.3.0 | 15/15 portables por invocación directa de los casos, C++20 y -O2. Se compiló el código portable de la revisión de implementación. GCC comunicó advertencias de inicialización agregada en la prueba histórica de churn. |
| Fedora 45 nativo | NOT MEASURED para 05.1. La evidencia nativa de 04 conserva su alcance. |
| Recorrido humano de Renato en la G16 | Pendiente de la guía. La ejecución automatizada anterior se realizó en el mismo modelo de equipo. |

Los 23 casos incluyen 11 portables Core (replay, identity, admission, overflow, correlation, snapshot, providers, authority, session, topology y churn), cinco Windows Core (integration, startup, quiet, recovery y churn), cuatro portables Overview (projection, layout, navigation y lifecycle) y tres Windows Overview (integration, recovery y metrics). En ambas configuraciones del primer lote Core observó proveedor público Partial y el fixture de churn mantuvo su etiqueta al minimizar y restaurar, luego desapareció al cerrar. El recovery de Core finalizó solo la instancia hija y comprobó la supervivencia de Explorer y del fixture.

El código de producción conserva `core/`, `platform/` y el manifiesto PMv2 de entrada. La revisión de las rutas de 05.1 comprobó que los HWND propios se usan para controles, renderizado y ciclo de vida propio. Las operaciones externas siguen bloqueadas en Core. Las pruebas nativas dirigen mensajes a las ventanas del binario de prueba y alteran solo sus fixtures.

## Tiempos internos y recursos de proceso

Primer lote normal en `7a73706` pasó 23/23 en Release y Debug. Retuvo aproximadamente 26 MB de memoria privada después de 12 ciclos en ambas configuraciones. El control de `6b90452` repitió cada serie con un proceso nuevo de perfil normal y otro con Win32 forzado también en el Inspector. El proveedor recibió fallo simulado. Había tres tarjetas ajenas adicionales y se midieron cuatro y ocho visibles. Los tiempos son observaciones individuales, sin percentiles.

| Configuración y renderer | Tarjetas | Crear host (µs) | Proyección (µs) | Layout (µs) | Navegable (µs) | Primer paint del host (µs) | Primer dibujo de tarjeta (µs) |
|---|---:|---:|---:|---:|---:|---:|---:|
| Release D2D/DirectWrite | 4 | 4797 | 9 | 5 | 30402 | 30434 | 30384 |
| Release D2D/DirectWrite | 8 | 8955 | 4 | 3 | 34621 | 34655 | 34601 |
| Release Win32 forzado | 4 | 4421 | 9 | 5 | 10097 | 10193 | 10016 |
| Release Win32 forzado | 8 | 8716 | 3 | 3 | 15830 | 15909 | 15741 |
| Debug D2D/DirectWrite | 4 | 4942 | 23 | 20 | 31416 | 31452 | 31391 |
| Debug D2D/DirectWrite | 8 | 9096 | 24 | 19 | 36486 | 36594 | 36429 |
| Debug Win32 forzado | 4 | 5463 | 22 | 21 | 11514 | 11596 | 11453 |
| Debug Win32 forzado | 8 | 8311 | 12 | 18 | 15373 | 15468 | 15264 |

Proyección mide la apertura inicial del modelo. Creación del host incluye WM_CREATE, controles y layout. Layout mide el algoritmo portable. La referencia de navegabilidad es el retorno de la preparación y el foco inicial. Paint y dibujo son marcadores propios desde el inicio interno de apertura y pueden ocurrir durante ShowWindow. Estas medidas se solapan. La presentación efectiva de DWM y la respuesta física no se midieron.

| Configuración y renderer | Cerrado, bytes privados | Abierto 4 | Abierto 8 | Cerrado después de 12 ciclos | Cerrado tras espera adicional |
|---|---:|---:|---:|---:|---:|
| Release D2D/DirectWrite | 56 872 960 | 79 867 904 | 80 875 520 | 81 137 664 | 81 006 592 |
| Release Win32 forzado | 3 096 576 | 3 096 576 | 3 133 440 | 3 145 728 | 3 145 728 |
| Debug D2D/DirectWrite | 56 852 480 | 79 769 600 | 80 785 408 | 79 867 904 | 79 052 800 |
| Debug Win32 forzado | 3 907 584 | 3 919 872 | 4 050 944 | 4 050 944 | 3 391 488 |

| Configuración y renderer | Handles cerrado/4/8/final | USER cerrado/4/8/final | GDI cerrado/4/8/final | Hilos cerrado/4/8/final | 12 ciclos (ms) |
|---|---|---|---|---|---:|
| Release D2D/DirectWrite | 348/413/413/348 | 36/47/51/37 | 13/18/18/17 | 15/22/22/15 | 714 |
| Release Win32 forzado | 197/197/197/197 | 37/47/51/38 | 14/20/20/19 | 7/7/7/7 | 426 |
| Debug D2D/DirectWrite | 348/413/413/348 | 36/47/51/37 | 13/18/18/17 | 15/22/22/15 | 713 |
| Debug Win32 forzado | 197/197/197/197 | 37/47/51/38 | 14/20/20/19 | 7/7/7/7 | 474 |

Las ventanas de CPU duraron aproximadamente 1 s, tras 300 ms de asentamiento. El contador de CPU del proceso no avanzó en las cinco ventanas Release y Debug del perfil normal. En Win32 avanzó 15,625 ms con el host cerrado en Release, y 78,125 ms cerrado, 15,625 ms con cuatro tarjetas y 46,875 ms en la muestra final en Debug. Las demás ventanas de esta serie registraron delta cero. Los ciclos incluyen sondeos y pausas de la prueba. La muestra final empezó unos tres segundos tras cerrar el último host. Se observó retirada del host durante el fallo lento simulado en 15 ms en Release y 19 ms en Debug, con oráculo de 1000 ms y proceso aún vivo.

La memoria privada retenida en el perfil normal y el delta pequeño en Win32 reproducen una diferencia de coste entre perfiles. El control cambia los dos renderizadores del proceso y no atribuye la retención a una asignación concreta. Los handles y los hilos vuelven al nivel inicial en las muestras. USER y GDI conservan un delta pequeño. Por inspección el host libera sus controles, fuente, brocha, target y referencias Direct2D/DirectWrite. Las asignaciones de driver, memoria GPU, wakeups físicos, residencia prolongada y tiempos input-to-photon quedan NOT MEASURED. D25, D26, K14 y ADR 0015 conservan sus estados.

## Custodia local

Los extractos anteriores contienen agregados y ningún título ni contenido externo. Los logs quedan en `out/overview05/phase05-final-Release.log` y `phase05-final-Debug.log` localmente. Binarios x64 ensayados, SHA-256.

- Release `e2c568e6e0ad445cbb6bafca2032f53fd20d9e5cf54abd3b0a67716ad8fd13d7`
- Debug `005bf2e0588e7b8c27155d09b692fa52f216714ee5866b6c2b123aae1814dccc`

[Reproducción y evidencias humanas solicitadas](PHASE_05_01_MANUAL.md) · [Handoff](GWinNOME-FASE-05-01-HANDOFF.md)

## Consolidación de 05.1 para la puerta 05.2

Las ejecuciones efectuadas por Codex se conservan arriba con sus revisiones y entornos. La auditoría independiente de ChatGPT inspeccionó la implementación, el diff, los ADR y el expediente publicado. Según el informe de auditoría, ejecutó Linux con GCC 14.2 y obtuvo **15/15 PASS** portables. No se dispone aquí del log original de esa ejecución.

Renato comunicó **15/15 PASS** en Fedora 45 nativo, GCC 16.2.1, para `b92536eb30c020c40106a652bebaae58a093d7a0`. CTest reportó Core 11/11 y Overview 4/4, 0 fallos y 0,05 s totales. El propietario también comunicó que completó el recorrido físico en Windows sobre la G16 y que fue satisfactorio. Su informe global carece de desglose por control, paso o transición. No se incorpora un artefacto original ni una huella para estos resultados comunicados.

O12 sigue REVIEW. Después de la espera adicional de la serie de 12 ciclos quedaron aproximadamente 24,13 MB privados adicionales en Release y 22,2 MB en Debug con Direct2D/DirectWrite, frente a diferencias pequeñas en el perfil Win32. El control varió los renderizadores del Inspector y Overview conjuntamente. La atribución sigue incompleta y la evidencia no establece una fuga. GPU, wakeups, latencia física y estabilidad prolongada siguen pendientes.
