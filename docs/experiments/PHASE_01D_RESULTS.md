# 01D · Evaluación parcial del 19 de diciembre de 2026

**Aceptación pendiente.** El escritorio de esta sesión no se confirmó como desechable. Se abrió y cerró el panel, se verificó el canal independiente sin alta y se muestreó el reposo. Ningún ensayo envió ABM_NEW al Shell real. Por tanto, la recuperación observada aquí corresponde a un escritorio sin reserva.

Windows 11 Home (Core) x64 26300.10251, VS 2022 Build Tools 17.14.45, MSVC 19.44.35230 x64, SDK 10.0.26100.0, CMake/CTest 3.31.6-msvc6, Release. La lectura PMv2 encontró dos monitores. Principal (0,0,1920,1080), área (0,0,1920,1032), 96 DPI. Secundario (-1920,0,0,1080), área (-1920,0,0,1020), 120 DPI. En Fedora 35 bajo WSL se usó GNU 11.3.1. WSL notificó un error al configurar la red reflejada y continuó sin red; la compilación y las pruebas locales finalizaron correctamente.

| Caso | Dictamen de lo medido | Resultado y límite |
|---|---|---|
| E01 | PASS portable | En Windows y WSL pasaron geometría, generaciones y precondiciones. Casos de 96/120/144/192 DPI, origen negativo, borde ocupado, principal cambiado, alta ambigua, efecto tardío que exige retirar, duplicados y cancelación con intención caducada. Pruebas de política. |
| E02 | PASS en comprobaciones ejecutadas; REVIEW global | Nueve condiciones de la puerta portable. Nativo: panel seguro, duplicidad, lectura privada con acceso denegado, corrupción en archivo aislado, dos solicitudes secuenciales y dos concurrentes sin alta. Falta contraste en sesión bloqueada/desconectada con reserva. |
| E03 | NOT MEASURED | 0 de 10 ciclos ejecutados. Sin geometría concedida ni marco maximizado medidos durante una reserva. |
| E04 | NOT MEASURED | Falta observar callback real de pantalla completa, foco, orden Z y estabilidad. Avisos de reinicio sintéticos sin reserva se comprobaron aparte. |
| E05 | NOT MEASURED | Dos recuperaciones secuenciales devolvieron 2 (sin base registrada) en 15 y 16 ms en 7793c55. Las simultáneas también devolvieron 2. Ninguna muerte, bloqueo o baja activa ensayados. |
| E06 | NOT MEASURED real | Dos avisos TaskbarCreated sintéticos en modo seguro, cero llamadas AppBar. Faltan reinicio humano, nueva disponibilidad, renegociación y baja verificada. |
| E07 | PASS automático parcial; REVIEW humano | Cuatro nombres, rol Button, Invoke y estado de foco por idioma. Reserva deshabilitada en modo seguro. Tab simulado pasó de Liberar a Salir. Inicio, bandeja, barra, Alt+Tab, Escape y rescate desde Administrador de tareas requieren observación humana. |
| E08 | REVIEW parcial | Tres muestras nativas de reposo sin reserva en 1826728. Falta el reposo con reserva activa, la evolución entre ciclos y el cierre tras campaña. |

### Reposo medido

Duración de 60 015 ms según GetTickCount64, muestras aproximadamente cada 30 s. CPU acumulada de GetProcessTimes en unidades de 100 ns. El coste del proceso observador incluye la instrumentación. Tres puntos no caracterizan fugas a largo plazo.

| Proceso | CPU inicial → final, ms | Bytes privados, tres muestras | Handles | USER | GDI |
|---|---:|---|---|---|---|
| Fixture con panel seguro | 46,875 → 46,875 | 2453504 / 2408448 / 2379776 | 191 / 191 / 191 | 24 / 22 / 22 | 14 / 12 / 12 |
| Observador | 0 → 0 | 1609728 / 1507328 / 1507328 | 133 / 133 / 133 | 1 / 1 / 1 | 0 / 0 / 0 |

Cero llamadas AppBar en las tres muestras. Los contadores bajaron o se mantuvieron. El recuperador se lanzó aparte; las muestras inmediatas de arranque en 7793c55 dieron 380928 y 385024 bytes privados. Esas muestras no representan un pico.

### Incidencias y revisiones

En 22d2c6e pasaron 4/4 CTest Windows y 3/3 WSL. El cliente UIA expuso los nombres de los controles estándar como Pane sin capacidad de foco. En f5dc481 se conservó la observación por clase y se verificó el canal. La primera compilación del proveedor propio necesitó incluir ole2.h antes de UIAutomation.h con los encabezados ligeros. En 137a691 y después, UIA expuso Button, patrón Invoke y foco en controles habilitados. En 1826728 se añadió la prueba nativa de almacenamiento, quedaron 5/5 en Windows y 3/3 en WSL. En 7793c55 se amplió la política común probada; volvieron a pasar 5/5 y 3/3, canal y UIA. En 8049482 el punto de caída estable espera también el registro aplicado, y el observador manual exige su propia comprobación de canal antes de habilitar el panel. La compilación y esa comprobación sin alta pasaron. Las revisiones y hashes constan en el [inventario](evidence/01d/README.md).

La aceptación sigue bloqueada por evidencia crítica ausente. Se conservaron C09, los ocho REVIEW, D44 y D45 de 01C. El complemento D46 pertenece a Fedora 44 nativo sobre el cierre de 01C y no constituye prueba de 01D.

## Complemento final · ASUS ROG Strix G16

El informe anterior conserva el estado parcial de la TUF F15 al 19 de diciembre. La campaña final del 27 de diciembre, sobre la revisión 7ca10a0fc1d4e45b91e2b26f77464fc02b52db22, acreditó diez ciclos con restitución exacta en 296–328 ms, recuperación ante caídas y bloqueos dentro de las rutas ensayadas, un reinicio manual de Explorer con reposición en 609 ms tras detectar el nuevo Shell, diez confirmaciones humanas de acceso nativo y 60 s de reposo con contadores estables. El propietario comunicó 5/5 CTest previas en la G16. E02 conserva REVIEW parcial y E04 conserva el límite de instrumentación. [Matriz final y procedencia](PHASE_01D_FINAL_VALIDATION.md) · [ZIP auditado](evidence/01d/g16-2026-12-27/README.md).

Renato cerró 01D como **ACCEPTED WITH LIMITATIONS**. [Cierre formal](PHASE_01D_CLOSURE.md).
