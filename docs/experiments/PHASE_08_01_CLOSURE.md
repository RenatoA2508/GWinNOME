# 08.1 y 08.1-R · ACCEPTED WITH LIMITATIONS

Renato aprobó la auditoría independiente de ChatGPT, el recorrido físico de la G16 y el cierre consolidado el 1 de enero de 2027. D287 formaliza el cierre sin repetir campañas. D288 acepta ADR 0030 exclusivamente para la arquitectura observacional integrada acreditada. [Aprobación](PHASE_08_01_OWNER_APPROVAL.md#cierre-definitivo) · [ADR 0030](../adr/0030-integrated-workspace-overview.md)

## Revisiones y evidencia

Al iniciar, el árbol y el índice de `main` estaban limpios. HEAD, `origin/main` y la punta de GitHub consultada mediante su conector coincidían en `646149661d3536062fc74df275c0a8e782c79378`. El intento SSH local de `ls-remote` fue bloqueado al crear la tubería de Git. La revisión de código de 08.1-R fue `00eca86025121e1a33294ca96a74e32ae47be6d2`.

| Procedencia | Hallazgo y alcance |
|---|---|
| Auditoría independiente aprobada | 21/21 huellas SHA-256 de código fuente verificadas por ChatGPT. La verificación documental confirma el alcance, los resultados y sus limitaciones. |
| Automatización en G16 | Windows Release 47 PASS, 4 FAIL y 1 SKIP. Debug 48 PASS, 3 FAIL y 1 SKIP. Recuperación Release pasó en repetición. |
| Automatización portable | 39/39 pruebas GCC en WSL2. Fedora nativo para la corrección sigue NOT MEASURED. |
| Comparación histórica | El fallo de primer plano de pantallas y miniaturas se reprodujo en la base. Los fallos de búsqueda y entrada se reprodujeron en la implementación anterior antes de ejercitar el editor. Los registros conservan sus respectivos FAIL, SKIP, REVIEW y NOT MEASURED. |
| Recorrido físico | Renato confirmó que el recorrido posterior a 08.1-R en G16 fue correcto. Su confirmación es general. No aporta un registro separado de cada transición de foco, de la pertenencia de la terminal remota, del alto contraste, DPI o Narrador. |

| Corrección | Dictamen consolidado | Límite |
|---|---|---|
| R01 · Ciclo de vida | PASS WITH LIMITATIONS | Evidencia portable, Escape y reapertura en Windows y recorrido general. La secuencia nativa de foco real conserva SKIP. |
| R02 · Prioridad y pertenencia | PASS WITH LIMITATIONS | Candidata priorizada, grupo actual real y F5. Falta acreditar individualmente la terminal remota y la cobertura de pertenencia sigue parcial. |
| R03 · Nombres y navegación | PASS | En el alcance probado de controles nativos, selección, sincronización y UIA ES/EN. |
| R04 · Transparencia del Dash | PASS WITH LIMITATIONS | Regresiones dirigidas y recorrido general. El contraste físico y las comprobaciones ópticas individuales conservan sus límites. |
| R05 · Separación y distribución | PASS WITH LIMITATIONS | Geometría automatizada y recorrido general, con cobertura física por configuración pendiente. |

[WM01–WM10](PHASE_08_01_VALIDATION.md#dictamen-consolidado) · [Resultados y custodia](PHASE_08_01_RESULTS.md) · [Manifiesto de fuente](evidence/08.1-r/source.sha256)

Core y Activities comparten una proyección observacional con dos consultas públicas, identidad lógica propia, filtro local común y tarjetas estáticas elegibles. Windows conserva el control de la topología nativa y las operaciones. D22 y D44 permanecen vigentes. D289–D292 delimitan la continuación de 08.2 y la puerta operativa. El cierre documental se registra localmente en `main`.
