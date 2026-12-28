# 01D · Mandato experimental

Renato aprobó D49–D58 sin modificaciones el 19 de diciembre de 2026. Base efectiva y punta remota consultada `05493302be924ff5fa4b9d63cc23768dcb70f078`. Al inicio main y origin/main locales estaban en `e67675f20421bc3103e82f2addfd84260becd99c`, sin cambios preparados o pendientes. Árbol experimental separado para incluir el complemento D46. D01–D48 conservan su alcance.

| ID | Decisión aprobada |
|---|---|
| D49 | Aprobar un laboratorio 01D aislado de Nivel 1 con franja funcional, panel de control y ventana propia de demostración. Conservar Explorer, DWM y los accesos nativos. |
| D50 | Extender solo al experimento C++20, MSVC x64, Win32, Windows SDK, CMake y CTest sin dependencias externas. Mantener portable la política pura. |
| D51 | Aprobar una AppBar superior propia de 32 DIP en el monitor principal, activación local explícita, arranque sin reserva y panel ordinario como alternativa. |
| D52 | Aprobar un proceso normal, panel y un hilo propietario de la AppBar, escritor único, RAII, mensajes acotados, generaciones y ausencia de sondeo permanente. |
| D53 | Aprobar negociación y verificación por geometría, cesión de pantalla completa sin liberar espacio y recuperación acotada tras reinicio confirmado de Explorer. |
| D54 | Conservar D22 y D44. Excluir manipulación de ventanas ajenas, proveedores anteriores, API privadas, captura, elevación, cambios de preferencias, servicios e inicio automático. |
| D55 | Aprobar cuenta desechable, modo seguro, recuperación invocable por separado, registro local mínimo y observador de pruebas sin guardián residente. Detener el experimento si la reversibilidad falla. |
| D56 | Aprobar E01–E08 y sus plazos, diez ciclos, pruebas de caída y bloqueo, y una sesión guiada con un reinicio manual de Explorer. |
| D57 | Aprobar medición ligera, matriz y evidencias saneadas, ADR 0018 inicialmente Proposed, documentación y aceptación formal separada. Mantener abiertos los ADR generales propuestos. |
| D58 | Autorizar que el próximo prompt independiente encargue a Codex implementar, compilar, validar y documentar exclusivamente 01D, con commits locales descriptivos. Cada push, publicación, cambio de licencia o visibilidad queda fuera de esta autorización. |

## Aceptación final del propietario

El 27 de diciembre de 2026 (America/Guayaquil), Renato aprobó expresamente y sin modificaciones el cierre de 01D como **ACCEPTED WITH LIMITATIONS**, la incorporación de la evidencia de la ASUS ROG Strix G16 y la aceptación del ADR 0018 exclusivamente para la arquitectura experimental validada. Aceptó la utilidad de la reserva AppBar, la restitución exacta en la configuración ensayada, las rutas de recuperación demostradas, la conservación de los accesos nativos y todas las limitaciones y riesgos residuales documentados.

Esta aprobación autoriza el cierre documental y técnico y los commits descriptivos locales en main. D01–D58 mantienen su alcance. La Fase 02 y las posteriores requieren autorización expresa e independiente. [Validación final](PHASE_01D_FINAL_VALIDATION.md) · [Cierre formal](PHASE_01D_CLOSURE.md).
