# 01C · Cierre formal de Keyboard and Gesture Integration

**ACCEPTED WITH LIMITATIONS · 17 de diciembre de 2026.** Renato acepta expresamente el experimento y sus límites mediante D39–D48. El [ADR 0017](../adr/0017-keyboard-gestures.md) está Accepted exclusivamente para la arquitectura experimental validada. D48 cierra 01C. El inicio de 01D o de cualquier fase posterior requiere autorización independiente.

## Decisiones aprobadas

D29–D38 fijaron alcance, arquitectura y protocolo. D39–D48 se aprobaron expresamente y sin modificaciones. [Registro del propietario](PHASE_01C_OWNER_APPROVAL.md).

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

## Revisiones y entorno

| Revisión | Procedencia |
|---|---|
| `ae1b182` | Implementación del laboratorio aislado de entrada. |
| `4554daa`, `b0a44d4` | Revocación explícita de tokens, lectura concurrente de traza y barreras temporales. |
| `0ce61d6`, `761f03c` | Asistente automático de recuperación y reposo, y revisión de la sesión física original. |
| `ce5b690` | Mitigación de C09, controlador retenido y revocación por interacción. |
| `1e6a6f8` | Asistente reanudable y revisión de la campaña física corregida. |
| `ed5f31d28f4168334b16f6162996b9771d89a657` | Auditoría y propuesta. Coincidencia de main local, origin/main y remoto al comenzar el cierre. |

Windows 11 Home 26H2 x64 26300.10251, consola local con usuario estándar, procesador Intel Core i7-11370H y ASUS Precision Touchpad 16.0.0.31. El Release de ce5b690 usado en la continuación se compiló con MSVC x64 19.44.35230 y Windows SDK 10.0.26100.0. Los hashes de ejecutables y expedientes están en el inventario. [Resultados y entorno](PHASE_01C_RESULTS.md) · [Inventario](evidence/01c/README.md).

## Matriz definitiva C01–C12

| Criterio | Resultado definitivo | Evidencia y alcance |
|---|---|---|
| C01 Configuración | PASS | Validación y modo seguro Windows. Configuración en memoria. |
| C02 Comandos | PASS | Modelo, contexto y navegación propia corroborada en C10. |
| C03 Repetición | PASS WITH LIMITATIONS | Generación, ID obsoleto y repetición sintéticos. La pulsación física mantenida de C07 quedó ambigua. |
| C04 Colisiones | PASS | Colisión entre procesos, alta parcial, alternativa local y recuperación. |
| C05 Reconocimiento | PASS | Política portable con datos sintéticos, inversión, cancelación y doble fin. |
| C06 Recursos | PASS WITH LIMITATIONS | 30 ciclos, cierre y revocación. Ruta SDK ausente y retirada física sin medir. |
| C07 Atajos | PASS WITH LIMITATIONS | 17/20 intervalos con apertura única y cancelación. Panel 1, 2 y 5 ambiguos. |
| C08 Coexistencia | PASS WITH LIMITATIONS | Observación humana agrupada y suspensión/reactivación instrumentadas. |
| C09 Touchpad | PASS WITH LIMITATIONS | Ruta directa enfocada y alternativa nativa funcionales. Fallo histórico y ocho REVIEW conservados. |
| C10 Accesibilidad | PASS WITH LIMITATIONS | Navegación instrumentada ES/EN y cuatro observaciones humanas de Narrador. Casilla UIA con cobertura parcial. |
| C11 Recuperación | PASS WITH LIMITATIONS | Pausa, bloqueo, reactivación, dos relanzamientos históricos y cierre. Barrera interna durante Modern Standby sin acreditar. |
| C12 Rendimiento | PASS WITH LIMITATIONS | Reposo y latencia históricos dentro de objetivos en las muestras disponibles. Granularidad, tamaño muestral y revisión del binario limitan su alcance. |

**4 PASS · 8 PASS WITH LIMITATIONS.** La matriz consolida la calificación D37. El FAIL de la primera sesión física C09 sigue registrado como resultado histórico.

## Evidencia física y límites

| Campaña reanudada el 17-12 | Respuestas positivas | PASS del asistente | REVIEW |
|---|---:|---:|---:|
| Directos | 15 | 10 | 5 |
| Segundo plano | 1 | 1 | 0 |
| Atajo nativo | 5 | 2 | 3 |
| Accesibilidad | 6 | 6 | 0 |
| Recuperación | 4 | 4 | 0 |
| Total | 31 | 23 | 8 |

Cero INCOMPLETE. Los contadores directos registraron 19 479 callbacks de puntero y 51 comandos en 15 intervalos. Hubo repeticiones de gestos físicos sin identificación de los intervalos afectados. La atribución individual queda indeterminada y la inversión y cancelación se acreditan con cobertura parcial. Se conservan todos los resultados originales. [Auditoría por intervalo](PHASE_01C_FINAL_VALIDATION.md).

- **Estabilidad de C09.** El 13 de diciembre se registró `0xC0000005` en InputHost.dll al despachar movimiento tras perder foco. La sesión original quedó interrumpida y su primer intento descendente permanece NOT MEASURED. Con ce5b690 se observaron tres pérdidas de foco, baja de cinco suscripciones a cero, cero comandos Gesture en esos intervalos, reactivación y cierre normal. La causa interna y la generalización a otros sistemas siguen abiertas. [Incidente C09](PHASE_01C_C09_INCIDENT.md).
- **Coexistencia con Windows.** C08 conserva la observación humana agrupada y las transiciones de pausa y reactivación. El proveedor directo quedó sin actividad nueva en la prueba de segundo plano. La asociación manual produjo nueve aperturas con foco y sus cierres por Escape en cinco intervalos, con cero suscripciones directas. La restauración a **Vista de tareas** se confirmó por declaración del propietario. El gesto nativo emite una activación discreta y depende de la configuración manual y de la disponibilidad del atajo.
- **Accesibilidad.** Las trazas respaldan la navegación, confirmación y cancelación por teclado en ES/EN. Narrador, Tab, etiquetas y foco visible tienen observaciones humanas. La casilla del touchpad conserva la limitación UIA detectada. El resultado cubre el recorrido experimental.
- **Recuperación.** Pausa persistente durante bloqueo, reactivación explícita con recuperación de dos altas y dos relanzamientos históricos tras terminación forzada. El cierre normal acreditó salida 0 y cero hotkeys, suscripciones y registros WTS. Windows registró entrada y salida de Modern Standby y hubo uso posterior. La traza carece de sleep/wake. La barrera interna de energía permanece NOT MEASURED y deberá validarse antes de emplear estos mecanismos en operaciones sobre ventanas reales, según D44.
- **Rendimiento.** Se conservan 30 ciclos C06 con 99→99 handles. En el reposo histórico hubo 30 s de estabilización y 122,355433 s entre lecturas. CPU normalizada 0 % a resolución del contador con objetivo ≤0,1 %, working set privado 1,6602→1,5703 MiB con objetivo ≤20 MiB y compromiso privado 2,3711→2,1836 MiB con objetivo ≤32 MiB. C07 registró 25 Toggle, incluidos los ambiguos. T2−T0 p95 0,6072 ms y p99 y máximo 0,6764 ms frente a objetivos p95 ≤10 ms y p99 ≤25 ms. Las mediciones corresponden al binario anterior a ce5b690. Sigue sin medirse el reposo posterior al uso del controlador retenido. [Resultados de rendimiento](PHASE_01C_RESULTS.md#rendimiento).

## Continuidad

La validación portable diferida por D46 se completó el 17 de diciembre de 2026 en Fedora 44 Workstation nativo x86_64. Las cinco pruebas de entrada pasaron en Release sobre el commit de cierre `e67675f20421bc3103e82f2addfd84260becd99c`. El resultado complementa la matriz de aceptación experimental. [Resultados Fedora](PHASE_01C_RESULTS.md#validación-portable-en-fedora-44-nativo) · [Inventario](evidence/01c/README.md#complemento-fedora-44-nativo-d46) · [Handoff](GWinNOME-FASE-01C-HANDOFF.md). Las decisiones de producción y compatibilidad quedan fuera de D47.

## Orientación metodológica del propietario

- Priorizar funcionalidades útiles y evitar optimizaciones prematuras.
- Automatizar las comprobaciones repetitivas cuando sea viable y reservar las pruebas humanas para condiciones que las requieran.
- Agrupar las validaciones manuales relacionadas con instrucciones comprensibles, breves y orientadas a resultados.
- Proponer validaciones compactas y proporcionales al riesgo, con los controles críticos de seguridad, estabilidad y recuperación.

Estas preferencias orientan planes futuros. Los protocolos aprobados conservan su vigencia y los controles de seguridad se evalúan según el riesgo de cada fase.

El cierre reutiliza la evidencia histórica y el protocolo D37. [Auditoría previa](PHASE_01C_FINAL_VALIDATION.md) · [Propuesta histórica](PHASE_01C_CLOSURE_PROPOSAL.md).
