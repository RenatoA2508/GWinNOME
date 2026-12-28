# PHASE 02 — ACCEPTED WITH LIMITATIONS

Renato, propietario de GWinNOME, aprobó expresamente el cierre de **02 · Render and Composition Experiment** el 28 de diciembre de 2026 (America/Guayaquil). Aceptó los resultados experimentales, sus limitaciones, los riesgos residuales y las orientaciones acotadas. Autorizó la documentación, la conservación de evidencia y los commits locales de cierre en `main`. Las decisiones quedan registradas como [D75–D80](PHASE_02_OWNER_APPROVAL.md#cierre-formal-del-28-de-diciembre-de-2026).

**D22 Y D44 PERMANECEN VIGENTES.**

**FASE 03 Y POSTERIORES SIN AUTORIZACIÓN.**

## Revisión y verificación

Al iniciar, el árbol y el índice estaban limpios. `main`, `origin/main` y `refs/heads/main` en el remoto oficial, consultado por `git ls-remote`, coincidían en `59faf72ecbda0b06be3097c2675c0c09a00e40cb`. El commit local posterior registra exclusivamente este cierre documental y el inventario de evidencias. Cada ensayo conserva su revisión y su binario en sus manifiestos. Para localizar el commit de cierre, usar `git log -1 --diff-filter=A -- docs/experiments/PHASE_02_CLOSURE.md`.

Codex verificó en Windows los SHA-256 externos e internos de los dos ZIP definitivos y de los cuatro ZIP publicados. Contrastó las copias archivadas de los ZIP publicados y de PresentMon con el repositorio, verificó el enlace del suplemento al expediente y cotejó la huella y el resultado 3/3 del registro original de Fedora. El índice incluido en el ZIP definitivo corresponde a `5a41e3e`, anterior al registro del suplemento en `59faf72`. Los paquetes se conservan intactos en las rutas locales fijadas en el [índice de evidencias](evidence/02/README.md#custodia-y-verificación-de-cierre). El cierre usó comprobaciones de documentación y archivos existentes. Las campañas y pruebas funcionales corresponden a las ejecuciones históricas registradas.

ChatGPT revisó la documentación publicada y el registro original de Fedora 45. El [complemento histórico](PHASE_02_COMPLEMENT.md) registra además su revisión de los tres ZIP de la entrega inicial. La inspección directa de los bytes del expediente definitivo y del suplemento G12 corresponde a Codex. La auditoría independiente de ambos ZIP sigue sin completarse.

## Matriz definitiva G01–G12

La [validación final](PHASE_02_FINAL_VALIDATION.md#matriz-g01g12) conserva el detalle de los oráculos, las observaciones y las excepciones por caso.

| Caso | Dictamen | Alcance acreditado y límite |
|---|---|---|
| G01 | PASS WITH LIMITATIONS | 3/3 de 02 en Windows Release y Debug por configuración y 3/3 en Fedora 45 nativo. Batería histórica 33/34 Release y 31/31 Debug. C04 de 01C conserva FAIL por conflicto ambiental Win32 1409, con titular del atajo desconocido. |
| G02 | PASS | Arranque A–D y panel Win32 operativo tras el fallo de inicialización inyectado. |
| G03 | REVIEW | Patrón premultiplicado verificado internamente. Orden, halos, recorte y opacidad de grupo en pantalla carecen de observación específica. |
| G04 | PASS WITH LIMITATIONS | UIA ES/EN con 17 botones por idioma, salida y Escape sintético. Legibilidad, navegación completa por teclado y Narrador ES/EN con cobertura física parcial. |
| G05 | PASS WITH LIMITATIONS | 1/5/10/20 miniaturas y ciclo de alta, restauración y baja. Orden, etiquetas y recorte visibles con observación agrupada. Primera imagen fría/caliente NOT MEASURED. |
| G06 | PASS WITH LIMITATIONS | WGC sobre fixtures propios con límites, resize, baja y rechazo ensayados. El bloqueo histórico conserva FAIL y se registra la repetición corregida. Indicadores y protección visual carecen de confirmación individual. |
| G07 | PASS WITH LIMITATIONS | Oráculos internos y observación de inversión A/B. Cobertura incompleta de interrupción, resize y cancelación. Cadencia visible NOT MEASURED. |
| G08 | PASS WITH LIMITATIONS | Política 96/120/144/192 DPI y traslado físico de B entre 96/120 DPI con origen negativo. Desconexión y escalas físicas 150/200 % sin verificación específica. |
| G09 | NOT MEASURED | ETW denegado en usuario estándar y sin toma óptica calificada. Cadencia visible, percentiles, refrescos perdidos, Presents descartados, primera respuesta, primera imagen e input-to-photon NOT MEASURED. |
| G10 | REVIEW | Multimonitor a 60 Hz 14/18. Piloto monomonitor separado 2/2. A–D r3 y actividad GPU periódica atribuible a 60 Hz NOT MEASURED. CPU y memoria corresponden a las ventanas observadas. |
| G11 | PASS WITH LIMITATIONS | Fallos inyectados, reconstrucción acotada, fallback y supervisión del hijo. Pérdida física de adaptador y TDR fuera del ensayo. |
| G12 | REVIEW | FAIL original en Modern Standby. PASS posterior limitado a un recorrido dirigido optativo con un fixture sintético. Ruta original y transiciones sin cobertura en REVIEW. |

En G12, la barrera dirigida registró retirada lógica en aproximadamente **35,284 ms desde la recepción de Off**. On dejó los recursos retirados y la captura requería una nueva acción explícita. La transición original conserva incertidumbre sobre la señal recibida, el estado de captura y sus recursos. El intervalo observado carece de valor como tiempo mínimo de suspensión o garantía general. Mantener aisladas las rutas de energía sin acreditar y los mecanismos afectados. [Recorrido dirigido y límites](PHASE_02_G12_DISPLAY_VALIDATION.md).

## Orientaciones experimentales y estado de ADR

| Variante | Orientación aprobada | Límite |
|---|---|---|
| A | Direct2D y DirectWrite como referencia diagnóstica. | Escena propia y atribución incompleta de presentación. |
| B | DirectComposition como candidato prioritario para superficies gráficas propias. | Cadencia y latencia visibles por acreditar para cualquier integración que las requiera. |
| C | Miniaturas DWM como transporte prioritario. | Fuentes elegibles dentro del alcance histórico Accepted de ADR 0005. |
| D | WGC como complemento experimental acotado. | Fixtures sintéticos propios, selección explícita, límites de captura y buffers de 02, estado de sesión, protección y recuperación. |

0003, 0004, 0007, 0008 y 0015 siguen **Proposed**. 0016, 0017 y 0018 siguen **Accepted** exclusivamente para 01B, 01C y 01D, respectivamente. Las orientaciones de 02 carecen de aprobación de arquitectura de producción. [Índice de ADR](../adr/README.md).

## Restricciones y riesgos residuales

- D22 limita los mecanismos de observación a su alcance experimental de solo lectura. Los tokens experimentales carecen de autoridad operativa sobre ventanas reales. D44 exige validar la barrera interna de Modern Standby antes de operar sobre ventanas reales con los mecanismos afectados. El resultado dirigido de G12 mantiene esa condición pendiente.
- Conservar Nivel 1, usuario estándar, límites de sesión e integridad, protección de contenido, comprobación de capacidad y autorización, y recuperación independiente. Cualquier mutación externa futura exige alcance autorizado y restitución verificada. Las limitaciones de 01A–01D siguen aplicando.
- Los límites de seguridad bloquean las operaciones afectadas. El aislamiento deja disponibles las funcionalidades independientes que puedan verificarse dentro de su propio alcance cuando estén autorizadas.
- La cobertura parcial de accesibilidad, orden visual y DPI restringe las afirmaciones de compatibilidad. Los intervalos de presentación, la latencia visible y la atribución GPU requieren evidencia específica cuando sean condiciones de aceptación de un entregable. Los contadores internos y el preflight ETW denegado conservan su alcance.
- Las series B/C muestran recuperación parcial de memoria tras ocultar. Siguen abiertas la tendencia entre series, la evolución de handles/GDI de C y la atribución a objetos D3D11, caché o controlador. Las inyecciones de fallos acreditan recuperación en el laboratorio. Una integración que dependa de otras rutas debe verificarlas en su contexto.
- ASUS ROG Strix G16 es el equipo principal y Windows 11 x86-64 la plataforma objetivo. Fedora 44 GNOME permanece como referencia original y Fedora 45 es el entorno Linux nativo actual. D46 se limita a la validación histórica de 01C en Fedora 44.

## Método para trabajo futuro autorizado

Renato aprobó avanzar por funcionalidades y entregables utilizables. Priorizar aplicaciones ejecutables y demostraciones funcionales, reutilizar la investigación acreditada e integrar en incrementos verificables. Ajustar las pruebas automatizadas al riesgo, concentrar la validación manual en recorridos compactos y detectar regresiones con evidencia reproducible. Mantener recuperación independiente y optimizar a partir de necesidades observadas.

Reabrir investigaciones o campañas cerradas únicamente ante una necesidad justificada. Acotar diagnósticos a la funcionalidad que depende de ellos y preservar el aislamiento de los mecanismos bloqueados. Diferir optimizaciones prematuras y mantener cada cambio dentro de la autorización expresa. El siguiente punto de control es una autorización independiente de Renato. [Handoff](GWinNOME-FASE-02-HANDOFF.md).
