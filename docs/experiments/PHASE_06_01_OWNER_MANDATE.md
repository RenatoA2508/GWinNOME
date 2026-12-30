# Fase 06.1 · Mandato del propietario

Renato autorizó expresamente el 29 de diciembre de 2026 la implementación exclusiva de **Integrated Application Grid and Application Catalog**. Base oficial auditada `d195522ac23a85902363d4881ad7d1d87f8d9128`, en main de [GWinNOME](https://github.com/RenatoA2508/GWinNOME). Fase 05 mantiene **ACCEPTED WITH LIMITATIONS**. Los commits son locales en main.

| Decisión | Alcance aprobado |
|---|---|
| D169 | Aceptar ADR 0020 exclusivamente para la arquitectura integrada acreditada de Activities Overview, sus hosts coordinados, proyección observacional, controles nativos, ciclo de vida, barreras, DWM experimental dentro de sus límites y la frontera privada del piloto D168. Se conservan los REVIEW y límites de compatibilidad. |
| D170 | Integrar catálogo y cuadrícula en gwinnome.exe con el Core y la presentación existente. |
| D171 | Consultar AppsFolder mediante API públicas de Windows Shell, con medición de cobertura Win32 y empaquetada y estados parciales. |
| D172 | Separar identidades, generaciones e instantáneas de aplicaciones de los tokens de ventanas y la autoridad operativa. |
| D173 | Mantener enumeración, búsqueda e iconos en rutas acotadas con invalidación y recuperación independientes de la latencia del proveedor. |
| D174 | Autorizar filtro local y favoritos de sesión. Lanzamiento y persistencia requieren incrementos y mandatos propios. |

El recorrido incluye acceso visible ES/EN, nombres e iconos reales y fallback, búsqueda por nombre, selección con teclado y ratón, favoritos, actualización explícita, vuelta por Escape y salida, con DPI, alto contraste y controles accesibles. Enter en la cuadrícula selecciona. La autoridad de D168 sigue reservada a sus fixtures. D22, D44, D154, D158 y D166 conservan sus alcances. Se excluyen lanzamiento, verbos del Shell, activación externa, mutaciones del sistema, miniaturas y descubrimiento fuera de AppsFolder.

Aplican D79, D103 y D137. Verificar en Windows Release y Debug y con el modelo portable. Medir primera publicación, filtro, caché, iconos y reposo. Hacer una comprobación funcional proporcionada en la G16, con guía de demostración y handoff. La revisión de ChatGPT y Renato precede al cierre. 06.2 queda como propuesta.

[Diseño de partida](PHASE_06_PROPOSAL.md) · [ADR 0019](../adr/0019-core-integration.md) · [ADR 0020](../adr/0020-activities-overview.md) · [Cierre de Fase 05](PHASE_05_CLOSURE.md)
