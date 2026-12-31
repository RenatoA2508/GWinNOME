# 07.2 · Campaña física dirigida

[Mandato D260–D266](PHASE_07_02_OWNER_MANDATE.md) · [Matriz](PHASE_07_02_RESULTS.md) · [Rescate](PHASE_07_02_RECOVERY.md)

La auditoría independiente comunicada por Renato fue favorable para `302d79a` y reprodujo 3/3 con GCC 14.2 y C++20. El lote usa el ejecutable Release acreditado, con SHA-256 `96ede92550ce70a823ab511558bce291930b4315150163c8fa5924e5000d731c`. Reutiliza únicamente las verificaciones relevantes de 01D. D79, D103, D137 y D44 siguen vigentes.

## Iniciar desde la cuenta de prueba

1. Cambiar a la cuenta estándar desechable de 01D en la consola de la G16. Cerrar normalmente el Inspector que quedó abierto en el intento anterior. La cuenta preparada está habilitada y su carpeta compartida de entrega tiene permiso de escritura. El lanzador comprueba que no haya otra instancia de GWinNOME en la sesión y verifica el ejecutable, la identidad de cuenta y la consola activa.
2. Abrir `C:\Users\Public\Documents\GWinNOME-07.2\Unicode-R1\Iniciar-07.2.cmd` sin elevación. El asistente muestra la orden para **Ctrl+Mayús+Esc → Ejecutar nueva tarea**. Comprobar el diálogo de rescate, cerrar ese diálogo y confirmar Inicio, barra y Win+B. Dejar Administrador de tareas accesible. El lote coteja también el código de salida del rescate y dos lecturas de la base.
3. El primer bloque realiza alta, maximización y retirada con restitución. Si Windows impide el cambio automático de foco, pulsar **Reservar borde superior** cuando el asistente lo solicite. El bloque posterior se habilita con los tres resultados satisfactorios. El operador comprueba Win+B y el icono, autoriza el rescate por el PID mostrado y reinicia manualmente el Explorer de la cuenta de prueba mediante Administrador de tareas. El asistente observa el proceso antiguo y la nueva identidad. Se debe detener el lote ante pérdida de acceso nativo, aviso de conflicto o restitución incierta.
4. Al terminar o detenerse, volver a la sesión habitual. Los nuevos registros aparecen en `C:\Users\Public\Documents\GWinNOME-07.2\Unicode-R1\Entrega`, separados de los intentos originales. Cada ejecución crea una subcarpeta distinta. Conservar el intento parcial si algo falla.

## Oráculos y custodia

| Bloque | Comprobación |
|---|---|
| Paso de alta, maximización y retirada | Franja de 42 DIP, cambios limitados al borde superior útil del primario, rectángulo visible DWM de una ventana propia maximizada y restitución antes de continuar. Este recorrido dirigido excluye la repetición de Activities, Dash y Grid. |
| Retirada y fullscreen | Dos lecturas de la topología y áreas útiles originales separadas al menos 250 ms con el mismo Explorer. Para fullscreen, la ventana propia debe cubrir el primario y conservar el foco mientras desaparece la barra. |
| Caída y bloqueo | La caída termina solo el proceso hijo retenido. Para el bloqueo se suspende únicamente el hilo propietario del HWND corroborado y se conserva el handle del hilo para reanudarlo si el intento se detiene. Se distinguen el timeout del rescate cooperativo, la respuesta del Inspector, la confirmación manual para terminar el propietario y la restitución. |
| Explorer y bandeja | Abra Win+B y compruebe icono, menú, estado e Inspector antes del reinicio. El lote exige la salida del Explorer original, la nueva identidad, restitución y ausencia de reposición de la reserva. Repita Win+B y acceso nativo y retire el icono desde su menú. |

La campaña conserva `casos-original.jsonl`, el detalle de fallo si existe y una copia privada del diario en `%LOCALAPPDATA%\GWinNOME-072-validacion`. La carpeta compartida recibe `GWinNOME-07.2-fisico-saneado.zip`, `SHA256SUMS` y `ZIP-SHA256`. El ZIP contiene registros y resumen con campos acotados. El diario, los datos de cuenta y el texto del error original permanecen en el perfil de prueba. Ante un fallo de exportación, recuperar el ZIP de esa carpeta local y conservar el diagnóstico.

La preparación se comprobó bajo Windows PowerShell 5.1 con lectura de geometría, cotejo del binario, rechazo de la ejecución activa desde la sesión habitual y lectura Unicode en modo seguro. La prueba física empieza únicamente después de cambiar de cuenta y verificar el rescate. Modern Standby, cambios físicos de DPI y estabilidad prolongada quedan fuera de este recorrido. [SuspendThread](https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/nf-processthreadsapi-suspendthread) · [GetProcessIdOfThread](https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/nf-processthreadsapi-getprocessidofthread) · [DwmGetWindowAttribute](https://learn.microsoft.com/en-us/windows/win32/api/dwmapi/nf-dwmapi-dwmgetwindowattribute) · [Shell_NotifyIconGetRect](https://learn.microsoft.com/en-us/windows/win32/api/shellapi/nf-shellapi-shell_notifyicongetrect).
