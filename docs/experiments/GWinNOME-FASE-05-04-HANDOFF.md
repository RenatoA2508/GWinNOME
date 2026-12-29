# GWinNOME · handoff 05.4

**Activation Readiness and Interaction Gate · [ACCEPTED WITH LIMITATIONS](PHASE_05_04_CLOSURE.md).** Renato aceptó [05.3 con limitaciones](PHASE_05_03_CLOSURE.md) y autorizó [05.4](PHASE_05_04_OWNER_MANDATE.md). El cierre exclusivamente documental está en `e2e801e`. La implementación está en `8d6814e3d8d0fee090f4243166c79cf5ee371bd3` y la verificación adicional de coexistencia DWM en `ccad5e4db6e3`. Trabajar en main. El remoto oficial auditado al comenzar era `949779f24048baefee7d7a81da36de92af607917`.

## Demostración

Ejecuta `out/overview054/app/Release/gwinnome.exe --es --experimental-activation-assessment` como usuario estándar. En Actividades, selecciona una tarjeta y pulsa F8 o **Evaluar activación (F8)**. El Inspector muestra razón, validez, pertenencia y autoridad bloqueada. Escape sale del Overview y conserva el Inspector. La ruta `--safe-mode` y la recuperación independiente por PID siguen disponibles. La evaluación normal y el DWM experimental mantienen vidas y presupuestos separados. [Guía Windows y Fedora](PHASE_05_04_MANUAL.md).

## Artefactos y alcance

| Área | Evidencia o archivo |
|---|---|
| Intención, candidato, caducidad, revocación y consumo | `core/interaction.*`, `tests/unit/interaction_tests.cpp`. El adaptador simulado está en el ejecutable de pruebas portable. |
| Observación nativa | `platform/windows/observation.*`. Consulta de solo lectura, resolución privada y retorno por categoría. |
| Diagnóstico y revocación coordinada | `app/main.cpp`, `app/interaction_diagnostics.*`, `ui/activities_overview/overview_{host,controller}.*`. |
| Verificación | [Protocolo previo](PHASE_05_04_TEST_PROTOCOL.md) · [Resultados](PHASE_05_04_RESULTS.md) · [Matriz O01–O12](PHASE_05_04_VALIDATION.md). |
| Contratos, decisiones y alternativas | [Diseño](PHASE_05_04_DESIGN.md) · [Informe D22/D44/D154 y D165–D167 aprobadas con sus condiciones](PHASE_05_04_AUTHORITY.md) · [ADR 0020 Proposed](../adr/0020-activities-overview.md). |

Las corridas completas de Windows dieron 34/35 en Release y Debug. En ambas, el caso DWM de recursos falló al esperar autorización de primer plano y pasó 1/1 en cada repetición dirigida. El suplemento de evaluación con DWM pasó 2/2 en cada perfil. El banco portable WSL2 pasó 22/22. Los resultados distinguen el primer fallo de cada repetición.

## Próxima puerta

Fedora 45 nativo y auditoría independiente pasaron 22/22 cada uno. Renato comunicó un recorrido físico satisfactorio y 1→0 durante bloqueo y suspensión. Dos pares Kernel-Power y dos sesiones Sleep corroboran las transiciones físicas. La traza interna se perdió tras reiniciar. La correlación causal se traslada a 05.5-A. D22, D44, D153, D154 y D158 mantienen la frontera. O12, K09, K14 y G12 general siguen REVIEW. D25 y D26 siguen abiertos. La discrepancia de visibilidad se mantiene por separado.

El [mandato 05.5](PHASE_05_05_OWNER_MANDATE.md) autoriza solo 05.5-A inicialmente. 05.5-B exige acreditar las barreras, revisión independiente de ChatGPT y autorización operativa expresa de Renato. Fase 06 queda fuera del mandato.
