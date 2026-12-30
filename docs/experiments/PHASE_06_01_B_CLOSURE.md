# 06.1-B · ACCEPTED WITH LIMITATIONS

El 30 de diciembre de 2026 Renato comunicó un recorrido físico completo satisfactorio en la G16 y aprobó el dictamen favorable de la auditoría independiente de ChatGPT. D188 acredita el buscador integrado dentro de ADR 0021 en el alcance auditado en `cd5547268b35c1971c45b877171a0217c160c0db`. Comprende ranking, siglas, alias por identidad, prefijos combinados, favoritos, selección por identidad y separación entre búsqueda y autoridad operativa. El alcance de ADR 0021 es observacional.

| Evidencia | Resultado |
|---|---|
| Windows G16 | Release 37/37, Debug 36/37, catálogo 7/7 en ambas configuraciones |
| WSL2 portable comunicado por Codex | 4/4 |
| Linux portable ejecutado por ChatGPT | 4/4, GCC 14.2.0 y C++20 |
| Recorrido físico G16 | Satisfactorio, comunicado expresamente por Renato |

## Custodia y comprobación de cierre

El ZIP `GWinNOME-06.1-B-registros-originales.zip` y sus originales se conservan localmente fuera de Git en `out/phase061b`. Se comprobó el ZIP y la correspondencia byte a byte por SHA-256 de sus cuatro entradas contra los originales y las huellas de la auditoría. El cierre fue documental y no repitió pruebas.

| Archivo | SHA-256 |
|---|---|
| GWinNOME-06.1-B-registros-originales.zip | `75bcd3b7145e876cafb2cdfd1a4b9a87fc5c3e1af30246450f893cee2c5b1758` |
| 06-01-b-Release.log | `30cf33900b49d1fde8ac05ca5ecb31ab37a8067c1359cdbcfb7b108d9550e5aa` |
| 06-01-b-Debug.log | `9ced2d918a1f0fab4ea76b1980196a521189f1e59ebfab9751ef7aa6a35b422b` |
| 06-01-b-Debug-interaction-rerun.log | `cd3ed7ebac436c750759e46bccc1b65cdcd40d3ffb3327f78e8f941ca3ef8605` |
| 06-01-b-Debug-interaction-baseline-061.log | `47c7dc449bd04b6010ac649f4843e96d11fe48fbaa380738cc257b28d7c16a41` |

## Línea base y pendientes

143 entradas de catálogo, 45 empaquetadas y 10 identidades reconocidas para alias. Filtro p95 Release 15,8 µs y Debug 101,1 µs. Con 1.024 filas, Release 132,9 µs y Debug 1,8843 ms. [Metodología y resultados](PHASE_06_01_B_RESULTS.md).

`overview.windows.interaction` Debug permanece REVIEW. Se conservan el fallo original, el rerun y el control con los binarios Debug de 06.1. En los tres, la cuarta evaluación termina con `intent pending at assessment 4` y el diagnóstico indica inventario o continuidad no vigente. El control acredita reproducción con 06.1. La causa raíz sigue abierta.

Se conservan el REVIEW histórico de DWM y primer plano, las limitaciones de COM, accesibilidad, DPI, recursos retenidos y actualización ante cambios de instalación. D25 y D26 siguen abiertas. K09, K14, O12 y G12 general siguen REVIEW. [Cierre 06.1](PHASE_06_01_CLOSURE.md) · [Handoff 06.1-B](GWinNOME-FASE-06-01-B-HANDOFF.md).

El siguiente trabajo autorizado se limita a 06.2-A y a la preparación documental de 06.2-B y la ruta de 06.2-C. [Mandato](PHASE_06_02_A_OWNER_MANDATE.md).
