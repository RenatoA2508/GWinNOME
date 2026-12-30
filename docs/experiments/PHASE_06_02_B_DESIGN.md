# 06.2-B · Diseño y política

El modo experimental Win32 requiere el build vinculado a la G16 con GWIN_CONTROLLED_LAUNCH=ON. 06.2-A conserva su modo de fixture. Cada generación vigente autoriza una consulta de perfiles en el STA de lanzamiento. Se comprueban origen de instalación de máquina, rutas finales, archivo, directorio, ACL para el token estándar, asociación directa, editor, producto y manifiesto. La tabla operativa queda fuera del catálogo. La búsqueda y favoritos conservan sus reglas.

WinVerifyTrust valida Authenticode con recuperación por caché solamente y sin revocación en línea. La cadena validada debe identificar a Microsoft Corporation y terminar en la raíz Microsoft Root Certificate Authority 2011 observada en los candidatos. El pin es de raíz. Una rotación requiere revisar la política. XmlLite prohíbe DTD y exige asInvoker con uiAccess=false en el manifiesto integrado. Se excluyen manifiestos externos.

**Edge.** Registro de instalación HKLM y App Paths de máquina para el ejecutable directo en Program Files (x86). El acceso directo de Inicio lleva el indicador de origen del menú Inicio. La entrada ejecutable independiente aporta la apertura ordinaria del navegador sin argumentos y el acceso directo se conserva intacto.

**VS Code.** La G16 registra la variante por usuario. El ejecutable tenía firma válida y manifiesto estándar. La instalación bajo LocalAppData contiene payload versionado y carece de evidencia equivalente sobre la integridad del conjunto escribible. La clase inicial exige una raíz administrada. Una clase por usuario podrá aportar evidencia adicional de procedencia y sustitución del payload.

El permiso vincula descriptor, identidad, generación, selección visible, gesto, superficie y sesión. Se admite un trabajo y un despacho. Un cambio de archivo invalida el descriptor. F5 renueva la resolución. La UI distingue despacho, retorno, proceso nuevo y efecto. La ventana visible de un proceso recién creado se puede corroborar con el handle devuelto, hora de creación, imagen y PID. Sin esa correlación, el efecto queda desconocido. Se conserva salida por PID propio. Una solicitud despachada puede finalizar aunque GWinNOME ya haya cerrado.

## Fuentes consultadas

Microsoft Learn, 2026-12-30, Windows SDK 10.0.26100.0. Los símbolos de política están en win32_launch_policy.inl y el despacho en ControlledLaunch::run. [WinVerifyTrust](https://learn.microsoft.com/en-us/windows/win32/api/wintrust/nf-wintrust-winverifytrust) · [WINTRUST_FILE_INFO](https://learn.microsoft.com/en-us/windows/win32/api/wintrust/ns-wintrust-wintrust_file_info) · [Raíces de Microsoft](https://learn.microsoft.com/en-us/troubleshoot/windows-server/certificates-and-public-key-infrastructure-pki/trusted-root-certificates-are-required) · [ShellExecuteExW](https://learn.microsoft.com/en-us/windows/win32/api/shellapi/nf-shellapi-shellexecuteexw).
