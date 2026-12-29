# GWinNOME · handoff Fase 04

La entrega siguiente corrige la clasificación de eventos y las identidades
no verificadas, y permite distinguir el fixture de GWinNOME. Consultar antes
de repetir el recorrido físico. [Hallazgo y compilación corregida](PHASE_04_EVENT_FOLLOWUP.md).

**Núcleo implementado y disponible para demostración.** La Fase 04 sigue abierta
hasta auditoría independiente y decisión de Renato. El punto de partida fue
`c263ff38ad52c4c12075a124e845c600d0cb2e3b`; main, origin/main y main remoto
coincidían y el árbol e índice estaban limpios. La revisión de código probada
es `07c28f68a705333141faa55802106e490aabfc47`. Obtén la revisión de entrega
documental con `git log -1 --diff-filter=A -- docs/experiments/PHASE_04_RESULTS.md`.

| Commit de código | Incremento |
|---|---|
| `a31b51b` | Mandato y primer Inspector Win32 ejecutable. |
| `10e015c` | Registro central, eventos, topología, capacidades y sesión. |
| `2401205` | STA público de escritorios, renderer/fallback, diagnóstico y pruebas. |
| `07c28f6` | Renovación conservadora de identidad en lecturas manuales sin continuidad de eventos. |

## Arquitectura entregada

- `core/`: reductor C++20 portable, cola compartida con 01B, registro con
  IDs lógicos, snapshots y correlación de resultados. `platform/windows/`:
  huellas Win32, WinEvent, DPI, sesión y STA COM.
- `app/`: escritor único en el hilo principal, límites de tiempo, degradación
  y salida. Normalmente existen el hilo principal y el STA propio, además de
  hilos de Windows observados al medir. Safe mode inicia sin STA ni WinEvent.
- `ui/session_inspector/` y `ui/rendering/`: cuatro vistas nativas bilingües,
  navegación y selección locales, encabezado D2D/DirectWrite compartido con 03.
  Fallback nativo, diagnóstico y exportación local explícita.
- Reutilización: cola de 01B y modelos públicos/renderer de 03 extraídos a módulos
  compartidos. Se adaptaron el criterio de elegibilidad y límites de lectura
  de 01A/03, el agrupamiento y las generaciones de 01B, los principios de
  intención y revocación de 01C, la recuperación de 01D y el patrón gráfico
  de 02. Los experimentos conservan sus ejecutables y su alcance histórico.

[Grafo y decisiones de implementación](PHASE_04_DESIGN.md) ·
[Matriz K01–K14](PHASE_04_VALIDATION.md) · [Resultados](PHASE_04_RESULTS.md).

## Decisiones y ADR

| Decisiones | Estado |
|---|---|
| D105–D115 | Aplicadas en el incremento integrado. Identidad y solicitudes observacionales, escritor único, cola acotada y separación del STA. |
| D116–D120 | D22/D44 y G12 general vigentes. Inspector Win32 y ruta gráfica propia. Pertenencia pública parcial; política sintética conservada en 03. |
| D121–D126 | Modo seguro, diagnóstico, recuperación independiente, contratos y pruebas integrados. Cobertura física y métricas limitadas según K01–K14. |
| D127–D129 | ADR Proposed bajo revisión, evidencia y commits solo en main. D129 satisfecha para implementar y validar 04. |

[Mandato D105–D129](PHASE_04_OWNER_APPROVAL.md). ADR 0001, 0009 y 0010 mantienen
sus estados Accepted. 0002, 0011 y 0012 se extienden a Core. 0005, 0006, 0016,
0017 y 0018 mantienen sus alcances Accepted históricos. 0003, 0004, 0007,
0008, 0013, 0014 y 0015 permanecen Proposed. ADR 0019 Proposed documenta el
límite integrado pendiente de revisión. [Índice](../adr/README.md).

## Entrega y puerta siguiente

Compila y ejecuta según [Windows](../WINDOWS_DEVELOPMENT.md#fase-04--gwinnome-core).
Binario local de demostración `out/core04/app/Release/gwinnome.exe`. La
[guía G16](PHASE_04_MANUAL.md) incluye recuperación independiente. Si el STA
permanece bloqueado, conserva el PID, usa el Administrador de tareas para esa
instancia y relanza con `--safe-mode`. El bloqueo COM nativo indefinido queda
pendiente. Si una prueba lo confirma y se requiere salida limpia en esa
condición, el aislamiento físico necesita autorización propia.

Renato tiene pendientes el recorrido físico, Narrador, validación Linux nativa
y decisión tras auditoría independiente de ChatGPT. Una futura Fase 05 requiere
autorizar alcance, cerrar su evaluación de identidad/revocación y recuperar
cualquier barrera D44 aplicable antes de usar operaciones, además del diseño de
renderer, DPI, accesibilidad y restauración correspondientes. Se preservan
C04 histórico, REVIEW general de G12 y las limitaciones de W02/W08.

Custodia local en main. El remoto permanece en el cierre de la Fase 03 y la
Fase 05 permanece pendiente de autorización. [Inventario de evidencia](evidence/04/README.md).
