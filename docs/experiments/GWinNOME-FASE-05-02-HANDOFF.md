# GWinNOME · handoff 05.2

**05.2 · Dynamic Window Previews** queda en revisión. 05.1 se consolidó como **ACCEPTED WITH LIMITATIONS** y la Fase 04 conserva su cierre. El mandato de Renato autoriza 05.2 utilizando D145–D164. La Fase 05 continúa abierta y 05.3 en adelante requieren un nuevo mandato. D22, D44, D25, D26, K09, K14, O12 y G12 general conservan su estado. ADR 0020 sigue Proposed. [Mandato](PHASE_05_OWNER_APPROVAL.md) · [Consolidación 05.1](PHASE_05_01_VALIDATION.md) · [ADR 0020](../adr/0020-activities-overview.md)

Partida local y en GitHub `b92536eb30c020c40106a652bebaae58a093d7a0`, comprobada en HEAD, main, origin/main y refs/heads/main con índice y árbol inicialmente limpios. Los cinco commits 05.1 ya estaban publicados por el propietario. Los commits de 05.2 son locales en main. Sigue pendiente la discrepancia de visibilidad.

`gwinnome.exe --experimental-dwm-previews` habilita el transporte solo para fuentes vigentes con afinidad conocida. Se exige primer plano y la apertura tiene una duración máxima de 60 s. El arranque ordinario, modo seguro y renderer Win32 forzado conservan placeholders. La interfaz coordina relaciones con el layout, una sola ventana de destino, y las rutas de revocación existentes. Un fallo persistente retira el destino propio y conserva la incertidumbre en diagnóstico. La selección sigue siendo local. [Diseño](PHASE_05_DESIGN.md#052--límite-de-integración)

| Área | Archivos |
|---|---|
| Nuevos contratos y adaptador | `core/preview_policy.hpp`, `platform/windows/previews/source_resolver.*`, `platform/windows/previews/dwm_thumbnail.*` |
| Integración | `app/main.cpp`, `core/state.*`, `platform/windows/observation.cpp`, su CMake y `ui/activities_overview/overview_host.*`, `overview_model.*` |
| Pruebas | `tests/unit/overview_tests.cpp`, `tests/windows/inspector_tests.cpp` y el registro CTest |
| Expediente | Protocolo, resultados, matriz, guía y handoff 05.2. Aceptación limitada y resultados de 05.1. Índices, ADR 0020 y documentación transversal. |

`git diff --name-status b92536e..HEAD` muestra la lista exacta. Integración `6fe9af4`, revalidación `65cec25` y medición `043de1f`. Windows Release y Debug obtuvieron 26/26 casos cada uno en dos particiones. WSL2 obtuvo 16/16 casos portables. Se reutilizaron la política conservadora de afinidad, el ajuste de aspecto y el modelo de propiedad/retiro de 01A/02, así como el Core, la navegación, el layout y el renderer de 05.1. [Pruebas ejecutadas y recursos](PHASE_05_02_RESULTS.md) · [Matriz](PHASE_05_02_VALIDATION.md) · [Recorrido G16](PHASE_05_02_MANUAL.md)

Para la siguiente puerta, corroborar imagen y capas con el contador sintético, retirada en transiciones físicas permitidas, DPI y aplicaciones elegibles. Añadir Fedora 45 nativo para el nuevo contrato y revisar O12 y la atribución de costes. El opt-in permanece mientras estos oráculos estén abiertos. La auditoría y la aceptación de 05.2 preceden a una eventual autorización de 05.3.
