# Evidencia y auditoría

Esta guía reúne prácticas documentadas en [TESTING.md](TESTING.md), [D73 y D75–D80](experiments/PHASE_02_OWNER_APPROVAL.md), [D128 y D130–D138](experiments/PHASE_04_OWNER_APPROVAL.md) y [D163](experiments/PHASE_05_OWNER_APPROVAL.md). Los oráculos, mandatos y dictámenes de cada expediente conservan su alcance.

## Resultados y clase de afirmación

| Resultado | Uso |
|---|---|
| PASS | El oráculo aplicable se cumplió en la revisión, configuración y entorno registrados. |
| FAIL | El oráculo aplicable falló o la cobertura incumplió el criterio previo. Conservar la fila original aunque haya corrección o PASS dirigido posterior. |
| REVIEW | La evidencia es parcial, incierta, contradictoria o necesita revisión para emitir un dictamen. Indicar qué faltó o qué riesgo mantiene abierto. |
| PASS WITH LIMITATIONS | Cumplimiento acreditado dentro de condiciones o excepciones explícitas. Registrar el alcance y conservar los casos individuales pendientes o fallidos. |
| NOT MEASURED | No se midió el caso o la métrica. Conservar también los estados de omisión, interrupción y denegación usados por la matriz original. |

**ACCEPTED WITH LIMITATIONS** es un dictamen del propietario sobre una fase o incremento. Las filas de su matriz conservan sus clasificaciones. Citar autor, revisión, entorno, oráculo y evidencia. Un intento exitoso acotado, un código de retorno o una ausencia de fallo observado por sí solos carecen de alcance para declarar éxito en un caso sin evidencia.

| Clase | Qué acredita |
|---|---|
| Contrato de API o hecho de fuente | Lo que documenta la fuente consultada o muestra el código en una revisión. Registrar URL, fecha, revisión, archivo y símbolo según proceda. |
| Hipótesis | Interpretación por comprobar. Identificar la incertidumbre y el posible modo de distinguirla. |
| Propuesta | Diseño o decisión pendiente. El estado Proposed y su evidencia motivan revisión del propietario. |
| Decisión aprobada | Alcance que Renato autorizó en el expediente, con sus restricciones. |
| Evidencia automatizada o instrumental | Qué comprobó el banco o instrumento, bajo qué entorno, con qué entradas, sustitutos, condiciones y resultado. Distinguir cancelación lógica de efecto físico y despacho de efecto observado. |
| Observación física | Qué observó la persona, cuándo y en qué equipo. Atribuir el relato y distinguir instrumentación de percepción. Un recorrido global favorable conserva los pasos individuales sin acreditar. |

## Custodia y reproducción

1. Fijar caso, oráculo, revisión de fuente, configuración, entorno, comandos y versiones de herramientas. Registrar fecha y hora, resultado, código de salida, bloqueos, permisos denegados o carencias de entorno. Identificar por separado build, revisión auditada y commit de cierre.
2. Guardar originales y manifiesto SHA-256 donde indique el protocolo. Registrar huellas de artefactos pertinentes y cotejar ubicación, nombre, hash y cobertura del manifiesto antes de citar una coincidencia. Usar `Get-FileHash -Algorithm SHA256 -LiteralPath <archivo>` en PowerShell o `sha256sum -- <archivo>` en Linux. La huella verifica integridad respecto al manifiesto citado. Identificar quién verificó qué, incluidos originales o ejecutables que quedaron fuera de su alcance.
3. Conservar originales, fallos, intentos abortados, discrepancias y filas sin medir. Referenciar cada repetición o derivado por separado y explicar su relación con el original. Reutilizar resultados cuando entorno, revisión, código relevante y oráculo sean pertinentes. Justificar un rerun según D79, D103 y D137.
4. Revisar cada copia antes de publicarla. Mantener fuera de Git originales privados, datos de ventanas de usuario, títulos y contenido sensible, credenciales, identificadores de dispositivo, diarios binarios y rutas personales. Versionar solo material saneado y autorizado, más las referencias y huellas que el expediente permita. Conservar metadatos de custodia publicables suficientes para incorporar a otro agente aunque los originales requieran acceso separado.
5. Si falta acceso a un original, registrar qué se puede corroborar mediante el resumen o el manifiesto y qué queda sin cotejo. La revisión documental, la reproducción técnica y la observación física tienen alcances propios.

## Auditoría independiente y decisión

Registrar quién revisó, la revisión exacta, la documentación y el código examinados, los originales y huellas cotejados, las pruebas que se reprodujeron y las limitaciones. Comparar el dictamen con el mandato, las matrices y los riesgos residuales. La aceptación requiere el registro expreso de Renato cuando así lo establezca el mandato. Una plataforma concreta de IA o su historial privado son prescindibles si el expediente público conserva el dictamen y su trazabilidad.

Ejemplos de custodia y separación de alcances. [01B R2](experiments/evidence/01b/r2/README.md) · [05.5-A, correlación y originales locales](experiments/PHASE_05_05_EVIDENCE.md) · [07.2, matriz, SHA-256 e intentos históricos](experiments/PHASE_07_02_RESULTS.md).
