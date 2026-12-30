# Handoff · 06.1-B Enhanced Application Search

**Estado** [ACCEPTED WITH LIMITATIONS bajo D188](PHASE_06_01_B_CLOSURE.md) tras auditoría independiente de ChatGPT y recorrido físico satisfactorio comunicado por Renato. 06.1 permanece **ACCEPTED WITH LIMITATIONS**. D175–D181 delimitan este incremento y la preparación documental de 06.2. [Cierre 06.1](PHASE_06_01_CLOSURE.md) · [Mandato](PHASE_06_01_B_OWNER_MANDATE.md).

`core/application_catalog.*` contiene la única implementación de ranking y los datos derivados de cada publicación. `platform/windows/application_source.cpp` conserva la normalización NLS existente y publica la instantánea inmutable. `ui/activities_overview/application_grid.cpp` usa los índices ordenados de esa instantánea y conserva la selección por identidad. El banco existente se amplía en `tests/unit/catalog_tests.cpp` y `tests/windows/catalog_checks.inl`.

Los ejecutables Release y Debug están bajo `out/phase061b/app`. La guía cubre nombres, prefijos, siglas, favoritos y actualización. La evidencia distingue los casos sintéticos de la lectura real en la G16 y la latencia del modelo de la comprobación del control nativo. [Demostración](PHASE_06_01_B_MANUAL.md) · [Resultados, revisión y SHA-256](PHASE_06_01_B_RESULTS.md).

Se conserva REVIEW en Debug para la cuarta evaluación de interacción y el control contemporáneo con 06.1. El próximo trabajo queda limitado al [mandato de 06.2-A](PHASE_06_02_A_OWNER_MANDATE.md).
