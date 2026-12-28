# 02 · Validación dirigida de G12

Renato autorizó una intervención y un único recorrido dirigido en el laboratorio experimental de Nivel 1. Se conserva el intento adverso de Modern Standby del expediente anterior. D22 conserva la prohibición de extrapolar la autoridad sobre ventanas reales y D44 sigue pendiente. [Resultado original y propuesta](PHASE_02_FINAL_VALIDATION.md#g12--escena-y-recursos-en-modern-standby).

## Alcance del cambio

`--g12-display` abre el panel de laboratorio en D con una tarjeta y un único fixture sintético. El HWND del panel se registra para `GUID_SESSION_DISPLAY_STATUS` y lee solo el valor DWORD de esa notificación. Con registro válido, estado On y sesión interactiva apta, la captura exige una acción explícita. Off, Dim o un valor desconocido retiran una escena que ya existe. La ruta reutiliza `Lab::session_barrier` y `Lab::teardown`: avanza la generación, oculta el HWND propio y libera sesión, pool, escena y elementos lógicos. On no crea una escena ni activa captura. Los otros modos de comparación conservan la ruta de energía de la entrega original. [Implementación experimental](../../experiments/02/lab.cpp) · [Contrato de Win32](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-registerpowersettingnotification) · [Estados de pantalla de sesión](https://learn.microsoft.com/en-us/windows/win32/power/power-setting-guids).

El registro añade QPC, UTC en FILETIME, tipo de señal, generación, estado del HWND, sesiones, memoria nominal de pools, relaciones DWM, animaciones, contador acumulado de recepción y HRESULT de liberación. Las muestras antes y después delimitan la retirada lógica. La correlación UTC con el registro System identifica el orden observado en el equipo. El estado de pantalla describe la sesión interactiva y la prueba carece de cobertura para otras rutas de suspensión.

## Prueba automatizada directa

En Windows nativo, MSVC Release, compiló `gwin-render-lab`. El único caso automatizado `--g12-display-probe` recibió el estado inicial On, inició una sesión WGC del fixture propio y consumió al menos un frame. Inyectó Off dentro del laboratorio, verificó retirada y avance de generación, verificó denegación de captura mientras Off, probó un payload inválido y confirmó que On no volvió a abrir escena ni captura. El oráculo dio `probe_verified=1` y el hijo terminó con código 0. Los valores inyectados están marcados en la traza.

## Recorrido físico dirigido

Un bloqueo de sesión como control, seguido de una suspensión interactiva del mismo laboratorio con un fixture. La revisión combina observación del operador, traza original y eventos de Windows de la ventana del intento. Se acredita retirada por la señal de pantalla únicamente si la traza registra Off con recursos activos y una barrera atribuible a esa señal que deje la escena y los recursos lógicos en cero. La ausencia de captura automática requiere el intervalo posterior a despertar hasta la salida. Si falta la señal, la retirada o su atribución, el resultado queda en revisión y se mantiene el aislamiento operativo.
