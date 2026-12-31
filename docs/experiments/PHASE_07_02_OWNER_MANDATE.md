# 07.2 · AppBar and Native Tray

Renato autorizó expresamente implementar 07.2 en main tras el [cierre documental de 07.1](PHASE_07_01_CLOSURE.md). D260 registra esa autorización. D261–D266 formalizan las condiciones operativas del mandato y las decisiones técnicas conservadoras de implementación. El recorrido confirmado por Renato corresponde a 07.1-B. La verificación y aprobación de 07.2 siguen su propia puerta.

| ID | Decisión |
|---|---|
| D260 | Autorizar 07.2 — AppBar and Native Tray. |
| D261 | Integrar una reserva superior propia, explícita y limitada al monitor principal. |
| D262 | Adaptar negociación, aislamiento y recuperación acreditados en 01D. |
| D263 | Conservar la barra flotante de 07.1 como alternativa reversible. |
| D264 | Integrar un icono propio con la bandeja nativa bajo autoridad de Explorer. |
| D265 | Exigir recuperación independiente, restitución verificada y cancelación frente a incertidumbre. |
| D266 | Aplicar verificación proporcional bajo D79, D103 y D137. Fases posteriores requieren autorización expresa. |

Se conservan D22, D44, D154, D158, D166, D168 y la autoridad de lanzamiento acreditada de 06.2 y 07.1-B. La primera campaña con mutación real requiere un entorno desechable y controlado en la G16, acceso independiente a Administrador de tareas y rescate, y detención ante pérdida de acceso nativo o restitución incierta.
