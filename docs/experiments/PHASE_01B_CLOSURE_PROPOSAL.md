# 01B · Propuesta de aceptación y cierre

> **Nota del 13 de diciembre de 2026.** Propuesta histórica anterior a la decisión. El propietario aprobó D20–D27 y añadió D28. El [cierre definitivo](PHASE_01B_CLOSURE.md) registra 01B ACCEPTED WITH LIMITATIONS y 01C AUTHORIZED, NOT STARTED. El texto siguiente conserva las alternativas originales.

**13 de diciembre de 2026 · Pendiente de revisión del propietario. 01B abierta.**

Recomiendo **GO para cerrar el experimento con limitaciones explícitas**. La evidencia permite evaluar el modelo de observación y su recuperación. Las lagunas no justifican repetir la batería ni iniciar R3. El propietario debe resolver en particular la interpretación de B15 y la suficiencia de la cobertura física antes de emitir un dictamen formal.

[Validación y matriz B01–B18](PHASE_01B_FINAL_VALIDATION.md) · [Hoja física](evidence/01b/r2/manual.csv) · [Mandato vigente](PHASE_01B_OWNER_APPROVAL.md) · [Protocolo previo](PHASE_01B_R2_TEST_PROTOCOL.md) · [ADR](../adr/README.md)

## Decisiones propuestas, todas pendientes

Los identificadores son provisionales. D01–D19 permanecen intactas. El propietario puede aprobar, rechazar o aplazar cada punto por separado. La aceptación de un hallazgo técnico no cierra la fase.

| Propuesta | Decisión solicitada al propietario | Consecuencia y alcance |
|---|---|---|
| D20 · B15 | Adoptar PASS WITH LIMITATIONS para R2 al aplicar el límite de 0,1 % a cada uno de los diez reposos largos de calificación. | Cumplen latencia individual y agrupada, memoria y los diez largos. Conservar los nueve excesos de Matrix y tres de Health como caracterización y riesgo. Sin modificar presupuestos ni excluir muestras. Si se exige el límite a todo tramo, mantener FAIL. R1 permanece FAIL en ambos casos. |
| D21 · Evidencia física | Aceptar expresamente la cobertura parcial de D19 como suficiente para el PoC, con excepción de la repetición y el desglose manuales incompletos. | Seis rutas guiadas y primera ronda en A. Sin tres secuencias humanas completas por modo, sesión física en B, cloak externo individual ni certificación por acción de apps, teclado y Narrador. Mantener NOT MEASURED donde falta evidencia. Ninguna excepción a D16. |
| D22 · Modelo | Aceptar experimentalmente la reconciliación incremental de grupos con retorno a inventario autoritativo y escritor único. | Solo lectura, una versión global y barreras conservadoras. A y B quedan disponibles como variantes de ensayo. Sin selección de intervalo ni autorización para usar tokens en comandos. |
| D23 · ADR 0016 | Aceptar [0016](../adr/0016-incremental-observation.md) exclusivamente en el alcance validado de 01B, o mantenerlo Proposed si se prefiere diferir la decisión. | Recomiendo aceptación limitada. Documentar ese alcance en el ADR únicamente tras aprobación. Ninguna decisión de producción se deriva de ella. |
| D24 · Observabilidad | Aceptar los límites de ventanas efímeras, identidades inaccesibles, recreación idéntica silenciosa, consultas concurrentes y pérdida de detalle durante suspensión. | Preservar el rechazo de referencias dudosas. Conservar las 235 admisiones sin detalle de A2, las renovaciones y los casos no observados. Revisar antes de consumidores reales. |
| D25 · Estabilidad | Mantener seguimiento de handles y degradaciones para la integración del núcleo. | Revisar por tipo si reaparece crecimiento. Vigilar duración, recuperación y divergencias. Conservar 128/128/131/131, 23 degradadas y una renovación de B16. Sin afirmar fuga ni descartarla. |
| D26 · Diagnóstico y energía | Diferir el estudio del coste de render, trazas y V hasta la integración real. Conservar wakeups físicos como NOT MEASURED. | Mantener separado el tiempo del modelo. No añadir trabajadores por esta evidencia. Reservar medición física de energía para una fase autorizada. |
| D27 · Cierre formal | Aceptar expresamente 01B con los límites resueltos y registrar el dictamen final del propietario. | Solo una decisión expresa cierra 01B. Mientras D20 o D21 estén pendientes, mantener la fase abierta. Si se conserva FAIL, la propuesta de cierre con B15 satisfactorio no aplica. |

## Fronteras de la aceptación

- [ADR 0008](../adr/0008-concurrency.md) sigue Proposed. D06 permite el escritor de prueba. La afinidad de COM, cancelación, interacción con presentación y necesidad de trabajadores requieren consumidores y trazas reales. [ADR 0007](../adr/0007-processes.md) permanece Proposed.
- [ADR 0015](../adr/0015-performance.md) sigue Proposed. El presupuesto experimental por observador se mantiene separado del coste total del producto, DWM, GPU, energía y latencia visual.
- [ADR 0005](../adr/0005-previews.md) conserva la aceptación limitada de 01A y sus excepciones D01–D03. No se autoriza integrar previsualizaciones ni elegir tecnología gráfica.
- La revisión de 01B termina aquí. No se solicita otra iteración ni una nueva ejecución general. La siguiente fase planificada es 01C, Keyboard and Gesture Integration. Su inicio, cualquier cambio de roadmap y cualquier push requieren autorización independiente.

El siguiente paso corresponde al propietario. Registrar su resolución en un cambio posterior que identifique fecha, alcance aprobado, límites retenidos y estado efectivo de los ADR. Este documento no registra aprobaciones.
