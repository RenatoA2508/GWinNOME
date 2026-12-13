# 01B · Observación de ventanas y estado

[Autorización](PHASE_01B_OWNER_APPROVAL.md) · [Protocolo](PHASE_01B_TEST_PROTOCOL.md) · [ADR 0008, Proposed](../adr/0008-concurrency.md)

## Contratos y límites

Microsoft Learn, consulta del 12 de diciembre de 2026, revisión indicada por página. Windows SDK 10.0.26100.0, encabezados winuser.h, processthreadsapi.h (procesos), dwmapi.h (DWM), profileapi.h (QPC) y wtsapi32.h (sesión). La última columna incluye la respuesta conservadora elegida para el ensayo. Las mediciones se registran aparte.

| Símbolo o tabla | Revisión | Contrato y aplicación |
|---|---|---|
| [SetWinEventHook](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-setwineventhook) | 2021-10-13 | Rangos concretos, proceso e hilo cero en el escritorio actual. OUTOFCONTEXT entrega en cola y en orden al hilo instalador con bomba. Puede haber reentrada. SKIPOWNPROCESS perdería foco propio si se aplicase a FOREGROUND. |
| [WinEventProc](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nc-winuser-wineventproc) | 2024-02-22 | HWND puede faltar. Separar objeto e hijo de los eventos de sistema. El tiempo del emisor en ms no sustituye a T1. |
| [UnhookWinEvent](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-unhookwinevent) | 2021-10-13 | Liberar en el hilo instalador, conservar deuda ante FALSE. |
| [EnumWindows](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-enumwindows) | 2024-02-22 | Enumera ventanas superiores de apps de escritorio, con excepciones de sistema. FALSE incluye interrupción del callback. Sin garantía de corte atómico. |
| [GetWindowThreadProcessId](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-getwindowthreadprocessid) | 2024-02-22 | TID cero invalida la consulta, inicializar PID y contrastar ambos al final. |
| [OpenProcess](https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/nf-processthreadsapi-openprocess) | 2022-11-01 | El descriptor de seguridad puede denegar el handle. Pedir solo PROCESS_QUERY_LIMITED_INFORMATION, cerrar por RAII. |
| [GetProcessTimes](https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/nf-processthreadsapi-getprocesstimes) | 2022-11-01 | FILETIME de creación del proceso disponible con consulta limitada. No fecha el HWND. |
| [GetClassLongPtrW](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-getclasslongptrw) | 2023-02-09 | GCW_ATOM caracteriza la clase. Cero no da una identidad fiable. |
| [IsWindow](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-iswindow) | 2024-02-22 | Un HWND puede desaparecer o reciclarse tras la consulta. Reservar comprobaciones de destrucción para el fixture propio. |
| [IsWindowVisible](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-iswindowvisible) | 2021-10-13 | WS_VISIBLE en la cadena puede coexistir con oclusión física. |
| [IsIconic](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-isiconic) | 2024-02-22 | Indica minimización. Verificar junto con placement en una instancia estable. |
| [IsZoomed](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-iszoomed) | 2024-02-22 | Indica maximización. El resultado se observa en un instante. |
| [GetWindowPlacement](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-getwindowplacement) | 2021-10-13 | Inicializar length, contrastar showCmd, separar el rectángulo normal de las coordenadas de pantalla. |
| [GetForegroundWindow](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-getforegroundwindow) | 2024-02-22 | Puede ser NULL al perder activación. Conservar desconocido. |
| [GetWindowRect](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-getwindowrect) | 2025-04-11 | Pantalla, límite inferior derecho exclusivo, bordes invisibles y virtualización DPI posibles. |
| [GetWindowLongPtrW](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-getwindowlongptrw) | 2023-02-09 | GWL_EXSTYLE puede valer cero. Limpiar último error y comprobarlo. |
| [GetAncestor](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-getancestor) | 2024-11-27 | GA_ROOT sube por padres. NULL indeterminado. |
| [GetWindow](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-getwindow) | 2021-10-13 | GW_OWNER consulta propiedad, NULL sin error en ventana validada indica sin propietario observado. |
| [DwmGetWindowAttribute](https://learn.microsoft.com/en-us/windows/win32/api/dwmapi/nf-dwmapi-dwmgetwindowattribute) | 2024-02-22 | Comprobar HRESULT y tamaño DWORD para DWMWA_CLOAKED. |
| [QueryPerformanceCounter](https://learn.microsoft.com/en-us/windows/win32/api/profileapi/nf-profileapi-queryperformancecounter) | 2025-11-21 | Contador de alta resolución. Convertir diferencias por QueryPerformanceFrequency en el mismo equipo. |
| [WTSRegisterSessionNotification](https://learn.microsoft.com/en-us/windows/win32/api/wtsapi32/nf-wtsapi32-wtsregistersessionnotification) | 2022-07-27 | NOTIFY_FOR_THIS_SESSION entrega WM_WTSSESSION_CHANGE. Puede fallar si los servicios aún no están listos. |
| [WTSUnRegisterSessionNotification](https://learn.microsoft.com/en-us/windows/win32/api/wtsapi32/nf-wtsapi32-wtsunregistersessionnotification) | 2024-02-22 | Una baja por alta antes de destruir el destino. |
| [DWMWINDOWATTRIBUTE](https://learn.microsoft.com/en-us/windows/win32/api/dwmapi/ne-dwmapi-dwmwindowattribute) | 2026-03-09 | DWMWA_CLOAKED distingue APP, SHELL e INHERITED. No inferir minimización. |
| [events](https://learn.microsoft.com/en-us/windows/win32/winauto/event-constants) | 2025-07-14 | Señales de objeto y sistema. No asumir una notificación por operación ni cobertura completa. |

## Diseño del ensayo

Un hilo bombea mensajes y publica por versión. Sin trabajadores propios ni COM. Reservar la cola al inicio. Los callbacks registran secuencia, QPC, evento y clave efímera. Solicitar despertar una vez por lote. Sin inspección, E/S ni actualización visual en el callback. Instalar antes de enumerar. Observar EVENT_OBJECT_CREATE, DESTROY, SHOW, HIDE, LOCATIONCHANGE, CLOAKED y UNCLOAKED solo para OBJID_WINDOW y CHILDID_SELF. EVENT_SYSTEM_FOREGROUND, MINIMIZESTART/END y MOVESIZESTART/END se tratan aparte. Evitar SKIPOWNPROCESS para el foco. No hay brecha que justifique RegisterShellHookWindow.

La política inyecta instantáneas y tiempo. Usar EnumWindows y releer estado tras invalidación. Contrastar PID/TID y clase antes y después de consultar atributos. Procesar las carreras por lotes posteriores, invalidando trabajo anterior ante nuevas barreras. La enumeración independiente de auditoría compara pertenencia sin aplicar elegibilidad. Separar divergencia previa, residual y datos desconocidos. No realimentar el modelo desde el auditor. La hipótesis es que el coste de una lectura por lote es aceptable. Medir antes de añadir hilos.

El registro conserva máximo una fila por HWND y emite instancia lógica, generación de sesión y generación de ventana. CREATE o DESTROY incluso tardíos cortan la continuidad y fuerzan relectura. Si existe una ventana nueva, se conserva como nueva, incluso si coincide toda la huella. Una huella incompleta no permite reutilizar una referencia. Las respuestas asíncronas simuladas deben coincidir en instancia, generaciones y versión. Un ciclo perdido por completo con huella idéntica es indistinguible incluso con salud periódica. No hay selección ni comandos externos.

Distinguir minimización, visibilidad, geometría, propietario y cloak de elegibilidad provisional. La capacidad de previsualización queda sin consultar. Mantener también las excluidas. Agrupar solo geometría consecutiva de una clave, reteniendo primer y último tiempo y multiplicidad. El desbordamiento tiene señal independiente y revoca referencias. En fallo de enumeración conservar el inventario como incierto y reintentar con límite. Las barreras de sesión caducan el estado. Revocar hooks y WTS antes de destruir la ventana propia. El cierre abrupto no requiere restaurar ventanas ajenas.

El monitor usa controles Win32 y recursos EN/ES. Medición sin refresco gráfico. No guardar títulos, metadatos de procesos, rutas del usuario, contenido o identificadores de aplicaciones en las trazas. Los identificadores sintéticos sirven solo de oráculo y correlación, nunca como entrada al resolvedor.
