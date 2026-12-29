# 05.5-A · resultados y correlación de D44

[Protocolo dirigido](PHASE_05_05_D44_PROTOCOL.md) · [Custodia local](PHASE_05_05_EVIDENCE.md) · [Dictamen y propuesta](PHASE_05_05_AUTHORITY_REVIEW.md).

[Cierre ACCEPTED WITH LIMITATIONS y D168](PHASE_05_05_A_CLOSURE.md).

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

### Intento físico del 29 de diciembre de 2026

**No concluyente para D44.** En la G16, Windows corroboró una fase Sleep en corriente alterna y GWinNOME recibió `Off` y retiró dos superficies propias. Al recibir `Off` la intención ya estaba en cero. La comprobación causal sigue abierta.

Se correlacionaron los cuatro originales de `out/overview055/evidence/20261229T1944324928075Z/`. `capture.json` acota la captura a 19:44:32.5466318–19:47:46.9084846 UTC con HEAD `7d13eb580a096bb6643a7101f5c78ae7e1d453e6`. `gwinnome-diagnostics.txt` identifica Release `8d6814e3d8d0`; el SHA-256 declarado del ejecutable coincide con el binario Release conservado. El par de `kernel-power.csv` coincide con una nueva consulta del registro System. `sleepstudy.html` contiene la fase Screen Off (sesión 28) seguida de Sleep (sesión 29). El informe atribuye la salida a teclado y la entrada a una solicitud de apagado de pantalla, sin identificar el control inicial que usó el operador. La exportación tiene hora de escritura 19:46:37.506 UTC, posterior a la reanudación.

| Oráculo | Resultado del intento |
|---|---|
| D44.1 · contexto | **No cumple.** Una evaluación acumulada y dos hosts, apertura 2. En el `before` de `Off`, `pending=0`. El último candidato registró modalidad incompatible y pertenencia incierta. |
| D44.2 · entrega | **Cumple la entrega.** `536/32787 display=0` a las 19:45:41.881 UTC, aproximadamente 57,6 ms después del 506. `536/32787 display=1` a las 19:45:58.103, aproximadamente 22,4 ms después del 507. La exportación conserva esos cambios de pantalla, sin WTS ni notificaciones `PBT_APMSUSPEND` o `PBT_APMRESUME*` en el intento. |
| D44.3 · revocación | **No cumple.** `gate=3→4`, `pending=0→0` y `revoked=0` en `Off`. El total `revoked=1` acredita una revocación anterior de una intención, sin timestamp ni causa específica conservados. Los 1.200 ns desde recepción miden el avance de contexto con la intención ya vacía. |
| D44.4 · superficies y DWM | **Cumple en placeholders.** `hosts=2→0`, con `dwm_active=0` y `dwm_uncertain=0` antes y después. Este perfil deja sin acreditar una retirada con vínculos DWM activos y el retorno físico de COM. |
| D44.5 · autoridad y recuperación | **Cumple en la traza.** `authority=blocked`, `simulated=0`. En `On` y en el resumen exportado se mantienen una sola evaluación y cero pendientes. En `On` permanecen cero hosts. El binario identificado conserva la frontera de producción bloqueada verificada en la regresión. |
| D44.6 · Windows | **Cumple.** Kernel-Power 506 a las 19:45:41.8234153 y 507 a las 19:45:58.0805892 UTC, intervalo de 16,2571739 s. SleepStudy sesión 29 confirma Sleep de 14:45:41 a 14:45:58 UTC−5, con marcas a precisión de segundos. Su duración interna de 16,144592 s corresponde a Sleep, separado de la fase Screen Off. |

Para un nuevo intento dirigido, usar un fixture sintético normal y sin propietaria o dependientes modales, confirmar el contexto pendiente y preservar el mismo host y selección desde F8 hasta la suspensión. El dato decisivo sigue siendo `before pending=1` en la señal física. D44 sigue abierta, G12 general sigue REVIEW y la puerta de 05.5-B sigue bloqueada.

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

## Incremento diagnóstico posterior al intento físico

[Inventario de rutas y formato causal](PHASE_05_05_D44_CAUSAL_TRACE.md) · [Guía del nuevo intento](PHASE_05_05_D44_FINAL_RUN.md).

El Release preparado se compiló de `023af04cb39f264f4718391060854092171c9c25`. Los cambios posteriores del banco no modifican el código de `gwinnome.exe`. Win11 x64 build 26300.10251, G16, MSVC 19.44.35230.0 y SDK 10.0.26100.0. El plazo de 60 s y las condiciones de revocación conservan su comportamiento. Los manifiestos Release y Debug confirman `asInvoker`, `uiAccess=false` y PMv2. Los imports de ambos ejecutables no contienen las llamadas de activación, inyección o colocación externa inspeccionadas. El fixture manual del banco nativo abrió y cerró normalmente.

| Serie | Release | Debug |
|---|---|---|
| Windows portables | **22/22** | **22/22** |
| Nativas dirigidas antes del binario con revisión embebida | **3/4**, fallo de primer plano DWM | **3/4**, mismo fallo |
| Nativas dirigidas con revisión embebida | **3/4**, fallo de primer plano DWM | **2/4**, DWM y una espera de ruta causal en `overview.windows.interaction` |
| Repetición de los casos fallidos de esa corrida | DWM **0/1** | DWM e interacción **0/2** |
| Control DWM con el binario y banco históricos 05.4 | **0/1**, misma espera | **0/1**, misma espera |
| Nativas dirigidas con el banco sincronizado `297ec43` | **3/4**, fallo de primer plano DWM | **3/4**, mismo fallo |
| Repeticiones adicionales de `overview.windows.interaction` con el banco sincronizado | **3/3** | **3/3** |

Las repeticiones Debug diagnósticas pasaron de forma aislada y junto al caso DWM en una corrida, pero volvieron a fallar al comenzar una serie posterior. La traza demostró que la consulta de escritorio `3→0` revocó la intención antes de que el banco pudiera probar su sustitución. Se corrigió la sincronización del banco para esperar esa consulta. El binario `gwinnome.exe` y la política conservadora conservan el mismo código.

Ubuntu 24.04 WSL2 con GCC 13.3.0 pasó **22/22** por compilación e invocación directa. Los avisos de inicialización parcial en `tests/unit/state_tests.cpp` son preexistentes. El límite de caducidad se verificó en el Gate portable con reloj controlado. La entrega anticipada, los contadores y la conservación tras reanudación se comprobaron con mensajes controlados en Windows. Estas pruebas no abarcan una transición física con el binario instrumentado.

SHA-256 de `out/overview055/d44/app/Release/gwinnome.exe`: `5901e7aa0b8b839679f16810fbcacfd6517cea63da362ddb3e0ad9f3bbd57203`. SHA-256 Debug: `151696b08813898c44def01879f45d54bd9dae8edc3e1988e04519e9610456b4`. Los originales de la regresión y control quedan en `out/overview055/d44/`, y `d44-portable-wsl.log` en el directorio padre. Se conserva el expediente independiente del intento anterior. D44 permanece abierta y 05.5-B sigue bloqueada.

## Último intento físico con traza causal

29 de diciembre de 2026, G16, Windows 11 x64 26300.10251, corriente alterna, placeholders, Release `023af04cb39f264f4718391060854092171c9c25`. Se cotejaron los cuatro originales en `out/overview055/evidence/20261229T2247511983603Z/`. `capture.json` registra HEAD `2aa70cfbf35fcbcb55f36ea676a75e20b1c381ff`, 22:47:51.2352103–22:49:40.6912174 UTC y el SHA-256 Release, coincidente con el ejecutable local. Se verificó el par 506/507 en System. La exportación se escribió a las 22:48:53.108 UTC, después de reanudar. SleepStudy distingue la fase Sleep de Screen Off. [Contrato de SleepStudy, consulta 2026-12-29](https://learn.microsoft.com/en-us/windows-hardware/design/device-experiences/modern-standby-sleepstudy).

| Oráculo | Dictamen |
|---|---|
| D44.1 · Contexto | **No cumple.** La intención 1 se creó a las 22:48:04.763 UTC, pero ya estaba en cero al llegar `Off`. |
| D44.2 · Entrega | **Acreditada.** `536/32787 display=0` a las 22:48:08.979 UTC, ~53,0 ms después del 506. `display=1` a las 22:48:40.562 UTC, ~12,8 ms después del 507. |
| D44.3 · Revocación | **No cumple para energía.** `causal_seq=4` registró revocación por snapshot a las 22:48:05.805 UTC, ~1,041 s después de crear y ~3,174 s antes de `Off` según el reloj monotónico. `pending=1→0`, Gate `2→3`. La propia señal produjo `causal_seq=5`, `power_barrier/invalidated`, `pending=0→0`, Gate `3→4` y `revoked=0`. Cinco registros causales, cero sobrescrituras. |
| D44.4 · Superficies y DWM | **Acreditado en placeholders.** Dos superficies a cero en `Off`. DWM activo e incierto quedaron en cero. No se probó retirada con DWM activo ni retorno físico de COM. |
| D44.5 · Autoridad y recuperación | **Acreditado en la traza.** `authority=blocked`, `simulated=0`, sin ejecución externa. Tras `On`, cero pendientes y superficies, evaluaciones sin incremento ni reapertura automática. |
| D44.6 · Windows | **Acreditado.** 506 22:48:08.9260520 → 507 22:48:40.5491757 UTC (31,6231237 s). SleepStudy sesión 27, 17:48:09–17:48:40 UTC−5 con marcas de un segundo, duración interna Sleep de 31,515372 s y salida por teclado. Captura consigna el botón físico como método previsto. |

**Dictamen físico.** Causa lógica de la revocación identificada. D44.1 y D44.3 siguen abiertos bajo D166. El intento aporta evidencia reutilizable de las demás propiedades dentro del perfil medido. El [dictamen técnico y la propuesta D168](PHASE_05_05_AUTHORITY_REVIEW.md#propuesta-d168) delimitan el punto de decisión.
