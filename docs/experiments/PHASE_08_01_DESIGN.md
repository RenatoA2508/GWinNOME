# Fase 08.1 · Integrated Workspace Overview · Diseño de implementación

Incremento autorizado exclusivamente: Fase 08.1 sobre la revisión `d912b6b` (main). Decisiones aplicables: D271–D285, D22, D44, D79, D103, D137, D154, D158, D166, D168. Alcance: navegación horizontal y representación de escritorios observados dentro de `gwinnome.exe` y Activities Overview. Sin 08.2, 08.3, 08.4 ni Fase 09.

## 1. Modelo de workspaces (Core)

`core/workspace_reading.hpp` amplía `workspace::ObservedGroups`:

- `workspace::Group`: identidad lógica de presentación (`WorkspaceId` secuencial, nunca un GUID nativo fabricado), GUID nativo opcional observado, indicador de grupo activo confirmado, cobertura, conteo de miembros observados.
- `ObservedGroups::update(windows, correlated)` reconstruye grupos a partir de las lecturas del proveedor (`IVirtualDesktopManager` público, ruta existente de `platform/windows/workspaces.cpp`). El identificador lógico es estable por GUID entre observaciones. El orden horizontal de presentación (`order_`, orden de primera observación) se separa del orden nativo desconocido del mapa indexado por GUID.
- El grupo activo es aquel con un miembro `current == true`; `active_confirmed` solo cuando la publicación del proveedor está correlacionada (vigencia current/degradado con provider ready/partial).
- `Reading::membership()` conserva la pertenencia al escritorio actual confirmada aunque el GUID falte. No se infiere cantidad de escritorios ni se afirma vacío por ausencia de ventanas.
- Las contradicciones se resuelven con `check_coherence` (marcado `inconsistent`), incertidumbre explícita, sin deducciones optimistas.

`core/state.hpp`/`core/state.cpp`: `Snapshot` publica `groups` (vector de `workspace::Group` en orden horizontal) y `active_group` (grupo activo confirmado, cuando la observación lo permite). `publish()` los lleva de `State::groups_`; `workspace_result()` actualiza `groups_` pasando `result.available` como correlación. Un único escritor lógico, snapshots inmutables, resultados asíncronos correlacionados. Límites existentes de inventario (1024), solicitudes y proveedor (128) sin cambios.

## 2. Activities Overview — selector horizontal de grupos (`ui/activities_overview/`)

`overview_model.hpp/cpp`:

- `GroupView`: id lógico, activo (observado y confirmado), selección local, conteo de miembros, cobertura completa.
- `Card.workspace`: grupo observado de la ventana (puede faltar).
- `Model::project_groups(snapshot)` construye la lista de grupos por superficie a partir de `Snapshot.groups` y las tarjetas proyectadas; selecciona el grupo activo del snapshot y mantiene `selected_group_` (selección local, un único modelo global entre monitores).
- `Model::groups(surface)`, `Model::select_group(id, generation)`, `Model::selected_group()`, `Model::active_group()`, `Model::group_count(surface)`.
- La selección de tarjeta se limita conceptualmente al grupo abierto; la habilitación interactiva se evalúa en el host al distribuir (ver abajo).
- Tarjetas de escritorios ajenos (`Desktop::other`) se representan como tarjetas estáticas (no seleccionables en la distribución del host) solo cuando su pertenencia está acreditada por la observación correlacionada. Ventanas cloaked/restringidas: sin habilitación indiscriminada (filtro existente de `eligible()` y `previews::eligible` se conserva; proyección conservadora).

`overview_host.hpp/cpp`:

- Tira horizontal de botones nativos (uno por grupo observado, en orden de presentación): label bilingüe `Escritorio N / Desktop N` con marcadores `· Activo / · Active` (grupo activo confirmado) y `· Selección / · Selection` (selección local). Nombre accesible = texto del botón (ES/EN).
- Teclado: con el foco en un botón de grupo, Left/Right mueven entre botones de la tira; Enter/Space selecciona el grupo. Ratón: clic en el botón lo selecciona.
- Distribución: la tira se sitúa sobre el área de tarjetas (30 DIP de alto, ancho adaptativo); el área de tarjetas comienza debajo. Las tarjetas de otros grupos son estáticas: `EnableWindow(FALSE)` cuando `selected_group_` está establecido y la tarjeta no pertenece a él; el foco se reubica en Salir si se deshabilita la tarjeta con foco.
- Escape, cierre y F5 conservados sin cambios; F5 invalida y solicita republicación al Core (ruta existente).
- Coordinación: `OverviewController::select_group(id)` actualiza el modelo único y distribuye a todos los hosts (`sync_groups` + `relayout`), por lo que la selección de grupo es coherente entre monitores.
- Application Grid, búsqueda, favoritos y Dash se conservan sin modificación (`begin_overview`, `sync_dash`, ruta de aplicaciones intacta).

## 3. Límites de autoridad (D283, D281)

No se usa `MoveWindowToDesktop`, `IVirtualDesktopManagerInternal`, APIs privadas de escritorio, el Registro como fuente de topología, inyección de DLL, hooks globales nuevos, entrada sintética para cambiar escritorios ni automatización de Task View. No hay nuevas operaciones sobre ventanas externas. No se amplía la autoridad de DWM Thumbnails ni se habilita WGC. La retirada de superficies y previews ante barreras existentes se conserva (D148, ADR 0005). Usuario estándar, Nivel 1, Explorer y DWM activos.

## 4. Reconciliación (D282)

Se reutilizan eventos nativos (WinEvent OUTOFCONTEXT), invalidación, publicaciones del Core y el proveedor STA existente (`platform/windows/workspaces.cpp`, plazo de 2 s, cuarentena por timeout). Los cambios voluntarios del propietario en Task View (cambio de escritorio, movimiento de ventanas, creación y eliminación de escritorios de prueba vacíos) se reflejan cuando la observación lo permite; no hay suscripción completa a topología nativa. Publicación obsoleta, parcial o en cuarentena: se informa su estado en la UI y se conserva función local, F5, cierre y recuperación. No se bloquea la interfaz esperando COM ni se introduce polling permanente.

## 5. Navegación visual sin efecto sobre Windows (D279)

La navegación horizontal de 08.1 es selección visual sobre la representación observada; no cambia el escritorio de Windows real.

## 6. Compilación y pruebas

Stack sin cambios: C++20, MSVC x64 / GCC, Win32, Windows SDK, CMake y CTest, sin dependencias externas nuevas. No hay archivos de construcción nuevos (se reutilizan `core`, `ui/activities_overview`, `app`, `tests`). Pruebas portables nuevas: `core.groups` (modelo de grupos) y `overview.groups` (modelo de Overview). Matriz dirigida WM01–WM10 en `PHASE_08_01_VALIDATION.md`; recorrido físico compacto en `PHASE_08_01_MANUAL.md`.

## 7. Documentación asociada

- `docs/experiments/PHASE_08_01_OWNER_APPROVAL.md`: D271–D285 aprobadas.
- `docs/experiments/PHASE_08_01_OWNER_MANDATE.md`: mandato formalizado.
- `docs/experiments/PHASE_08_01_VALIDATION.md`: protocolo, matriz WM01–WM10 y resultados.
- `docs/experiments/PHASE_08_01_MANUAL.md`: guía física compacta G16.
- `docs/experiments/GWinNOME-FASE-08-01-HANDOFF.md`: handoff (sin cierre formal de 08.1).
- `docs/adr/0030-workspaces-integrated-overview.md`: ADR 0030, estado Proposed.
- Actualizaciones: `docs/DECISIONS.md` (D271–D285), `docs/adr/README.md` (0030), `docs/AGENT_HANDOFF.md`, `docs/PROJECT_CONTEXT.md`, `docs/ROADMAP.md`, `CHANGELOG.md`.
