# Fase 04 · matriz K01–K14

El recorrido inicial reveló actividad continua y dificultad para seguir una
ventana. Véase la [validación dirigida posterior](PHASE_04_EVENT_FOLLOWUP.md)
para el binario corregido. Esta matriz conserva la cobertura de la revisión
original.

## Matriz histórica de la revisión original

Validación previa a la auditoría, revisión de código
`07c28f68a705333141faa55802106e490aabfc47`. El
[protocolo inicial](PHASE_04_TEST_PROTOCOL.md) conserva los oráculos y las
calificaciones. Los PASS se aplican a la cobertura indicada.

| Caso | Resultado | Evidencia y límite |
|---|---|---|
| K01 Reducción y replay | PASS en alcance automatizado | Dos replays idénticos con la misma secuencia de admisión, tiempo, revisión e identidad. CTest en MSVC y ejecución directa con GCC en WSL. |
| K02 Identidad | PASS en alcance automatizado | Reuso con barrera, cambio de huella, pérdida y renovación sin suscripción. La recreación sin señal fiable conserva la limitación de D22. |
| K03 Admisión y reentrada | PASS en alcance automatizado | Coalescencia, orden local, duplicados y alta durante lectura; la segunda planificación reentrante se rechaza. |
| K04 Desbordamiento | PASS en alcance automatizado | Altas y bajas perdidas, marca persistente, lectura incompleta y recuperación autoritativa. |
| K05 Correlación | PASS en alcance automatizado | Restricción por solicitud, sesión, topología, proveedor e instancia; resultado atrasado y generación incorrecta descartados. |
| K06 Snapshots | PASS en alcance automatizado | Proyección inmutable, propietario observado, propietaria deshabilitada y GUID contradictorios. El fixture ejercita lectura Win32 de propietario y minimización. |
| K07 Proveedor opcional | PASS para fallos ensayados | Proveedor real parcial, fallo `E_FAIL`, demora de 4,5 s, cuarentena a 2 s e inventario actualizable. Bloqueo COM nativo indefinido NOT MEASURED. |
| K08 Autoridad | PASS en alcance de Core | Política tipada y revisión de llamadas/imports. Operaciones externas quedan bloqueadas. D22 y D44 en vigor. |
| K09 Sesión y energía | REVIEW | Prueba portable de purga, cambio de época y readmisión observacional. Bloqueo, desbloqueo y suspensión física de 04 NOT MEASURED. G12 general conserva REVIEW. |
| K10 Monitores y DPI | REVIEW | Coordenadas negativas y reordenación en replay. Windows comprueba topología y lectura DPI. Hotplug físico y escalado dinámico del Inspector NOT MEASURED. |
| K11 Inicio y salida | PASS para proveedores controlables | Arranque normal/seguro, D2D/DirectWrite observado, fallback, modo seguro durante ejecución, F5, Escape y WM_CLOSE. El STA simulado retorna y permite salida 0. |
| K12 Recuperación | PASS en fixture independiente | Terminar exclusivamente el proceso de prueba por su handle, código 91, otra ventana y Shell presentes, reinicio seguro y salida 0. La ruta física en Administrador de tareas queda pendiente. |
| K13 Accesibilidad | REVIEW | UI Automation acredita nombre de botón y foco posible en ES/EN. La prueba envía F5 y Escape a la propia ventana. Narrador, recorrido Tab humano y revisión visual NOT MEASURED. |
| K14 Recursos y regresiones | REVIEW | CTest de Core y regresiones de 01B/03, y muestras Release/Debug. Wakeups, actividad gráfica atribuible y fugas a largo plazo NOT MEASURED. D25 y D26 abiertos. |

## Cobertura consolidada de la revisión corregida

Código `8181c3ddfd2431d3209ffc22b931771688771da9`. Fedora ejecutó el mismo
código en la base documental `ea6b8140125ef2de41cccad8a199a42efc566d7c`.
**Dictamen definitivo D131. 5 PASS, 7 PASS WITH LIMITATIONS, 2 REVIEW y 0 FAIL.**
Cada calificación se limita al oráculo y a las rutas indicadas.
P = portable automatizado, W = automatización Windows, G = observación
física comunicada por Renato, D = revisión documental de fuentes o trazas.
Se distingue el resultado favorable parcial de REVIEW (oráculo incompleto) y
NOT MEASURED (ruta sin ejercicio). Los REVIEW se admiten como limitaciones
para cerrar el alcance observacional de Core. Las rutas que dependan de sus
garantías siguen sujetas a evidencia y autorización propias.

| Caso | Dictamen definitivo | Cobertura corregida y límite |
|---|---|---|
| K01 Reducción y replay | PASS | P: `core.replay` en Windows y Fedora, repetición de entradas y reloj controlados. |
| K02 Identidad | PASS WITH LIMITATIONS | P/W: identidad y churn, revocación y filas sin ID cuando la huella es insuficiente. G: ciclo de vida, nueva instancia y mismo ID #350 en Task View. D22, reuso indistinguible y pérdida silenciosa abiertos. |
| K03 Admisión y reentrada | PASS | P: `core.admission` y `core.churn`. W: ráfaga dirigida de 24 eventos, ocho deltas y cero lecturas completas. El orden global de Windows queda fuera del oráculo. |
| K04 Desbordamiento | PASS | P: pérdida inducida, revocación y resync con lectura completa. W: regresión `state.overflow`. G: cero pérdidas contabilizadas y desbordamientos en el exportado puntual. Pérdida silenciosa NOT MEASURED. |
| K05 Correlación | PASS | P: generaciones y descarte, conservación de solicitud para delta compatible y revocación ante incompatibilidad. W: regresión `workspace.generations`. G: dos cancelaciones y un descarte agregados, sin atribución. |
| K06 Snapshots | PASS WITH LIMITATIONS | P/W: snapshots y coherencia de propietario/GUID en fixtures. G: modal y propiedad comunicados, #350 con pertenencia/GUID desconocidos. Las lecturas nativas pueden corresponder a instantes distintos. |
| K07 Proveedor opcional | PASS WITH LIMITATIONS | P/W: correlación, fallo y retraso finito simulado, cuarentena y continuidad. G: cuarentena espontánea con inventario vigente. D: plazo y cancelación lógica, etiqueta de duración ambigua. Causa/frecuencia y bloqueo nativo indefinido NOT MEASURED. |
| K08 Autoridad | PASS | P: `core.authority`. D: revisión original de fuentes/imports y alcance de la corrección limitada a observación. G: Task View es la ruta nativa. D22, D44 y autoridad de Windows vigentes. |
| K09 Sesión y energía | REVIEW | P: purga, época y readmisión. G: bloqueo/desbloqueo y suspensión/reanudación comunicados. F5 tras suspensión y comportamiento durante la transición sin detalle. Barrera interna de Modern Standby NOT MEASURED; G12 general REVIEW. |
| K10 Monitores y DPI | PASS WITH LIMITATIONS | P/W: topología, coordenadas y lectura DPI en pruebas. G: movimiento/DPI y hotplug comunicados. Generaciones, geometrías de hotplug y otras configuraciones físicas sin registro. |
| K11 Inicio y salida | PASS WITH LIMITATIONS | W: inicio, fallback y salida con proveedores controlables. G: inicio normal, Win32 y exportación con nombre personalizado comunicados. Salida limpia con COM nativo indefinido NOT MEASURED. |
| K12 Recuperación | PASS WITH LIMITATIONS | W: terminación del hijo exacto, Shell/fixture supervivientes y reinicio seguro. G: Administrador de tareas, modo seguro y retorno normal. Estado final del proveedor sin especificar; terminación de emergencia y salida limpia tienen oráculos distintos. |
| K13 Accesibilidad | PASS WITH LIMITATIONS | W: UIA, nombres ES/EN, foco posible y teclas propias. G: teclado, bilingüismo y Narrador comunicados. Cobertura por control, lectura de Narrador en cada lengua y foco visible por paso quedan sin detalle. |
| K14 Recursos y regresiones | REVIEW | W: 24/24 Release y Debug en batería dirigida, secuencia de churn y muestras de ~12 s. P: 11/11 en Fedora. G: captura perturbó el reposo de 60 s; exportado puntual. Estabilidad prolongada, fugas, wakeups, GPU atribuible y presupuestos de producto NOT MEASURED. D25 y D26 abiertos. |

### Cierre y próxima autorización

**PHASE 04 — ACCEPTED WITH LIMITATIONS.** El recorrido físico mantiene
**PASS WITH LIMITATIONS**. C04 histórico conserva FAIL, G12 general conserva
REVIEW y W08 conserva F5 tras suspensión dentro de Fase 03. En 04 la
necesidad de F5 tras suspensión queda sin especificar. D22, D44, D79 y D103
siguen vigentes. Fase 05 y posteriores permanecen sin autorización.
[Cierre](PHASE_04_CLOSURE.md) · [Protocolo](PHASE_04_TEST_PROTOCOL.md) ·
[Resultados](PHASE_04_RESULTS.md) · [Registro físico y portable](PHASE_04_PHYSICAL_PORTABLE.md) ·
[Custodia](evidence/04/README.md).
