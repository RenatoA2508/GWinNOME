# 02 · Validación dirigida de G12

Renato autorizó una intervención y un único recorrido dirigido en el laboratorio experimental de Nivel 1. Se conserva el intento adverso de Modern Standby del expediente anterior. D22 conserva la prohibición de extrapolar la autoridad sobre ventanas reales y D44 sigue pendiente. [Resultado original y propuesta](PHASE_02_FINAL_VALIDATION.md#g12--escena-y-recursos-en-modern-standby).

## Alcance del cambio

`--g12-display` abre el panel de laboratorio en D con una tarjeta y un único fixture sintético. El HWND del panel se registra para `GUID_SESSION_DISPLAY_STATUS` y lee solo el valor DWORD de esa notificación. Con registro válido, estado On y sesión interactiva apta, la captura exige una acción explícita. Off, Dim o un valor desconocido retiran una escena que ya existe. La ruta reutiliza `Lab::session_barrier` y `Lab::teardown`: avanza la generación, oculta el HWND propio y libera sesión, pool, escena y elementos lógicos. On no crea una escena ni activa captura. Los otros modos de comparación conservan la ruta de energía de la entrega original. [Implementación experimental](../../experiments/02/lab.cpp) · [Contrato de Win32](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-registerpowersettingnotification) · [Estados de pantalla de sesión](https://learn.microsoft.com/en-us/windows/win32/power/power-setting-guids).

El registro añade QPC, UTC en FILETIME, tipo de señal, generación, estado del HWND, sesiones, memoria nominal de pools, relaciones DWM, animaciones, contador acumulado de recepción y HRESULT de liberación. Las muestras antes y después delimitan la retirada lógica. La correlación UTC con el registro System identifica el orden observado en el equipo. El estado de pantalla describe la sesión interactiva y la prueba carece de cobertura para otras rutas de suspensión.

## Prueba automatizada directa

En Windows nativo, MSVC Release, compiló `gwin-render-lab`. El único caso automatizado `--g12-display-probe` recibió el estado inicial On, inició una sesión WGC del fixture propio y consumió al menos un frame. Inyectó Off dentro del laboratorio, verificó retirada y avance de generación, verificó denegación de captura mientras Off, probó un payload inválido y confirmó que On no volvió a abrir escena ni captura. El oráculo dio `probe_verified=1` y el hijo terminó con código 0. Los valores inyectados están marcados en la traza.

## Recorrido físico dirigido

**PASS para el intento dirigido en la G16.** Se completó un bloqueo de control y una transición Modern Standby con un único fixture y el binario compilado sobre `5a41e3e` más el diff de `experiments/02/lab.cpp` registrado en `c8ba6c8`. Renato confirmó que desapareció la escena y los contadores volvieron a cero tras ambas acciones.

| Paso | Evidencia |
|---|---|
| Bloqueo de control | La escena y la sesión WGC pasaron de activas a cero. La primera barrera se completó antes de registrarse `WTS_SESSION_LOCK`. La recepción de esa notificación invocó la barrera con los recursos ya retirados. No hubo nueva captura hasta la orden explícita para preparar la suspensión. |
| Entrada en Modern Standby | Kernel-Power 506, registro 7640, a las 18:04:49.2165138 UTC. El laboratorio recibió Off a las 18:04:49.2343229, con escena visible, una sesión y 354.304 bytes nominales de pool. La barrera avanzó de generación 3 a 4 y registró escena, HWND, sesiones, pools, relaciones y animaciones en cero 35,284 ms después de recibir Off, con HRESULT de liberación cero. |
| Salida de Modern Standby | Kernel-Power 507, registro 7645, a las 18:06:02.3129100 UTC. El laboratorio recibió On con los recursos ya en cero. Durante los 20,259 s entre On y el marcador de salida cooperativa no hubo otro inicio WGC y el contador acumulado de fotogramas permaneció en 398. La traza acredita el cierre lógico y se verificó que el proceso terminó. El código de salida de este recorrido físico no se recogió. |

Los registros 506 y 507 distan 73,096 s. Renato comunicó que esperó antes de despertar y planteó que la reanudación rápida anterior pudo influir. Los dos intentos utilizaron binarios distintos y la duración anterior fue diferente. Los datos acreditan que la notificación activó la retirada en este intento. No permiten atribuir a la duración la causa del fallo anterior, fijar un tiempo mínimo de espera ni acreditar la fase Sleep de bajo consumo. Los intervalos anteriores son correlaciones entre señales de software, no mediciones ópticas.

## Dictamen y evidencia

G12 dirigido queda **PASS**, con una validación física de la ruta experimental optativa. Se conserva el **FAIL** de retirada del intento original y la incertidumbre sobre el estado de captura en esa transición. El dictamen general G12 sigue en **REVIEW** para la ruta original y las transiciones sin cobertura. D22 y D44 permanecen vigentes. Renato cerró [la Fase 02 como ACCEPTED WITH LIMITATIONS](PHASE_02_CLOSURE.md), con los límites de G12 y D44 vigentes.

El suplemento local `out/02/g12-display-validation-20261228T1808525054524Z.zip` conserva las trazas automática y física, la nota original de Renato, el extracto System, el diff exacto, los manifiestos y `SHA256SUMS`. Su revisión enlaza la huella SHA-256 del [expediente anterior](evidence/02/README.md#expediente-para-auditoría-independiente), que conserva los originales adversos.
