# Handoff · 06.1 Application Grid

**Estado** [ACCEPTED WITH LIMITATIONS](PHASE_06_01_CLOSURE.md) tras auditoría independiente y recorrido satisfactorio comunicado por Renato. Renato aprobó D169–D174 sobre la base auditada `d195522ac23a85902363d4881ad7d1d87f8d9128`. Fase 05 mantiene **ACCEPTED WITH LIMITATIONS**. ADR 0020 queda aceptado con el alcance acreditado bajo D169. ADR 0021 queda aceptado bajo D176 para la arquitectura observacional acreditada. [Mandato](PHASE_06_01_OWNER_MANDATE.md) · [ADR 0020](../adr/0020-activities-overview.md) · [ADR 0021](../adr/0021-application-catalog.md).

## Uso y compilaciones

Abrir `gwinnome.exe --overview --es`, pulsar **Aplicaciones**, buscar por nombre y utilizar flechas, Tab, ratón y favoritos. Escape vuelve a Vista de actividades y al pulsarlo allí vuelve al Inspector. Cerrar el Inspector para salir. Las compilaciones verificadas están en `out/phase061-d168/app/Release/gwinnome.exe` y `out/phase061-d168/app/Debug/gwinnome.exe`. Los ejecutables de entrega se compilaron en `2d4889395109` con el vínculo local D168 preexistente. La demostración de la cuadrícula usa la ruta predeterminada de solo lectura. [Demostración](PHASE_06_01_MANUAL.md) · [Resultados](PHASE_06_01_RESULTS.md).

## Inventario

| Componente | Responsabilidad |
|---|---|
| `core/application_catalog.*` | Modelo portable, identidad, snapshot, deduplicación, generaciones, filtro, selección y favoritos de sesión. |
| `platform/windows/application_source.*` | STA Shell bajo demanda, lectura de AppsFolder, claves Unicode, PIDL privado, iconos y retirada lógica. |
| `ui/activities_overview/application_grid.*` | Ventana propia y cuadrícula iconográfica nativa Win32, controles ES/EN, navegación, páginas, caché y fallback. |
| `OverviewController`, `OverviewHost` y `App` | Entrada Aplicaciones, ciclo coordinado, barreras, foco, mensajes y recuperación junto al Inspector. |
| `tests/unit/catalog_tests.cpp` y `tests/windows/catalog_checks.inl` | Casos portables y extensiones al banco nativo con resultados de cobertura, tiempos y recursos. |

## Continuidad

La enumeración cubre lo que publica AppsFolder en la sesión. La actualización explícita rehace la consulta y vuelve a aplicar el filtro. El alcance de D168 sigue confinado a sus fixtures. Los nombres de catálogo, consultas e iconos se mantienen en memoria durante el uso y no aparecen en el expediente.

La revisión debe considerar el recorrido humano ES/EN con Narrador, alto contraste y DPI mixto, y una actualización tras un cambio independiente de AppsFolder. La operación de lectura tolera la retirada lógica. Una llamada COM que permanezca bloqueada puede requerir la recuperación externa de la instancia identificada por PID. [Limitaciones verificadas](PHASE_06_01_RESULTS.md).

El siguiente incremento autorizado es [06.1-B](PHASE_06_01_B_OWNER_MANDATE.md). La [propuesta 06.2](PHASE_06_02_PROPOSAL.md) requiere autorización específica para el primer lanzamiento controlado.
