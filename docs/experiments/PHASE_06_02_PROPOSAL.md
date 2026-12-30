# 06.2 · Controlled Application Launch · propuesta para autorización

Propuesta histórica. D182–D187 fueron aprobadas dentro del [mandato 06.2-A](PHASE_06_02_A_OWNER_MANDATE.md). El primer incremento operativo propuesto se integra en Application Grid y requiere un mandato que fije el destino, la autoridad, el gesto y el entorno. [Handoff 06.1-B](GWinNOME-FASE-06-01-B-HANDOFF.md).

## Contratos públicos y primer destino

| Clase | Contrato documentado y alcance propuesto |
|---|---|
| Win32 local | `ShellExecuteExW` acepta `open` para un ejecutable. El primer destino recibe una ruta absoluta validada, un directorio de trabajo fijo y argumentos vacíos. La API puede delegar a extensiones del Shell. Su resultado y el handle de proceso opcional tienen significado separado. El solicitante cierra el handle si lo recibe. [ShellExecuteExW](https://learn.microsoft.com/en-us/windows/win32/api/shellapi/nf-shellapi-shellexecuteexw) · [SHELLEXECUTEINFOW](https://learn.microsoft.com/en-us/windows/win32/api/shellapi/ns-shellapi-shellexecuteinfow). |
| AppsFolder y accesos directos | El AUMID puede agrupar ventanas o procesos y una PIDL identifica un elemento Shell. Ninguno acredita por sí solo un ejecutable. `SEE_MASK_INVOKEIDLIST` puede delegar en un handler contextual. Reservar esas rutas para una revisión posterior. En un acceso directo, inspeccionar destino y argumentos vía `IShellLinkW` antes de admitirlo. Denegar rutas ambiguas, remotas, intermediarios y argumentos. [AppUserModelID](https://learn.microsoft.com/en-us/windows/win32/shell/appids) · [SHELLEXECUTEINFOW](https://learn.microsoft.com/en-us/windows/win32/api/shellapi/ns-shellapi-shellexecuteinfow) · [GetPath](https://learn.microsoft.com/en-us/windows/win32/api/shobjidl_core/nf-shobjidl_core-ishelllinkw-getpath) · [GetArguments](https://learn.microsoft.com/en-us/windows/win32/api/shobjidl_core/nf-shobjidl_core-ishelllinkw-getarguments). |
| Empaquetada | Evaluar `IApplicationActivationManager::ActivateApplication` con AUMID de aplicación registrada para el usuario, argumentos vacíos y `AO_NONE`. El contrato documenta activación genérica `Windows.Launch` en la sesión actual, HRESULT y PID. Comprobar que el destino pertenece a la aplicación autorizada y admite ese contrato antes de ampliar. [ActivateApplication](https://learn.microsoft.com/en-us/windows/win32/api/shobjidl_core/nf-shobjidl_core-iapplicationactivationmanager-activateapplication) · [GetPackagesByPackageFamily](https://learn.microsoft.com/en-us/windows/win32/api/appmodel/nf-appmodel-getpackagesbypackagefamily). |

El primer destino será un fixture Win32 propio con ventana reconocible y manifiesto `asInvoker`. El banco nativo existente aporta una única fila controlada a la cuadrícula en el binario de prueba. Autorizar su ruta final y la identidad del archivo de la compilación ensayada. El adaptador usa `ShellExecuteExW` con `open` explícito en un STA con bombeo, fuera de la UI. La prueba conserva la ruta normal de la cuadrícula y permite ensayar sin registrar accesos directos. La validación por handle comprueba el destino. La resolución posterior de la ruta por Shell es una operación separada. Para ese intervalo usar un directorio de prueba controlado y rechazar cambios o rutas que atraviesen un destino ajeno. [Ruta final por handle](https://learn.microsoft.com/en-us/windows/win32/api/fileapi/nf-fileapi-getfinalpathnamebyhandlew) · [Manifiestos](https://learn.microsoft.com/en-us/windows/win32/sbscs/application-manifests).

## Frontera de autoridad

1. El resultado de búsqueda representa una fila de una generación. La selección conserva su identidad. El backend recibe un destino tipado obtenido por una ruta de validación propia. El campo de búsqueda y los alias se limitan al ranking.
2. Clic, doble clic y Enter dentro de la cuadrícula seleccionan. El botón **Abrir** es el gesto independiente. Enter o Espacio cuando tiene el foco accionan el botón nativo. Para destinos incompatibles, deshabilitarlo con un motivo visible y accesible.
3. Un permiso efímero y consumible una vez vincula identidad, generación, selección, superficie, sesión y gesto. Revocar ante modo seguro, bloqueo, cierre, selección distinta, cambio de catálogo o pérdida de contexto. Rechazar replay y reintento automático.
4. Revalidar registro y destino justo antes del despacho. Excluir cambios, rutas desaparecidas, elevación, verbos secundarios y argumentos. El primer alcance se limita a un fixture con manifiesto comprobado. Windows conserva UAC y sus políticas. La retirada lógica después del despacho no garantiza cancelar la operación nativa.
5. Mostrar denegación, revocación previa, aceptación, error o resultado desconocido tras un vencimiento posterior al despacho. El retorno de Windows, el proceso que pueda comunicar y una ventana posterior son oráculos distintos. Mantener Escape, salida independiente por el Inspector y recuperación de la instancia de GWinNOME.

D22, D44, D154, D158, D166 y D168 conservan sus alcances. La autoridad propuesta de lanzamiento es independiente de la activación de ventanas.

## Trayecto integrado y aprobación

Primero, probar el fixture en Release y Debug con un gesto y una sola petición, una señal inequívoca del fixture, revocación por contexto, modo seguro y bloqueo, destino modificado, replay, error y llamada lenta simulada. Hacer una ejecución física controlada en la G16 después de la verificación dirigida.

Después, para un primer Win32 real, acreditar identidad, ejecutable local estable, política ordinaria sin elevación y ausencia de argumentos. Obtener aprobación de ese destino y verificar una invocación y la ruta de instancia existente si corresponde. Para una empaquetada, obtener mandato específico y comprobar registro por usuario, contrato y una activación observable. Mientras tanto, dejar ambos tipos incompatibles fuera de la operación.

Considerar utilizable diariamente cuando los destinos elegidos por Renato estén acreditados, teclado y ratón lleguen al gesto con un resultado comprensible ES/EN, y los errores, destinos no compatibles y llamadas lentas conserven recuperación y respuesta de la cuadrícula. Reutilizar el banco y los oráculos anteriores para cada ampliación.

| Decisión | Propuesta para el siguiente mandato |
|---|---|
| D182 | Autorizar el incremento integrado opt-in y un fixture Win32 propio como primer destino. |
| D183 | Autorizar `ShellExecuteExW` con `open` para el ejecutable local validado, sin argumentos y con directorio fijo. |
| D184 | Adoptar permiso efímero de consumo único, revalidación y revocación previas al despacho. |
| D185 | Conservar selección local en las tarjetas y autorizar **Abrir** como gesto explícito independiente. |
| D186 | Exigir aprobación de destinos Win32 adicionales y revisar por separado la ruta de empaquetadas, accesos directos y namespace. |
| D187 | Aprobar oráculos separados de petición, retorno y observación, validación dirigida y recuperación independiente. |

Los enlaces documentan contratos públicos consultados el 2026-12-29 contra el SDK 10.0.26100.0. El mandato 06.2-A fija el primer destino y las verificaciones. Los destinos adicionales requieren un mandato propio.

[Puerta de lanzamiento original](PHASE_06_PROPOSAL.md#puerta-de-lanzamiento-posterior) · [Mandato exclusivo 06.1](PHASE_06_01_OWNER_MANDATE.md)
