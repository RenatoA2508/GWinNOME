# 05.4 · resultados dirigidos

[Protocolo previo](PHASE_05_04_TEST_PROTOCOL.md) · [Matriz O01–O12](PHASE_05_04_VALIDATION.md) · [Guía física](PHASE_05_04_MANUAL.md).

## Entorno y procedencia

Implementación `8d6814e3d8d0fee090f4243166c79cf5ee371bd3`. ASUS ROG Strix G16 G614PM, Windows 11 x64 build 26300.10251, sesión local de usuario estándar, MSVC 19.44.35230.0, Windows SDK 10.0.26100.0, Visual Studio 17 2022 x64. El ejecutable se configuró desde el commit de implementación. Los bancos ejecutaron Core, Overview e Interaction, sin laboratorios históricos adicionales. Ubuntu WSL2 24.04, kernel 6.18.58.1-microsoft-standard-WSL2 y GCC 13.3.0, con invocación directa por falta de CMake en esa distribución.

| Corrida | Resultado |
|---|---|
| Windows Release completa | **34/35** en 62,31 s. `overview.windows.preview-resources` falló al esperar foreground para el host de prueba. |
| Windows Debug completa | **34/35** en 62,34 s. El mismo caso DWM falló en la espera inicial de foreground. |
| Windows repeticiones dirigidas | El caso DWM pasó **1/1 Release** en 13,45 s y **1/1 Debug** en 13,34 s sobre los mismos binarios. El suplemento `ccad5e4db6e3` amplió el banco nativo y pasó **2/2** en cada configuración, en 5,04 s y 4,67 s respectivamente. |
| Ubuntu WSL2 | **22/22** en las invocaciones compiladas con GCC 13.3.0. Los avisos por inicializadores de agregados proceden de `tests/unit/state_tests.cpp`. |
| Fedora 45 nativo, recorrido físico y revisión independiente | Ver el complemento del cierre al pie. La evidencia de 05.3 queda en su expediente separado. |

### Pilotos de calibración Release

Los pilotos 1–3 aislaron un fallo de evaluación del fixture. Windows devolvió NULL en `GW_ENABLEDPOPUP` aun con el fixture habilitado, su propia raíz propietaria y su propio último popup. El piloto posterior al retiro de esa consulta como oráculo excluyente acreditó la lectura del fixture y detectó un identificador incorrecto en la comprobación UIA española. Los siguientes dos pilotos no encontraron una intención pendiente en el instante esperado tras cambios de inventario de la prueba. Se distinguió el avance ordinario de una revisión de inventario de la ruptura de continuidad, y el banco esperó una reconciliación confirmada tras preparar cada escenario. El séptimo piloto pasó 1/1, antes de las corridas completas. Se preservan los siete originales como `pilot-Release*.log` en `out/overview054`.

## Oráculos de autoridad y energía

El caso `overview.windows.interaction` comprobó siete evaluaciones explícitas, incluida la primera sin selección y la última en modo seguro. Con un fixture normal y proveedor no disponible, el evaluador correlacionó la observación y devolvió pertenencia incierta. Durante la evaluación se conservaron HWND en foreground, rectángulo, visibilidad, habilitación, minimización y maximización del fixture. Enter solo eligió la tarjeta. Al cerrar el fixture desde el banco se revocó la intención y se retiró su tarjeta. La reapertura posterior requirió nueva selección y nueva evaluación.

En dos superficies lógicas de Windows, el bloqueo simulado encontró una intención pendiente. El registro mostró una revocada, cero pendientes, cero superficies Overview y cero relaciones DWM activas tras la barrera en ese perfil de placeholders. La topología simulada y el suspend simulado también revocaron contextos pendientes. Resume no reabrió el Overview ni restauró la intención. La evaluación posterior en energía desconocida quedó bloqueada. El caso portable ejerció On lógico sin reproducción. El decodificador nativo comprobó Off, On, Dim y longitud inesperada con payload local. La cadena de entrega física de On y Off queda fuera de este oráculo.

El caso `overview.windows.recovery` evaluó con el STA artificialmente ocupado y acreditó Escape antes de su retorno. `core.windows.recovery` conserva terminación por PID independiente. El portátil limitó la concesión a un solo contexto, rechazó revocación, vencimiento, modalidad, replay y barreras, y registró una ejecución sintética única. La aplicación registró cero simulaciones.

`powercfg /a` en la G16 confirmó S0 Low Power Idle con red desconectada, hibernación e Inicio rápido. S1, S2 y S3 no estaban disponibles y la conectividad durante S0 estaba deshabilitada. La consulta no cambia configuración. D44 sigue pendiente de una señal observada durante una transición física corroborada, con una intención todavía pendiente al llegar la barrera. Ver [informe](PHASE_05_04_AUTHORITY.md) y [protocolo físico](PHASE_05_04_MANUAL.md).

La repetición DWM completó en ambos perfiles un máximo agregado de 20, siete enlaces tras paginar y 27 altas/actualizaciones/retiradas en el caso denso, con cero errores, reintentos e invalidaciones en esa serie. El suplemento ejecutó F8 con una miniatura ligada y comprobó que siguieron una relación activa, el mismo total de registros y el mismo host en foreground. También repitió la evaluación, las barreras y la salida. El suplemento corrigió comparaciones signed/unsigned en las aserciones Windows de payload; no recompiló el ejecutable de producción. No se convierte ninguna corrida completa en 35/35.

## Rendimiento

Promedios del bucle portable de 10 000 operaciones y muestras únicas dirigidas en el banco nativo. Construcción, evaluación, readback y traza se expresan en ns. El tiempo de lectura nativa incluye la consulta local de sesión. Los sondeos de selección y Escape se expresan en ms e incluyen coste del banco. El perfil nativo de lectura usó un fixture y dos superficies.

| Entorno | Construcción portable ns | Evaluación portable ns | Revocación portable ns |
|---|---:|---:|---:|
| Windows Release | 43 | 28 | 18 |
| Windows Debug | 210 | 450 | 26 |
| Ubuntu WSL2 GCC | 34 | 26 | 17 |

| Configuración | Construcción | Evaluación | Readback | Recepción hasta revocación | Trazado | Bloqueo hasta final de manejador medido | Selección | Escape |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Release | 600 | 800 | 735000 | 800 | 1000 | 14218800 | 7 | 25 |
| Debug | 9600 | 5900 | 379100 | 4200 | 3500 | 14477200 | 8 | 17 |

El tramo interno estricto de revocación registró 0 ns en Release a resolución del reloj y 500 ns en Debug. Los tiempos desde recepción incluyen trabajo en la aplicación desde la entrega de la señal, sin inferir el inicio físico. El trazado medido comprende captura UTC y contadores de la muestra, previo a inserción, formato y proyección. En el recorrido con STA ocupado, Escape retiró el Overview en 19 ms Release y 16 ms Debug según el sondeo del banco. La regresión multimonitor registró dos hosts lógicos a 120 y 96 DPI, transferencia de 591/452 µs y cierre coordinado de 20465/21078 µs en Release/Debug. Estas mediciones no representan DPI físico ni latencia óptica. O12, K14 y G12 general siguen REVIEW. Permanecen abiertos costes sostenidos, actividad de GPU, wakeups y coste atribuible de renderizar o exportar el informe.

## Binarios y custodia

`dumpbin` y `mt` confirmaron PE x64, `asInvoker`, `uiAccess=false`, PerMonitorV2 y los cuatro imports DWM del transporte en ambos perfiles. No se encontraron imports `SetForegroundWindow`, `AttachThreadInput`, `SendInput`, `SetWindowPlacement`, `SwitchToThisWindow` ni `keybd_event`. La búsqueda de llamadas en fuentes de producción confirmó que `SetActiveWindow` y las mutaciones de posición, visibilidad y foco del Overview apuntan a hosts y controles propios. El adaptador de prueba está excluido de `gwinnome.exe`.

SHA-256 Release `a81181fb9986fe4e212faed89072c70995dda5860fbd15baf64ddcd8308796c0`. Debug `a2733fae1f6e72638d0bfc8dcf0ee0b68472dc6da33af1c6420b33772bb84615`. Los originales de CTest, pilotos, compilación, manifiestos e imports quedan en el directorio ignorado `out/overview054`. El repositorio conserva mediciones y extractos saneados.

## Complemento físico y portable del cierre

El 29 de diciembre de 2026, en la ASUS ROG Strix G16 con Windows 11 x64 build 26300.10251, Renato comunicó un recorrido satisfactorio y observó la intención pendiente pasar de 1 a 0 durante bloqueo con Win+L y suspensión. Windows registró los siguientes intervalos de Kernel-Power:

| Transición | 506, entrada UTC | 507, salida UTC | Intervalo | SleepStudy, hora local UTC−5 |
|---|---|---|---|---|
| Primera | 19:09:07.4747879 | 19:09:32.7498876 | 25,2751 s | Sesión 21, Sleep desde las 14:09:07, 25 s mostrados. |
| Segunda | 19:12:11.6289771 | 19:12:26.0198971 | 14,39092 s | Sesión 24, Sleep desde las 14:12:11, 14 s mostrados. |

El informe `gwinnome-054-sleepstudy.pdf`, revisado por ChatGPT, confirma Modern Standby habilitado. Las horas locales de Sleep y las duraciones redondeadas coinciden con los pares UTC tras aplicar UTC−5. La traza interna de GWinNOME no se conservó tras reiniciar para probar Fedora. Estos datos corroboran la transición física y preservan el resultado que comunicó Renato. El instante causal de revocación, la generación y el estado DWM para esas señales concretas quedan sin acreditar. La comprobación dirigida pasa a [05.5-A](PHASE_05_05_OWNER_MANDATE.md).

La auditoría independiente de ChatGPT pasó **22/22** en Debian con GCC 14.2.0. Fedora 45 nativo con GCC 16.2.1 pasó **22/22 CTest**, cero fallos y 0,07 s en `05b42df31b254059a79287277f325f560248b929`. Las ejecuciones Windows completas y sus repeticiones conservan los resultados separados de la tabla inicial. [Cierre formal](PHASE_05_04_CLOSURE.md).
