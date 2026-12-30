# 06.2-A · ACCEPTED WITH LIMITATIONS

Renato confirmó el recorrido físico satisfactorio en la G16 y aprobó el dictamen independiente de ChatGPT sobre la revisión oficial `738f7bc7b11dc2facdaeaa25f83625e50af0f171`. D195 formaliza el cierre. D196 acepta ADR 0022 exclusivamente para la arquitectura y el piloto propio de D182–D187.

La auditoría verificó integración, separación de autoridad, permiso de un uso, selección e identidad por generación, validación por SHA-256, STA, deshabilitación predeterminada y recuperación independiente. ChatGPT reprodujo 6/6 pruebas portables C++20. Los resultados de Codex se conservan: Release 43/43, Debug 42/43, lanzamiento 6/6 en ambas, WSL2 6/6, build predeterminado 2/2 y piloto automatizado real satisfactorio. [Resultados automatizados](PHASE_06_02_A_RESULTS.md).

## Recorrido físico

Se cotejaron el original y la única entrada del ZIP con las huellas auditadas. Conservación fuera de Git, en un expediente distinto del ZIP de 14 registros automatizados.

| Original local | SHA-256 |
|---|---|
| `out/phase062a/06-02-a-physical-20261230T124644Z.log` | `46605e3d77cd2b291cecee4655721552fefd68bb53defb74c5259791317639cf` |
| `out/phase062a/recorrido-fisico/GWinNOME-06.2-A-registros-originales.zip` | `41fd82c597440e1f43029709cc07e03837734057bdeaebdd6c1bc7ce7227fc3d` |

Validación 774 µs, despacho 4294 µs, API 33740 µs, observación 44867 µs. Emisión y consumo quedaron por debajo de la resolución de 1 µs del registro. Una petición, un retorno satisfactorio, ventana corroborada y token sin elevación. Salida ordinaria en 88 ms con código 0. El fixture, el Inspector, Explorer y la ventana de control cumplieron sus oráculos. PASS.

D22, D44 fuera de D168, D154, D158, D166 y D168 conservan sus ámbitos. D25 y D26 siguen abiertas. K09, K14, O12, G12 general, DWM y primer plano y `overview.windows.interaction` Debug siguen en REVIEW. Se conservan los límites de Shell, COM, accesibilidad, señalización y recuperación. [Mandato 06.2-B](PHASE_06_02_B_OWNER_MANDATE.md).
