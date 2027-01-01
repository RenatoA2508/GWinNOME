# Fase 08.1 · Aprobación de Renato

Mandato expreso de Renato del 31 de diciembre de 2026 para revertir la implementación de OpenCode y reiniciar 08.1 con Codex sobre un árbol equivalente a `d912b6ba8779bfbec5178de9327b799e1ff1daba`. Esta es la transcripción de las decisiones originales ratificadas por Renato en el reinicio. La transcripción anterior de `f4d2819` permanece accesible en el historial del incremento descartado.

| ID | Decisión ratificada |
|---|---|
| D271 | Adoptar la alternativa C evolucionada como orientación arquitectónica integrada de Fase 08. |
| D272 | Mantener Windows como autoridad sobre escritorios virtuales reales y descartar la virtualización basada en ocultar o minimizar ventanas externas. |
| D273 | Implementar Workspace Manager dentro de gwinnome.exe, reutilizando Core y Activities Overview. |
| D274 | Separar identidad lógica, pertenencia observada, escritorio activo, selección, orden de presentación, generaciones y capacidades. |
| D275 | Limitar 08.1 a las dos consultas públicas acreditadas de IVirtualDesktopManager, sin mutaciones externas. |
| D276 | Incorporar navegación horizontal y tarjetas de ventanas de otros escritorios mediante proyección observacional segura. |
| D277 | Mantener un modelo global para todos los monitores, coordinado mediante los hosts existentes. |
| D278 | Conservar Explorer, DWM, Task View, atajos nativos y recuperación independiente. |
| D279 | Mantener D22 y D44 y todas las limitaciones operativas heredadas, sin extrapolar D168. |
| D280 | Reservar para 08.2 la calificación de nuevas capacidades de topología nativa, incluida cualquier propuesta de API no documentada bajo ADR 0010. |
| D281 | Condicionar la creación, eliminación, cambio y movimiento de ventanas a autorizaciones operativas independientes y verificadas. |
| D282 | Mantener la política dinámica real condicionada a capacidad de enumeración, ocupación, creación, eliminación y recuperación. |
| D283 | Aplicar D79, D103 y D137 mediante pruebas dirigidas, regresiones pertinentes y un recorrido físico compacto en G16. |
| D284 | Crear ADR 0030 en estado Proposed durante 08.1, sujeto a evidencia y aceptación expresa. |
| D285 | Limitar el primer mandato de implementación exclusivamente a 08.1, desarrollando sobre main, sin push ni inicio de 08.2 o Fase 09. |

[Mandato 08.1](PHASE_08_01_OWNER_MANDATE.md) · [D270](PHASE_07_OWNER_APPROVAL.md)

## D286 · Autorización expresa de 08.1-R

Texto literal de la sección 1 del mandato de Renato.

> Renato ha aprobado expresamente las correcciones propuestas por ChatGPT después del análisis de cuatro vídeos del recorrido físico realizado en G16 y dos capturas de pantalla.
>
> Se autoriza exclusivamente la implementación del incremento correctivo 08.1-R, dentro de la Fase 08.1.
>
> Conservar íntegramente la arquitectura y los componentes acreditados de la implementación actual.
>
> No revertir la implementación existente.
>
> No iniciar 08.2, 08.3, 08.4 ni Fase 09.
>
> La aprobación de este mandato no constituye aceptación ni cierre de 08.1.

La sección 16 añade literalmente «La implementación de 08.1-R está expresamente autorizada.» y «Procede directamente con el análisis dirigido, implementación, compilación, pruebas, documentación y commits locales.» Las condiciones R01–R05 y los límites de entrega se registran en el [mandato](PHASE_08_01_OWNER_MANDATE.md#incremento-correctivo-081-r).

## Cierre definitivo

Renato aprobó expresamente el 1 de enero de 2027 la auditoría independiente de ChatGPT, su recorrido físico posterior a 08.1-R en G16 y el siguiente alcance. [Expediente consolidado](PHASE_08_01_CLOSURE.md)

| ID | Decisión aprobada |
|---|---|
| D287 | Cerrar definitivamente 08.1 y 08.1-R como ACCEPTED WITH LIMITATIONS, usando las campañas existentes. |
| D288 | Aceptar ADR 0030 exclusivamente para la arquitectura observacional integrada acreditada. |
| D289 | Iniciar el análisis y la planificación de 08.2, Native Workspace Capability Qualification. |
| D290 | Implementar y validar Quitar de favoritas desde el Dash durante 08.2 mediante la organización compartida y la persistencia existente. |
| D291 | Mantener D22, D44 y las demás autoridades y restricciones operativas vigentes dentro de sus alcances previos. |
| D292 | Requerir autorización expresa posterior para nuevas mutaciones externas, ejecución de contratos privados y avances a 08.3, 08.4 o Fase 09. |
