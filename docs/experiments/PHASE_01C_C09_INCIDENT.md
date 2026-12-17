# 01C · Interrupción de C09 al perder el foco

**Incidente del 13 de diciembre de 2026 · revisión del 17 de diciembre.** C09 registró un fallo de proceso. La mitigación requiere validación física. [Continuar desde abajo, intento 1](PHASE_01C_MANUAL.md). D37, los umbrales y el estado de aceptación se mantienen.

## Secuencia comprobada

El manifiesto identifica `761f03ce8437b780d918844d4359685cc74f4852` limpio, Release, consola local sin elevación, Windows 11 Home 26H2 x64 26300.10251 y ASUS Precision Touchpad 16.0.0.31. El inicio del proceso coincide con la sesión de las 18:07:12. Se cotejaron los dos ejecutables con el manifiesto y se conservaron antes de recompilar. Los cinco archivos de la sesión permanecen intactos según SHA-256. [Inventario y huellas](evidence/01c/README.md).

| Hora local UTC−05 | Fuente | Observación |
|---|---|---|
| 18:27:15.934 | session.txt | Comienza arriba 5, pérdida de foco, tras 194 filas. |
| Hasta 18:27:25.675 | physical/commands.csv | Última escritura del archivo. Filas 195–197, activate, Panel.Show y deactivate. La lista queda visible sin foco, generación 9, suscripciones de 5 a 0, pad 7, 8754 eventos acumulados, 116 comandos recibidos y ejecutados, cero rechazos y errores registrados. Falta exit. La hora del archivo no fecha cada fila. |
| 18:27:26.052 | Application Error 1000, registro 235122 | Excepción 0xC0000005 en gwin-input-lab.exe, módulo InputHost.dll 10.0.26100.10248, desplazamiento 0x3679c. |
| 18:27:29.716 y 18:27:31.328 | Windows Error Reporting 1001, registros 235123 y 235134 | Misma firma APPCRASH. Se contabiliza un incidente. La consulta de Security 4689 no aportó un registro coincidente. |
| 18:27:29.859 y 18:27:29.876 | session.txt y manual.csv | Llega la respuesta positiva para arriba 5 y comienza abajo 1. El error ya se había registrado. |
| 18:27:40.172–40.180 | manual.csv y session.txt | Respuesta positiva para abajo 1, intervalo vacío 198–197. SESSION INCOMPLETE por salida inesperada. |

El asistente anterior esperaba la respuesta en Read-Host y guardaba el resultado humano antes de comprobar la salida. Los 28 PASS de summary.csv incluyen la preparación y ambos intentos afectados. El error de Windows precede al aviso de abajo. **Arriba 5 queda asociado al fallo y abajo 1 queda NOT MEASURED**. No hay base para atribuir la excepción a un deslizamiento descendente.

## Evidencia de la excepción y alcance de la corrección

El volcado local del proceso correspondiente, inspeccionado con CDB, `.exr -1`, `.ecxr`, `k` y [símbolos públicos de Microsoft](https://msdl.microsoft.com/download/symbols), confirma una lectura de **0x5c** en `InputHost!Microsoft::WRL2::ApiEntryGuard::ApiEntryGuard+0x28`. La pila incluye `InputHost!TouchpadGesturesController::OnPointerMoved+0x1b`, `Windows_UI` en OnPointerMoveEvent, `user32!DispatchMessageWorker` y `gwin_input_lab+0x5987`. CDB avisó que no pudo verificar el checksum del ejecutable. El hash local coincide con el manifiesto. La pila muestra un fallo nativo al despachar movimiento. No aparecen el destructor, CompleteGesture, un callback de la aplicación ni una excepción C++ como punto de fallo. Se descarta un cierre normal.

El [fallo anterior de C06](PHASE_01C_RESULTS.md) también fue 0xC0000005. Entonces `input_tests` falló en `winrt::weak_ref::from_com_ref` al crear el revocador automático de PointerPressed antes de recibir movimiento. Se conserva la revocación explícita de 4554daa. Las pilas y momentos difieren.

**Hipótesis principal.** Al perder el foco, WM_ACTIVATE llevaba a Touchpad::stop y a la liberación inmediata del controlador mientras todavía podía despacharse movimiento. La secuencia y la pila son compatibles con esa hipótesis. El volcado no prueba el uso de un objeto liberado, una reentrada concreta ni la responsabilidad de un componente. Cero suscripciones propias tampoco acredita que haya terminado el despacho interno.

**Cambios de ce5b690** en [touchpad.cpp](../../experiments/01c/touchpad.cpp) y [lab.cpp](../../experiments/01c/lab.cpp).

- Touchpad conserva un controlador desde la primera creación hasta salir del bucle, antes de cerrar el apartment. Al perder el foco retira la interacción, descarta resultados, deshabilita el controlador y comprueba Enabled. Al volver crea otro reconocedor y suscripciones por intervalo solo si procede.
- Los delegados toman una referencia temporal desde un weak_ptr de C++ y comprueban la identidad de la interacción. El destructor de Impl revoca los tokens explícitos al terminar el último callback en curso, con las fuentes aún vivas. La retirada ya no fuerza CompleteGesture. La cancelación explícita invalida el resultado y bloquea la finalización síncrona.
- La pérdida de foco incrementa la generación. La entrega de comandos y el mensaje diferido de fallo comprueban vigencia. Se controlan excepciones C++ durante la entrega. Una infracción de acceso nativa sigue siendo fatal.

Contratos consultados el 13-12-2026, sin revisión fija. [TouchpadGesturesController, Enabled y CreateForProcess](https://learn.microsoft.com/en-us/windows/win32/input-precisiontouchpad/touchpadgesturescontroller) describe el enrutamiento y el bucle del hilo. [PhysicalGestureRecognizer, CompleteGesture](https://learn.microsoft.com/en-us/windows/win32/input-precisiontouchpad/physicalgesturerecognizer) permite forzar el fin del reconocimiento. [Eventos C++/WinRT, event_token y auto_revoke](https://learn.microsoft.com/en-us/windows/uwp/cpp-and-winrt-apis/handle-events) explica la baja y las referencias débiles. Mantener el controlador deshabilitado es una decisión experimental.

## Revisión de los intervalos originales

En C07 hubo 20 respuestas positivas. Las filas 7–105 contienen 17 intervalos con una sola apertura visible y enfocada seguida de Keyboard.Cancel y ocultación. Son los intentos del panel 3, 4 y 6–10 y los diez externos. Los tres intervalos ambiguos se conservan.

| Panel | Filas | Qué se registró |
|---|---|---|
| 1 | 7–22 | Dos aperturas separadas por 37,971 s con cancelación intermedia. Termina visible. |
| 2 | 23–37 | Cancelación inicial y seis Toggle alternando visibilidad en 4,691 s. |
| 5 | 46–45 | Sin filas nuevas. |

El propietario informó confusión inicial con el procedimiento. La traza no identifica pulsaciones físicas, duración de la pulsación, aplicación externa ni escritura. Los Toggle adicionales no permiten concluir que haya duplicación indebida. C07 queda provisionalmente PASS WITH LIMITATIONS. Para C12 se conservaron los 25 Toggle de C07, incluidos los ambiguos. Tiempo interno en ms = 1000 × (T2 − T0) / hz. Por rango más próximo, posición techo de p × n, p95 0,6072 ms y p99 y máximo 0,6764 ms. Muestra pequeña de comandos, con incertidumbre alta en los extremos. No se midió presentación ni se repitió el reposo.

En C08 el propietario indicó PASS de forma agrupada. Las filas 106–107 acreditan suspensión desde el panel y reactivación, dos registros pasando a cero y de vuelta a dos, generaciones 7 y 8, sin errores registrados. PASS WITH LIMITATIONS por falta de comprobación independiente de cada acción nativa.

| C09 directo | Filas | Eventos nuevos | Comandos Gesture | Interpretación |
|---|---|---:|---:|---|
| Arriba normal | 109–131 | 1410 | 18 | PASS humano, varias acciones en el intervalo |
| Arriba repetición | 132–142 | 645 | 9 | PASS humano, varias direcciones |
| Arriba inversión | 143–170 | 4653 | 26 | PASS humano, inversión individual sin aislar |
| Arriba cancelación | 171–194 | 1764 | 5 | PASS humano, cancelación individual sin aislar |
| Arriba pérdida de foco | 195–197 | 282 | 0 | FAIL por terminación inesperada |
| Abajo normal | Vacío | 0 | 0 | NOT MEASURED, sesión interrumpida |

Las primeras cuatro respuestas y las 58 acciones demuestran actividad real. Cada intervalo puede abarcar varios movimientos. No hay identificadores de gestos físicos que permitan asociar cada acción con un único deslizamiento. La asociación personalizada de Windows aún no se había probado.

## Verificación y siguiente paso

El 13-12-2026 se compilaron gwin-input-lab e input_tests x64 en Release y Debug con MSVC 19.44.35230 y SDK 10.0.26100.0. El código local probado se registró posteriormente en ce5b690. CTest con `^input\.(C05|C06|C06_provider)$` dio 3/3 en Release y 2/2 en Debug. C05 cubre generación antigua. La prueba nativa solo en Release obtuvo HRESULT 0, un controlador, cinco suscripciones tras reconectar y cero al detener. El controlador permaneció deshabilitado. No se repitieron los ciclos nativos ni las campañas.

El asistente se verificó con sustitutos de proceso, traza y respuestas en PowerShell. Desde abajo 1 recorrió 26 pasos sin la opción de Windows y 31 con ella. Desde C10-ES recorrió diez. Se comprobó el rechazo de parámetros incompatibles y la separación entre respuesta positiva y salida inesperada. El 17-12 se verificaron además dirección incorrecta, inversión, eventos ausentes y restauración simulada. Ningún ensayo del asistente califica entrada física.

La [continuación](PHASE_01C_MANUAL.md) conserva los cinco intentos ascendentes y comienza en abajo 1. Revisar especialmente la pérdida de foco de abajo 5 y la recuperación al volver a la lista dentro de los intentos pendientes. Si vuelve a fallar, detener la sesión, conservar el nuevo expediente y comprobar el escritorio. **La estabilidad física sigue pendiente. No se recomienda aceptar 01C mientras siga abierto este incidente.**
