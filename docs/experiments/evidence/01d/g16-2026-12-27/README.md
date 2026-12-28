# 01D · Evidencia final de la G16

Renato entregó la campaña de la ASUS ROG Strix G16, revisión 7ca10a0fc1d4e45b91e2b26f77464fc02b52db22. Fecha local 2026-12-27, America/Guayaquil (UTC−05). Las marcas de la campaña son del 2026-12-28 UTC. El archivo original conserva los bytes y finales de línea de las trazas. SHA-256 62e1fd0e9856ed66b1fb1ca6049fa0ed533086d9e68e6e20093078017d53d1e8. [ZIP original](GWinNOME-01D-G16-EVIDENCE.zip).

Las 26 entradas comprenden ocho conjuntos de marca, traza y registro, más environment.json y final-snapshot.txt. Cada marca CASE.pass nombra la traza indicada y contiene su hash. El registro asociado se obtiene quitando el sufijo .trace de ese nombre.

| Caso | Traza | SHA-256 de los bytes originales | Salida del registro |
|---|---|---|---:|
| cycles | cycles-20261228T0017131900Z.log.trace | abde8db8d176eca5b5280104364146480b45bf2dcda842392e0ac44040ef1f6e | 0 |
| fullscreen | fullscreen-20261228T0017212858Z.log.trace | 9c7430ca20aa646a731ad0954a41a39ef74528499b006b00c97d6d6847001d0c | 0 |
| crash-setpos | crash-setpos-20261228T0017234923Z.log.trace | a528cb015ba69c496fec2096126f7dea704c6da492328e747b1e1b79f47683b1 | 0 |
| crash-stable | crash-stable-20261228T0017252315Z.log.trace | be7297c8874193f77202d88de9c3ac22ef45e260e5c1adbc19be45c8eaa325f6 | 0 |
| panel-hang | panel-hang-20261228T0017270442Z.log.trace | 605b8e0132fd31a9bf0a95573b7a348954eb75c53fd10f19f4e22e42c323d573 | 0 |
| owner-hang | owner-hang-20261228T0017354760Z.log.trace | 89b19207d55cd7b1547a309294a3a59689bc095756c3223dd2790299536b87ce | 0 |
| idle | idle-20261228T0017423971Z.log.trace | 778eca3ab0ccc8d6b2ff691029a77163aa8ddc9107163d1a2fae1497d338965f | 0 |
| restart | restart-20261228T0018441618Z.log.trace | ff4f8262fa585dfe74493be5ed687576f9c0f21afd094cbb4a734253364471b4 | 0 |

## Archivos de ejecución consignados en environment.json

Se calcularon los hashes de los ejecutables y del asistente conservados en el repositorio principal sin ejecutarlos. El ZIP conserva sus hashes como texto y carece de ejecutables.

| Entrada | SHA-256 | Comparación |
|---|---|---|
| gwin-explorer-observer | 3208e275eb6b853bffbd2f7d4f0888a349d0d29afa37f6b6294c5e1b7a347727 | Coincide |
| gwin-explorer-lab | 2ee0b4f6c1c361b1a1693415e2e7e110afd601af55bdb164f676c906b7b0bada | Coincide |
| gwin-explorer-fixture | d5503af91eb959866dded76768cf7bfdb6718bccf7ef66bb6fec8f7c2e514460 | Coincide |
| assistant | 6b5fd27d0a62a0b0d2d0361cc778c39ce8781c70a5c7e8b15a38be6edd870e6f | Coincide |

El manifiesto registra una revisión limpia y la geometría inicial, igual a final-snapshot.txt. La auditoría excluyó datos sensibles de la documentación y confirmó que el ZIP contiene solo datos técnicos. La salida previa de CTest, UIA y canal seguro fue comunicada por el propietario. [Validación y fuentes](../../../PHASE_01D_FINAL_VALIDATION.md) · [Cierre formal](../../../PHASE_01D_CLOSURE.md) · [Inventario histórico](../README.md).
