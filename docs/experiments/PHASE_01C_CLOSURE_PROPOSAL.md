# 01C · Propuesta de aceptación para Renato

> Documento histórico anterior al cierre. El dictamen definitivo de Renato consta en el [cierre formal D39–D48](PHASE_01C_CLOSURE.md).

**Pendiente de decisión del propietario.** Se recomienda aceptar la Fase 01C con limitaciones para el laboratorio evaluado. Las siguientes recomendaciones se someten a decisión independiente. D29–D38 conservan su alcance experimental. [Auditoría y matriz C01–C12](PHASE_01C_FINAL_VALIDATION.md).

| Materia | Decisión propuesta y fundamento |
|---|---|
| Atajos | Conservar RegisterHotKey como vía principal experimental con MOD_NOREPEAT, detección de conflictos y recuperación local. C04 verificó la colisión y C07 acreditó 17/20 intervalos inequívocos. Admitir como limitación la pulsación mantenida ambigua. |
| Gestos directos | Admitir el proveedor opcional en primer plano en la combinación de equipo y versión medida. Reconocer el FAIL histórico y calificar ce5b690 como mitigación observada en tres pérdidas de foco. Reservar decisiones de producción y compatibilidad más amplia. |
| Precisión | Aceptar cobertura física parcial de cancelación, inversión y unicidad. Cinco REVIEW directos y tres nativos quedan abiertos a interpretación. La señal física independiente necesaria para atribuir repeticiones no figura en las trazas. |
| Asociación nativa | Admitir la asignación manual como vía discreta desde otras aplicaciones. Cinco P humanos, dos intervalos de apertura única y restauración de Vista de tareas confirmada por el propietario. |
| Accesibilidad | Reconocer acceso básico ES/EN por teclado y Narrador durante los seis pasos. Aceptar el límite de la comprobación UIA para la casilla y el carácter humano de las observaciones de voz y foco visible. |
| Recuperación y seguridad | Aceptar pausa persistente, recuperación tras bloqueo y cierre con cero recursos propios registrados. Resolver expresamente si se admite que el laboratorio carezca de evidencia de su barrera interna ante Modern Standby. Si esa garantía es indispensable, aplazar la aceptación hasta contar con una comprobación dirigida de energía autorizada. |
| Rendimiento | Admitir los resultados de las muestras históricas con sus umbrales originales y limitar su extrapolación al binario corregido. |
| Fedora 44 | Diferir expresamente la validación portable nativa, o condicionar el dictamen a recibir su resultado. La auditoría incluye el comando filtrado de 01C. |
| Fase y ADR | Si se admiten estas excepciones, formalizar por separado la aceptación con limitaciones de 01C y decidir si ADR 0017 se acepta exclusivamente como arquitectura experimental. Hasta esa resolución el ADR figura Proposed. |

El incidente original confirmó un defecto de estabilidad. En la continuación no se confirmó reincidencia ni otro bloqueante D37. La falta de evidencia sobre suspensión interna, las muestras con múltiples comandos y la limitación UIA permanecen en el expediente para la decisión. La recomendación no exige repetir los gestos ambiguos.
