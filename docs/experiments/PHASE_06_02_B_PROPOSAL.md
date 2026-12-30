# 06.2-B · Win32 cotidiano · propuesta de autorización

**Estado** Propuesta histórica. Las decisiones aplicables se formalizaron en el [mandato](PHASE_06_02_B_OWNER_MANDATE.md). Los primeros candidatos son aplicaciones presentes en esa G16, sujetas a comprobación previa.

| Candidato observado el 2026-12-30 | Evidencia local de solo lectura | Principal comprobación pendiente |
|---|---|---|
| Microsoft Edge | Inicio devuelve `MSEdge`. `msedge.exe` en la instalación de Edge bajo Program Files (x86), versión 159.0.4402.78, Authenticode Valid. | Correlacionar el registro exacto y probar nueva ventana e instancia existente bajo la política de perfiles de Edge. |
| Visual Studio Code | Inicio devuelve `Microsoft.VisualStudioCode`. `Code.exe` en la instalación local de VS Code, versión 1.151.1, Authenticode Valid. | Acreditar procedencia de la instalación por usuario y correlacionar la identidad con el ejecutable real. El alias de consola `code.cmd` queda fuera de la clase. |
| Bloc de notas, Paint y Calculadora | Inicio devuelve `Microsoft.WindowsNotepad_8wekyb3d8bbwe!App`, `Microsoft.Paint_8wekyb3d8bbwe!App` y `Microsoft.WindowsCalculator_8wekyb3d8bbwe!App`. | Candidatos de 06.2-C. Evaluar registro por usuario y contrato de activación empaquetada. |

Fuentes Microsoft Learn consultadas el 2026-12-30. La lectura local usó `Get-StartApps`, propiedades de archivo y `Get-AuthenticodeSignature`. Presencia y estado de firma son observaciones. La relación de cada identidad con el ejecutable y el comportamiento en ejecución todavía requieren pruebas. [Get-StartApps](https://learn.microsoft.com/en-us/powershell/module/startlayout/get-startapps) · [WinVerifyTrust](https://learn.microsoft.com/en-us/windows/win32/api/wintrust/nf-wintrust-winverifytrust).

## Primera clase autorizable

Resolver desde una identidad exacta y la procedencia de instalación. Aceptar registros respaldados por localizadores verificables del Windows instalado. Una lectura de acceso directo mediante `IShellLinkW` puede aportar una ruta y su procedencia. Comprobar argumentos, directorio y clase, y publicar un destino Win32 independiente. Denegar rutas que necesiten resolver un MSI anunciado, scripts, alias, protocol handlers, documentos, namespace, intermediarios, rutas remotas o argumentos. El nombre presentado y la posición entre resultados se reservan a la presentación. [GetPath](https://learn.microsoft.com/en-us/windows/win32/api/shobjidl_core/nf-shobjidl_core-ishelllinkw-getpath) · [GetArguments](https://learn.microsoft.com/en-us/windows/win32/api/shobjidl_core/nf-shobjidl_core-ishelllinkw-getarguments) · [AppUserModelID](https://learn.microsoft.com/en-us/windows/win32/shell/appids).

La política inicial admite ejecutables locales directos, con ruta final comprobada, origen de instalación verificable, identidad de archivo vigente, editor esperado, manifiesto compatible con usuario estándar, `open`, argumentos vacíos y directorio de trabajo admitido. Empezar con raíces de instalación administradas. Las instalaciones por usuario requieren evidencias de procedencia y una política acotada de sustitución. Una actualización renueva el descriptor y revoca permisos pendientes. La firma y tipo de instalación pueden formar una política por clase para cambios de versión. El hash fijado por build sigue siendo específico de 06.2-A.

La promoción inicial por clase exige muestras reales que cubran un primer arranque, una instancia existente, una actualización o un cambio de identidad simulado y una denegación. Dentro de una clase aprobada, un destinatario adicional requiere verificar identidad, procedencia, política del archivo y un recorrido corto con oráculos y recuperación. Reutilizar pruebas compartidas de permiso, backend y rechazo. Reservar otro mandato o campaña para un backend, clase de riesgo, elevación, argumentos o mecanismo de redirección nuevos.

Si una aplicación reutiliza una instancia, el éxito de Shell puede venir sin handle de proceso nuevo o con un proceso transitorio. Registrar por separado el retorno, proceso nuevo, señal de instancia existente atribuible y efecto desconocido. No otorgar la capacidad de enfocar ni terminar ventanas ajenas. El usuario debe poder distinguir una apertura solicitada de un efecto comprobado.

Mantener **Abrir / Open**, con foco y razón accesible. Proponer Enter y doble clic sobre una tarjeta admitida como un gesto directo separado, después de la acreditación inicial de la clase Win32. El gesto exige la fila visible y selección correlacionada en la generación vigente. El Enter que confirma una edición pendiente o que se produce dentro del campo de búsqueda conserva la acción local salvo decisión posterior explícita. El botón mantiene una alternativa para teclado y lector de pantalla.

## 06.2-C · ruta de evaluación separada

Examinar registro por usuario y AUMID exacto de una aplicación presente. Verificar familia, aplicación y elegibilidad. Evaluar `IApplicationActivationManager::ActivateApplication` con argumentos vacíos y `AO_NONE` en el contexto de escritorio interactivo. HRESULT, PID y efecto pertenecen a oráculos separados. Probar en una G16 acreditada aplicación fría, en ejecución y registro retirado o distinto. Solicitar su propio mandato antes de incorporar la ruta operativa. [ActivateApplication](https://learn.microsoft.com/en-us/windows/win32/api/shobjidl_core/nf-shobjidl_core-iapplicationactivationmanager-activateapplication) · [GetPackagesByPackageFamily](https://learn.microsoft.com/en-us/windows/win32/api/appmodel/nf-appmodel-getpackagesbypackagefamily).

| Decisión propuesta | Alcance a considerar |
|---|---|
| D189 | Autorizar 06.2-B tras dictamen de 06.2-A y acreditar una clase inicial Win32 directa y local. |
| D190 | Correlacionar identidades de catálogo con ejecutables verificados y aplicar política de instalación, editor, privilegio y argumentos vacíos. |
| D191 | Distinguir proceso nuevo, reutilización y efecto desconocido. |
| D192 | Aprobar alta proporcional de destinos bajo una clase ya acreditada. |
| D193 | Evaluar Enter y doble clic como gestos directos para la clase aprobada. |
| D194 | Reservar un mandato independiente para 06.2-C empaquetada. |
