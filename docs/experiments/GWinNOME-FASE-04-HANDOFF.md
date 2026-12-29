# GWinNOME · handoff Fase 04

**PHASE 04 — ACCEPTED WITH LIMITATIONS.** La auditoría independiente de ChatGPT
y la aprobación expresa de Renato constan en el [cierre formal](PHASE_04_CLOSURE.md).
El punto de partida fue el cierre de Fase 03
`c263ff38ad52c4c12075a124e845c600d0cb2e3b`. La matriz original corresponde a
`07c28f68a705333141faa55802106e490aabfc47`. Windows probó el código corregido
`8181c3ddfd2431d3209ffc22b931771688771da9` y Renato ejecutó el portable sobre
la base documental `ea6b8140125ef2de41cccad8a199a42efc566d7c`. Antes de cerrar,
HEAD, `main`, `origin/main` y `main` de GitHub coincidían en el expediente
auditado `7c8165dc2b527ab29ded269d609c70a532bad56d`, con árbol e índice limpios.
El cierre se registra en un commit local sobre esa base. Para localizarlo,
usar `git log -1 --diff-filter=A -- docs/experiments/PHASE_04_CLOSURE.md`.

| Commit de código | Incremento |
|---|---|
| `a31b51b` | Mandato y primer Inspector Win32 ejecutable. |
| `10e015c` | Registro central, eventos, topología, capacidades y sesión. |
| `2401205` | STA público de escritorios, renderer/fallback, diagnóstico y pruebas. |
| `07c28f6` | Renovación conservadora de identidad en lecturas manuales sin continuidad de eventos. |
| `8181c3d` | Clasificación de eventos, identidad verificable, correlación de solicitudes y fixture identificable. |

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
| D127–D129 | ADR Proposed durante la implementación, evidencia y commits solo en main. D129 satisfecha para implementar y validar 04. |
| D130–D138 | Dictamen final, ADR 0019 acotado, preservación de barreras y reutilización en incrementos expresamente autorizados. |

[Mandato D105–D129](PHASE_04_OWNER_APPROVAL.md). ADR 0001, 0009 y 0010 mantienen
sus estados Accepted. 0002, 0011 y 0012 se extienden a Core. 0005, 0006, 0016,
0017 y 0018 mantienen sus alcances Accepted históricos. 0003, 0004, 0007,
0008, 0013, 0014 y 0015 permanecen Proposed. ADR 0019 está Accepted
solo para la arquitectura integrada y observacional acreditada de Fase 04. [Índice](../adr/README.md).

## Entrega y puerta siguiente

Compila y ejecuta según [Windows](../WINDOWS_DEVELOPMENT.md#fase-04--gwinnome-core).
El binario histórico se generó en `out/core04/app/Release/gwinnome.exe`.
Binario corregido de referencia `out/core04-followup/build/app/Release/gwinnome.exe`,
SHA-256 `66c7c0fb86c1324477b66a5ab84ac27bd0e04913cb174c8149bfafcaf2d3c383`. La
[guía G16](PHASE_04_MANUAL.md) incluye recuperación independiente. Si el STA
permanece bloqueado, conserva el PID, usa el Administrador de tareas para esa
instancia y relanza con `--safe-mode`. El bloqueo COM nativo indefinido queda
pendiente. Si una prueba lo confirma y se requiere salida limpia en esa
condición, el aislamiento físico necesita autorización propia.

La [matriz definitiva](PHASE_04_VALIDATION.md) conserva los resultados
históricos y fija 5 PASS, 7 PASS WITH LIMITATIONS, 2 REVIEW y 0 FAIL.
Windows corregido pasó 24/24 en Release y Debug. Fedora 45 nativo pasó 11/11.
El recorrido físico de Renato queda PASS WITH LIMITATIONS. ChatGPT verificó
independientemente las siete trazas versionadas y sus huellas, además de los
resultados de CTest publicados. La inspección de cierre solo fue documental.
[Resultados](PHASE_04_RESULTS.md) · [Custodia](evidence/04/README.md).

## Barreras y siguiente autorización

El aislamiento funcional del STA permitió mantener vigente el inventario
durante una cuarentena espontánea. Siguen pendientes su causa y frecuencia,
la reproducción de la posible cuarentena repetida y el bloqueo COM nativo
indefinido. Los consumidores futuros de pertenencia deben comprobar
`workspace_freshness` y generaciones. F5 tras suspensión y estado del
proveedor tras el último reinicio quedaron sin especificar. La cobertura por
control e idioma de Narrador, Modern Standby y recursos prolongados conservan
sus límites. [Registro físico](PHASE_04_PHYSICAL_PORTABLE.md) ·
[Condiciones de reutilización](PHASE_04_CLOSURE.md#limitaciones-y-condiciones-para-incrementos-autorizados).

D22 y D44 permanecen vigentes, junto con D79, D103, D25 y D26, C04 histórico,
G12 general REVIEW y W02/W08. Nivel 1, usuario estándar, Explorer y DWM
activos y autoridad de Windows delimitan el Core reutilizable.
**Fase 05 y posteriores permanecen sin autorización.** La próxima puerta
es un mandato separado de Renato para el alcance concreto y sus barreras.
