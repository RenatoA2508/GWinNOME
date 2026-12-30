# 06.4 · ACCEPTED WITH LIMITATIONS

Renato aprobó el cierre de la revisión `ff850dc0e95857afe27c1abfe739677461b0de94` tras la auditoría independiente de ChatGPT y el recorrido físico satisfactorio en la G16, con salida 0.

| Decisión | Alcance |
|---|---|
| D241 | Cerrar 06.4 como ACCEPTED WITH LIMITATIONS. |
| D242 | Aceptar ADR 0027 exclusivamente para la búsqueda local y la interacción de cuadrícula acreditadas. |
| D243 | Conservar como limitaciones no bloqueantes la UX de creación y navegación entre carpetas y las animaciones de arrastre pendientes. |
| D244 | Cerrar la Fase 06 como ACCEPTED WITH LIMITATIONS. |

Windows Release obtuvo 57/58 inicialmente y 1/1 en la repetición focalizada. Windows Debug obtuvo 58/58. Lanzamiento obtuvo 14/14 por configuración. WSL2 y la validación portable independiente obtuvieron 8/8 cada una. [Resultados y entorno](PHASE_06_04_RESULTS.md).

| Original en `out/phase064` | SHA-256 cotejado localmente |
|---|---|
| `GWinNOME-06.4-registros-originales.zip` | `d01fb024c3844f922b9cd5dd99474485e39e96ef77fa5d8b20ad71173b6caf42` |
| `06-04-SHA256SUMS` | `66d434f8ab986369d676bab13ce5008d8ceec871b9a798306c07d49c4e739faa` |
| `06-04-physical-20261230T234431Z.log` | `44c33fe1fb5d633080260b5dbdc87579b46ff000561fb9be152efb36b2ce5a6d` |

El ZIP auditado contiene 21 registros cotejados y el manifiesto verificado, 22 entradas en total. Los ejecutables referenciados quedan fuera del ZIP y de esa comprobación independiente. El registro físico se conserva aparte.

La cobertura y frescura del índice dependen de Windows. Archivos y temas de configuración conservan su alcance observacional. La cancelación lógica retira resultados mientras el proveedor puede seguir en ejecución. Se preservan los pendientes de IME, Narrador y DPI mixto, las restricciones de lanzamiento, activación y seguridad, y la recuperación independiente. [ADR 0027](../adr/0027-local-search-and-grid-interaction.md) · [Cierre consolidado](PHASE_06_CLOSURE.md).
