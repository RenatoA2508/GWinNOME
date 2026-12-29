# GWinNOME · handoff intermedio 05.5-A

**Controlled Window Activation and Overview Consolidation.** 05.4 quedó [aceptada con limitaciones](PHASE_05_04_CLOSURE.md) en `31f1be0`. Renato autorizó [05.5-A](PHASE_05_05_OWNER_MANDATE.md) y aprobó [D165–D167](PHASE_05_04_AUTHORITY.md#decisiones-del-propietario) dentro de sus condiciones. Trabajar exclusivamente en `main` con commits locales.

| Área | Estado y referencia |
|---|---|
| D44 físico | Abierto. El intento dirigido corroboró Sleep, entrega de `Off` y retirada de dos superficies propias. La revocación fue previa a `Off`, con causa sin determinar. Falta una transición con `before pending=1` y revocación atribuible a la señal. [Resultados](PHASE_05_05_A_RESULTS.md#intento-físico-del-29-de-diciembre-de-2026) · [Protocolo](PHASE_05_05_D44_PROTOCOL.md) · [Custodia](PHASE_05_05_EVIDENCE.md). |
| Windows | El Release instrumentado `023af04` y Debug pasaron 22/22 portables por perfil. La última corrida nativa dio 3/4 por perfil, con fallo de foreground DWM reproducido también en el control histórico. El caso causal pasó 3/3 repeticiones adicionales por perfil tras sincronizar el banco. [Resultados y hashes](PHASE_05_05_A_RESULTS.md#incremento-diagnóstico-posterior-al-intento-físico). |
| Linux | Ubuntu WSL2 22/22. El Fedora 45 nativo 22/22 corresponde a 05.4 en la revisión oficial. |
| Autoridad | D22 conserva identidad observacional, D44 sigue abierta y D154 conserva la puerta específica. F8 evalúa y Enter selecciona localmente. [Dictamen y propuesta de piloto](PHASE_05_05_AUTHORITY_REVIEW.md). |
| Fase 05 | [Matriz de integración](PHASE_05_CONSOLIDATION.md). ADR 0020 sigue Proposed. O12, K09, K14 y G12 general siguen REVIEW. D25 y D26 siguen abiertos. |

La [traza causal de 05.5-A](PHASE_05_05_D44_CAUSAL_TRACE.md) distingue revocaciones efectivas y contexto invalidado sin pendiente. El Release instrumentado y su fixture se abren siguiendo la [guía exacta de la G16](PHASE_05_05_D44_FINAL_RUN.md). El paso pendiente es conservar una muestra física bajo el protocolo. Con una muestra concluyente, documentar la revisión exacta, alcance, oráculos, riesgos y propuesta para revisión independiente de ChatGPT. 05.5-B requiere además aceptación de las condiciones y autorización operativa expresa de Renato. El cierre de toda la Fase 05 requiere auditoría independiente y aprobación expresa. La visibilidad del repositorio sigue como asunto independiente.
