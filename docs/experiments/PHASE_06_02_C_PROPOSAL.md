# 06.2-C · Apertura empaquetada · propuesta documental

D194 reserva la ruta para un mandato independiente. En la G16 se observaron Bloc de notas con AUMID Microsoft.WindowsNotepad_8wekyb3d8bbwe!App, Calculadora con Microsoft.WindowsCalculator_8wekyb3d8bbwe!App y Paint con Microsoft.Paint_8wekyb3d8bbwe!App.

Antes de implementar, acreditar registro por usuario, familia, aplicación del manifiesto y vigencia del catálogo. Evaluar IApplicationActivationManager::ActivateApplication con AUMID exacto, argumentos vacíos y AO_NONE en sesión interactiva. Reutilizar gesto, selección visible, permiso y recuperación. Distinguir HRESULT, PID y efecto. Probar aplicación fría, instancia existente, registro retirado o cambiado, denegación y respuesta de la interfaz. Windows conserva el primer plano. [Contrato de activación](https://learn.microsoft.com/en-us/windows/win32/api/shobjidl_core/nf-shobjidl_core-iapplicationactivationmanager-activateapplication).
