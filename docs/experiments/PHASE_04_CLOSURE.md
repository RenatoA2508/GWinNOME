# PHASE 04 — ACCEPTED WITH LIMITATIONS

Renato autorizó expresamente el cierre de **04 · Core Architecture and
Implementation** después de la auditoría independiente de ChatGPT. La
autorización disponible del propietario se registra textualmente.

> POr el momento apruebo y autorizo TODO para cerrar fase 04

[D130–D138](PHASE_04_OWNER_APPROVAL.md#cierre-formal-del-28-de-diciembre-de-2026)
formalizan el dictamen bajo esa autorización general. D01–D129 conservan
íntegros su texto y alcance.

**D22 Y D44 PERMANECEN VIGENTES.**

**FASE 05 Y POSTERIORES SIN AUTORIZACIÓN.**

## Revisiones y verificación

| Revisión | Papel en el expediente |
|---|---|
| `c263ff38ad52c4c12075a124e845c600d0cb2e3b` | Cierre de Fase 03 y base autorizada de Core. |
| `07c28f68a705333141faa55802106e490aabfc47` | Implementación original ensayada. Conserva su matriz y el hallazgo físico de actividad e identidad. |
| `8181c3ddfd2431d3209ffc22b931771688771da9` | Código corregido ensayado en Windows y base de código de Fedora 45 nativo en `ea6b8140125ef2de41cccad8a199a42efc566d7c`. |
| `7c8165dc2b527ab29ded269d609c70a532bad56d` | Expediente auditado. El diff desde `8181c3d` contiene únicamente documentación y evidencia. |

Al iniciar el cierre, Codex verificó que HEAD, `main`, `origin/main` y
`refs/heads/main` de GitHub correspondían a `7c8165d`, con el árbol y el
índice limpios. La revisión documental de cierre se localiza con
`git log -1 --diff-filter=A -- docs/experiments/PHASE_04_CLOSURE.md`.
[Expediente auditado en GitHub](https://github.com/RenatoA2508/GWinNOME/commit/7c8165dc2b527ab29ded269d609c70a532bad56d).

- **Pruebas automatizadas.** Windows corregido **24/24 PASS en Release**
  y **24/24 PASS en Debug**. En Fedora 45 nativo, Renato ejecutó la batería
  portable Release con **11/11 PASS**. Los resultados cubren las
  configuraciones, fixtures y entornos documentados.
- **Recorrido físico G16.** **PASS WITH LIMITATIONS** en el Release corregido.
  Renato comunicó las observaciones. En Task View la ventana sintética #350
  conservó su identidad en tres estados y se detectó el enmascaramiento.
  Pertenencia y GUID quedaron desconocidos. Se conservaron como transcripción
  las observaciones de las capturas y del diagnóstico exportado.
- **Verificación independiente.** ChatGPT leyó los resultados de CTest
  publicados y recalculó siete SHA-256 de archivos en GitHub. Coincidieron
  `event-followup/baseline-final.log`, `event-followup/build-Release.log`,
  `event-followup/build-Debug.log`, `event-followup/ctest-Release.log`,
  `event-followup/ctest-Debug.log`, `fedora45/LastTest.log` y
  `fedora45/CTestCostData.txt`. Esta verificación cubre los bytes
  versionados. Los originales locales, los binarios Windows, las capturas
  y el exportado físico original quedaron fuera de la inspección directa
  de ChatGPT. Las huellas originales previamente registradas conservan
  su propia procedencia.
- **Verificación del cierre.** Codex cotejó el alcance del diff, las
  revisiones, los blobs publicados presentes en el expediente local,
  sus huellas, la matriz y los enlaces documentales. El cierre formaliza
  las ejecuciones existentes.

[Resultados](PHASE_04_RESULTS.md) · [Registro físico y portable](PHASE_04_PHYSICAL_PORTABLE.md) ·
[Inventario y SHA-256](evidence/04/README.md).

## Matriz definitiva y alcance aceptado

La [matriz definitiva K01–K14](PHASE_04_VALIDATION.md#cobertura-consolidada-de-la-revisión-corregida)
queda en **5 PASS, 7 PASS WITH LIMITATIONS, 2 REVIEW y 0 FAIL**. K09
(sesión y energía) y K14 (recursos y regresiones) siguen REVIEW. Se admiten
como limitaciones que permiten cerrar el Core observacional. Las rutas
futuras que dependan de esas garantías requieren su propia evidencia.
La matriz histórica de `07c28f6` y el
[protocolo original](PHASE_04_TEST_PROTOCOL.md) conservan sus oráculos y límites.

D132 acepta [ADR 0019](../adr/0019-core-integration.md) exclusivamente para
la arquitectura integrada y observacional acreditada de Fase 04. Abarca el
proceso único modular, el dominio portable y los adaptadores Windows, el
escritor lógico único, snapshots inmutables, cola acotada, reconciliación
incremental y autoritativa, identidad observacional, correlación por
generaciones y STA opcional de observación pública. Abarca los contratos
tipados internos, el Inspector bilingüe, Direct2D/DirectWrite con fallback
Win32, el modo seguro y la recuperación independiente. D136 conserva
Core y `gwinnome.exe` como fundamento reutilizable para incrementos
expresamente autorizados.

ADR 0007, 0008, 0013 y 0015 siguen Proposed. ADR 0002, 0011 y 0012
conservan la extensión a Core de D109. ADR 0006 sigue Accepted
exclusivamente para la observación pública y la política sintética de
Fase 03. Los demás ADR Accepted conservan sus alcances históricos.
[Índice de ADR](../adr/README.md).

## Limitaciones y condiciones para incrementos autorizados

| Hallazgo o límite | Condición de reutilización y resolución |
|---|---|
| Cuarentena espontánea en ejecución normal, con inventario vigente. Causa y frecuencia desconocidas. | D134 acepta el aislamiento funcional observado. Los 30620 µs corresponden al último resultado aplicado. Core asigna `0x800705b4` durante la cuarentena, sin atribución a un método COM específico. Si un incremento necesita diagnosticarla, correlacionar disparador, solicitud, tiempos y retorno del STA con trazas dirigidas. |
| Un plazo lógico revoca el trabajo a nivel de Core. Una llamada síncrona puede seguir ejecutándose físicamente. La interacción entre temporizador y resultado tardío puede repetir la cuarentena, publicar de forma redundante e incrementar la generación. | La ruta repetida se identificó en fuentes y carece de reproducción física acreditada. Verificar el orden de los mensajes y resultados en un incremento autorizado que dependa de esa semántica. [Revisión del código](PHASE_04_PHYSICAL_PORTABLE.md#revisión-de-la-implementación-para-auditoría). |
| Bloqueo COM nativo indefinido **NOT MEASURED**. El monoproceso comparte el destino del STA durante el apagado si nunca retorna. | Mantener la terminación por PID como recuperación independiente de emergencia. La salida limpia exige el retorno del trabajador. Si una ruta futura requiere una garantía más fuerte, acreditar el caso y evaluar el aislamiento físico bajo D107 con autorización propia. |
| Las observaciones previas de pertenencia pueden conservarse con vigencia obsoleta. La asignación de GUID es parcial. Reutilización indistinguible de HWND y pérdida silenciosa quedan fuera de las garantías. | Los consumidores futuros deben comprobar `workspace_freshness` y las generaciones aplicables antes de usar pertenencia. Mantener incertidumbre explícita, invalidación conservadora y D22. |
| F5 tras suspensión de Fase 04 quedó sin detalle suficiente. Narrador fue comunicado, con cobertura por control e idioma incompleta. | K09 conserva REVIEW, G12 general conserva REVIEW y D44 mantiene la barrera interna de Modern Standby. Antes de depender de reanudación automática o de una cobertura accesible más amplia, verificar el recorrido y el oráculo correspondiente en un incremento autorizado. W08 mantiene el F5 histórico de Fase 03. |
| Reposo físico controlado, wakeups, GPU atribuible, estabilidad prolongada y fugas pendientes. Las capturas perturbaron el reposo físico y las muestras de unos 12 s son caracterización. | K14 conserva REVIEW. D25 y D26 siguen abiertos. Los presupuestos históricos se conservan bajo D126. Si se amplía el uso, medir con una línea base comparable, atribución y ventana apropiada al objetivo. |
| Compatibilidad acotada a las builds, hardware y rutas acreditadas. | Comprobar capacidades y permisos en ejecución y verificar cualquier entorno o ruta adicional que el incremento requiera. |

Se conservan **D22, D44, D79, D103, D25 y D26**, el **FAIL histórico de C04**,
el **REVIEW general de G12** y las limitaciones aceptadas de **W02 y W08**.
Nivel 1, usuario estándar, Explorer y DWM activos, autoridad de Windows
sobre escritorios reales, identidades exclusivamente observacionales y
recuperación independiente delimitan la aceptación. Las mutaciones de
ventanas externas, captura, integraciones privadas, reemplazo de Explorer,
atajos globales y operaciones con barreras de seguridad pendientes quedan
fuera de su alcance.

## Custodia y próxima autorización

D137 mantiene el desarrollo incremental, la reutilización de evidencia y
la validación proporcionada bajo D79 y D103. D138 limita esta entrega al
cierre documental con commit local en `main`. Cualquier implementación
posterior, incluida Activities Overview, requiere una autorización separada.
Pushes y releases requieren autorización expresa.
[Handoff y binario de referencia](GWinNOME-FASE-04-HANDOFF.md) · [Roadmap](../ROADMAP.md).
