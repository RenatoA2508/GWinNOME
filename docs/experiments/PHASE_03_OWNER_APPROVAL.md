# Fase 03 · Autorización de Renato

Renato autorizó expresamente implementar, compilar, validar y documentar Workspace Experiments en `main` sobre `c47522187293a444b04ced670b825dbb42bf446f`. La aceptación es posterior y corresponde exclusivamente a Renato tras revisión independiente.

| ID | Decisión aprobada |
|---|---|
| D81 | Aplicar D79 mediante un incremento funcional de workspaces, evitando nuevos laboratorios independientes que no aporten utilidad al entregable. |
| D82 | Seleccionar provisionalmente la alternativa C como estrategia experimental de 03, manteniendo Windows como autoridad real sobre los escritorios. |
| D83 | Limitar el proveedor nativo inicial a consultas públicas de `IVirtualDesktopManager`, sin mutaciones externas. |
| D84 | Desarrollar GWinNOME Workspace Explorer como entregable ejecutable de 03, sin implementar Core ni Activities Overview. |
| D85 | Separar identidad lógica, GUID nativo, orden, pertenencia, generación y estado de capacidad. Mantener incertidumbre explícita. |
| D86 | Implementar la política dinámica inspirada en GNOME mediante un modelo puro y una demostración sobre datos propios. No modificar todavía la topología real de escritorios. |
| D87 | Extender exclusivamente a 03 el stack experimental C++20, MSVC x64, Win32, Windows SDK, CMake y CTest, sin dependencias externas nuevas. |
| D88 | Adoptar un proceso modular, escritor lógico único, eventos de invalidación, reconciliación acotada y RAII, sin aceptar los ADR generales de producción. |
| D89 | Reutilizar selectivamente los mecanismos acreditados de 01A–02, extendiendo únicamente sus alcances observacionales y de presentación propia autorizados. |
| D90 | Utilizar Win32 y Direct2D/DirectWrite como base del entregable. DirectComposition será opcional para superficies propias; WGC queda fuera del alcance inicial. |
| D91 | Mantener D22 y D44 íntegramente. El resultado dirigido de G12 no concede autorización operativa sobre ventanas reales. |
| D92 | Conservar Explorer, Task View y atajos nativos. No introducir hooks globales, entrada sintética, modificación del registro ni integración COM privada activa. |
| D93 | Mantener la alternativa B limitada a comparación documental, modelo puro y fixtures propios no destructivos. Cualquier prueba adicional de mutación requerirá aprobación específica. |
| D94 | Sustituir la matriz experimental amplia prevista originalmente por pruebas proporcionales al backend autorizado, un recorrido manual compacto y regresiones dirigidas. Mantener los criterios de restitución para cualquier operación futura que realmente modifique el sistema. |
| D95 | Mantener ADR 0006 en estado Proposed durante la implementación experimental. Su aceptación y alcance definitivo requerirán revisión de evidencia y aprobación del propietario. |
| D96 | Reservar una autorización de implementación independiente para 03, con documentación, evidencia, commits locales descriptivos en main y actualización del contexto. No autorizar pushes, 04 ni fases posteriores. |

El mandato ejecuta la autorización prevista en D96. D01–D80 mantienen sus alcances. D12 preserva la visibilidad actual. D46 corresponde exclusivamente al complemento histórico 01C.

## Cierre formal del 28 de diciembre de 2026

Renato, propietario de GWinNOME, conoció y aprobó expresamente el resultado de la auditoría independiente de ChatGPT sobre `cc74fb44b3be3c1cc4c266e44030d89634f7e9a0`. Aprobó la totalidad de D97–D104 y el [cierre formal](PHASE_03_CLOSURE.md). D01–D96 conservan sus alcances.

| ID | Decisión aprobada por Renato |
|---|---|
| D97 | Aceptar formalmente la Fase 03 como ACCEPTED WITH LIMITATIONS, incluyendo implementación, evidencias, limitaciones y riesgos residuales. |
| D98 | Aceptar ADR 0006 exclusivamente para la arquitectura experimental de observación pública y política dinámica sintética acreditada. |
| D99 | Incorporar Workspace Explorer y sus componentes reutilizables al patrimonio técnico de GWinNOME, sin convertir sus contratos experimentales en contratos definitivos de producción. |
| D100 | Aceptar la agrupación parcial por GUID como limitación conocida. Mantener la incertidumbre explícita y no introducir mecanismos privados para resolverla sin autorización independiente. |
| D101 | Aceptar F5 tras suspensión como limitación funcional actual. Conservar la barrera de Modern Standby y D22/D44 sin modificaciones. |
| D102 | Aceptar el alcance limitado de la evidencia de Narrador, la compatibilidad acreditada por build, las mediciones de recursos y las limitaciones de concurrencia y recuperación. |
| D103 | Mantener D79. No repetir pruebas ni ampliar investigaciones de la Fase 03 salvo necesidad técnica demostrada en un incremento posterior autorizado. |
| D104 | Autorizar exclusivamente el cierre documental, actualización de ADR, contexto, roadmap y handoff, y commits descriptivos correspondientes sobre main. No autoriza push ni inicio de la Fase 04. |
