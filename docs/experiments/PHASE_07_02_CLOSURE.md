# 07.2 · AppBar and Native Tray — ACCEPTED WITH LIMITATIONS

D267 formaliza la aceptación expresa de Renato. D268 acepta [ADR 0029](../adr/0029-integrated-appbar-and-native-tray.md) dentro del alcance acreditado de la revisión `302d79a`. [Aprobación del propietario](PHASE_07_OWNER_APPROVAL.md).

## Evidencia acreditada

- Reserva AppBar explícita de 42 DIP en el monitor primario de la G16. El rectángulo fue `(0, 0, 1920, 42)`, el área útil primaria pasó a `(0, 42, 1920, 1032)` y la secundaria conservó `(-1920, 0, 0, 1140)`.
- Recuperación independiente con código 0 y restitución exacta de ambos monitores, incluidos el área primaria original `(0, 0, 1920, 1032)` y el área secundaria original. Las lecturas externas estuvieron separadas 291 ms en Unicode-R1 y 295 ms en Semi-R2. Renato comunicó la verificación independiente de los ZIP y del alcance acreditado. La evidencia de cooperación automatizada corresponde a un propietario de prueba.
- Confirmación física directa de Renato para la opción C. La Top Bar con reserva permaneció visible al seleccionar y maximizar Bloc de notas. Esta confirmación visual conserva su propio alcance. La medición instrumental del marco y la retirada ordinaria carecen de confirmación adicional.
- Se conservan Windows x64 Release 19/19, Debug 19/19, WSL2 3/3 y auditoría independiente 3/3 con GCC 14.2 y C++20. [Matriz definitiva, hashes e intentos históricos](PHASE_07_02_RESULTS.md).

## Límites operativos

La aceptación cubre el propietario AppBar aislado, el diario privado, la negociación explícita, la recuperación independiente y el arranque sin reserva en sus ámbitos comprobados. La barra flotante de 07.1 sigue disponible. Las reservas permanentes en producción y cualquier ampliación de capacidades requieren autorización independiente.

Siguen pendientes la recuperación integrada ante caída y bloqueo del propietario, el reinicio de Explorer con reserva activa, la retirada normal instrumentada y los escenarios físicos de fullscreen real y Native Tray. La retirada preventiva de Semi-R2 queda **REVIEW**. El diario registró `fullscreen` antes del rescate. Sus dos rutas de origen comparten esa causa y la evidencia no distingue Alt+Tab de otras transiciones ambiguas. La opción C acredita el recorrido manual confirmado y conserva el intento interrumpido. Narrador, cambios físicos de DPI, estabilidad prolongada y Modern Standby quedan sin acreditación. [Registro de riesgos](../RISKS.md#072--reservation-and-notification-icon).

D22, D44, D79, D103, D137, D154, D158, D166 y D168 siguen vigentes. La formalización en main es exclusivamente documental.
