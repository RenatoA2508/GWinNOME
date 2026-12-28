# Inventario 01D

## G16 · Campaña final del 27 de diciembre de 2026

Renato entregó la campaña en la revisión 7ca10a0fc1d4e45b91e2b26f77464fc02b52db22. El ZIP original tiene SHA-256 62e1fd0e9856ed66b1fb1ca6049fa0ed533086d9e68e6e20093078017d53d1e8. [Archivo e inventario de la G16](g16-2026-12-27/README.md) · [Validación final](../../PHASE_01D_FINAL_VALIDATION.md).

## TUF F15 · Evidencia parcial histórica

[Resultados por caso](../../PHASE_01D_RESULTS.md) · [Protocolo previo](../../PHASE_01D_TEST_PROTOCOL.md). Medición y commit documental separados. Las siguientes copias saneadas registran entorno, selección, resultados, geometría y SHA-256. Los archivos de salida se conservan localmente en `out/01d-evidence/<revisión>/`. Los binarios compilados están en `out/windows-x64-release/experiments/01d/Release/` y `out/fedora-release/experiments/01d/`; una compilación posterior puede sustituirlos.

| Revisión | Evidencia local | Alcance |
|---|---|---|
| f5dc481 | channel.txt, uia.txt, geometry.txt | Canal sin reserva y rol Pane antes de la corrección. |
| 137a691 | channel.txt, uia.txt | Tab simulado y rol Button tras la corrección. |
| [1826728](manifest-1826728.json) | ctest-win.txt, channel.txt, uia.txt, geometry.txt, idle.txt | Archivo privado aislado, recuperadores simultáneos y reposo de 60 s en modo seguro. |
| [7793c55](manifest-7793c55.json) | ctest.txt, channel.txt, uia.txt | Repetición con política de resultado tardío, ambigüedad y cambio de principal. |

[8049482](manifest-8049482.json) identifica los binarios entregados. El observador manual completó su preflight independiente, dos respuestas de 16 ms sin base, dos peticiones solapadas y la lectura final de geometría. Sus comprobaciones nuevas de alta estable y reposición esperan sesión desechable.

El lote que requiere confirmación desechable todavía carece de intentos. Sus resultados corresponden a `out/01d-campaign/`. Conservar cada intento y motivo de parada. No exportar trazas privadas.
