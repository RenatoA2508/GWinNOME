# 05.4 · ACCEPTED WITH LIMITATIONS

Renato aprobó expresamente el cierre de **Activation Readiness and Interaction Gate** el 29 de diciembre de 2026 (America/Guayaquil). La aceptación cubre la evaluación observacional integrada, su diagnóstico y la simulación en pruebas. La revisión oficial auditada es `05b42df31b254059a79287277f325f560248b929`.

Antes de editar, HEAD, `main`, `origin/main` y `main` oficial coincidieron en esa revisión. Árbol e índice limpios. La consulta directa por HTTPS falló por el proxy local. La [comparación oficial de GitHub](https://github.com/RenatoA2508/GWinNOME/compare/05b42df31b254059a79287277f325f560248b929...main) devolvió referencias idénticas mediante el conector. La visibilidad se mantiene como asunto independiente.

## Evidencia aceptada

| Entorno o prueba | Resultado |
|---|---|
| ASUS ROG Strix G16, Windows 11 x64 build 26300.10251, Release completo | **34/35**. Falló la espera de foreground del fixture DWM. |
| Mismo entorno, Debug completo | **34/35**. Mismo caso DWM. |
| Repetición dirigida del caso DWM | **1/1 Release y 1/1 Debug**. |
| Suplemento de evaluación con DWM activo | **2/2 por configuración**. |
| Ubuntu WSL2, GCC 13.3 | **22/22**. |
| Auditoría independiente de ChatGPT, Debian, GCC 14.2.0 | **22/22**. |
| Fedora 45 nativo, GCC 16.2.1, revisión `05b42df31b254059a79287277f325f560248b929` | **22/22 CTest**, cero fallos, 0,07 s. |
| Recorrido físico Windows | Satisfactorio según Renato. Comunicó revocación de intención pendiente de 1 a 0 durante bloqueo y suspensión. |

Renato informó «el recorrido fisico fue correcto y si ocurrio lo de pasar de valor pendiente en 1 a cero con win L y suspension». Luego autorizó «ya no conservo los diagnosticos porque reinicie G16 justamente para hacer las pruebas en fedora, si se puede usar otra alternativa, demos por terminada 05.4 y genera el prompt para 05.5, autorizo y apruebo».

La traza interna de GWinNOME no se conservó tras el reinicio. Los eventos Kernel-Power y SleepStudy acreditan las dos transiciones físicas, y la observación de Renato acredita el resultado comunicado. El instante causal de la revocación interna queda sin acreditar. [Correlación histórica y procedencia](PHASE_05_04_RESULTS.md#complemento-físico-y-portable-del-cierre) · [Matriz](PHASE_05_04_VALIDATION.md).

## Continuidad

D01–D164 conservan sus alcances. La aprobación de [D165–D167](PHASE_05_04_AUTHORITY.md#decisiones-del-propietario) incorpora sus condiciones. El [mandato 05.5](PHASE_05_05_OWNER_MANDATE.md) autoriza 05.5-A y traslada la comprobación causal pendiente de D44. D22, D44, D79, D103, D137, D153, D154 y D158 siguen vigentes. O12, K09, K14 y G12 general siguen REVIEW. D25 y D26 siguen abiertos. ADR 0019 conserva su alcance observacional. ADR 0020 sigue Proposed.

La autoridad de producción sigue bloqueada. 05.5-B exige acreditar las barreras, revisión independiente y autorización operativa específica de Renato. La Fase 05 continúa abierta. [Handoff de 05.4](GWinNOME-FASE-05-04-HANDOFF.md).
