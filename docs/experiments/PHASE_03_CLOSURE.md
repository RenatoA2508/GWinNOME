# PHASE 03 — ACCEPTED WITH LIMITATIONS

Renato, propietario de GWinNOME, aprobó expresamente el cierre de **03 · Workspace Experiments** el 28 de diciembre de 2026, después de conocer y aprobar la auditoría independiente de ChatGPT. La aceptación cubre la implementación experimental de Workspace Explorer, sus evidencias, limitaciones y riesgos residuales. [Decisiones D97–D104](PHASE_03_OWNER_APPROVAL.md#cierre-formal-del-28-de-diciembre-de-2026).

**D22, D44 Y D79 PERMANECEN VIGENTES.**

**Estado al cierre de 03. PHASE 04 AND SUBSEQUENT PHASES — NOT AUTHORIZED.**

El estado posterior de Core consta en el [cierre de Fase 04](PHASE_04_CLOSURE.md).

## Auditoría independiente y verificación de cierre

ChatGPT revisó mediante la integración de GitHub la rama oficial y sus commits, documentación y código de Workspace Explorer, equivalencia del código validado en Windows y Fedora, cambios posteriores a la implementación, originales publicados, matriz W01–W08, cumplimiento de D81–D96, vigencia de D22, D44 y D79, diagnóstico de las 88 publicaciones degradadas y estrategia de ADR 0006. La auditoría concluyó que dentro del alcance experimental aprobado no había defectos bloqueantes identificados que justificaran prolongar la fase. No requirió cambios de código ni repetición de pruebas. [Revisión auditada en GitHub](https://github.com/RenatoA2508/GWinNOME/commit/cc74fb44b3be3c1cc4c266e44030d89634f7e9a0).

Al iniciar el cierre documental, Codex comprobó que `main`, `HEAD`, `origin/main` y la punta oficial consultada con `git ls-remote` correspondían a `cc74fb44b3be3c1cc4c266e44030d89634f7e9a0`. El árbol y el índice estaban limpios. El cierre anterior de Fase 02 corresponde a `c47522187293a444b04ced670b825dbb42bf446f`. El commit local de cierre se localiza con `git log -1 --diff-filter=A -- docs/experiments/PHASE_03_CLOSURE.md`.

## Matriz definitiva W01–W08

| Caso | Dictamen |
|---|---|
| W01 — Política dinámica | PASS |
| W02 — Topología y pertenencia | PASS WITH LIMITATIONS |
| W03 — Concurrencia | PASS WITH LIMITATIONS |
| W04 — Minimización y modales | PASS WITH LIMITATIONS |
| W05 — Monitores | PASS WITH LIMITATIONS |
| W06 — Fallos del proveedor | PASS WITH LIMITATIONS |
| W07 — Capacidades y seguridad | PASS |
| W08 — Salida y recuperación | PASS WITH LIMITATIONS |

**2 PASS, 6 PASS WITH LIMITATIONS y 0 casos bloqueantes** dentro del alcance aprobado. El dictamen se limita al experimento. La seguridad general y la preparación para producción quedan fuera de esta aceptación. [Matriz con evidencia por caso](PHASE_03_VALIDATION.md#w01w08).

## Resultados y custodia

| Entorno o conjunto | Resultado conservado |
|---|---|
| ASUS ROG Strix G16, Windows 11 Pro x64 26300.10251, Fase 03 | Release 4/4 PASS y Debug 4/4 PASS |
| Regresión completa Windows | Release 37/38 y Debug 35/35 |
| GCC en Ubuntu bajo WSL | 3/3 PASS |
| Fedora 45 nativo x86-64 en la G16 | 3/3 PASS, código de salida 0 |

`input.C04` conserva el FAIL histórico de Release. Esta ejecución reprodujo el fallo en la comprobación de colisión, sin identificar al titular del atajo ni volver a medir el código Win32 1409. ChatGPT verificó directamente por GitHub el original de Fedora 45 y la traza del recorrido físico Windows. Sus huellas coinciden con el expediente. Codex verificó localmente los otros siete artefactos, que quedan fuera de la inspección directa de ChatGPT mediante GitHub. Los originales se conservan byte por byte. [Validación](PHASE_03_VALIDATION.md) · [Originales y SHA-256](evidence/03/README.md).

## Limitaciones aceptadas

- **Agrupación parcial por GUID.** Las 88 publicaciones de la primera instancia instrumentada fueron degradadas. En 79 faltaron dos GUID y en nueve faltaron tres. Esas filas conservaron pertenencia confirmada al escritorio activo y quedaron fuera de los grupos por GUID. La traza no atribuye cada ausencia a una respuesta individual del proveedor y no descarta causas concurrentes. La auditoría consideró correcto conservar esa incertidumbre. D100 mantiene la agrupación parcial y reserva cualquier mecanismo privado para una autorización independiente. Quedan excluidos los identificadores ficticios y las deducciones de pertenencia no acreditadas.
- **Suspensión y recuperación.** Se observó actualización automática tras Win+L y desbloqueo, y actualización con F5 tras suspensión y reanudación. Se acreditaron Escape, cierre convencional, terminación independiente por PID, continuidad del fixture y acceso posterior a Task View y Explorer. La barrera de Modern Standby sigue vigente bajo D44 y el resultado general de G12 sigue REVIEW.
- **Accesibilidad.** Renato confirmó que Narrador funcionó durante el paso 7. Es evidencia humana directa limitada a ese paso.
- **Compatibilidad y concurrencia.** La compatibilidad nativa se acredita en Windows 11 Pro x64 26300.10251. Quedan sin ensayo dirigido el bloqueo indefinido de COM, el reinicio de Explorer, las ráfagas físicas extremas y la desaparición de ventanas durante consultas. La convergencia automática multimonitor queda sin cuantificar.
- **Rendimiento.** Las mediciones de recursos conservan sus condiciones. En el recorrido físico, la primera publicación figura a **17,519126 s** desde la entrada y su reconciliación interna duró **3,020 ms**. La diferencia queda sin causa atribuida. Los **51,9–60,6 ms** de primera publicación en los smoke tests describen esas ejecuciones. La estabilidad prolongada, la ausencia de fugas y el cumplimiento general de presupuestos gráficos quedan fuera de lo acreditado. [Mediciones y condiciones](PHASE_03_VALIDATION.md#medición-ligera).

## ADR y reutilización

D98 acepta ADR 0006 exclusivamente para la alternativa C experimental. Incluye las dos consultas públicas autorizadas de `IVirtualDesktopManager`, Windows como autoridad de los escritorios reales, agrupación parcial, identidad lógica independiente, incertidumbre explícita, invalidación por generaciones, política dinámica sobre datos propios y separación entre observación y autoridad operativa. A queda como referencia nativa y B como comparación documental y experimental dentro de sus límites previos. [ADR 0006](../adr/0006-workspaces.md).

El backend de producción, las mutaciones en escritorios reales o ventanas externas, la integración COM privada, la captura WGC y las operaciones afectadas por D22/D44 quedan fuera de esta aceptación. El [handoff](GWinNOME-FASE-03-HANDOFF.md#componentes-reutilizables) identifica el ejecutable, los componentes acreditados y sus condiciones de reutilización. Una integración en GWinNOME Core o Activities Overview requiere su propia autorización. D79 sigue rigiendo el desarrollo incremental y D103 limita cualquier repetición a necesidades técnicas demostradas dentro de incrementos autorizados.

D104 autorizó exclusivamente este cierre documental y sus commits locales en `main`. Al cerrar 03, las fases posteriores quedaron sujetas a autorización expresa e independiente de Renato. [Contexto](../PROJECT_CONTEXT.md) · [Roadmap](../ROADMAP.md).
