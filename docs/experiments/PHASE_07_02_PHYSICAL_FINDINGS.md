# 07.2 · Detención del primer recorrido físico

[Campaña](PHASE_07_02_PHYSICAL_CAMPAIGN.md) · [Matriz](PHASE_07_02_RESULTS.md) · [Rescate](PHASE_07_02_RECOVERY.md)

## Hechos comprobados

El intento `fisico-20261231-135551-574` de la revisión `302d79a` confirmó el acceso físico al rescate. El recuperador previo devolvió 2 a las 08:57:21, hora local de la G16. El asistente registró la base de dos monitores y se detuvo a las 08:57:32 en `reserva-maximo-integracion`. Renato comunicó el aviso «No se observó alta activa» y el código 4 del asistente. A las 08:57:38 se registró 0 del recuperador ejecutado después de la detención. Dos muestras separadas 286 ms coincidieron con la base completa.

| Monitor | Área útil de la base y posterior al rescate |
|---|---|
| Principal, 96 DPI | `(0, 0, 1920, 1032)` |
| Secundario, 120 DPI | `(-1920, 0, 0, 1140)` |

El segundo intento, `fisico-20261231-140003-299`, quedó en `preflight`. El registro original indica «Cierra las otras instancias de GWinNOME de esta cuenta». Su copia del diario es idéntica a la del primer intento. No hubo una segunda negociación.

| Intento | SHA-256 del ZIP | SHA-256 del manifiesto |
|---|---|---|
| Primer recorrido | `617c24e51c09525ad5eeb56e1166571e1a9455f288c9ae20eceaa15857dc00e3` | `4b8d420772a78091af30cf4159bdedc5919a5ebda35286534c85c6475162ce3d` |
| Preflight posterior | `998ab82bdce4daa1bdc566c7a0a2e78dd658ffa88a2f9626104013046ce36025` | `2963f948489d123f5810f5d32ed9f70e286dc2a41ff56de1bec6b98bb0eff11b` |

Ambos ZIP se cotejaron entrada por entrada y se copiaron, junto con sus manifiestos, a `out/phase072/physical-attempts`. Los originales y los diarios privados permanecen en el perfil de la cuenta de prueba.

## Causa confirmada

Se verificaron las siete huellas de la exportación privada y el checksum interno del diario. Los dos registros originales coincidieron byte a byte con los de sus ZIP. La generación 1 superó la admisión y llegó al retorno de `ABM_SETPOS` con el rectángulo pedido `(0, 0, 1920, 42)`. El registro final contiene `verified` y `cancel`. Se escribió 314,42 ms después del timeout del asistente, en el intervalo de la retirada cooperativa solicitada en su limpieza. La retirada se corroboró con el código 0 del recuperador y las dos lecturas de base. La maximización y la observación completa de la reserva activa siguen pendientes.

El falso negativo está en el asistente. `Reserve-AppBar` exige que el control 122 contenga «Reserva activa». `PhysicalNative.ControlText` llama a `SendMessageTimeout` con el juego de caracteres predeterminado ANSI y decodifica el búfer como UTF-16 mediante `Marshal.PtrToStringUni`. Se verificó que el ayudante de la carpeta compartida coincide con el archivado. Con el mismo ejecutable auditado, Windows PowerShell 5.1 y el Inspector iniciado en modo seguro, el lector original volvió a interpretar bytes ANSI como UTF-16. La llamada explícita a `SendMessageTimeoutW` leyó correctamente «Reserva desactivada» en el mismo control. Todas las áreas útiles permanecieron iguales durante la comprobación. [Resolución de nombres y caracteres en P/Invoke](https://learn.microsoft.com/en-us/dotnet/standard/native-interop/specifying-a-character-set) · [SendMessageTimeoutW](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-sendmessagetimeoutw) · [WM_GETTEXT](https://learn.microsoft.com/en-us/windows/win32/winmsg/wm-gettext).

## Corrección del asistente autorizada

La copia de trabajo `Unicode-R1` vincula explícitamente los mensajes del ayudante a `SendMessageTimeoutW` con `ExactSpelling=true` y mantiene el búfer UTF-16. Windows PowerShell 5.1 leyó el estado y el texto del botón en el propio Inspector en modo seguro. Ambas áreas útiles conservaron su base. El ejecutable conserva la huella de `302d79a`. El [recorrido](PHASE_07_02_PHYSICAL_CAMPAIGN.md) comprueba primero que no haya otra instancia en la sesión de prueba, después valida alta, maximización y retirada y continúa con los casos pendientes solo si pasa ese bloque. La copia histórica del asistente permanece disponible para reproducir el diagnóstico.

Los originales permanecen en el perfil de prueba y la copia en la carpeta de acceso restringido. Los dos registros saneados del diagnóstico y su manifiesto están en `out/phase072/diagnostico-observador/GWinNOME-07.2-diagnostico-saneado.zip`. Se cotejaron las tres entradas. SHA-256 del ZIP `934e48ec5bc60d868332d7c9069aa23fccc7e62c1341f59b1b73a7f6138f71f7`. SHA-256 del manifiesto `ae9582965aa1a3ef1f011d7a01a3ab344d3b75c45902b7f9b28f32ec4f75cead`.
