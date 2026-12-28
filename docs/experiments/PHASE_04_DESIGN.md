# Diseño de GWinNOME Core

El hilo de interfaz de gwinnome.exe posee el reductor y publica por valor mediante
un único snapshot inmutable reemplazable. La vista proyecta IDs lógicos sin HWND.
La capa Windows traduce HWND y HMONITOR en claves opacas para el reductor y
retiene el acceso a las API. Los límites son core, platform/windows, app y
ui/session_inspector. La prueba portable vincula directamente Core.

La admisión WinEvent reutiliza la cola de 01B. Las ráfagas ordinarias se drenan con
un temporizador de una sola ráfaga. Los cambios locales se reconcilian por grupos
de propietario, con escalada ante ambigüedad, foco, altas/bajas y pérdida. Una
barrera global invalida continuidad antes de resync. Un recorrido incompleto
conserva filas ausentes como inciertas. Bloqueo, suspensión y desconexión retiran
datos e invalidan todos los trabajos. Las notificaciones y lecturas son
observacionales y no garantizan continuidad ante pérdida silenciosa.

El STA opcional mantiene un trabajo físico y un resultado acotados. Correlación
por solicitud, revisión de inventario, sesión, topología, proveedor e instancia.
El timeout lógico pone al proveedor en cuarentena hasta el siguiente arranque.
Se invalida por generaciones y se verifica nuevamente la identidad nativa al
consultar. En apagado se revocan trabajos y el hilo principal mantiene el pump.
Si el STA no termina, se informa y se ofrece el procedimiento de Windows por PID.
Esta ruta evita detach, terminación de hilos y esperas síncronas de la interfaz.

La vista usa controles nativos para lectura y navegación y D2D/DirectWrite para
el encabezado de estado con fallback GDI. Modo seguro prescinde de WinEvent,
COM y renderer avanzado, con inventario manual si la sesión puede verificarse.
Diagnóstico en memoria sin títulos, contenidos, HWND, nombres de procesos ni
telemetría. Exportación explícita del resumen saneado.

Fuentes consultadas el 28-12-2026 sobre la base c263ff3. Repositorio,
`experiments/01b/state.hpp` (Queue, Registry, Selection), `experiments/03/model.hpp`
(Reading, check_coherence, ObservedGroups), `experiments/03/observer.cpp`
(inspect, readable_session y Observer), `experiments/03/cards.cpp` y
`experiments/02/graphics.cpp` (vida útil D2D y fallback). Contratos SDK en Microsoft
Learn, revisión visible en la fecha de consulta.
[SetWinEventHook](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-setwineventhook) ·
[IVirtualDesktopManager](https://learn.microsoft.com/en-us/windows/win32/api/shobjidl_core/nn-shobjidl_core-ivirtualdesktopmanager) ·
[STA](https://learn.microsoft.com/en-us/windows/win32/com/single-threaded-apartments) ·
[WTS](https://learn.microsoft.com/en-us/windows/win32/api/wtsapi32/nf-wtsapi32-wtsregistersessionnotification) ·
[Display affinity](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-getwindowdisplayaffinity).
