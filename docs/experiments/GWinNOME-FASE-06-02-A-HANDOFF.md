# Handoff · 06.2-A Controlled Launch Foundation

**Estado** [ACCEPTED WITH LIMITATIONS](PHASE_06_02_A_CLOSURE.md). 06.1-B está [ACCEPTED WITH LIMITATIONS](PHASE_06_01_B_CLOSURE.md). D182–D187 delimitan este primer lanzamiento. D188 formaliza el cierre anterior. [Mandato](PHASE_06_02_A_OWNER_MANDATE.md) · [Resultados](PHASE_06_02_A_RESULTS.md) · [ADR 0022 Accepted en 06.2-A](../adr/0022-controlled-fixture-launch.md).

`core/launch.hpp` contiene el permiso portable y la correlación de resultados. `platform/windows/controlled_launch.*` valida el fixture y ejecuta el STA y oráculo. `platform/windows/application_source.*` aporta la identidad experimental a la publicación. `ui/activities_overview/application_grid.*` comprueba fila visible, búsqueda y gesto y comunica el resultado. `app/launch_fixture.cpp` contiene la aplicación de prueba. La configuración CMake genera el pin por build y el banco existente conserva las regresiones.

El recorrido automatizado Release obtuvo un lanzamiento real y lo cerró de forma ordinaria. Las pruebas específicas de lanzamiento pasaron en Release y Debug. `overview.windows.interaction` sigue REVIEW en Debug. Para la demostración usa la G16 acreditada y el ejecutable Release de la ruta original, con el comando de la [guía física](PHASE_06_02_A_MANUAL.md).

El recorrido físico y la auditoría están acreditados. [Mandato 06.2-B](PHASE_06_02_B_OWNER_MANDATE.md). La [propuesta 06.2-B](PHASE_06_02_B_PROPOSAL.md) describe candidatos Win32 presentes, política de clase, oráculos y ruta 06.2-C. Ambas ampliaciones requieren mandatos propios.
