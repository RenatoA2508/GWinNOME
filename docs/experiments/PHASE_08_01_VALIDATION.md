# Fase 08.1 · Validación WM01–WM10

Protocolo dirigido bajo D283, D79, D103 y D137. El [registro de ejecución](PHASE_08_01_RESULTS.md) fija revisiones, entornos, resultados, incidencias y huellas. Las ejecuciones automatizadas locales usan pruebas portables y el harness Windows existente, con fixtures propios y la configuración ordinaria de `gwinnome.exe`. Task View y los atajos de Windows se verifican con acciones voluntarias del propietario en el recorrido físico.

| Caso | Oráculo dirigido | Evidencia automatizada | Comprobación física reservada |
|---|---|---|---|
| WM01 · Pertenencia actual | Agrupar solo evidencia actual, distinguir grupo activo y conservar el ID lógico tras una reconciliación compatible. | `core.workspace-groups`, `overview.workspaces`, `overview.windows.workspaces`. | Contrastar el grupo actual con Task View. |
| WM02 · GUID y vigencia | Mantener el positivo actual sin GUID, retirar publicaciones vencidas, omitir filas contradictorias y tratar la cobertura parcial. | Correlación, snapshot, grupos y proyección portable. | Observar estados del proveedor al cambiar con Task View. |
| WM03 · Navegación horizontal | Aplicar un filtro local común, mantener el seleccionado visible, retirar la selección de ventana incompatible y limpiar al reabrir. | Modelo a capacidad máxima y controles Windows de grupo. | Teclado, puntero, Inicio/Fin, secuencia de más grupos que botones. |
| WM04 · Otros escritorios | Tarjeta estática solo con token vigente y pertenencia corroborada. Excluir protección, ocultación ajena, dependientes y fuentes ambiguas. | `overview.workspaces`, `overview.preview-policy` y regresión nativa de previews. | Ventana de prueba real en otro escritorio, estado minimizado y ausencia de imagen o acción. |
| WM05 · Task View | Reconciliar las observaciones tras cambios voluntarios, conservar acceso local y F5, evitar inferir escritorios vacíos. | Simulación de cambio e invalidación en `core.workspace-groups`; F5 en integración nativa. | Cambio, movimiento manual de una ventana de prueba y alta/baja de un escritorio vacío. |
| WM06 · Multimonitor | Un orden y filtro, asignación conservadora de tarjeta por superficie y revocación si cambia topología. | `overview.multi-monitor`, `overview.multi-navigation`, `overview.windows.displays`, controles de grupo. | Dos monitores con DPI disponible, comprobar foco y legibilidad. |
| WM07 · Fallo y cuarentena | Mostrar pendiente, indisponible y cuarentena. Mantener Escape, función local, F5 y recuperación bajo el bloqueo finito simulado. | `core.providers`, `overview.windows.integration` y `overview.windows.recovery`. | Confirmar la salida normal en el recorrido principal. |
| WM08 · Autoridad | Verificar el diff, las capacidades bloqueadas y ausencia de nuevos ejecutores, hooks, capturas y mutaciones. | `core.authority`, `interaction.*`, inspección de llamadas y prueba Windows con fixture cuando esté disponible. | Confirmar que las ventanas y el escritorio de Windows conservan su estado tras cambiar el filtro. |
| WM09 · Regresiones 03–07 | Preservar pertenencia y generación de 03, uso de Overview, Grid, búsqueda, favoritos, Dash, barra y recuperación. | Dos casos portables de 03, suites dirigidas de Core, Overview, catálogo, interacción, compañía y AppBar. | Comprobación integrada corta de barra y caminos de vuelta. |
| WM10 · Rendimiento y accesibilidad | Medir los costes de primera proyección, layout, apertura, reposo y cierre con un caso comparable. Verificar controles con nombre ES/EN, estado marcado y teclado. | `overview.windows.metrics` en base y revisión, UI Automation donde haya evidencia. | Narrador, foco visible, DPI y respuesta percibida. |

La comparación de métricas usa el banco histórico de Overview con proveedor indisponible inducido y perfiles normal y Win32. El coste de proyección con muchos escritorios reales, dispositivos físicos de accesibilidad y uso prolongado requiere evidencia propia. Referenciar el registro de ejecución antes de asignar un PASS.

**Repetición controlada de WM04, WM06 y WM09.** Los casos `overview.windows.displays` y `overview.windows.preview-lifecycle` se detuvieron en la espera del primer plano en Release y Debug, tanto en REVIEW como en la base. La ejecución se detuvo antes de alcanzar los oráculos de asignación multimonitor y ciclo de miniaturas. La evidencia previa y los dictámenes se conservan. [Comparación y tiempos](PHASE_08_01_RESULTS.md#repetición-controlada-de-multimonitor-y-miniaturas)

## Subcasos 08.1-R

| Caso | Relación | Oráculo y banco |
|---|---|---|
| R01 | WM06, WM07, WM09 | `overview.lifecycle` valida la decisión portátil. `overview.windows.focus` comprueba el traspaso entre hosts, entrada y vuelta de Grid, retiro global ante foco externo, reapertura y Escape. El oráculo usa primer plano real y registra SKIP si Windows no lo entrega al fixture. |
| R02 | WM01, WM02, WM04, WM05, WM08 | `core.providers` incluye una candidata observada por Shell en un inventario que supera el límite. `core.workspace-groups`, `overview.workspaces` y `overview.windows.workspaces` comprueban generaciones, protección, filtro y F5. La presentación de una ventana real de otro escritorio se contrasta en G16. |
| R03 | WM03, WM06, WM10 | `overview.windows.workspaces` lee los nombres ES/EN por UIA, verifica el estado marcado y la navegación en los hosts. La legibilidad de frases completas a DPI físico queda para el recorrido. |
| R04 | WM09, WM10 | Las regresiones de Dash y Grid verifican favoritas, composición integrada, manejo de recursos y acciones previas. Los fondos, halos y contraste se corroboran visualmente durante el recorrido. |
| R05 | WM06, WM09 | `overview.layout` y `companion.windows.dash` comprueban geometría. El caso nativo coteja las franjas de estado, iconos y respuesta del Dash, y que las tarjetas queden por encima. El recorrido cubre ambos monitores. |

[Resultados de 08.1-R](PHASE_08_01_RESULTS.md#correcciones-081-r)

## Dictamen consolidado

Las columnas y subcasos anteriores conservan el protocolo y los resultados de entrega. El recorrido físico satisfactorio comunicado por Renato se registra como evidencia general. [Cierre y dictámenes R01–R05](PHASE_08_01_CLOSURE.md)

| Caso | Dictamen | Alcance acreditado y límite |
|---|---|---|
| WM01 | PASS WITH LIMITATIONS | Grupo actual real en el banco de 08.1-R. La pertenencia global conserva cobertura parcial. |
| WM02 | PASS | Correlación, vigencia y tratamiento de identidad faltante en el alcance observacional probado. |
| WM03 | PASS | Controles Windows, teclado, estado marcado y filtro compartido en el alcance ensayado. |
| WM04 | PASS WITH LIMITATIONS | Política portable de tarjetas y observación. La terminal remota carece de corroboración específica y miniaturas conserva REVIEW. |
| WM05 | PASS WITH LIMITATIONS | Invalidación y F5. La cobertura de cambios de Task View, altas, bajas y escritorios vacíos queda pendiente. |
| WM06 | PASS WITH LIMITATIONS | Modelo y selector coordinados, con recorrido físico general. Pantallas conserva REVIEW y la secuencia de foco real conserva SKIP. |
| WM07 | PASS WITH LIMITATIONS | Recuperación Debug y repetición Release favorables. Se conserva el FAIL inicial y el bloqueo indefinido queda NOT MEASURED. |
| WM08 | PASS | Autoridad observacional y barreras conservadas según inspección y pruebas de autoridad. |
| WM09 | PASS WITH LIMITATIONS | Regresiones dirigidas de los consumidores principales. Se conservan los FAIL de búsqueda y editor y los REVIEW de pantalla y miniaturas. |
| WM10 | PASS WITH LIMITATIONS | Métricas y nombres UIA ES/EN en las condiciones probadas. DPI físico, Narrador, GPU atribuible y mediciones prolongadas siguen pendientes. |
