# Handoff · 06.1-B Enhanced Application Search

**Estado** Incremento integrado para revisión independiente de ChatGPT y Renato. 06.1 permanece **ACCEPTED WITH LIMITATIONS**. D175–D181 delimitan este incremento y la preparación documental de 06.2. [Cierre 06.1](PHASE_06_01_CLOSURE.md) · [Mandato](PHASE_06_01_B_OWNER_MANDATE.md).

`core/application_catalog.*` contiene la única implementación de ranking y los datos derivados de cada publicación. `platform/windows/application_source.cpp` conserva la normalización NLS existente y publica la instantánea inmutable. `ui/activities_overview/application_grid.cpp` usa los índices ordenados de esa instantánea y conserva la selección por identidad. El banco existente se amplía en `tests/unit/catalog_tests.cpp` y `tests/windows/catalog_checks.inl`.

Los ejecutables Release y Debug están bajo `out/phase061b/app`. La guía cubre nombres, prefijos, siglas, favoritos y actualización. La evidencia distingue los casos sintéticos de la lectura real en la G16 y la latencia del modelo de la comprobación del control nativo. [Demostración](PHASE_06_01_B_MANUAL.md) · [Resultados, revisión y SHA-256](PHASE_06_01_B_RESULTS.md).

La próxima puerta consta de la revisión independiente de 06.1-B, la aprobación de Renato y una decisión explícita sobre el primer backend y destino de 06.2. [Propuesta técnica 06.2](PHASE_06_02_PROPOSAL.md).
