# GWinNOME · Handoff de Fase 08.1 (sin cierre formal)

## Estado

**Fase 08.1 — Integrated Workspace Overview: implementada y comprometida localmente en `main`, en espera de REVIEW.**

La Fase 07 permanece cerrada como ACCEPTED WITH LIMITATIONS (D267–D269). D270 (análisis, diseño y planificación de Fase 08) queda cumplida por este incremento. Renato aprobó expresamente y sin modificaciones las decisiones D271–D285 y autorizó exclusivamente la implementación, compilación, validación y documentación de Fase 08.1 sobre `main`.

**No se ha cerrado formalmente 08.1 ni se ha iniciado 08.2, 08.3, 08.4 ni Fase 09.** La siguiente puerta es la auditoría independiente de ChatGPT y la aceptación expresa de Renato; únicamente entonces puede considerarse el cierre de 08.1.

## Revisión de base

`d912b6ba8779bfbec5178de9327b799e1ff1daba` (main), sincronizada con `origin/main` verificada mediante `git ls-remote origin refs/heads/main`. Árbol de trabajo limpio al inicio de la sesión de implementación; sin cambios locales ajenos al mandato.

## Qué se entregó

- Código: modelo de workspaces en Core (`core/workspace_reading.hpp`, `core/state.hpp`, `core/state.cpp`), selector horizontal de grupos en Activities Overview (`ui/activities_overview/overview_model.*`, `overview_host.*`, `overview_controller.*`), diagnóstico de grupos en `app/main.cpp`, y pruebas portables `core.groups` y `overview.groups` (`tests/unit/state_tests.cpp`, `tests/unit/overview_tests.cpp`, `tests/CMakeLists.txt`).
- Documentación: `PHASE_08_01_OWNER_APPROVAL.md` (D271–D285), `PHASE_08_01_OWNER_MANDATE.md`, `PHASE_08_01_DESIGN.md`, `PHASE_08_01_VALIDATION.md` (matriz WM01–WM10), `PHASE_08_01_MANUAL.md` (recorrido físico compacto G16), `ADR 0030` (Proposed), actualización de `DECISIONS.md`, `adr/README.md`, `AGENT_HANDOFF.md`, `PROJECT_CONTEXT.md`, `ROADMAP.md` y `CHANGELOG.md`.
- No hay archivos de construcción nuevos ni dependencias externas nuevas (C++20, Win32, Direct2D/DirectWrite, Windows SDK, CMake/CTest).

## Límites y restricciones vigentes

D22, D44, D79, D103, D137, D154, D158, D166, D168 y las demás decisiones vigentes conservan su alcance. En particular: no `MoveWindowToDesktop`, no `IVirtualDesktopManagerInternal`, no APIs privadas de escritorio, no Registro como fuente de topología, no inyección de DLL, no hooks globales nuevos, no entrada sintética para cambiar escritorios, no automatización de Task View, no nuevas operaciones sobre ventanas externas, no ampliar la autoridad de DWM Thumbnails ni habilitar WGC, usuario estándar, Nivel 1, Explorer y DWM activos. No se modifica la autoridad de lanzamiento de 06.2 ni el AppBar de 07.2.

## Riesgos residuales

- Inventario parcial de escritorios: depende de las consultas públicas de Windows; no se infiere cantidad real de escritorios ni se afirma vacío por ausencia de ventanas.
- Publicación obsoleta, parcial o en cuarentena: la UI informa el estado y conserva función local, F5, cierre y recuperación.
- **Validación física pendiente:** esta sesión no dispone de toolchain C++ (MSVC/GCC/CMake). Las pruebas dirigidas Windows Release y Debug, las pruebas portables con GCC y el recorrido físico de la G16 quedan pendientes de ejecución por Renato (matriz WM01–WM10 en `PHASE_08_01_VALIDATION.md`; guía en `PHASE_08_01_MANUAL.md`). Sin evidencia no se afirma conformidad.

## Próxima puerta

1. Ejecutar la validación dirigida WM01–WM10 (Windows Release/Debug, portable GCC, registro de entornos y resultados).
2. Recorrido físico compacto del propietario en G16 conforme a `PHASE_08_01_MANUAL.md`.
3. Auditoría independiente de ChatGPT sobre la revisión comprometida.
4. Aceptación expresa de Renato.
5. Solo entonces: cierre formal de 08.1, actualización del handoff y posible planificación de 08.2 (cada una bajo su propia autorización).

## Rama, commits y publicación

Trabajo exclusivamente sobre `main`, sin push, sin ramas y sin releases. Commits locales descriptivos en `main`, preservando cualquier cambio ajeno al mandato. Originales privados y datos sensibles fuera de Git (EVIDENCE_POLICY.md).
