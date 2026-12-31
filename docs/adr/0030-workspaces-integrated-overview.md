# ADR 0030 · Workspaces integrados en Activities Overview

**Status:** Proposed · requiere aprobación explícita del propietario (D285 formaliza el alcance de 08.1 bajo D271–D285).

## Context and alternatives

Fase 05 entrega Activities Overview con ventanas observadas del escritorio actual (placeholder/DWM controlado). Fase 03 y 04 acreditan la observación pública de pertenencia a escritorios (`IVirtualDesktopManager`: `GetWindowDesktopId`, `IsWindowOnCurrentVirtualDesktop`) con identidad lógica propia, incertidumbre explícita y generaciones. Fase 07 entrega Top Bar, Dash y AppBar sin tocar el modelo de escritorios. Falta una representación integrada y observable de varios escritorios dentro de Activities Overview: navegación horizontal por grupo de escritorio, distinción entre grupo activo (observado) y selección local (de interfaz), y tarjetas de ventanas de otros escritorios cuando la pertenencia esté suficientemente acreditada.

Alternativas:
- A: no hacer nada (08.1 no implementado; el Overview sigue mostrando solo el escritorio actual).
- B: backend propio de escritorios con creación/cambio/movimiento (requiere `IVirtualDesktopManagerInternal` y APIs privadas; bloqueado por D283 y fuera del alcance de Nivel 1).
- C (aceptado para 08.1): representación observacional y de solo lectura de los escritorios observados, dentro del ejecutable integrado y el Overview existente, sin autoridad sobre escritorios reales.

## Accepted decision (Proposed)

Implementar Fase 08.1 — Integrated Workspace Overview como incremento integrado de `gwinnome.exe`:

1. Extensión mínima del modelo de workspaces en Core (`core/workspace_reading.hpp`, `core/state.*`): grupos lógicos con identidad secuencial, pertenencia nativa observada, grupo activo confirmado, orden horizontal de presentación, vigencia, generaciones, cobertura parcial y estados desconocido/restringido/contradictorio/obsoleto. Publicación en snapshots inmutables del Core.
2. Selector horizontal de grupos en Activities Overview (`ui/activities_overview/`): tira de botones nativos por grupo, navegación de puntero y teclado, grupo activo vs selección local, ventanas de los grupos observados, tarjetas estáticas de otros escritorios solo con pertenencia acreditada, indicadores de minimizadas e inciertos, ES/EN, foco visible, nombres accesibles, Escape/cierre/F5, modelo global único entre monitores, conservación de Grid/búsqueda/favoritos/Dash.
3. Reconciliación mediante eventos nativos, invalidación, publicaciones del Core y proveedor STA existente; validación voluntaria vía Task View; sin suscripción completa de topología; sin polling permanente; sin bloqueo de la interfaz esperando COM.
4. Límites estrictos D283: no `MoveWindowToDesktop`, ni `IVirtualDesktopManagerInternal`, ni APIs privadas de escritorio, ni Registro como fuente de topología, ni DLL inyección, ni hooks globales, ni entrada sintética, ni automatización de Task View, ni nuevas operaciones sobre ventanas externas. Sin ampliar autoridad de DWM Thumbnails ni WGC (D281).

## Consequences and risks

- La navegación horizontal es selección visual sobre la representación observada; no cambia el escritorio de Windows real (D279).
- El inventario de escritorios es parcial: no se infiere la cantidad real de escritorios ni se afirma vacío por ausencia de ventanas (D275).
- Las pertenencias pueden quedar obsoletas, parciales o en cuarentena; la UI informa el estado y conserva F5, cierre y recuperación (D282).
- No hay compilación ni validación física en esta sesión por ausencia de toolchain MSVC/GCC en el entorno de implementación; Windows Release/Debug y el recorrido físico G16 quedan pendientes de Renato (D284).

## References

- [Mandato 08.1](../experiments/PHASE_08_01_OWNER_MANDATE.md) · [Diseño 08.1](../experiments/PHASE_08_01_DESIGN.md) · [Validación WM01–WM10](../experiments/PHASE_08_01_VALIDATION.md) · [Decisiones D271–D285](../DECISIONS.md#081--integrated-workspace-overview)
- [ADR 0006](0006-workspaces.md) · [ADR 0019](0019-core-integration.md) · [ADR 0020](0020-activities-overview.md) · [ADR 0029](0029-integrated-appbar-and-native-tray.md)
- `core/workspace_reading.hpp` · `core/state.hpp` · `core/state.cpp` · `ui/activities_overview/overview_model.*` · `ui/activities_overview/overview_host.*` · `ui/activities_overview/overview_controller.*` · `platform/windows/workspaces.*` · `platform/windows/observation.cpp`
