# GWinNOME · handoff 05.3

**05.3 · Multi-Monitor Activities Overview** queda [ACCEPTED WITH LIMITATIONS](PHASE_05_03_CLOSURE.md) tras auditoría independiente y aprobación expresa de Renato. **05.2 · ACCEPTED WITH LIMITATIONS** se formalizó antes de modificar producción. [Cierre](PHASE_05_02_CLOSURE.md) · [Mandato](PHASE_05_OWNER_APPROVAL.md#aceptación-de-052-y-mandato-independiente-para-053) · [Guía G16 y Fedora nativo](PHASE_05_03_MANUAL.md).

El punto de partida `41a9e6b0eca590b7be12eac2bb520d2f0565a6af` coincidía en HEAD, main, origin/main y refs/heads/main en GitHub. Árbol e índice estaban limpios. `cb58b95` contiene solo el cierre 05.2 y el mandato. `cdc05b1` integra 05.3 y su validación dirigida. Los commits son locales en main. La discrepancia de visibilidad queda pendiente de resolución independiente.

## Ejecutable y comportamiento

Compilación Release en `out/overview053/app/Release/gwinnome.exe`. Usa Actividades desde el Inspector o `gwinnome.exe --overview`. Cada host usa el área de trabajo del monitor observado y un layout en DIP. Una única sesión mantiene la selección local. Las ventanas con monitor sin acreditar se etiquetan en la superficie de apertura. Las flechas comparan coordenadas físicas de escritorio y el foco puede cambiar entre superficies propias. Escape y las barreras existentes retiran el conjunto. `--safe-mode` y recuperación independiente por PID conservan sus rutas.

`--experimental-dwm-previews` conserva el destino propio en primer plano, la retirada antes de transferir, el plazo compartido de 60 s y un máximo de 20 relaciones incluyendo las inciertas. Los otros hosts conservan placeholders. Las fuentes se revalidan por identidad, afinidad, frescura y sesión. La selección carece de autoridad sobre aplicaciones reales. [Diseño y fuentes](PHASE_05_DESIGN.md#053--coordinación-en-el-hilo-de-interfaz) · [ADR 0020 Proposed](../adr/0020-activities-overview.md).

## Inventario por área

| Área | Archivos |
|---|---|
| Coordinación y presentación | `ui/activities_overview/overview_controller.*`, `overview_host.*`, `overview_model.*`, `overview_layout.*` |
| Contratos y proveedor | `core/state.hpp`, `core/preview_policy.hpp`, `platform/windows/previews/dwm_thumbnail.*` |
| Integración y diagnóstico | `app/main.cpp`, `app/CMakeLists.txt` |
| Pruebas | `tests/CMakeLists.txt`, `tests/unit/overview_tests.cpp`, `tests/windows/inspector_tests.cpp` |
| Expediente e índices | Cierre 05.2, mandato, diseño, protocolo, guía, matriz, resultados y handoff 05.3. Actualizaciones de contexto, roadmap, archivos de entrada, ADR 0020 y documentación transversal. |

`git diff --name-status 41a9e6b..HEAD` lista cada ruta del encargo. `git diff --name-status cb58b95..HEAD` lista 05.3.

## Próxima puerta

En la G16, Debug pasó 30/30. Release pasó 29/30 y 1/1 en la repetición dirigida por denegación de primer plano. Ambos perfiles probaron dos superficies Windows a 120 y 96 DPI, transferencia DWM, rollback y revocación coordinada. WSL2 con GCC 13.3 pasó 18/18 por invocación directa. Release y Debug verificaron PE x64 y manifiesto PerMonitorV2. [Resultados](PHASE_05_03_RESULTS.md).

La auditoría independiente de la revisión oficial pasó 18/18 en Debian con GCC 14.2.0. Renato comunicó 18/18 en Fedora 45 nativo y recorrido físico Windows satisfactorio. La [matriz O01–O12](PHASE_05_03_VALIDATION.md) conserva los pendientes específicos. O12, K09, K14 y G12 general siguen REVIEW. D25 y D26 siguen abiertos. El [mandato de 05.4](PHASE_05_04_OWNER_MANDATE.md) conserva D22, D44, D79, D103, D137 y D154. 05.5 y Fase 06 requieren mandatos separados.
