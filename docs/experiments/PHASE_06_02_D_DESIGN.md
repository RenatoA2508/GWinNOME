# 06.2-D · Diseño consolidado

El build experimental incorpora `app/launch-profiles.txt`, esquema `gwin-launch-v1`. El análisis portable comprueba versión, límite, campos de clase, identidades exactas, duplicados, formato de ejecutable y rutas relativas. El modelo operativo representa un identificador de fila tipado por backend. El catálogo de Windows y su búsqueda siguen siendo observacionales. La UI correlaciona la fila visible, la generación y el descriptor con el permiso de un solo uso.

## Alta proporcional

1. Contrastar AUMID o AppUserModelID con el catálogo y acreditar clase, procedencia y privilegios. Revisar los argumentos y la ruta de apertura directa. Las entradas del fichero tienen aprobación previa o revisión en sesión.
2. Para un candidato ya validado por el registro, seleccionar la tarjeta visible y enfocada y pulsar F9. El gesto nativo habilita la identidad exacta en la visita actual a la cuadrícula. F9 retira dicha aprobación, y F5 o salida de la cuadrícula la invalidan. Abrir, Enter o doble clic realizan una solicitud separada. Un candidato compatible puede así pasar a habilitado sin recompilar.
3. Para ampliar el registro de candidatos, añadir una fila de datos revisada y generar el build. No se cambian el modelo, la UI ni el backend de la clase. Una fuente externa editable de perfiles no otorga autoridad. Se evaluó distribuir perfiles firmados de forma independiente, pendiente de un modelo de claves, revocación y actualización apropiado.

Word correlaciona instalación Click-to-Run de máquina, ruta Office16, App Paths, identidad, producto, ACL, manifiesto y Authenticode. Su raíz Microsoft 2010 se fija solo en los perfiles que la requieren. La apertura directa independiente usa argumentos vacíos. La política admite la entrada de mitigación de Office en el registro de máquina si contiene exclusivamente MitigationOptions, QWORD como el observado o un binario acotado, sin subclaves. Se conserva la política del sistema y se rechazan otras opciones de ejecución. Los perfiles de Excel y PowerPoint comparten esa clase, y los paquetes candidatos usan la misma verificación de registro de ADR 0024. La declaración de candidato no concede autoridad por sí sola. [Mitigaciones por aplicación](https://learn.microsoft.com/en-us/defender-endpoint/exploit-protection-reference).

VS Code sigue observacional. Su binario está firmado, pero su instalación por usuario carga JavaScript suelto bajo el control de escritura del usuario. El archivo de entrada del payload evaluado carece de firma Authenticode y no se obtuvo un manifiesto editorial verificable para el conjunto instalado. Una futura política puede admitir una instalación por usuario cuando una evidencia independiente vincule el payload que se carga con el instalador y editor esperados.

Se conserva un único trabajo de lanzamiento. La resolución ocupa a lo sumo un trabajador Win32 y uno empaquetado. Las invalidaciones y resultados se leen en el mismo bucle de interfaz. Un proveedor que no termina bloquea su propio slot, mientras que el otro puede publicar y admitir lanzamientos. Los handles y las comprobaciones previas acotan, pero no eliminan, el intervalo hasta que Windows procesa la solicitud.

Solicitar apertura, observar un proceso y corroborar una ventana se mantienen separados. La integración futura para recuperar ventanas existentes o solicitar ventanas nuevas necesita autorización propia. Se preservan D22 y D168.

## Fuentes y evidencia

Microsoft Learn consultado el 2026-12-30. Los contratos y sus límites se aplican en `installed_path`, `validate_win32`, `resolve_package` y `ControlledLaunch`. [App Paths](https://learn.microsoft.com/en-us/windows/win32/shell/app-registration) · [WinVerifyTrust](https://learn.microsoft.com/en-us/windows/win32/api/wintrust/nf-wintrust-winverifytrust) · [Registro de paquetes](https://learn.microsoft.com/en-us/windows/win32/api/appmodel/nf-appmodel-getpackagesbypackagefamily) · [Oráculos de 06.2-C](PHASE_06_02_C_RESULTS.md).
