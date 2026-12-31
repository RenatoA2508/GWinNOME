# 07.2 · Campaña física dirigida

[Mandato D260–D266](PHASE_07_02_OWNER_MANDATE.md) · [Matriz](PHASE_07_02_RESULTS.md) · [Rescate](PHASE_07_02_RECOVERY.md)

La auditoría independiente comunicada por Renato fue favorable para `302d79a` y reprodujo 3/3 con GCC 14.2 y C++20. El lote usa el ejecutable Release acreditado, con SHA-256 `96ede92550ce70a823ab511558bce291930b4315150163c8fa5924e5000d731c`. Reutiliza únicamente las verificaciones relevantes de 01D. D79, D103, D137 y D44 siguen vigentes.

## Iniciar desde la cuenta de prueba

1. Cambiar a la cuenta estándar desechable de 01D en la consola de la G16. La cuenta preparada está habilitada y su carpeta compartida de entrega tiene permiso de escritura. El lanzador comprueba el ejecutable, la identidad de la cuenta, la consola activa y que el escritorio esté disponible.
2. Abrir `C:\Users\Public\Documents\GWinNOME-07.2\Iniciar-07.2.cmd` sin elevación. El asistente muestra la orden exacta para pegar en **Ctrl+Mayús+Esc → Ejecutar nueva tarea**. Comprobar el diálogo de rescate, cerrar ese diálogo y confirmar Inicio, barra y Win+B. Dejar Administrador de tareas accesible. El lote coteja también el código de salida de una segunda invocación de rescate y dos lecturas de la base.
3. Seguir las pausas de la consola. Si Windows impide el cambio automático de foco, el asistente solicita pulsar **Reservar borde superior** o **Actividades**. El operador comprueba físicamente Win+B y el icono, autoriza el rescate por el PID mostrado y reinicia manualmente el Explorer de la cuenta de prueba desde Administrador de tareas. El asistente observa el proceso antiguo y la nueva identidad. Se debe detener el lote ante pérdida de acceso nativo, aviso de conflicto o restitución incierta.
4. Al terminar o detenerse, volver a la sesión habitual y revisar la carpeta `C:\Users\Public\Documents\GWinNOME-07.2\Entrega`. Cada ejecución crea una subcarpeta distinta. Conservar el intento parcial si algo falla.

## Oráculos y custodia

| Bloque | Comprobación |
|---|---|
| Alta, maximización y navegación | Franja de 42 DIP, cambios limitados al borde superior útil del primario, rectángulo visible DWM de una ventana propia maximizada y presencia de Activities, Dash y Grid al abrirlos desde la barra reservada. |
| Retirada y fullscreen | Dos lecturas de la topología y áreas útiles originales separadas al menos 250 ms con el mismo Explorer. Para fullscreen, la ventana propia debe cubrir el primario y conservar el foco mientras desaparece la barra. |
| Caída y bloqueo | La caída termina solo el proceso hijo retenido. Para el bloqueo se suspende únicamente el hilo propietario del HWND corroborado y se conserva el handle del hilo para reanudarlo si el intento se detiene. Se distinguen el timeout del rescate cooperativo, la respuesta del Inspector, la confirmación manual para terminar el propietario y la restitución. |
| Explorer y bandeja | Abra Win+B y compruebe icono, menú, estado e Inspector antes del reinicio. El lote exige la salida del Explorer original, la nueva identidad, restitución y ausencia de reposición de la reserva. Repita Win+B y acceso nativo y retire el icono desde su menú. |

La campaña conserva `casos-original.jsonl`, el detalle de fallo si existe y una copia privada del diario en `%LOCALAPPDATA%\GWinNOME-072-validacion`. La carpeta compartida recibe `GWinNOME-07.2-fisico-saneado.zip`, `SHA256SUMS` y `ZIP-SHA256`. El ZIP contiene registros y resumen con campos acotados. El diario, los datos de cuenta y el texto del error original permanecen en el perfil de prueba. Ante un fallo de exportación, recuperar el ZIP de esa carpeta local y conservar el diagnóstico.

La preparación se comprobó bajo Windows PowerShell 5.1 en la sesión habitual con lectura de geometría, cotejo del binario y rechazo de la ejecución activa. Ese preflight no inició GWinNOME. La prueba física empieza únicamente después de cambiar de cuenta y verificar el rescate. El lote no acredita Modern Standby, cambios físicos de DPI o estabilidad prolongada. [SuspendThread](https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/nf-processthreadsapi-suspendthread) · [GetProcessIdOfThread](https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/nf-processthreadsapi-getprocessidofthread) · [DwmGetWindowAttribute](https://learn.microsoft.com/en-us/windows/win32/api/dwmapi/nf-dwmapi-dwmgetwindowattribute) · [Shell_NotifyIconGetRect](https://learn.microsoft.com/en-us/windows/win32/api/shellapi/nf-shellapi-shell_notifyicongetrect).
