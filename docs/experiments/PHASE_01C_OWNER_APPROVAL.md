# 01C · Mandato de Renato del 13 de diciembre de 2026

Aprobadas expresamente sin modificaciones. Verificados main limpio, origin/main y ls-remote de main en `f839b44cfda8cc67da0b247ca03f804baada810d`. Este mandato independiente ejecuta [D28](PHASE_01B_OWNER_APPROVAL.md). El [cierre de 01B](PHASE_01B_CLOSURE.md) permanece intacto.

| ID | Decisión aprobada |
|---|---|
| D29 | Crear Input Manager y un prototipo interactivo independiente, sin implementar Overview, workspaces ni integraciones de fases posteriores. |
| D30 | Extender a 01C C++20, MSVC x64, Win32, CMake y CTest. C++/WinRT únicamente si el proveedor de gestos lo requiere. Sin nuevas dependencias externas. |
| D31 | Adoptar RegisterHotKey, WM_HOTKEY, MOD_NOREPEAT y UnregisterHotKey como mecanismo principal experimental. Permitir configuración y detectar colisiones. |
| D32 | Mantener Super, Inicio y Alt+Tab bajo control de Windows. No introducir hooks globales de teclado en esta implementación. |
| D33 | Investigar TouchpadGesturesController y PhysicalGestureRecognizer. Implementar un proveedor opcional sujeto a comprobaciones de SDK, sistema y hardware. |
| D34 | Validar la asociación manual de un gesto nativo de Windows con un atajo de GWinNOME. Conservar y restaurar la configuración original. Sin modificaciones automáticas del sistema. |
| D35 | Un único proceso, un hilo propio inicial, bucle de mensajes, RAII, comandos tipados y política de sesión. Sin IPC, servicios, sondeo permanente ni integración con 01A/01B. |
| D36 | Usuario estándar, ninguna captura general del teclado, ninguna API privada, suspensión segura, Escape y recuperación independiente mediante Windows. |
| D37 | Aprobar C01–C12, las cantidades reducidas de pruebas y los objetivos preliminares de rendimiento. Priorizar corrección y utilidad sobre optimización prematura. |
| D38 | Autorizar la implementación, compilación, pruebas y documentación exclusivamente de 01C, con commits locales y aceptación final separada. |

[D12](PHASE_01B_OWNER_APPROVAL.md) sigue vigente. Repositorio público. Cada push, release, cambio de licencia o divulgación de evidencia sensible requiere autorización independiente. Sin R3 ni autorización desde 01D. [Protocolo](PHASE_01C_TEST_PROTOCOL.md)
