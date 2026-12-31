# Fase 08.1 · Mandato del propietario — Integrated Workspace Overview

GWinNOME — Mandato de implementación 08.1. Repositorio oficial: https://github.com/RenatoA2508/GWinNOME. Revisión remota comprobada: `d912b6ba8779bfbec5178de9327b799e1ff1daba` (main, sincronizada con `origin/main`).

**Precondición verificada:** Renato aprobó expresamente y sin modificaciones las decisiones D271–D285 y autorizó la implementación, compilación, validación y documentación exclusivamente de Fase 08.1. Este mandato entra en vigor con esa aprobación.

## 1. Reconstrucción del contexto

Aplicar AGENTS.md y docs/AGENT_HANDOFF.md. Verificar raíz, remoto oficial, rama main, HEAD, origin/main, punta remota, índice y árbol de trabajo, ausencia de cambios locales ajenos, cierre formal de Fase 07 y D270, y aprobación expresa del presente mandato. Consultar PROJECT_CONTEXT.md, ROADMAP.md, DECISIONS.md, DEVELOPMENT_STANDARDS.md, EVIDENCE_POLICY.md, WORKSPACE_MANAGER.md, ARCHITECTURE.md, DESIGN_SYSTEM.md, RISKS.md y los cierres de las fases 03–07. Consultar ADR 0006, 0010, 0019, 0020, 0028 y 0029 respetando sus alcances de aceptación. HEAD coincide con la revisión de planificación (`d912b6b`), por tanto el mandato aplica sin revisión de diff.

## 2. Objetivo

Implementar un gestor integrado de espacios de trabajo observados dentro de gwinnome.exe y Activities Overview. El incremento entrega navegación horizontal, representación de ventanas agrupadas por escritorio observado, selección local, reconciliación con Windows y coordinación multimonitor. No presentar una simulación como gestión operativa real. Aplicar las decisiones D271–D285, formalmente aprobadas.

## 3. Arquitectura

C++20, Win32, Direct2D/DirectWrite, Windows SDK, CMake y CTest, sin dependencias externas nuevas. Reutilizar core/state.hpp y core/state.cpp; core/workspace_reading.hpp; platform/windows/workspaces.hpp y workspaces.cpp; platform/windows/observation.cpp; ui/activities_overview/overview_model.*, overview_controller.*, overview_host.* y overview_layout.*; el coordinador multimonitor y los mecanismos existentes de revocación; los modelos y pruebas de experiments/03; los mecanismos existentes de diagnóstico y recuperación. Un único escritor lógico, snapshots inmutables y resultados asíncronos correlacionados. No crear un inventario paralelo, un nuevo laboratorio ni una aplicación independiente.

## 4. Modelo de workspaces (D271–D275)

Ampliación mínima para representar: identidad lógica del grupo; pertenencia nativa observada; grupo activo confirmado, cuando sea posible; selección local; orden horizontal de presentación; vigencia y generaciones; cobertura parcial; estados desconocidos, restringidos, contradictorios y obsoletos; capacidades y autoridad. Separar el orden de presentación del orden nativo desconocido. No deducir la cantidad real de escritorios ni afirmar que un escritorio está vacío por ausencia de ventanas observadas. No fabricar GUID ni escritorios reales. Conservar pertenencia actual confirmada aunque el GUID esté ausente. Resolver contradicciones mediante incertidumbre explícita. Conservar los límites existentes de inventario, solicitudes y proveedor.

## 5. Integración de Activities Overview (D276–D281)

Selector horizontal de grupos de espacios de trabajo observados con navegación mediante puntero y teclado; diferenciación de grupo activo y selección local; representación de ventanas de los grupos observados; tarjetas estáticas para ventanas de otros escritorios cuando su pertenencia esté suficientemente acreditada; indicadores de ventanas minimizadas y estados inciertos; ES/EN, foco visible y nombres accesibles; Escape, cierre y F5; coordinación de un único modelo global entre monitores; conservación de Application Grid, búsqueda, favoritos y Dash. Revisar el filtro que excluye ventanas cloaked e introducir una proyección separada y conservadora de pertenencia a otros escritorios, sin habilitar indiscriminadamente ventanas ocultas o restringidas. No ampliar la autoridad de DWM Thumbnails; no habilitar WGC. Conservar la retirada de superficies y previews ante las barreras existentes. La navegación horizontal de 08.1 es una selección visual; no representa un cambio efectivo del escritorio de Windows.

## 6. Reconciliación (D282)

Reutilizar eventos nativos, invalidación, publicaciones del Core y proveedor STA existente. Validar cambios voluntarios del propietario mediante Task View: cambio de escritorio, movimiento de ventanas, creación de escritorios y eliminación de escritorios de prueba vacíos. GWinNOME debe actualizar la representación cuando la observación lo permita. Sin garantizar suscripción completa a topología nativa. Si la publicación queda obsoleta, parcial o en cuarentena, informar su estado y mantener función local, F5, cierre y recuperación. No bloquear la interfaz esperando COM. No introducir polling permanente.

## 7. Límites estrictos (D283)

Mantener D22, D44, D154, D158, D166, D168 y las demás decisiones vigentes. No utilizar MoveWindowToDesktop, IVirtualDesktopManagerInternal, APIs privadas de escritorios, el Registro de Windows como fuente autoritativa de topología, inyección de DLL, hooks globales nuevos, entrada sintética para cambiar escritorios ni automatización de Task View. No activar, trasladar, minimizar, ocultar, restaurar ni cerrar ventanas externas de forma nueva. No ampliar excepciones existentes. No modificar la autoridad de lanzamiento de 06.2 ni el AppBar de 07.2. Usuario estándar, Nivel 1, Explorer y DWM. No implementar 08.2, 08.3, 08.4 ni Fase 09.

## 8. Validación dirigida (D284)

Matriz WM01–WM10: pertenencia, agrupación y GUID ausentes; contradicciones, degradación y resultados obsoletos; navegación local y conservación de selección; ventanas de otros escritorios y filtros conservadores; reconciliación mediante cambios voluntarios de Task View; multimonitor y topología; fallo y cuarentena del proveedor; autoridad bloqueada y seguridad; regresiones de funcionalidades integradas 05–07; ES/EN, accesibilidad y métricas de respuesta. Pruebas dirigidas Windows Release y Debug y pruebas portables con GCC, indicando si corresponden a WSL2 o Fedora nativo. Preservar fallos históricos, SKIP, REVIEW y NOT MEASURED. Un único recorrido físico compacto para Renato en GWinLab/G16. No repetir campañas completas de Fase 03, 04 ni fases anteriores salvo necesidad demostrada. Medir costes añadidos cuando sean atribuibles, con línea base comparable. No afirmar conformidad de rendimiento, accesibilidad, recuperación o compatibilidad sin evidencia.

## 9. Documentación (D285)

Decisiones D271–D285; PHASE_08_01_OWNER_MANDATE.md; PHASE_08_01_DESIGN.md; ADR 0030 en estado Proposed; protocolo, resultados y matriz WM01–WM10; guía física compacta; handoff de 08.1. Actualizar AGENT_HANDOFF.md, PROJECT_CONTEXT.md, ROADMAP.md, DECISIONS.md, CHANGELOG.md e índice de ADR según corresponda. Corregir referencias históricas susceptibles de interpretarse como estado vigente, conservando antecedentes. Aplicar EVIDENCE_POLICY.md. Mantener originales privados, contenidos sensibles y datos de ventanas fuera de Git.

## 10. Entrega

1. Revisión base utilizada (`d912b6b`). 2. Arquitectura implementada y cambios por archivo. 3. Funcionalidades realmente operativas. 4. Funcionalidades bloqueadas o fuera del alcance. 5. Matriz de pruebas con resultados reales (o estado de ejecución cuando el entorno de esta sesión no lo permita). 6. Regresiones y limitaciones. 7. Métricas y revisión probada. 8. Instrucciones para el recorrido físico. 9. Evidencias y huellas SHA-256 pertinentes. 10. Riesgos pendientes y recomendación técnica.

Commits locales descriptivos exclusivamente en main, preservando cambios ajenos al mandato. Sin push, sin ramas, sin releases. Al finalizar, detenerse en REVIEW, a la espera de la auditoría independiente de ChatGPT y la aceptación expresa de Renato. No cerrar formalmente 08.1 ni comenzar 08.2 sin autorización expresa.
