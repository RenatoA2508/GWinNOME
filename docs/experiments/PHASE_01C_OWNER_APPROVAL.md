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

## Aprobación del cierre · 17 de diciembre de 2026

Renato aprobó expresamente y sin modificaciones D39–D48 tras la auditoría de ed5f31d. [Cierre formal](PHASE_01C_CLOSURE.md).

| Decisión | Aprobado por Renato |
|---|---|
| D39 · Atajos globales | Adoptar RegisterHotKey, WM_HOTKEY, MOD_NOREPEAT y UnregisterHotKey como mecanismo principal experimental. Conservar configuración, detección de conflictos y recuperación local. |
| D40 · Gestos directos | Aceptar el proveedor directo como mecanismo opcional, limitado al primer plano, sujeto a capacidad del sistema y dentro del entorno experimental validado. Conservar los requisitos de seguridad y el control nativo de Windows. |
| D41 · Precisión y cobertura | Aceptar las limitaciones de atribución entre gestos físicos y comandos, la cobertura parcial de inversión y cancelación y los intervalos ambiguos. Conservar los ocho REVIEW y todos los resultados originales. No convertirlos artificialmente en PASS. |
| D42 · Asociación nativa | Aceptar la asociación manual de gestos de Windows con atajos registrados como alternativa global discreta. Mantener la dependencia de disponibilidad, configuración voluntaria y restauración de preferencias. |
| D43 · Accesibilidad | Aceptar la evidencia experimental de navegación por teclado y Narrador en español e inglés, conservando la limitación UIA y el carácter humano de parte de las observaciones. |
| D44 · Recuperación y Modern Standby | Aceptar la recuperación observada tras bloqueo, suspensión y terminación, así como el cierre normal sin recursos propios pendientes. Conservar como pendiente la validación de la barrera interna de energía durante Modern Standby. Su resolución será necesaria antes de utilizar estos mecanismos para ejecutar operaciones sobre ventanas reales. No presentar esta excepción como una garantía de seguridad verificada. |
| D45 · Rendimiento | Aceptar los resultados históricos y sus limitaciones de cobertura. Mantener los presupuestos originales de D37 y documentar que el reposo posterior al uso del controlador retenido permanece sin medir. |
| D46 · Fedora 44 | Diferir la validación portable nativa hasta el cambio del propietario a Fedora 44. Su ausencia actual no impide cerrar experimentalmente 01C. La ejecución posterior se incorporará como complemento documental de esta misma fase. |
| D47 · ADR 0017 | Aceptar ADR 0017 exclusivamente para la arquitectura experimental validada. No considerar aprobadas decisiones definitivas de producción ni compatibilidad universal. |
| D48 · Cierre formal de 01C | Cerrar la Fase 01C como ACCEPTED WITH LIMITATIONS, conservando las limitaciones, riesgos residuales y comprobaciones pendientes expresamente aceptadas. La aprobación no autoriza la implementación de 01D. |
