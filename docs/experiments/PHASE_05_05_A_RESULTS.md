# 05.5-A · resultados y correlación de D44

[Protocolo dirigido](PHASE_05_05_D44_PROTOCOL.md) · [Custodia local](PHASE_05_05_EVIDENCE.md) · [Dictamen y propuesta](PHASE_05_05_AUTHORITY_REVIEW.md).

## Entorno y revisión

29 de diciembre de 2026. ASUS ROG Strix G16 G614PM, Windows 11 x64 build 26300.10251, sesión local, Explorer y DWM activos. `powercfg /a` anunció S0 Low Power Idle con red desconectada y sin S3. `powercfg /qh SCHEME_CURRENT SUB_BUTTONS PBUTTONACTION` confirmó **Suspender** para el botón físico tanto en corriente alterna como en batería. Ambas consultas fueron de solo lectura. El código de producción coincide con la revisión oficial auditada `05b42df31b254059a79287277f325f560248b929`. Los PE x64 ensayados son los binarios históricos de 05.4, con revisión de compilación `8d6814e3d8d0fee090f4243166c79cf5ee371bd3`. Sus SHA-256 coincidieron con los publicados en [05.4 Results](PHASE_05_04_RESULTS.md#binarios-y-custodia). El banco nativo de 05.4 incluye el suplemento `ccad5e4db6e3`. Solo se recompilaron los portables en 05.5-A, con la ampliación del simulador de pruebas registrada en `7e1bf83`.

## 05.4 · recuperación de fuentes y correlación retrospectiva

Se buscaron diagnósticos, exportaciones y registros accesibles en `out/`, el expediente de evidencias y las carpetas de usuario pertinentes. En la búsqueda acotada se halló una exportación de Fase 04 sin bloque de interacción 05.4, además del SleepStudy histórico en PDF, HTML y datos de sesión en JSON. La exportación interna de 05.4 sigue ausente. Se consultó `System` de nuevo y se conservaron únicamente cuatro filas de Kernel-Power y dos filas de SleepStudy en `out/overview055/evidence/historical-054-sleep/`. Se verificaron los tres hashes del manifiesto y la exclusión por Git. El informe completo permanece local.

| Fuente | Primera transición, 2026-12-29 | Segunda transición, 2026-12-29 |
|---|---|---|
| Kernel-Power 506 → 507, UTC | 19:09:07.4747879 → 19:09:32.7498876, 25,2751 s | 19:12:11.6289771 → 19:12:26.0198971, 14,39092 s |
| SleepStudy, UTC−5 | Sesión 21, Sleep 14:09:07 → 14:09:32, 25 s mostrados | Sesión 24, Sleep 14:12:11 → 14:12:26, 14 s mostrados |
| Observación de GWinNOME | Renato comunicó 1→0 durante bloqueo y suspensión en el recorrido global. Sin traza interna por transición. | Mismo alcance global comunicado, sin atribución por transición. |

Los instantes al segundo de SleepStudy coinciden con ambos pares 506/507 al aplicar UTC−5. Los dos pares y la fase Sleep acreditan las transiciones históricas de Windows. Faltan la señal recibida por GWinNOME, el pendiente y la generación de revocación antes y después, las superficies y estados DWM de esa señal, y el estado post-reanudación de esa instancia. Estas filas no constituyen una nueva campaña física.

## 05.5-A · campaña física

**Pendiente de ejecución local.** No hay una muestra nueva con intención pendiente al llegar la señal energética. Se requiere pulsar el botón físico ya configurado, reanudar localmente y conservar el archivo de Diagnósticos antes del cierre. La prueba dirigida queda preparada con el Release conocido, perfil inicial de placeholders y el procedimiento de custodia. Sin elevación de la aplicación ni de herramientas de energía en esta comprobación. D44 permanece abierta y no procede declarar una revisión físicamente acreditada.

## Regresión y ausencia de ejecución externa

| Perfil | Resultado efectivo |
|---|---|
| Windows Release, MSVC 19.44.35230.0, SDK 10.0.26100.0 | **22/22** portables, 2,51 s CTest. **4/4** nativos dirigidos, 21,50 s CTest. |
| Windows Debug, mismo entorno | **22/22** portables, 2,66 s CTest. **4/4** nativos dirigidos, 21,67 s CTest. |
| Ubuntu 24.04 WSL2, kernel 6.18.58.1-microsoft-standard-WSL2, GCC 13.3.0 | **22/22** por compilación e invocación directa. Los avisos de inicialización parcial de `tests/unit/state_tests.cpp` son preexistentes. |

Por perfil se ejecutaron `core.windows.recovery`, `overview.windows.recovery`, `overview.windows.preview-resources` y `overview.windows.interaction`. El caso de DWM pasó en ambos perfiles en esta corrida dirigida. Los 34/35 y repeticiones de 05.4 conservan sus dictámenes. El banco portable amplió selección, pérdida de foreground y resultados sintéticos; el consumo impide volver a solicitar tras simular denegación o resultado indeterminado. Los casos nativos verifican la evaluación, la invariancia del fixture, las barreras de mensajes controlados, la recuperación sin esperar COM y la terminación del proceso de prueba. El caso de recursos cubre el transporte DWM y su coexistencia con evaluación. Los originales de estas corridas están en `out/overview055/`.

Los manifiestos confirman `asInvoker`, `uiAccess=false` y PerMonitorV2. `dumpbin` conserva los cuatro imports DWM y no muestra `SetForegroundWindow`, `AttachThreadInput`, `SendInput`, `SetWindowPlacement`, `SwitchToThisWindow` ni `keybd_event` en los dos PE. Debug importa `GetProcAddress` y `__vcrt_LoadLibraryExW`. La revisión de fuentes de `app`, `core`, `platform/windows` y `ui` no encontró resolución dinámica específica ni llamadas para activar ventanas externas. `app/CMakeLists.txt` enlaza el evaluador observacional. El adaptador simulado está en `tests/unit/interaction_tests.cpp` y se compila únicamente en `gwin-interaction-tests`. F8 evalúa y Enter conserva selección local.

## Costes observados

Un bucle de 10 000 operaciones registró medias de construcción, evaluación y revocación de **194 / 436 / 24 ns** en Windows Debug y **34 / 26 / 16 ns** en WSL2. Una muestra Debug integrada registró 8,7 µs de construcción, 5,3 µs de evaluación y 605,7 µs de lectura nativa. La barrera simulada registró 2,0 µs desde recepción hasta revocación y 14,59 ms de transición interna medida. Son costes del oráculo y no miden latencia física ni una operación externa. O12 y K14 permanecen REVIEW. D25 y D26 siguen abiertos.
