# 07.1 · Integrated Top Bar and Dash

Renato concedió expresamente la autorización de 07.1 y aprobó D245–D252 en el mandato de inicio. La aprobación se registró antes de implementar en `2da3784`. La base local y `refs/heads/main` en el repositorio oficial coincidieron en `9c9c2d004bd2c17d28ff62107d9055fd844175a4`. [Cierre de Fase 06](PHASE_06_CLOSURE.md).

La tabla restituye la correspondencia original por ID que Renato volvió a proporcionar durante la corrección dirigida posterior a la auditoría de `744bec8`. Su fuente es la sección «5. Decisiones propuestas para tu aprobación» de la primera respuesta que Renato identificó en esa conversación. La síntesis histórica de `2da3784` queda en el historial, con esta tabla como referencia del expediente.

| ID | Decisión original |
|---|---|
| D245 | Autorizar exclusivamente 07.1 como primer incremento de Fase 07. |
| D246 | Integrar Top Bar y Dash en `gwinnome.exe`, reutilizando Win32 y los componentes existentes, sin nuevas dependencias. |
| D247 | Establecer una Top Bar inicial en el monitor principal, con Activities, reloj y estado básico, de activación explícita y sin reserva de área. |
| D248 | Integrar el Dash dentro de Activities Overview y compartir catálogo, iconos, favoritos e identidades con Application Grid. |
| D249 | Conservar la autoridad de lanzamiento y activación vigente; ninguna nueva superficie ampliará los permisos existentes. |
| D250 | Mantener Explorer, DWM, barra de tareas, bandeja nativa y recuperación independiente disponibles. |
| D251 | Aplicar validación proporcional bajo D79, D103 y D137, incluyendo ES/EN, teclado, recursos y regresiones pertinentes. |
| D252 | Preparar documentalmente 07.2 y dejar su implementación sujeta a autorización independiente. |

El mandato de la fase fija además `main` y commits locales, usuario estándar y modo seguro, accesibilidad ES/EN, publicación correlacionada, retirada de trabajo obsoleto y los límites de D22, D44, D154, D158, D166 y D168. El alcance experimental de ADR 0018 rige la propuesta de AppBar y Native Tray. Reservas reales, cambios a la geometría de Explorer, implementación de 07.2 o Fase 08, push y publicación requieren autorización aparte. La entrega se somete a auditoría independiente y recorrido de Renato en la G16. Hasta la decisión expresa de Renato, 07.1 sigue abierta y ADR 0028 permanece Proposed.
