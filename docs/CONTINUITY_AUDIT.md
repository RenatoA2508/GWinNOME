# Auditoría de continuidad documental

## Alcance y hallazgos

Renato autorizó reorganizar y ampliar la documentación para que cualquier agente pueda continuar el proyecto desde el repositorio. El encargo cubre documentación, verificación y un commit local en main. D270 mantiene la puerta de implementación de Fase 08.

Se cotejaron las páginas de entrada, los documentos generales, los ADR 0001–0029, las decisiones y los expedientes de fases 00–07, junto con los puntos de entrada del código, las reglas CMake, los presets, el registro CTest y las guías de recuperación. La revisión oficial de partida fue `34d80f4`, corroborada en `refs/heads/main` mediante una consulta de solo lectura a GitHub. Es la base de esta auditoría. Para comprobar la revisión vigente, seguir el [handoff](AGENT_HANDOFF.md#qué-verificar-en-cada-sesión).

| Hallazgo | Resolución |
|---|---|
| AGENTS.md, README, contexto y roadmap repetían hitos y autorizaciones. El contexto se presentaba como continuidad para herramientas de IA concretas. | AGENTS.md define el procedimiento común. El handoff mantiene estado, entorno y siguiente tarea. README describe capacidades y el contexto enlaza referencias. Los expedientes conservan la cronología. |
| El alcance general todavía destacaba el mandato de 01D y listaba como abiertas decisiones de stack ya acreditadas. El índice de ADR presentaba algunas decisiones solo en notas posteriores y omitía D144 en tres rótulos. | Se actualizaron las referencias a las fases y al alcance de ADR 0002, 0011 y 0012 con D109 y D144. Se incorporaron 0022–0029 a la tabla de ADR y se enlazaron los dictámenes acreditados. |
| Las decisiones estaban dispersas y algunos IDs aparecían también en propuestas o síntesis históricas. | El índice registra D01–D270 una vez por ID, enlazados a la aprobación. D168 y D231–D233 se recuperan de texto de cierre. D245–D252 usan la correspondencia restituida en el [mandato 07.1](experiments/PHASE_07_01_OWNER_MANDATE.md) y el cambio `22cad49`. Los registros anteriores permanecen en el historial. |
| En el expediente 05 las propuestas D165–D167 y la aprobación posterior aparecen en secciones contiguas. ADR 0020 aparece como Proposed en cierres históricos de 05. | Se enlazaron la [aprobación de 05.4](experiments/PHASE_05_04_CLOSURE.md), sus condiciones y la excepción D168. La lectura actual de ADR 0020 se vincula a D169. La redacción histórica se preserva. |
| Los estados de matrices, observaciones humanas y auditorías tenían reglas dispersas. Una aprobación global podía leerse como cobertura de cada paso. | Se consolidaron las clases de evidencia y custodia. Se conservaron, por ejemplo, el FAIL original de G12 y su PASS dirigido, G12 general REVIEW y la separación entre Semi-R2 y la confirmación de la opción C. [Evidencia](EVIDENCE_POLICY.md) · [G12](experiments/PHASE_02_G12_DISPLAY_VALIDATION.md) · [07.2](experiments/PHASE_07_02_RESULTS.md). |
| La guía del Core enlazaba un fragmento antiguo del recorrido G16. | Se actualizó el fragmento para apuntar a la cabecera actual del protocolo. [Guía 04](experiments/PHASE_04_MANUAL.md). |
| La [intención posterior sobre visibilidad](experiments/PHASE_05_OWNER_APPROVAL.md#revisión-y-visibilidad) quedó pendiente de resolución expresa. La procedencia de A08 en 01A sigue indeterminada por la metadata incompleta. | D12 sigue siendo la política registrada y el cambio de visibilidad conserva su puerta. Se conserva la incertidumbre de A08 y la separación de series según el [dictamen 01A](experiments/PHASE_01A_CLOSURE.md#qué-se-probó-y-cuándo). |

## Prueba de incorporación con material versionado

El recorrido partió de una copia del índice de Git en un directorio vacío. El escenario presupuso acceso al repositorio, sin contexto previo, archivos de usuario ni originales privados. Se siguieron las referencias de AGENTS.md y se contrastó cada respuesta con la fuente indicada.

| Pregunta del agente | Respuesta reconstruida y fuente |
|---|---|
| ¿Qué es el producto y qué existe? | Shell complementario nativo Nivel 1, con Core observacional, Inspector, Overview, catálogo y búsqueda, Top Bar y Dash. La AppBar es opt-in. [Mapa del código](AGENT_HANDOFF.md#arquitectura-y-mapa-del-código) · [Capacidades](AGENT_HANDOFF.md#capacidades-y-límites-de-uso). |
| ¿Qué fases están cerradas y cuál es la siguiente tarea? | 00 completada. 01A con excepciones documentadas. 01B–01D y 02–07 aceptadas con limitaciones en sus respectivos expedientes. Fase 08 admite análisis, diseño y planificación bajo D270. La implementación y las nuevas operaciones exigen aprobación expresa. [Fases](AGENT_HANDOFF.md#estado-y-siguiente-tarea-autorizada) · [D267–D270](experiments/PHASE_07_OWNER_APPROVAL.md). |
| ¿Qué puedo usar y cómo pruebo? | Identificar alcance en [DECISIONS.md](DECISIONS.md), localizar código y pruebas mediante el handoff y usar los [comandos de build](AGENT_HANDOFF.md#compilar-y-comprobar). Separar modelo portable, comportamiento Windows e instalación física. Los pilotos conservan su build, destino, gesto y verificación previa. |
| ¿Cómo preservo Windows y recupero una sesión? | Usar Nivel 1 y cuenta estándar, conservar Explorer y DWM, aplicar D22, D44 y las restricciones de autoridad. Preservar la salida nativa y seguir la recuperación independiente desde la misma sesión. Una reserva activa o incierta tiene una ruta específica y restitución verificable. [Seguridad](SECURITY.md) · [Rescate 07.2](experiments/PHASE_07_02_RECOVERY.md). |
| ¿Cómo entrego? | Conservar resultados y riesgos con sus revisiones y huellas, registrar la auditoría pertinente, actualizar el handoff y hacer un commit documental local en main para esta tarea. La publicación requiere autorización. [Protocolo](../AGENTS.md) · [Evidencia](EVIDENCE_POLICY.md). |

## Estado actual tras Fase 08.1

Nota de continuidad (no modifica el registro histórico de esta auditoría): Renato aprobó expresamente y sin modificaciones las decisiones D271–D285 y autorizó exclusivamente la implementación, compilación, validación y documentación de Fase 08.1 — Integrated Workspace Overview sobre `main` (revisión `d912b6b`). El incremento está comprometido localmente en `main` y detenido en REVIEW a la espera de la auditoría independiente de ChatGPT y de la aceptación expresa de Renato. D270 queda cumplida por este incremento; su implementación está limitada a 08.1. No se ha cerrado formalmente 08.1 ni se ha iniciado 08.2, 08.3, 08.4 ni Fase 09. Véase [AGENT_HANDOFF.md](AGENT_HANDOFF.md#estado-y-siguiente-tarea-autorizada), [DECISIONS.md §08.1](DECISIONS.md#081--integrated-workspace-overview) y [GWinNOME-FASE-08-01-HANDOFF.md](experiments/GWinNOME-FASE-08-01-HANDOFF.md).

## Verificación

- Se comprobaron 2.399 enlaces Markdown locales en 258 documentos, incluidos los fragmentos de encabezado, sin referencias rotas detectadas después de la corrección. Se comprobó la trazabilidad y unicidad de D01–D285 (incluidas D271–D285) y la correspondencia de los estados de ADR 0001–0030 con sus expedientes. La consulta del remoto validó el acceso al repositorio oficial. Las URLs técnicas externas históricas conservaron sus referencias de origen.
- Se configuró el preset Windows x64 en un directorio nuevo ignorado por Git. Con Windows 11 26H2 26300.10251, MSVC 19.44.35230.0, SDK 10.0.26100.0 y CMake/CTest 3.31.6-msvc6 se compiló `gwinnome` y se ejecutó `ctest -C <configuración> -L '^portable$'` en el árbol de compilación. Release 35/35 y Debug 35/35. El preset Linux se cotejó con CMakePresets.json.
- La comprobación usa evidencia publicada para el comportamiento nativo y los recorridos físicos. Los originales privados, la batería de integración Windows y los ensayos físicos quedan fuera de esta verificación documental. Conservan los resultados y límites de sus expedientes.
