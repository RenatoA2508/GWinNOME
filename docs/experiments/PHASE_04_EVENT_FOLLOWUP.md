# Fase 04 · seguimiento de eventos e identidad

El recorrido físico usó el código `07c28f68a705333141faa55802106e490aabfc47`
y el expediente `6ef46fe`. El SHA-256 del Release fue
`ec53205e1076e53dba8cc247626acca76c72cc8ba6d29d344f1a47f547f9f1be`.
Se conservó el ejecutable intacto en `out/core04-followup/baseline/`.

## Hallazgo y causa confirmada

En 42,106 s, una sola instancia registró 96 eventos admitidos, 4 agrupados,
18 lecturas completas, 0 incrementales, 18 revisiones de inventario,
52 publicaciones, 483 unidades de generación de identidad, 6 trabajos
cancelados y 6 resultados descartados, sin pérdida ni desbordamiento.
Las capturas carecen de desglose por evento y no acreditan qué actividad
originó cada lectura durante el reposo aparente.

- **Clasificación.** En `EventSource::event`, la rama por defecto convertía
  `EVENT_OBJECT_STATECHANGE`, `EVENT_OBJECT_REORDER`,
  `EVENT_SYSTEM_MOVESIZEEND` y `EVENT_SYSTEM_DESKTOPSWITCH` en
  `Kind::foreground`, que exige lectura completa. La corrección clasifica
  explícitamente todos los eventos suscritos y distingue también jerarquía
  y activación del Inspector. El cambio de escritorio conserva su lectura
  completa, al igual que foco, ciclo de vida, minimización/restauración,
  claves desconocidas y recuperación tras delta incompatible.
- **Identidad.** El código anterior asignaba otro token en cada lectura a
  filas restringidas, sin huella o inestables. Ahora estas filas se muestran
  sin ID, con su condición de acceso. Se revoca la identidad si deja de estar
  verificada. Los contadores separan clave recién observada con huella
  verificable, renovación o primera verificación de una clave existente,
  cambio de huella, revocación, barrera global y resultados por acceso.
  Una clave recién observada no demuestra el momento de creación de la
  ventana. El motivo primario de lectura cuenta una categoría por plan.
- **COM.** Cada reconciliación invalidaba el request lógico y el trabajo
  físico solicitado. Las lecturas incrementales de geometría, fin de
  movimiento, estado u orden retienen el request solo si el delta confirma
  huella, foco, propietario y los campos relevantes a pertenencia y selección
  de destinos. Se revoca ante incompatibilidad. Un resultado vigente
  rechazado por actividad pendiente libera el buzón lógico. Se conservan
  las barreras de sesión, topología, pérdida y el plazo lógico del STA.
- **Proveedor y realimentación.** El SDK 10.0.26100.0, `shared/winerror.h`,
  identifica `0x8002802B` como `TYPE_E_ELEMENTNOTFOUND`. El dato agregado
  de las capturas no atribuye el HRESULT a un método o fila. Los hooks
  omiten eventos generados por hilos propios con `WINEVENT_SKIPOWNPROCESS`.
  Los HWND temporales de DPI se usan en lecturas de topología. Completar
  COM publica su resultado y puede despachar otra consulta, sin pedir
  directamente una lectura del inventario. El Inspector puede recibir
  activación o cambios de DPI legítimos. El ensayo dirigido no demostró
  realimentación autosostenida ni atribuyó los estímulos del recorrido
  físico original.

Referencias consultadas el 28-12-2026. Código de `07c28f6`,
`platform/windows/observation.cpp` (`EventSource::event`, `read_topology`),
`core/state.cpp` (`plan`, `commit`, `workspace_result`) y
`app/main.cpp` (`reconcile`, `completion`).
[Contrato público SetWinEventHook](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-setwineventhook).

## Validación dirigida y entrega

En la G16, Windows 11 x64 26300.10251 en sesión estándar, SDK 10.0.26100.0
y MSVC 19.44.35230. Código corregido
`8181c3ddfd2431d3209ffc22b931771688771da9`. CTest dio **24/24 en Release y
24/24 en Debug**, con 16 casos de Core y 8 regresiones dirigidas de 01B/03
por configuración. Compilaciones y pruebas salieron 0.

El mismo ejecutable de pruebas envió a un fixture propio ocho ráfagas de
`STATECHANGE`, `REORDER` y `MOVESIZEEND`, separadas por 180 ms. Cada
columna representa el cambio durante la secuencia. Las latencias y costes
describen una muestra breve.

| Indicador | Release anterior | Release corregido |
|---|---:|---:|
| Recibidos / agrupados | 24 / 0 | 24 / 0 |
| Estado / orden / fin de movimiento | 8 / 8 / 8 emitidos | 8 / 8 / 8 admitidos |
| Lecturas completas / incrementales | 8 / 0 | 0 / 8 |
| Revisiones globales / de inventario | 24 / 8 | 8 / 8 |
| Generación de identidad | +208 | 0 |
| Cancelados / descartados durante la muestra | 0 / 0 | 0 / 0 |
| Tiempo de CPU del proceso | 343,75 ms | 31,25 ms |
| Memoria privada inicial → final (bytes) | 57 819 136 → 57 946 112 | 58 556 416 → 58 564 608 |

La secuencia controlada confirma que los tres tipos no globales provocaban
lecturas completas y que esas lecturas repetían las asignaciones de identidad.
El corregido registró 0 eventos adicionales de foco y ninguna escalada en
esa secuencia. El replay verificó conservación de un request durante un delta
compatible, revocación cuando el estado relevante cambia y liberación del
buzón tras descartar una respuesta. Las muestras Windows de la ráfaga no
mostraron cancelaciones adicionales en ninguna versión.

En sendas muestras de 12,034 s sin interacción, los dos binarios Release
registraron 0 eventos, 0 lecturas adicionales, 0 cambios de identidad,
0 publicaciones, 0 cancelaciones, 0 descartes y 0 incremento de CPU a la
resolución del contador. Memoria privada anterior 57 462 784 bytes y corregida
57 843 712 bytes, estables en sus respectivos extremos. Esta muestra no
reproduce el reposo aparente del recorrido original. El fixture automatizado
mantuvo la misma etiqueta e ID al pasar de Normal a Minimizada y volver a
Normal, y su fila desapareció tras el cierre. Renato comunicó después la
validación física con el Release corregido, incluidos teclado y Narrador.
Las herramientas de captura de Windows añadieron actividad e impidieron
acreditar 60 s de reposo físico controlado. Los 12,034 s automatizados
caracterizan solo esas dos muestras. Tampoco permiten generalizar estabilidad,
consumo o ausencia de pérdidas. La ejecución portable posterior en Fedora 45
nativo dio 11/11 PASS sobre `ea6b814`, con el código corregido.
D22, D44, D79, D103 y D111–D115 mantienen su alcance.
[Registro físico y portable](PHASE_04_PHYSICAL_PORTABLE.md).

Release para repetir el recorrido `out/core04-followup/build/app/Release/gwinnome.exe`.
SHA-256 `66c7c0fb86c1324477b66a5ab84ac27bd0e04913cb174c8149bfafcaf2d3c383`.
La auditoría independiente y la aprobación de Renato constan en el [cierre formal](PHASE_04_CLOSURE.md).
[Evidencia y reproducción](evidence/04/event-followup/README.md).

## Protocolo del recorrido dirigido en la G16

Abre el binario corregido en sesión estándar desde la raíz del repositorio.

```powershell
./out/core04-followup/build/app/Release/gwinnome.exe --es
```

1. Abre Diagnóstico y espera que termine la consulta inicial. Toma dos
   muestras de la misma instancia, separadas por 45–60 s, sin F5 ni cambios
   manuales de aplicación. Anota actividad de fondo conocida y compara
   categorías de eventos, motivos de lectura completa, revisiones de
   inventario, cambios de identidad, cancelaciones y descartes. Son
   admisibles eventos legítimos de Windows.
2. Ejecuta `./out/core04/experiments/03/Release/gwin-workspace-explorer.exe --fixture`
   una vez. En Ventanas, busca **Ventana de prueba GWinNOME #…** al principio.
   La etiqueta indica coincidencia con la clase sintética conocida y se
   obtiene sin leer títulos. El número sigue siendo observacional.
3. Minimiza, restaura y maximiza el fixture. Comprueba sus estados y que el
   número se mantiene mientras haya continuidad verificable. Abre su diálogo
   y comprueba la referencia a la propietaria. Cierra el fixture y verifica
   que su fila desaparece. La siguiente instancia debe recibir un número
   nuevo. Si aparece una barrera, registra la invalidación aunque cambie la
   continuidad visual.
4. Cambia de escritorio mediante Vista de tareas. Registra pertenencia
   parcial o incierta. Coordina las pruebas de bloqueo o suspensión. Puede
   ser necesario F5 tras reanudar.
5. Si reaparece actividad persistente, exporta dos diagnósticos saneados
   de la misma instancia y describe la secuencia. Continúa con el
   [recorrido completo](PHASE_04_MANUAL.md) cuando sea posible.
