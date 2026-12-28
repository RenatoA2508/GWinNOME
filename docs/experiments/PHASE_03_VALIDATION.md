# Fase 03 · Validación de Workspace Explorer

**PHASE 03 — ACCEPTED WITH LIMITATIONS.** Renato aprobó el dictamen y D97–D104 después de la auditoría independiente de ChatGPT sobre `cc74fb44b3be3c1cc4c266e44030d89634f7e9a0`. El código probado en Windows corresponde a `949944ec64c200ddce08fffa378905965c9b8ffc`. Fedora ejecutó el mismo código desde `04b88f808580b3ac54165eca5dc6ed24de4470a5`. [Cierre](PHASE_03_CLOSURE.md) · [Diseño y fuentes](PHASE_03_DESIGN.md) · [Originales y huellas](evidence/03/README.md).

## W01–W08

| Prueba | Dictamen | Evidencia y frontera |
|---|---|---|
| W01 · Política dinámica | PASS | CTest cubre mínimo, reserva, creación, poda, ID, activo, fijados, tres protecciones, selecciones caducadas y 500 secuencias rápidas por cada cardinalidad 1/5/10/20. El propietario confirmó por teclado la reserva, conservación, poda y reinicio. `workspace.policy` pasó en Fedora 45 nativo. |
| W02 · Topología y pertenencia | PASS WITH LIMITATIONS | El propietario verificó filtro local, movimiento voluntario con Task View y pertenencia desde los dos escritorios. En cada una de las 88 publicaciones faltaron dos o tres GUID de filas confirmadas en el escritorio activo. El inventario sigue siendo parcial. `workspace.membership` pasó en Fedora 45 nativo y cubre fallos parciales, obsolescencia y contradicciones. |
| W03 · Concurrencia | PASS WITH LIMITATIONS | `workspace.generations` pasó en Fedora 45 nativo. La prueba pura invalida 10.000 revisiones y rechaza duplicados y generaciones anteriores. El buzón del trabajador entrega la revisión sustituta. El límite de enumeración y la pérdida de HWND a mitad de recorrido se revisaron en código. La desaparición exacta entre dos llamadas y las ráfagas de eventos físicos quedan NOT MEASURED. |
| W04 · Minimización y modales | PASS WITH LIMITATIONS | El propietario verificó Normal → Minimizada → Normal y un diálogo modal con propietaria observable. La traza registra ambos tipos de observación. La desaparición durante una consulta sigue NOT MEASURED. |
| W05 · Monitores | PASS WITH LIMITATIONS | Dos monitores efectivos a 120 y 96 DPI, con coordenada negativa. El propietario confirmó legibilidad al mover el panel y recuento 2 → 1 → 2 tras actualización. La invalidación y la ausencia de recolocación ajena se verificaron en código. Los tiempos de convergencia automática quedan NOT MEASURED. |
| W06 · Fallos de proveedor | PASS WITH LIMITATIONS | Rama adversa de inicialización inyectada con `E_FAIL`, HRESULT y lecturas incompletas en modelo, muestra degradada real, discrepancia de generaciones y fallback Win32 dirigido. Bloqueo indefinido de COM y reinicio de Explorer quedan NOT MEASURED. |
| W07 · Capacidades y seguridad | PASS | Inspección del diff, rutas e imports. Solo catálogo SDK público de lectura, WinEvent limitado por PID de Explorer, observaciones de monitores y controles propios. No se habilitan mutaciones, captura, hooks globales, input sintético ni API privadas. D22 y D44 vigentes. |
| W08 · Salida y recuperación | PASS WITH LIMITATIONS | El propietario confirmó Escape, cierre convencional, terminación por PID, continuidad del fixture y acceso posterior mediante Win+Tab y Win+E. Tras desbloquear publicó automáticamente #61 frente a #54. Tras suspensión requirió F5. Renato confirmó que Narrador funcionó en el paso 7, con alcance limitado a esa observación. Las garantías generales de Modern Standby quedan sin acreditar. |

## Recorrido físico del propietario

| Paso | Observación comunicada por Renato |
|---|---|
| 1–2 | Abrieron el panel ES y los dos fixtures. Ambos estaban normales en el monitor principal y en el grupo del escritorio activo. Filtro local verificado. Vista «Muestra degradada» y dos monitores a 120/96 DPI. |
| 3–4 | Tras mover un fixture con Win+Tab, quedó en otro escritorio y cloaked por DWM. El otro seguía en el activo. El atajo nativo y una segunda instancia en inglés mostraron la pertenencia esperada desde el otro escritorio. |
| 5a–5b | Se observó Normal → Minimizada → Normal y un diálogo modal separado con referencia a su propietaria. |
| 6–7 | Confirmó el recorrido dinámico y el manejo por teclado, cambio ES/EN, foco visible y Escape. En un complemento al recorrido, Renato confirmó expresamente que probó Narrador y funcionó correctamente. Evidencia humana del paso 7, sin desglose de controles, anuncios o escenarios. |
| 8 | Legibilidad en el secundario y recuento 2 → 1 → 2 al desconectar y reconectar. |
| 9a–9b | Tras Win+L y desbloqueo, actualización automática #54 → #61. Tras suspender y reanudar, actualización válida al pulsar F5. |
| 10a–10b | Cierre convencional y terminación independiente por PID. Fixture siguió abierto. Win+Tab y Win+E funcionaron después. |

La traza corresponde a la primera instancia instrumentada, hasta su salida con Escape. El resto se acredita por observación del propietario. [Custodia y corroboración agregada](evidence/03/README.md#recorrido-físico-del-propietario).

## Diagnóstico documental de las 88 publicaciones degradadas

**Causa suficiente comprobada.** Al contrastar la traza con el código de `949944e` el 28 de diciembre de 2026, las 88 publicaciones registraron `provider=0` (`Capability::available`), `provider_hr=0`, dos monitores y cero filas restringidas, desconocidas, denegadas o inconsistentes. La diferencia `windows - usable_guids` fue **2 en 79 publicaciones y 3 en nueve**. Como `Report::sample` solo descuenta GUID ausentes, denegados o inconsistentes y los dos últimos contadores fueron cero, esas diferencias corresponden a filas sin GUID. `Reading::membership` exige GUID para clasificar una fila como `other`. Por tanto, esas filas eran `current`, confirmadas por la consulta de escritorio activo. Una sola fila sin GUID basta para que `Snapshot::degraded` marque la muestra. [Contadores](../../experiments/03/explorer.cpp#L64) · [Predicado](../../experiments/03/platform.hpp#L51) · [Clasificación](../../experiments/03/model.hpp#L37).

**Límite de atribución.** `read_desktop` guarda el GUID si la llamada devuelve `S_OK` y el GUID difiere de `GUID_NULL`. La traza agregada no registra los HRESULT de cada fila ni identifica las ventanas. El CTest de Windows documentó por separado un popup con `S_OK`, GUID nulo y pertenencia actual válida. Ese resultado muestra un mecanismo posible. El recorrido no permite identificar la respuesta de cada ventana ni determinar si la enumeración parcial, desapariciones de ventanas o metadatos incompletos de monitores también contribuyeron. [Lectura del proveedor](../../experiments/03/observer.cpp#L56) · [Traza original](evidence/03/03-owner-20261228-165033.txt).

**Impacto funcional observado.** Esas filas conservan la indicación de pertenencia al escritorio activo y quedan fuera de los grupos por GUID. Las demás filas pueden seguir formando grupos. El propietario verificó que el filtro, la pertenencia desde dos escritorios y la demo funcionaron. La etiqueta global advierte que la información de agrupación está incompleta en cada muestra. La actualización mediante F5 tras suspensión se conserva como limitación separada.

La auditoría independiente consideró correcto el tratamiento conservador de la incertidumbre. Renato aceptó la agrupación parcial en D100. [Cierre y límites](PHASE_03_CLOSURE.md#limitaciones-aceptadas).

## Compilación y regresiones

- Windows 11 Pro 26H2 x64, build **26300.10251**, ASUS ROG Strix G16, sesión interactiva estándar. MSVC **19.44.35230** x64, Visual Studio Build Tools 17.14.47, MSBuild 17.14.60, Windows SDK **10.0.26100.0**, CMake/CTest **3.31.6-msvc6**.
- Release: **4/4** pruebas de Workspace Explorer. Batería completa **37/38**, con `input.C04` FAIL en la comprobación de colisión del proceso hijo de 01C (líneas 122 y 140). Es la ruta del fallo ambiental registrado en 02. En esta ejecución no se identificó el titular del atajo ni se midió nuevamente el código Win32 1409. En el incremento no cambian el test, la biblioteca de atajos ni el ejecutable 01C. [Registro histórico](PHASE_02_COMPLEMENT.md#c04-de-01c--diagnóstico-acotado).
- Debug: **4/4** de 03 y **35/35** de la batería configurada. `input.C04` no forma parte de Debug.
- Fedora 45 nativo en la G16, x86_64, virtualización `none`, GCC 16.2.1 (Red Hat 16.2.1-3), CMake y CTest 4.3.0. En Release, `workspace.policy`, `workspace.membership` y `workspace.generations` dieron **3/3 PASS**, código de salida **0**, árbol limpio en `04b88f8`. Se verificó el original y la coincidencia de código con el incremento Windows. El antecedente separado con GCC 13.3.0 bajo Ubuntu WSL dio **3/3 PASS**. D46 pertenece a la validación histórica de 01C. [Registro original](evidence/03/03-fedora45-20261228-173353.txt).
- El smoke de interfaz comprobó nombres de controles mediante UIA y acciones por los controles accesibles. Cuando el cliente administrado presentó controles como Pane sin Invoke, la acción MSAA de Win32 funcionó. El smoke ejercitó render Direct2D/DirectWrite, fallback GDI forzado, primeras publicaciones reales, ES/EN, demo y terminación. El recorrido físico acreditó teclado y foco visible. [Procedimiento físico y portátil](PHASE_03_MANUAL.md).

## Capacidades por build

| Capacidad | Windows 11 Pro 26300.10251 x64 | Otras builds |
|---|---|---|
| `IVirtualDesktopManager` creado, lectura de escritorio activo y GUID no nulo | PASS con fixtures y sesión estándar desbloqueada | NOT MEASURED |
| Lectura real de ventana fuera del escritorio activo | PASS con fixtures trasladados voluntariamente mediante Task View y verificados desde ambos escritorios | NOT MEASURED |
| Inventario, orden, escritorios vacíos, suscripción completa de topología | NOT APPLICABLE al contrato de las consultas públicas. La UI informa inventario parcial. | Mismo límite del contrato |
| Monitor, coordenadas y DPI efectivo informado | PASS WITH LIMITATIONS, dos pantallas a 120 y 96 DPI | NOT MEASURED |
| Creación, cierre y cambio de escritorio, movimiento, API privadas | BLOCKED por decisión del propietario | BLOCKED |
| Operación sobre ventanas externas, captura WGC y gestos globales | BLOCKED bajo alcance y D22/D44 | BLOCKED |
| Demo y fallback Win32 | PASS automatizado | NOT MEASURED |

## Medición ligera

Tres arranques visibles instrumentados en Release publicaron en **51,9–60,6 ms** desde la entrada de la aplicación. Las reconciliaciones publicadas duraron **4,1–20,8 ms** en los dos smokes y la muestra en reposo. La prueba nativa aislada midió **26,9 ms** en Release y **17,5 ms** en Debug. Son tiempos internos en este equipo.

La auditoría identificó en la primera publicación del recorrido físico un tiempo de **17,519126 s** desde la entrada de la aplicación y **3,020 ms** de reconciliación interna (`elapsed_us=17519126`, `reconcile_us=3020`). La traza carece de datos para atribuir la diferencia a una causa concreta. Los tiempos de primera publicación de los smoke tests caracterizan únicamente esas ejecuciones. [Traza original](evidence/03/03-owner-20261228-165033.txt#L2).

Durante la ventana de reposo de **25,0004 s** tras el asentamiento, el tiempo de CPU registrado no aumentó a la resolución de la medición. CPU normalizada sobre 32 procesadores lógicos **0,000 %**, 2.863.104 bytes privados y 193 handles en ambos extremos. Hubo una publicación inicial y cero adicionales durante el proceso de reposo de 28,14 s. Se registraron 18 objetos GDI y 37 USER en la publicación, y 13/3 en el último punto antes de terminar. El proceso terminó con código 0.

En el smoke activo la demo Direct2D alcanzó **57.237.504 bytes privados**, 368 handles y GDI/USER 22/39. En el fallback los puntos activos llegaron a **2.859.008 bytes privados**, 193 handles y GDI/USER 23/37. Al salir de Direct2D, el último punto previo a terminar registró 21.659.648 bytes privados, 267 handles y GDI/USER 14/3. Son muestras de proceso, sin atribución a un subsistema ni conclusión de estabilidad prolongada. 60 Hz, cadencia visible, latencia input-to-photon, DWM y GPU quedan NOT MEASURED. Los presupuestos históricos siguen siendo referencias.

## Dictamen definitivo

Renato aceptó la Fase 03 con limitaciones. La matriz definitiva contiene **2 PASS, 6 PASS WITH LIMITATIONS y 0 casos bloqueantes** dentro del alcance experimental. ADR 0006 está Accepted exclusivamente para la observación pública y la política sintética acreditadas. Se mantienen D22, D44 y D79, el inventario parcial por GUID y F5 tras suspensión. El cierre fue documental y conserva las ejecuciones registradas. [Cierre formal](PHASE_03_CLOSURE.md) · [Decisiones D97–D104](PHASE_03_OWNER_APPROVAL.md#cierre-formal-del-28-de-diciembre-de-2026).
