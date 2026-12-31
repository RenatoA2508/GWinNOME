# Fase 08.1 · Recorrido físico compacto — GWinLab / G16

Recorrido para Renato (propietario), en la G16 (ASUS ROG Strix G16, Windows 11 x86-64, sesión estándar, Explorer y DWM activos, corriente alterna). Objetivo: verificar el incremento integrado 08.1 — Integrated Workspace Overview — de forma visible y verificable, sin operaciones sobre escritorios ni ventanas reales de Windows.

Duración estimada: ≈15–20 minutos. Build: Release y Debug de `gwinnome.exe` desde la revisión `d912b6b` más los commits de 08.1 en `main` (commits locales, sin push). Líneas de comando:

```
gwinnome.exe --overview --es          (español)
gwinnome.exe --overview --en          (inglés)
```

## Preparación

1. Abrir dos escritorios en Task View (Win+Tab) y crear una ventana de prueba en cada uno (por ejemplo, dos Bloc de notas), para que existan escritorios observables.
2. Lanzar `gwinnome.exe --overview --es` desde una sesión estándar, sin elevación.
3. Abrir Activities Overview (botón Activities del Inspector o `--overview` al arranque).

## Recorrido

| Paso | Acción | Observación esperada |
|------|--------|----------------------|
| 1 | Overview abierto en el monitor principal. | Se muestra la tira horizontal de grupos de escritorios observados: `Escritorio 1`, `Escritorio 2`, … en orden de presentación. El grupo del escritorio actual lleva el marcador `· Activo`. Ningún escritorio se afirma vacío por falta de ventanas; no hay GUID ni escritorios fabricados. |
| 2 | Cambiar de idioma a inglés (`--en` o conmutador del Inspector). | Los rótulos pasan a `Desktop 1`, `Desktop 2`, `· Active`. Foco visible y nombres accesibles de los botones de grupo. |
| 3 | Navegar la tira con teclado (foco en un botón de grupo; ← / →) y con el ratón (clic). | El foco se mueve entre botones de la tira; Enter/Space selecciona el grupo. La selección de grupo (local, de interfaz) es distinta del grupo activo (observado): se marca `· Selección` sobre el grupo seleccionado. |
| 4 | Seleccionar un grupo distinto del activo. | Sus ventanas aparecen representadas; las ventanas de otros escritorios con pertenencia acreditada aparecen como tarjetas estáticas (no seleccionables). Las ventanas cloaked o restringidas no se habilitan. |
| 5 | Seleccionar una ventana dentro del grupo abierto (Enter / clic). | Selección local de ventana conservada mientras la identidad siga vigente. Esta navegación es solo visual: no cambia el escritorio de Windows real. |
| 6 | Cambiar de escritorio con Win+Tab y mover una ventana entre escritorios (acción voluntaria del propietario en Task View). | GWinNOME actualiza la representación cuando la observación lo permite; el grupo activo se mueve con el escritorio actual. Sin bloqueo de la interfaz esperando COM. |
| 7 | Crear un escritorio nuevo y eliminar un escritorio de prueba vacío desde Task View. | La representación se ajusta cuando la observación lo permite; no hay suscripción completa a la topología nativa. |
| 8 | Cambiar a la sesión en inglés y volver a español. | Rótulos, foco y nombres accesibles coherentes en ambos idiomas. Application Grid, búsqueda, favoritos y Dash conservados sin modificación. |
| 9 | Escape o botón Salir de actividades. | Overview se cierra y se retiran sus superficies por la ruta existente; F5 vuelve a publicar. |
| 10 | Repetir en el segundo monitor (si hay dos). | Un único modelo global entre monitores; la tira de grupos es coherente en todos los hosts. |

## Criterios de aceptación del recorrido

- La tira de grupos representa los escritorios observados con orden horizontal estable.
- Grupo activo (observado) y selección local (de interfaz) diferenciados visualmente.
- Tarjetas estáticas de otros escritorios solo con pertenencia acreditada; sin habilitación de cloaked/restringidas.
- Escape, cierre y F5 funcionales; sin bloqueo de UI esperando COM.
- Sin cambio efectivo de escritorio de Windows (la navegación es visual).
- ES/EN, foco visible y nombres accesibles.

## Riesgos residuales de este recorrido

- Inventario parcial: la cobertura de escritorios depende de las consultas públicas de Windows; un escritorio sin ventanas observadas no aparece.
- Publicación obsoleta, parcial o en cuarentena: la UI informa el estado y conserva función local, F5, cierre y recuperación.
- Esta guía no sustituye la matriz dirigida WM01–WM10 ni la auditoría independiente de ChatGPT; los resultados de ejecución se registran en `PHASE_08_01_VALIDATION.md`.
