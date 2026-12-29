# Fase 04 · matriz K01–K14

El recorrido inicial reveló actividad continua y dificultad para seguir una
ventana. Véase la [validación dirigida posterior](PHASE_04_EVENT_FOLLOWUP.md)
para el binario corregido. Esta matriz conserva la cobertura de la revisión
original.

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

### Puerta de auditoría

El ejecutable está disponible en el árbol de compilación. El
[recorrido compacto G16](PHASE_04_MANUAL.md) y la ejecución **Fedora 45 nativo**
siguen pendientes. C04 histórico conserva FAIL, G12 general conserva REVIEW
y W08 conserva F5 tras suspensión. Esta fase requiere auditoría independiente
de ChatGPT y aprobación expresa de Renato. [Datos y límites](PHASE_04_RESULTS.md) ·
[Custodia](evidence/04/README.md).
