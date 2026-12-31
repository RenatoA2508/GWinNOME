# 07.2 · Validación proporcional y custodia

[Mandato](PHASE_07_02_OWNER_MANDATE.md) · [ADR 0029 Proposed](../adr/0029-integrated-appbar-and-native-tray.md) · [Guía G16](PHASE_07_02_MANUAL.md) · [Rescate](PHASE_07_02_RECOVERY.md)

## Entorno y alcance

ASUS ROG Strix G16 G614PM, Windows x64 `26300.10251`, sesión de consola sin elevación, MSVC 19.44.35230.0 y SDK 10.0.26100.0. El build reutiliza el vínculo G16 de 06.2. WSL2 Ubuntu usa GCC 13.3.0 y C++20. Se conservaron las pruebas existentes de Top Bar, Dash, Grid y admisión de lanzamiento que cubren las superficies afectadas. Los casos de lanzamiento utilizan el sustituto acreditado.

En la verificación dirigida inicial, la sesión disponible era la habitual y el ejecutable de Windows Sandbox no estaba disponible. Aquellas pruebas preservaron la configuración de Explorer y el área útil. La verificación de lectura empleó la geometría real de la sesión sin solicitar una reserva. La prueba cooperativa empleó eventos privados y un diario temporal aislados.

Renato comunicó un dictamen favorable de la auditoría independiente de `302d79a` y la reproducción de 3/3 con GCC 14.2 y C++20. La [campaña física dirigida](PHASE_07_02_PHYSICAL_CAMPAIGN.md) quedó preparada para la cuenta estándar de 01D. En la sesión habitual se verificaron el hash del binario, la lectura estable y el rechazo inmediato de la ejecución activa. El recorrido físico requiere el cambio de cuenta y la confirmación de rescate por el operador.

En la cuenta de prueba se confirmó el acceso al rescate. El primer recorrido registró un rectángulo de `ABM_SETPOS` igual al solicitado. El lector del asistente interpretó bytes ANSI como UTF-16 y produjo un falso negativo al comprobar el estado. El recuperador devolvió 0 y dos lecturas externas confirmaron las áreas útiles originales. El ayudante de la copia dirigida ya usa `SendMessageTimeoutW`. Windows PowerShell 5.1 leyó el estado y el botón correctos en modo seguro con las áreas útiles intactas. [Causa, corrección y custodia](PHASE_07_02_PHYSICAL_FINDINGS.md).

El ZIP consolidado de preparación está en `out/phase072/consolidado/evidencia-072-20261231-141844-407`. Reúne la evidencia automatizada anterior, la campaña original, el diagnóstico, los dos intentos físicos preservados y la verificación de la corrección. Se verificaron sus 21 entradas. SHA-256 del ZIP `ad890db27b290c39531b448383aef76fbb63274239c92d7c3ad1d32fb93b5c39`. SHA-256 del manifiesto `2201d5f770820fbdbe841c14a3d3ef3d93bd3bbd3c2aa85d14d75be49eed0d05`. Al prepararlo, GWinLab estaba desconectada y conservaba una instancia del intento previo. La copia Unicode exige cerrarla antes de iniciar la repetición dirigida.

La copia de preparación está en `out/phase072/physical-kit/GWinNOME-07.2-preparacion-fisica.zip`. Se cotejaron sus cinco entradas y las cuatro huellas de archivos. SHA-256 del ZIP `976f24b4597e6e3e98530d518ca52cdd4c8b5eb0a2a9ef9c15617ea7f18a8d1c`. SHA-256 del manifiesto `e2053493f7dc8953e290fef7e44ffb903e2fe1bec02dd396f20989a35e2c0aee`. El lector de resultados físicos verificó tres entradas de un ensayo sintético, clasificó la ejecución incompleta y rechazó una huella externa alterada.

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

| Caso | Resultado de este incremento |
|---|---|
| Arranque ordinario y seguro | `appbar.windows.off` verifica controles, estado ES/EN y área útil igual a la base. La preparación física rechaza la cuenta habitual antes de iniciar el ejecutable. |
| Negociación y área útil maximizada | `appbar.geometry` comprueba banda de 42 DIP, borde útil, rectángulo negociado y exclusión de secundarios en el modelo. El diario real registró `(0, 0, 1920, 42)` al retornar de `ABM_SETPOS`. El asistente produjo un falso negativo reproducido en su lector. La verificación del área útil con la reserva activa y la maximización siguen pendientes. |
| Retirada y restitución | `appbar.windows.recovery-readback` comprueba dos lecturas reales de la base separadas al menos 250 ms y exclusión por sesión. `appbar.restoration` verifica el reinicio de intervalo si aparece una observación discrepante. Tras el intento físico fallido, el rescate devolvió 0 y las dos áreas útiles coincidieron exactamente con la base. Retirada ordinaria desde una reserva activa pendiente. |
| Cancelación durante negociación | `appbar.cancellation` verifica el rechazo de generaciones retiradas y prioridad de cancelación y parada. Cancelación dentro de una llamada real a Explorer pendiente. |
| Journal y recuperación cooperativa | `appbar.windows.journal` verifica etapas, lectura después de escritura y corrupción. `appbar.windows.cooperative` comprueba exclusión de recuperadores, solicitud, confirmación y restitución con un propietario de prueba y la base real. |
| Caída inesperada y propietario bloqueado | Pendientes con reserva real, incluida terminación confirmada y restitución posterior. |
| Reinicio de Explorer | Pendiente en entorno desechable. La muerte del proceso anterior y la nueva identidad constituyen la corroboración operativa. |
| Fullscreen | Regresión de la barra flotante con ventana propia. Cesión y retirada de reserva real pendientes. |
| DPI, monitores y sesión | Política geométrica y correlación de sesión comprobadas. Cambios físicos y Modern Standby pendientes de evidencia específica. |
| Inicio, barra, bandeja, Win+B y ciclo de vida del icono | Pendientes de recorrido físico en el entorno autorizado. |
| Overview, Dash, Grid y autoridad de lanzamiento | Regresiones dirigidas de interacción, lanzamiento con sustituto, persistencia, búsqueda y edición de texto. |
| ES/EN, teclado y accesibilidad | Arranque y etiquetas ES/EN, control de reserva identificable y navegable en modo ordinario, regresiones de teclado de Top Bar y Dash. Narrador, recorrido del icono con teclado y DPI mixto pendientes. |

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
