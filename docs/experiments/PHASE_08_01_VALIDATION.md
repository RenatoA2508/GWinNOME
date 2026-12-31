# Fase 08.1 · Validación dirigida — matriz WM01–WM10

Incremento: Fase 08.1 — Integrated Workspace Overview sobre la revisión `d912b6ba8779bfbec5178de9327b799e1ff1daba` (main). Decisiones: D271–D285 (en particular D284), D22, D44, D79, D103, D137. Protocolo proporcionado a Renato para ejecución y revisión.

## Entornos de ejecución

Esta sesión de implementación no dispone de toolchain C++ (MSVC v143, CMake/CTest ni GCC) en el entorno de trabajo, por tanto **ninguna prueba de esta matriz se ha ejecutado aún**. Los resultados se registran como pendientes de ejecución y se cumplimentarán por Renato en las condiciones de cada caso, conservando evidencias originales (revisión, entorno, oráculo, código de salida, huellas SHA-256 de artefactos) de acuerdo con EVIDENCE_POLICY.md.

- **Windows 11 x86-64 (G16), Release y Debug:** VS 2022 Build Tools, MSVC v143, Windows SDK 10.0.26100.0, CMake/CTest ≥ 3.21 (per WINDOWS_DEVELOPMENT.md y scripts/Enter-GWinNOMEDev.ps1). Preset `windows-x64-release`; Debug mediante `cmake --build ... --config Debug`.
- **Portable (GCC):** lógica portable de Core y Overview (state_tests, overview_tests) compilable con GCC C++20 en Fedora nativo o WSL2 Ubuntu, indicando el entorno de cada ejecución. Las pruebas que requieren Win32/DWM (workspaces, observation) son propias de Windows y no son portables.

Estados de resultado por EVIDENCE_POLICY.md: PASS, FAIL, REVIEW, PASS WITH LIMITATIONS, NOT MEASURED. Fallos históricos, SKIP, REVIEW y NOT MEASURED de fases anteriores se preservan sin modificaciones.

## Matriz WM01–WM10

| Prueba | Objetivo y oráculo | Entorno | Resultado |
|--------|--------------------|---------|-----------|
| WM01 · Pertenencia, agrupación y GUID ausente | Abrir Overview con ventanas de dos escritorios observadas. Oráculo: los grupos observados aparecen en la tira horizontal con identidad lógica estable; las ventanas con pertenencia al escritorio actual conservan la indicación aunque falte GUID; no se fabrican GUID ni se afirma escritorio vacío por ausencia de ventanas. | Windows Release y Debug; portable `overview.groups` | Pendiente |
| WM02 · Contradicciones, degradación y obsoletos | Forzar observaciones contradictorias (misma ventana en dos escritorios), publicación parcial y proveedor en cuarentena. Oráculo: `Desktop::inconsistent` / `Desktop::restricted` / `Desktop::stale` representados explícitamente; la UI informa el estado; F5, cierre y recuperación funcionan. | Windows Release y Debug | Pendiente |
| WM03 · Navegación local y conservación de selección | Navegar grupos con teclado (Left/Right sobre la tira) y ratón; seleccionar ventana dentro del grupo. Oráculo: el grupo activo (observado) y la selección local (de interfaz) se diferencian visiblemente; la selección local se conserva entre actualizaciones de snapshot mientras la identidad siga vigente. | Windows Release y Debug; portable `overview.groups` | Pendiente |
| WM04 · Ventanas de otros escritorios y filtro conservador | Abrir un grupo no activo con pertenencia acreditada. Oráculo: sus ventanas aparecen como tarjetas estáticas (no seleccionables) sin habilitar ventanas cloaked ni restringidas; el filtro de cloaked existente no se relaja. | Windows Release y Debug | Pendiente |
| WM05 · Reconciliación mediante Task View | Renato realiza cambios voluntarios en Task View: cambio de escritorio, movimiento de ventanas entre escritorios, creación de escritorio y eliminación de escritorio de prueba vacío. Oráculo: GWinNOME actualiza la representación cuando la observación lo permite; sin suscripción completa a topología nativa; sin bloqueo de UI esperando COM. | Windows Release y Debug, sesión interactiva estándar del propietario | Pendiente |
| WM06 · Multimonitor y topología | Overview en dos monitores con DPI mixto y coordenadas negativas. Oráculo: un único modelo global entre monitores; la tira de grupos es coherente en todos los hosts; cambio de DPI/topología revoca y reabre por la ruta existente. | Windows Release y Debug, dos monitores | Pendiente |
| WM07 · Fallo y cuarentena del proveedor | Forzar fallo del proveedor de escritorios (`E_FAIL` / lenta) y timeout. Oráculo: proveedor pasa a `unavailable`/`quarantined`; la UI informa el estado; función local, F5, cierre y recuperación disponibles; no hay polling permanente. | Windows Release y Debug | Pendiente |
| WM08 · Autoridad bloqueada y seguridad | Intento de rutas prohibidas: `MoveWindowToDesktop`, `IVirtualDesktopManagerInternal`, APIs privadas de escritorio, Registro de topología, DLL, hooks globales, entrada sintética para escritorios, automatización de Task View, operaciones nuevas sobre ventanas externas. Oráculo: todas bloqueadas o ausentes del código (inspección de diff, rutas e imports); D22, D44, D154, D158, D166, D168 vigentes; usuario estándar, Nivel 1, Explorer y DWM. | Windows Release; inspección de código | Pendiente |
| WM09 · Regresiones 05–07 | Ejecutar el conjunto dirigido de regresiones de Overview, Grid, búsqueda, favoritos, Dash, Top Bar y AppBar del incremento sobre la revisión base. Oráculo: sin regresiones respecto a la revisión `d912b6b` en las capacidades acreditadas 05–07. | Windows Release y Debug | Pendiente |
| WM10 · ES/EN, accesibilidad y métricas de respuesta | Cambiar idioma ES/EN en Overview. Oráculo: rótulos bilingües en tira de grupos, tarjetas y estado; foco visible; nombres accesibles de botones de grupo y tarjetas; métricas de proyección/distribución registradas sin degradación atribuida al incremento (línea base comparable de 05–07). | Windows Release y Debug | Pendiente |

## Compilación y regresiones

No se repiten campañas completas de Fase 03, 04 ni anteriores (D284, D103). Se ejecutan las pruebas dirigidas del incremento y las pruebas de regresión dirigidas de 05–07 sobre la revisión base. Los costes añadidos se miden solo cuando sean atribuibles, con una línea base comparable.

## Dictamen

Registrado tras la ejecución: resultados por caso, entorno, revisión probada, regresiones y limitaciones. Sin afirmar conformidad de rendimiento, accesibilidad, recuperación o compatibilidad sin evidencia. El dictamen definitivo corresponde a la auditoría independiente de ChatGPT y a la aceptación expresa de Renato (REVIEW).
