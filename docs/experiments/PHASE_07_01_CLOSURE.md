# 07.1 y 07.1-B · ACCEPTED WITH LIMITATIONS

[Renato aprobó expresamente](PHASE_07_01_OWNER_APPROVAL.md) la auditoría independiente y confirmó un recorrido físico satisfactorio de 07.1-B en la G16. D258 cierra ambos incrementos. D259 acepta [ADR 0028](../adr/0028-companion-top-bar-and-dash.md) para la Top Bar flotante y el Dash compartido dentro del alcance acreditado.

## Evidencia de la revisión auditada

Revisión `e659d5bb184d8c0d653a2fa35564b0bd1920a220`.

| Verificación | Resultado |
|---|---|
| Windows x64 Release | 22/22 |
| Windows x64 Debug | 22/22 |
| WSL2 | 7/7 |
| Auditoría independiente GCC 14.2 y C++20 | 9/9 |
| ZIP independiente | 72 entradas íntegras y 71/71 huellas coincidentes |
| Manifiestos históricos | 43/43 y 30/30 |
| Recorrido físico G16 | Satisfactorio, confirmado expresamente por Renato |

| Archivo | SHA-256 |
|---|---|
| ZIP de registros 07.1-B | `a98d4791ab3e23b76477b5d7563b46e5c617487dbda316f1aa95354867a5ef5e` |
| Manifiesto SHA256SUMS | `d280a44279091626df909031d43536b9f9198cdc4e8fe9417024346341bc14f8` |

Cifras y huellas registradas según el expediente aprobado. Este cierre es documental. [Resultados y custodia](PHASE_07_01_B_RESULTS.md) · [Handoff](GWinNOME-FASE-07-01-HANDOFF.md).

## Límites vigentes

El lanzamiento desde Dash conserva el opt-in, los perfiles, el vínculo G16 y la autoridad acreditada de 06.2 bajo D254. Las pruebas dirigidas de gestos utilizaron el sustituto de envío acreditado. La aprobación física global conserva los pendientes sin evidencia específica de Narrador y accesibilidad, DPI mixto, compatibilidad extendida, estabilidad prolongada y Modern Standby. D22, D44, D79, D103, D137, D154, D158, D166 y D168 siguen vigentes.
