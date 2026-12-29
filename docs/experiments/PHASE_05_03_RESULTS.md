# 05.3 · resultados y evidencias

[Protocolo previo](PHASE_05_03_TEST_PROTOCOL.md) · [Matriz O01–O12](PHASE_05_03_VALIDATION.md) · [Guía](PHASE_05_03_MANUAL.md).

## Revisión y compilación

Código verificado `cdc05b10bf83134bc202239fc3f3b298213e0c10`. Windows 11 x64, build 26300.10251, sesión de usuario estándar en la ASUS ROG Strix G16 G614PM. MSVC 19.44.35230.0, Windows SDK 10.0.26100.0, generador Visual Studio 17 2022 x64. Se compilaron `gwinnome` y los tres ejecutables de prueba en Release y Debug. CTest seleccionó Core y Overview para evitar repetir laboratorios históricos. `dumpbin` y `mt` verificaron PE x64, las cuatro importaciones DWM de la relación, y manifiesto embebido `asInvoker`, `uiAccess=false` y `PerMonitorV2` en ambos ejecutables.

| Entorno | Resultado |
|---|---|
| Windows Release | 29/30 en la corrida completa (59,03 s). El caso de recursos DWM pasó 1/1 al repetirlo por separado sobre el mismo binario (13,38 s). La primera ejecución se detuvo al esperar que Windows concediera primer plano al destino. |
| Windows Debug | 30/30 CTest, 71,46 s. |
| Ubuntu 24.04.4 WSL2, GCC 13.3.0 | 18/18 invocaciones directas, 11 Core y 7 Overview. CMake no estaba instalado en esa distribución. |
| Auditoría independiente de ChatGPT, revisión oficial `949779f24048baefee7d7a81da36de92af607917`, Debian, GCC 14.2.0 | 18/18 portables. |
| Fedora 45 nativo | 18/18 comunicadas por Renato. |
| Recorrido humano G16 de 05.3 | Satisfactorio sin anomalías comunicadas por Renato. Cobertura global sin resultados individuales. |

La primera ejecución dirigida obtuvo 3/4 y detectó que el salto Tab fallaba. Se corrigió el cálculo del extremo del recorrido nativo. La segunda obtuvo 4/4, y ambos casos nuevos de HWND pasaron en Release y Debug. La denegación de primer plano del caso de recursos en Release se conserva como resultado de la primera corrida, con una repetición dirigida en vez de repetir toda la batería. El requisito de primer plano se mantuvo.

## Evidencia de coordinación

El banco enumeró dos monitores lógicos del escritorio Windows, ambos con sus propios HWND de Overview, a 120 y 96 DPI. Comprobó las áreas de trabajo, un fixture por superficie y un solo destino DWM vinculado. La selección por Enter y la flecha cruzaron superficies. Se verificó tanto la retirada del vínculo anterior como la vinculación nueva con el destino en primer plano. Tab volvió a la otra superficie. El movimiento del fixture mediante Win32 cambió su tarjeta de monitor con selección coherente, dejó la otra superficie vacía y preservó su salida. Escape retiró ambos hosts y el caso de topología simulada exigió reapertura explícita. La prueba de fallo creó controles antes de devolver error en WM_CREATE y verificó ausencia de HWND incluso ocultos. Los fixtures y Explorer sobrevivieron.

El banco usó COM simulado no disponible para los casos nuevos y mensajes simulados para barreras de topología y energía. La identificación de cada lectura de monitor, su comprobación en el HWND y la política de recursos inciertos se revisaron en código. La primera imagen óptica, el cambio físico de DPI, conexión y desconexión, bloqueo, suspensión y Modern Standby conservan oráculos separados.

## Costes del incremento

Una muestra por configuración de `overview.windows.displays`, con dos superficies en la G16 y dos fixtures. «Navegable» mide desde el inicio interno de apertura hasta que ambas superficies y sus controles están disponibles. La proyección incluye la preparación de topología y reparto. La transferencia mide retirada anterior y vinculación interna del destino nuevo. El registro y update de relaciones tienen contadores nativos separados. Todos los tiempos de la tabla son microsegundos.

| Configuración | Proyección y reparto | Creación por superficie | Layout inicial por superficie | Apertura hasta navegable | Transferencia interna | Cierre coordinado |
|---|---:|---:|---:|---:|---:|---:|
| Release | 63 | 2713 / 2312 | 3 / 1 | 40053 | 621 | 21387 |
| Debug | 129 | 2398 / 2107 | 13 / 6 | 37231 | 606 | 21314 |

Muestras de recursos del proceso en la misma prueba. Cada celda muestra cerrado / navegable / tras cierre.

| Configuración | Bytes privados | Handles | USER | GDI |
|---|---|---|---|---|
| Release | 58 572 800 / 88 375 296 / 83 165 184 | 366 / 497 / 367 | 38 / 55 / 42 | 15 / 23 / 21 |
| Debug | 59 305 984 / 89 194 496 / 85 909 504 | 366 / 497 / 367 | 38 / 55 / 42 | 15 / 24 / 21 |

En esta transferencia el pico fue una relación, hubo retirada confirmada antes de consolidar el segundo destino y el cierre dejó cero activas e inciertas. El perfil denso con ambas superficies abiertas, 20 fuentes en el destino en primer plano y siete adicionales en la página siguiente alcanzó un pico agregado de 20. El cambio de página dejó siete activas. Por configuración hubo 27 registros, 27 actualizaciones y 27 retiradas, cero inválidas, errores o reintentos en esa serie. El cierre dejó cero activas e inciertas. Registro/update/retirada sumaron 1444/528/2213 µs en Release y 1174/523/2763 µs en Debug. En el ciclo de vida DWM separado se registraron y retiraron nueve por configuración.

En el perfil de placeholders se midieron 12 aperturas y cierres consecutivos con fixtures, 806 ms en Release y 865 ms en Debug con Direct2D/DirectWrite. Con fallback Win32 fueron 458 y 491 ms. Son tiempos externos del ciclo del banco, incluidos el sondeo y la interacción de prueba. En el perfil Direct2D/DirectWrite después de los 12 ciclos quedaron 81 948 672 / 79 499 264 bytes privados (Release/Debug) y handles 348/348, USER 37/37, GDI 20/20. Tras la espera del banco se observaron 81 342 464 / 79 044 608 bytes con handles 348/348, USER 37/38 y GDI 20/20. En Win32 se observaron 3 457 024 / 3 588 096 bytes, handles 197/197, USER 38/38 y GDI 22/22 en ambas muestras tras el ciclo. Los perfiles incluyen sus propios costes de inicialización. Las subidas respecto a la base fría y la atribución quedan abiertas. O12 sigue REVIEW. Los valores de registro DWM no acreditan latencia física, primera imagen ni costes de GPU.

## Custodia local y revisión

Los logs quedan en `out/overview053/final-Release.log`, `final-Debug.log`, `retry-preview-resources-Release.log` y `targeted-release*.log`. El expediente conserva extractos sin contenido de ventanas. SHA-256 de los ejecutables entregados.

- Release `b1318f2cbe65aacf00d6bbaf45cbe100bcb27d42d69946bf5a44160aace719e5`
- Debug `9888c9b1ae880b3b527f4ba474a026dfd391c2c409c8317445d1e973b69b58e3`

[Handoff](GWinNOME-FASE-05-03-HANDOFF.md).
