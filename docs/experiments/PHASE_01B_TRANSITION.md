# 01B · Window Events and State

**PoC autorizado el 12 de diciembre de 2026.** [D01–D12](PHASE_01B_OWNER_APPROVAL.md) cierran [01A con excepciones](PHASE_01A_CLOSURE.md) y permiten la implementación experimental. Informar cobertura y brechas antes de revisar la aceptación.

## Pregunta y evidencia requerida

¿El estado derivado de eventos vuelve a coincidir con una instantánea autoritativa del sistema sin transferir identidad ni actuar sobre una instancia obsoleta? Usar [N02–N05 y N10](../REQUIREMENTS.md), [arquitectura](../ARCHITECTURE.md), [WinEvent](../WINDOWS_APIS.md), [seguridad](../SECURITY.md) y [pruebas de concurrencia](../TESTING.md). ADR 0008 sigue propuesto.

| Hallazgo 01A | Ensayo propuesto para 01B | Qué registrar |
|---|---|---|
| La lista individual se actualiza explícitamente y la cuadrícula parte de fuentes conocidas | Abrir y cerrar durante la enumeración, reordenar y duplicar eventos | Diferencias de inventario antes y después de reconciliar con una nueva enumeración |
| HWND, PID, nacimiento, hilo y clase reducen ambigüedad. Recreación rápida en el mismo hilo y clase sigue siendo un riesgo | Destruir y recrear, retrasar notificaciones, simular reutilización | Instancias caducadas y acciones descartadas, sin heredar selección |
| Una fuente minimizada puede seguir listada. Elegibilidad e imagen son independientes | Minimizar, restaurar, cambiar foco y cerrar la fuente seleccionada | Visibilidad, estado icónico, foco y elegibilidad contra snapshot, con denegaciones explícitas |
| Agrupar cambios de geometría no resuelve pérdidas o desorden | Ráfagas, desbordamiento, destrucción intercalada y recuperación | Profundidad, descartes, tiempo de convergencia y divergencia residual |

Evaluar suscripción previa a enumeración, invalidación por generación, barreras de destrucción y resincronización acotada sin sondeo permanente. Son propuestas experimentales. Conservar trazas anónimas, sin títulos ni píxeles. Mantener inventario, identidad y ciclo de vida independientes del proveedor visual.

Quedan fuera teclado y gestos (01C), Explorer/AppBar (01D), composición (02), workspaces (03), core definitivo (04) y Overview (05).

[Diseño experimental](PHASE_01B_WINDOW_EVENTS.md) · [Protocolo fijado](PHASE_01B_TEST_PROTOCOL.md)

## Entrega inicial

El [informe del 13 de diciembre](PHASE_01B_RESULTS.md) registra la implementación autorizada, los fallos de B15, los límites de identidad y las pruebas pendientes. No hay autorización para cerrar ni avanzar de fase.

[Segunda iteración autorizada](PHASE_01B_R2_PLAN.md) · [Resultados y puerta de revisión](PHASE_01B_R2_RESULTS.md).
