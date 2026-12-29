# GWinNOME · handoff 05.1

Fase 04 sigue cerrada **ACCEPTED WITH LIMITATIONS**. Fase 05 tiene diseño aprobado D139–D164. La entrega inicial de 05.1 se remitió a revisión de ChatGPT y Renato bajo su propio mandato. [Mandato](PHASE_05_OWNER_APPROVAL.md) · [Diseño](PHASE_05_DESIGN.md) · [ADR 0020 Proposed](../adr/0020-activities-overview.md)

Arrancar en `main` y verificar HEAD, índice y árbol. El punto de partida de 05.1 fue `4d00262e50a5ef8b85cac3f4029d68c9b4b0f897`. El host quedó integrado en `7a737069853c312c29e1a97b7c95a51ba592c7fc`. El control de rendimiento amplió la prueba en `6b9045252797c028986e8e1dedb68ec9a47b3ed3`. GitHub seguía público según D12. La intención de desarrollo privado requiere decisión independiente. Los commits de 05.1 fueron locales en la entrega inicial.

El módulo portable está en `ui/activities_overview`. Consume `Snapshot`, preserva un token compatible y mantiene geometría y selección de presentación en `Model`. `layout` y `navigate` trabajan en DIP. `OverviewHost` materializa los rectángulos con controles propios Win32, usa `workspace::Cards` y aplica la paleta del sistema cuando entra en fallback. `App` vincula sesión, topología, modo seguro y refresco existentes. `--overview` consume una intención inicial única. La entrada convencional queda en el Inspector.

[Resultados](PHASE_05_01_RESULTS.md) · [Matriz dirigida](PHASE_05_01_VALIDATION.md) · [Guía G16 y Fedora](PHASE_05_01_MANUAL.md). Las pruebas Windows se realizaron automáticamente en la G16. La comprobación física y la prueba Fedora 45 nativa se incorporaron posteriormente en la puerta descrita abajo. Cerrar el Overview es independiente del retorno físico de COM. Para el cierre del proceso se conserva la recuperación en Administrador de tareas por PID de la instancia. D22, D44 y G12 general siguen vigentes. D25, D26, K09 y K14 conservan su estado.

El recorrido del propietario y la auditoría independiente se consolidaron en la puerta posterior. 05.2 exige su mandato separado. Su diseño prevé DWM Thumbnails, resolvedor observacional, elegibilidad, protección, límite de 20 relaciones, retirada y un protocolo previo para esos subcasos. La política y el renderer de producción general siguen sujetos a sus propios ADR.

## Inventario y revisión

| Área | Archivos |
|---|---|
| Nuevos módulos | `ui/activities_overview/CMakeLists.txt`, `overview_model.cpp/.hpp`, `overview_layout.cpp/.hpp`, `overview_host.cpp/.hpp` |
| Integración existente | `CMakeLists.txt`, `app/CMakeLists.txt`, `app/main.cpp`, `ui/rendering/cards.cpp/.hpp`, `ui/session_inspector/inspector.cpp/.hpp` |
| Pruebas | Nuevo `tests/unit/overview_tests.cpp`. Ampliados `tests/CMakeLists.txt` y `tests/windows/inspector_tests.cpp`. |
| Expediente | Nuevo ADR 0020, mandato, diseño, protocolo, resultados, matriz, guía y este handoff. Actualizados AGENTS, README, CHANGELOG y los índices y documentos técnicos referenciados. |

`git diff --name-status 4d00262..HEAD` reproduce la lista completa. Los documentos históricos de cierre y los originales de evidencia conservan sus revisiones.

## Puerta posterior

05.1 queda **ACCEPTED WITH LIMITATIONS** tras el informe físico satisfactorio de Renato, su Fedora 45 nativo 15/15 y la auditoría independiente 15/15 en Linux. Los cinco commits ya están en la referencia oficial. Se mantiene O12 en REVIEW. El [mandato del propietario](PHASE_05_OWNER_APPROVAL.md#aceptación-de-051-y-mandato-independiente-para-052) autoriza avanzar exclusivamente a 05.2.
