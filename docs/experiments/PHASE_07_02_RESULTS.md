# 07.2 · Validación proporcional y custodia

[Mandato](PHASE_07_02_OWNER_MANDATE.md) · [Cierre con limitaciones](PHASE_07_02_CLOSURE.md) · [ADR 0029 Accepted](../adr/0029-integrated-appbar-and-native-tray.md) · [Rescate](PHASE_07_02_RECOVERY.md)

## Entorno y alcance

ASUS ROG Strix G16 G614PM, Windows x64 `26300.10251`, sesión de consola sin elevación, MSVC 19.44.35230.0 y SDK 10.0.26100.0. El build reutiliza el vínculo G16 de 06.2. WSL2 Ubuntu usa GCC 13.3.0 y C++20. Se conservaron las pruebas existentes de Top Bar, Dash, Grid y admisión de lanzamiento que cubren las superficies afectadas. Los casos de lanzamiento utilizan el sustituto acreditado.

En la verificación dirigida inicial, la sesión disponible era la habitual y el ejecutable de Windows Sandbox no estaba disponible. Aquellas pruebas preservaron la configuración de Explorer y el área útil. La verificación de lectura empleó la geometría real de la sesión sin solicitar una reserva. La prueba cooperativa empleó eventos privados y un diario temporal aislados.

Renato comunicó un dictamen favorable de la auditoría independiente de `302d79a` y la reproducción de 3/3 con GCC 14.2 y C++20. La [campaña física dirigida](PHASE_07_02_PHYSICAL_CAMPAIGN.md) quedó preparada para la cuenta estándar de 01D. En la sesión habitual se verificaron el hash del binario, la lectura estable y el rechazo inmediato de la ejecución activa. El recorrido físico requiere el cambio de cuenta y la confirmación de rescate por el operador.

En la cuenta de prueba se confirmó el acceso al rescate. El primer recorrido registró un rectángulo de `ABM_SETPOS` igual al solicitado. El lector del asistente interpretó bytes ANSI como UTF-16 y produjo un falso negativo al comprobar el estado. El recuperador devolvió 0 y dos lecturas externas confirmaron las áreas útiles originales. El ayudante de la copia dirigida ya usa `SendMessageTimeoutW`. Windows PowerShell 5.1 leyó el estado y el botón correctos en modo seguro con las áreas útiles intactas. [Causa, corrección y custodia](PHASE_07_02_PHYSICAL_FINDINGS.md).

El ZIP consolidado de preparación está en `out/phase072/consolidado/evidencia-072-20261231-141844-407`. Reúne la evidencia automatizada anterior, la campaña original, el diagnóstico, los dos intentos físicos preservados y la verificación de la corrección. Se verificaron sus 21 entradas. SHA-256 del ZIP `ad890db27b290c39531b448383aef76fbb63274239c92d7c3ad1d32fb93b5c39`. SHA-256 del manifiesto `2201d5f770820fbdbe841c14a3d3ef3d93bd3bbd3c2aa85d14d75be49eed0d05`. Al prepararlo, GWinLab estaba desconectada y conservaba una instancia del intento previo. La copia Unicode exige cerrarla antes de iniciar la repetición dirigida.

La copia de preparación está en `out/phase072/physical-kit/GWinNOME-07.2-preparacion-fisica.zip`. Se cotejaron sus cinco entradas y las cuatro huellas de archivos. SHA-256 del ZIP `976f24b4597e6e3e98530d518ca52cdd4c8b5eb0a2a9ef9c15617ea7f18a8d1c`. SHA-256 del manifiesto `e2053493f7dc8953e290fef7e44ffb903e2fe1bec02dd396f20989a35e2c0aee`. El lector de resultados físicos verificó tres entradas de un ensayo sintético, clasificó la ejecución incompleta y rechazó una huella externa alterada.

## Resultados físicos de Unicode-R1

El recibo `fisico-20261231-142325-898` quedó en preflight antes de registrar el control de instancias. El intento posterior, `fisico-20261231-142337-680`, registró cero instancias, rescate previo satisfactorio y **alta AppBar real**. El Inspector confirmó la reserva activa y el asistente midió el rectángulo `(0, 0, 1920, 42)`. El área útil primaria pasó a `(0, 42, 1920, 1032)` y la secundaria conservó `(-1920, 0, 0, 1140)`.

El lote se detuvo en `alta-maximizacion-retirada`, después del alta y antes de registrar la maximización. Los 4,61 s entre el alta y la detención son compatibles con la espera de foco de 4,5 s de la ventana de prueba. La causa exacta requiere el mensaje original, que permanece en el perfil privado de GWinLab. El rescate posterior devolvió 0. Dos lecturas separadas 291 ms confirmaron la restitución exacta de ambos monitores y el asistente confirmó la salida del propietario. La puerta `paso_appbar` quedó pendiente. No se abrieron los casos posteriores de caída, bloqueo, fullscreen, Explorer y bandeja.

| Recibo Unicode-R1 | SHA-256 del ZIP | SHA-256 del manifiesto |
|---|---|---|
| Preflight, `fisico-20261231-142325-898` | `01ca8a943488b115030a19c7b6de75b785e70badccbdfc7a0468369768e71c65` | `403d6b2f1d6c68824087523def192a2d99af910843d28aaeb3847095f322fa04` |
| Alta real, `fisico-20261231-142337-680` | `68ca2fe1b316e3e0db60d7833712b38690c28bfcd30892caa6fafaec9883f494` | `2f965f5e02052c406c7d9fea9077f4b3927951a3dbbc1657f511d053de0d55b9` |

Los recibos originales saneados están en `C:\Users\Public\Documents\GWinNOME-07.2\Unicode-R1\Entrega`. Se verificaron las tres entradas de cada ZIP y se preservaron ambos recibos en el consolidado `out/phase072/consolidado/evidencia-072-20261231-142613-895`. Allí, `ultimo-intento` contiene la copia cotejada de `casos.jsonl`, `resumen.json` y su manifiesto. El consolidado tiene 27 entradas verificadas, SHA-256 `858e943299569a4bb97dbaed51082530ab104b566d42195014f77eb5bb7614a5` y manifiesto SHA-256 `a9321bf684a86076469c04336af957ba8bde2462ff495b05264c8471d599d44d`.

## Acreditación y preparación final

Renato comunicó que la auditoría independiente confirmó la integridad del consolidado y acreditó la reserva AppBar real de 42 DIP y la restitución exacta de ambos monitores. Por D79, D103 y D137, el [recorrido semiautomático](PHASE_07_02_PHYSICAL_CAMPAIGN.md#último-recorrido-semiautomático) toma esos resultados como evidencia de partida. La maximización y el foco en fullscreen requieren intervención explícita, con `IsZoomed`, rectángulos DWM, primer plano y área útil como oráculos según el caso.

Se comprobó la preparación de Semi-R2 con el hash del Release auditado, compilación del ayudante en Windows PowerShell 5.1, dos lecturas estables, rechazo de ejecución activa fuera de GWinLab y pruebas sintéticas de reanudación. Se aceptaron recibos parciales y completos por bloque con sus oráculos. Se rechazaron una reanudación sin recibo previo y un bloque sin oráculos. No se abrió GWinNOME ni se solicitó una reserva durante la preparación.

El paquete `out/phase072/consolidado/semi-r2-20261231-143632-298` conserva el expediente acreditado como ZIP íntegro y el asistente semiautomático con su preflight. Se cotejaron 12 entradas. SHA-256 del ZIP `48cf5daeab76a93a148f9f4390abdaf628f72256d096e7cfc01426a8bce2fc24` y del manifiesto `98d9b1e00aa9114196fa17cbcb9d25486a75b32f439dc2e1c0e5557c66fe9d97`. Al preparar el paquete todavía no había recibos de Semi-R2.

## Último recibo y transición a recorrido manual

El intento `fisico-20261231-143911-402` confirmó otra reserva de 42 DIP con primario útil `(0, 42, 1920, 1032)` y secundario útil `(-1920, 0, 0, 1140)`. El error original fue «Reserva no activa al medir la maximizacion». El diario v1, con checksum interno válido, conserva generación 3, etapa `verified`, causa `fullscreen` y rectángulo `(0, 0, 1920, 42)`. Se escribió a las 09:39:45.314, 3,734 s antes del error y del rescate posterior. El asistente ya había detectado la ventana maximizada, pero se detuvo en la comprobación de reserva activa anterior a la espera de geometría. El rescate devolvió 0, las dos áreas útiles coincidieron con la base en observaciones separadas 295 ms y el propietario salió. Renato comunicó que la auditoría independiente verificó el último ZIP y volvió a acreditar la reserva y la restitución.

La causa registrada identifica la protección de pantalla completa. En `302d79a` pueden activarla tanto `ABN_FULLSCREENAPP` de Explorer como una comprobación de primer plano o geometría que detecte cobertura del monitor o una lectura ambigua. Ambas rutas guardan `fullscreen` y el diario carece del evento original. Alt+Tab y la maximización ocurrieron dentro del mismo caso, así que la evidencia no aísla cuál disparó la retirada. El error se produjo antes de la espera del marco, y el temporizador de admisión se limita a `Status::starting`. El diagnóstico se conserva en el destino privado, junto con el ZIP saneado cotejado. [GetForegroundWindow](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-getforegroundwindow) · [ABN_FULLSCREENAPP](https://learn.microsoft.com/en-us/windows/win32/shell/abn-fullscreenapp).

El recibo original está en `C:\Users\Public\Documents\GWinNOME-07.2\Semi-R2\Entrega\fisico-20261231-143911-402`. Se cotejaron sus tres entradas. SHA-256 del ZIP `ad6712e4c100b977c7ff4b9b56bf4284e558bb82b9881864b68a34a2428d8878` y del manifiesto `4f46a7cd139d12e1b4b7890be922c55eda2dc3a30af7d7711632220a6df56330`. El consolidado que lo incorpora está en `out/phase072/consolidado/semi-r2-20261231-144436-326`. Se cotejaron 15 entradas, ZIP `1310f18172106cb1e12a02e726ce0fbddf06f595080501fe9e5f79737678e709`, manifiesto `518b37cea9a848dfc4cc1ae0f08955c116555d53b13c54ad18f054fb3a242a3b`.

El [recorrido manual directo](PHASE_07_02_MANUAL_DIRECT.md) sustituye las campañas secuenciales. Reutiliza la reserva y restitución acreditadas, y registra cada comprobación pendiente por separado.

## Resultados y custodia SHA-256

| Banco | Resultado |
|---|---:|
| Windows x64 Release | 19/19 |
| Windows x64 Debug | 19/19 |
| WSL2 GCC 13.3.0, C++20 | 3/3 |
| Auditoría independiente GCC 14.2, C++20 | 3/3, resultado comunicado por Renato |

El árbol de código para la compilación es `f181495278cdcbbaf3029e2c962e5855f204abd7` sobre el cierre documental `cc65fc36242cc014f9b62e5fd6e4d05efdc60f29`. Se eliminó un objeto intermedio de Debug que conservaba la firma anterior de la comprobación de generación mediante una compilación limpia. El manifiesto embebido de ambos `gwinnome.exe` se comprobó con Common Controls 6.0 AMD64, `PerMonitorV2`, `asInvoker` y `uiAccess=false`.

Se verificaron las 13 entradas del ZIP contra sus originales saneados, incluidas las 12 huellas del manifiesto. Los registros y binarios locales están en `out/phase072`. Se sustituyeron las rutas del repositorio y del perfil. Los diarios privados quedan fuera del paquete.

| Archivo relativo a `out/phase072` | SHA-256 |
|---|---|
| `GWinNOME-07.2-registros-saneados.zip` | `ac05a59f02cd92396950fa600ccbe1ef849c42ba2d37074b56fb37c8915a8378` |
| `evidence-archive/SHA256SUMS` | `6da59cabe9348038e64cd0c5f1a2de4cbf82e04ba2cbba608b1734432404f131` |
| `app/Release/gwinnome.exe` | `96ede92550ce70a823ab511558bce291930b4315150163c8fa5924e5000d731c` |
| `app/Debug/gwinnome.exe` | `a2472b0d582523b257082a78c390aee9ed723b555de2fd5cfc021cbdad53566c` |

## Matriz

Dictamen definitivo bajo D267–D269. Renato confirma expresamente la opción C del recorrido manual. La Top Bar con reserva permaneció visible al seleccionar y maximizar Bloc de notas. La confirmación es física y visual. Los intentos interrumpidos y sus resultados instrumentados conservan su clasificación. [Aprobación del propietario](PHASE_07_OWNER_APPROVAL.md).

| Caso | Resultado de este incremento |
|---|---|
| Arranque ordinario y seguro | `appbar.windows.off` verifica controles, estado ES/EN y área útil igual a la base. La preparación física rechaza la cuenta habitual antes de iniciar el ejecutable. |
| Negociación y área útil maximizada | **Alta real acreditada** de 42 DIP con avance del borde útil primario y área secundaria intacta. **Confirmada por Renato** la permanencia de la Top Bar al seleccionar y maximizar Bloc de notas. La medición instrumental del marco maximizado de Semi-R2 sigue interrumpida. |
| Retirada y restitución | **Acreditada** la restitución exacta tras recuperación independiente, con código 0 y 291 ms entre lecturas en Unicode-R1 y 295 ms en Semi-R2. `appbar.windows.recovery-readback` y `appbar.restoration` conservan la cobertura dirigida. **Pendiente** la retirada ordinaria instrumentada desde una reserva activa. |
| Cancelación durante negociación | `appbar.cancellation` verifica el rechazo de generaciones retiradas y prioridad de cancelación y parada. Cancelación dentro de una llamada real a Explorer pendiente. |
| Journal y recuperación cooperativa | `appbar.windows.journal` verifica etapas, lectura después de escritura y corrupción. `appbar.windows.cooperative` comprueba exclusión de recuperadores, solicitud, confirmación y restitución con un propietario de prueba y la base real. |
| Caída inesperada y propietario bloqueado | **Pendientes** la recuperación integrada con reserva real, la terminación confirmada y la restitución posterior en esos escenarios. |
| Reinicio de Explorer con reserva activa | **Pendiente** corroborar el reemplazo de Explorer y la restitución con reserva activa. |
| Fullscreen real | Regresión de la barra flotante con ventana propia. **Pendiente** validar cesión y retirada de una reserva real en fullscreen. |
| Retirada preventiva durante transiciones de primer plano | **REVIEW.** Semi-R2 quedó interrumpido y el diario conservó `fullscreen`. El disparador individual sigue indeterminado. La confirmación de la opción C corresponde al recorrido manual posterior. |
| DPI, monitores y sesión | Política geométrica y correlación de sesión comprobadas. **Sin acreditar** cambios físicos de DPI y Modern Standby. |
| Inicio, barra, bandeja, Win+B y ciclo de vida del icono | **Pendientes** los escenarios físicos de Native Tray y acceso nativo que carecen de confirmación. |
| Overview, Dash, Grid y autoridad de lanzamiento | Regresiones dirigidas de interacción, lanzamiento con sustituto, persistencia, búsqueda y edición de texto. |
| ES/EN, teclado y accesibilidad | Arranque y etiquetas ES/EN, control de reserva identificable y navegable en modo ordinario, regresiones de teclado de Top Bar y Dash. Narrador, recorrido del icono con teclado y DPI mixto pendientes. |
| Estabilidad prolongada | **Sin acreditar.** Se conservan las muestras breves y la cobertura dirigida en su alcance. |

## Reproducción

```powershell
foreach ($profile in 'Release','Debug') {
    cmake --build out/phase072 --config $profile --target gwinnome gwinnome-activation-check gwin-core-native-tests gwin-catalog-tests gwin-appbar-tests gwin-appbar-native-tests
    ctest --test-dir out/phase072 -C $profile -R '^(appbar\.|companion\.windows\.(top-bar|top-bar-barriers|dash|dash-edit|dash-launch|dash-launch-stale|dash-lifetime)$|overview\.windows\.integration$|catalog\.windows\.(ui|text)$|catalog\.dash$|launch\.windows\.revocation$)' --output-on-failure -V
}
```

## Procedencia técnica

Consulta del 31 de diciembre de 2026. La base local acreditada de 01D es `7ca10a0fc1d4e45b91e2b26f77464fc02b52db22`. Se adaptaron `Owner::reserve`, `Owner::remove`, `Owner::run`, `snapshot`, `readAt`, `saveAt`, `recover` y `strip` de `experiments/01d/owner.hpp`, `native.cpp`, `native.hpp` y `policy.hpp`. La presentación procede de `ui/top_bar.cpp` en `e659d5bb184d8c0d653a2fa35564b0bd1920a220`. [Fuente 01D](https://github.com/RenatoA2508/GWinNOME/tree/7ca10a0fc1d4e45b91e2b26f77464fc02b52db22/experiments/01d).

Se consultó Microsoft Learn para geometría negociada, notificaciones, orden Z y el significado limitado del retorno de `ABM_REMOVE`. [AppBars](https://learn.microsoft.com/en-us/windows/win32/shell/application-desktop-toolbars) · [ABM_QUERYPOS](https://learn.microsoft.com/en-us/windows/win32/shell/abm-querypos) · [ABM_SETPOS](https://learn.microsoft.com/en-us/windows/win32/shell/abm-setpos) · [ABM_REMOVE](https://learn.microsoft.com/en-us/windows/win32/shell/abm-remove) · [ABM_GETAUTOHIDEBAREX](https://learn.microsoft.com/en-us/windows/win32/shell/abm-getautohidebarex).

Los contratos de `Shell_NotifyIconW`, `NOTIFYICON_VERSION_4` y `TaskbarCreated` sustentan el menú, callbacks y la invalidación de identidad. [Bandeja nativa](https://learn.microsoft.com/en-us/windows/win32/shell/taskbar) · [Shell_NotifyIconW](https://learn.microsoft.com/en-us/windows/win32/api/shellapi/nf-shellapi-shell_notifyiconw).

La comprobación de muerte utiliza el handle retenido tras la terminación asíncrona. El diario usa escritura y renombrado verificados por lectura. Los eventos nombrados distinguen propietario, solicitud, confirmación y recuperador. [TerminateProcess](https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/nf-processthreadsapi-terminateprocess) · [MoveFileExW](https://learn.microsoft.com/en-us/windows/win32/api/winbase/nf-winbase-movefileexw) · [CreateEventW](https://learn.microsoft.com/en-us/windows/win32/api/synchapi/nf-synchapi-createeventw).
