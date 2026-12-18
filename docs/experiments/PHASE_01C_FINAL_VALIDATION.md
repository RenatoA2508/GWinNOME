# 01C · Auditoría final de la validación física

> Documento histórico anterior al cierre. El dictamen definitivo de Renato consta en el [cierre formal D39–D48](PHASE_01C_CLOSURE.md).

**17 de diciembre de 2026 · ACCEPTANCE PENDING OWNER APPROVAL.** Propuesta de aceptación experimental con limitaciones. La ruta de atajos, la apertura desde otra aplicación mediante el gesto configurado en Windows y la supervivencia a las tres pérdidas de foco tienen evidencia física en este equipo. La correspondencia individual entre gesto y comando y la barrera de energía en Modern Standby siguen abiertas.

## Expediente y método

En main, HEAD limpio y main remoto coincidieron en `1e6a6f8fd643af51b9cf7fc7a26698cea9bcbd7b`. Entre los tres manifiestos de out/01c-lab solo la sesión del 17 a las 17:33:27 (UTC−05) enlazó mediante previousSession con la sesión interrumpida del 13 y comenzó en C09-direct-abajo-1. Ambos indicadores automáticos eran falsos. La carpeta physical contiene la traza real. Se conservaron por separado la ejecución automática de recuperación/reposo, la física original y los ensayos mock. Equipo y binario de la continuación: Windows 11 Home x64 26300.10251, ASUS Precision Touchpad 16.0.0.31, consola local estándar, Release de ce5b690. Los dos SHA-256 del manifiesto coincidieron con los ejecutables locales. Se cotejaron los cinco hashes originales con el inventario previo. [Inventario](evidence/01c/README.md).

Las marcas avanzan cronológicamente y los ticks QPC de los comandos conservan el orden en T0, T1 y T2. Los 31 pares START/END concuerdan con firstRow/lastRow y con las diferencias de eventos y contadores del proceso. Se revisaron las 327 filas, numeradas desde 1 sin cabecera. Los rangos vacíos preservan observaciones humanas. Inicio del proceso registrado por el asistente a las 17:33:35, EXIT normal y SESSION END a las 18:17:48. La consulta XML de Application para Application Error y Windows Error Reporting entre las 22:33:27 y 23:17:49 UTC devolvió cero eventos.

| Bloque | P del propietario | PASS del asistente | REVIEW |
|---|---:|---:|---:|
| Directos | 15 | 10 | 5 |
| Segundo plano | 1 | 1 | 0 |
| Atajo nativo | 5 | 2 | 3 |
| Accesibilidad | 6 | 6 | 0 |
| Recuperación | 4 | 4 | 0 |
| Total | 31 | 23 | 8 |

Cero INCOMPLETE en la continuación. En gestos directos el asistente compara eventos, cantidad y dirección, y en pérdida de foco exige deactivate. En el atajo nativo comprueba una apertura. En los demás bloques el PASS puede proceder exclusivamente de la respuesta humana. REVIEW señala una discrepancia con el resultado previsto en el intervalo. El propietario recuerda haber hecho varios gestos en algunos intervalos directos y desconoce cuáles. Los eventos cuentan callbacks de puntero. La traza carece de una delimitación física independiente de cada gesto.

## C09 directo, por intervalo

Todos tienen P humano, cero errores y cero rechazos. La tabla usa nombres de comandos semánticos. Un deslizamiento normal hacia abajo retrocede en la lista (Up). El tercer intento invierte el sentido, el cuarto busca cancelar y el quinto cambia el foco. A/D cuenta activate/deactivate. Las generaciones son las de la primera y última fila. Cada comando Gesture de toda la sesión presenta foco propio, pad activo y cinco suscripciones.

| Dirección/intento | Filas | Eventos | Esperado | Comandos Gesture observados | A/D | Generación | Cotejo |
|---|---|---:|---|---|---|---|---|
| abajo 1 | 8–32 | 1665 | Up | Up×12, Down×3 | 5/5 | 4–9 | REVIEW |
| abajo 2 | 33–35 | 66 | Up | Up×1 | 1/1 | 9–10 | PASS |
| abajo 3 | 36–38 | 1449 | Down | Down×1 | 1/1 | 10–11 | PASS |
| abajo 4 | 39–44 | 1407 | 0 | Up×4 | 1/1 | 11–12 | REVIEW |
| abajo 5 | 45–48 | 540 | 0 | 0 | 2/2 | 12–14 | PASS |
| izquierda 1 | 49–51 | 1141 | Left | Left×1 | 1/1 | 14–15 | PASS |
| izquierda 2 | 52–54 | 457 | Left | Left×1 | 1/1 | 15–16 | PASS |
| izquierda 3 | 55–57 | 696 | Right | Right×1 | 1/1 | 16–17 | PASS |
| izquierda 4 | 58–60 | 951 | 0 | Left×1 | 1/1 | 17–18 | REVIEW |
| izquierda 5 | 61–62 | 471 | 0 | 0 | 1/1 | 18–19 | PASS |
| derecha 1 | 63–65 | 87 | Right | Right×1 | 1/1 | 19–20 | PASS |
| derecha 2 | 66–68 | 84 | Right | Right×1 | 1/1 | 20–21 | PASS |
| derecha 3 | 69–93 | 8600 | Left | Right×13, Left×10 | 1/1 | 21–22 | REVIEW |
| derecha 4 | 94–96 | 950 | 0 | Right×1 | 1/1 | 22–23 | REVIEW |
| derecha 5 | 97–100 | 915 | 0 | 0 | 2/2 | 23–25 | PASS |

En los 15 intervalos se registraron 19 479 eventos y 51 comandos. Abajo 1 y derecha 3 abarcan comandos en ambos sentidos. En los tres intentos de cancelación hubo navegación dentro del intervalo. El deslizamiento concreto que la produjo y el momento en que cruzó el umbral son indeterminados. La precisión física de la cancelación queda sin acreditar en estas tres muestras. Los resultados sintéticos de C05 se conservan por separado.

Los tres quintos intentos registran 540, 471 y 915 eventos, cero comandos Gesture y baja de cinco suscripciones a cero, con pad de 8 (activo) a 7 (disponible). Tras abajo e izquierda, el siguiente movimiento en una nueva generación sí navegó. Tras derecha hubo reactivación en la fila 101. Los contadores y los comandos posteriores concuerdan con el contexto propio. La muestra no presenta acciones de gesto ejecutadas fuera de foco ni una salida inesperada. La traza no fecha el instante físico exacto de levantar los dedos.

**Incidente C09.** El fallo del 13 en InputHost.dll, 0xC0000005 al despachar movimiento, conserva su dictamen histórico FAIL. El primer intento descendente de aquel día sigue NOT MEASURED. El proceso corregido sobrevivió a las pérdidas de foco y llegó a cierre normal. La mitigación de ce5b690 resulta eficaz en las condiciones observadas. La liberación del controlador durante un despacho pendiente sigue siendo una hipótesis. La estabilidad en otros controladores, versiones y secuencias queda abierta. [Diagnóstico histórico](PHASE_01C_C09_INCIDENT.md).

## C09 en segundo plano y atajo nativo

En filas 101–104 hubo P humano para el comportamiento de Windows, cero eventos nuevos y cero comandos Gesture. Durante la preparación posterior, las filas 105–222 quedaron fuera de los cinco ensayos nativos: 653 eventos adicionales, 15 Gesture, 45 Hotkey.Toggle y un Hotkey.Suspend entre otras operaciones. Se conservan como actividad sin intento asignado. Los contadores se estabilizaron en 20 132 eventos antes del primer ensayo nativo.

| Arriba mediante Windows | Filas | Hotkey.Toggle | Keyboard.Cancel | Cotejo |
|---|---|---:|---:|---|
| 1 | 223–234 | 3 | 3 | REVIEW |
| 2 | 235–238 | 1 | 1 | PASS |
| 3 | 239–246 | 2 | 2 | REVIEW |
| 4 | 247–254 | 2 | 2 | REVIEW |
| 5 | 255–258 | 1 | 1 | PASS |

En los cinco intervalos, cada Toggle alternó con Keyboard.Cancel. Entre Toggles sucesivos transcurrieron al menos 1,129 s. Las nueve aperturas de la ruta WM_HOTKEY quedaron visibles y enfocadas y las nueve cancelaciones dejaron la lista oculta. En estos cinco intervalos se mantuvieron cero suscripciones y cero eventos directos nuevos. El propietario probó desde otra aplicación. Las filas acreditan el comando recibido, con origen físico indeterminado. La multiplicidad de los intervalos 1, 3 y 4 queda sin atribución. La observación sobre repeticiones humanas se refería a gestos **directos**.

Windows ofreció Acceso directo personalizado. El propietario identifica **Vista de tareas** como acción original hacia arriba. El asistente registró que guardó la configuración a las 18:04:28 y confirmó la restauración a las 18:07:27. La comprobación de la preferencia es humana. Esta vía permite invocar el laboratorio desde otra aplicación con el atajo registrado. Depende de configuración manual y disponibilidad del atajo. WM_HOTKEY entrega una activación discreta sin trayectoria ni progreso.

## C10 y C11

| C10 | Filas o comandos | Alcance |
|---|---|---|
| ES teclado | 259–282, 16 flechas, Confirm y Cancel | Apertura del panel de selección, navegación, confirmación y cierre. Tab, etiquetas, idioma y foco visible según el propietario. |
| ES espontánea / ES navegada | Dos intervalos vacíos tras 282 | P en cada uno para lectura al abrir y al navegar explícitamente. |
| EN teclado | 283–294, 7 flechas, Confirm y Cancel | Apertura, navegación, confirmación y cierre. Misma limitación para presentación. |
| EN espontánea / EN navegada | Dos intervalos vacíos tras 294 | P en cada uno. Sin captura de voz ni inspección del contenido. |

La revisión anterior de UIA mostró Pane sin Toggle/Invoke para la casilla del touchpad en ese cliente. Las observaciones bilingües respaldan uso básico de Narrador en este recorrido. El alcance es una comprobación de laboratorio.

| C11 | Evidencia | Dictamen de la observación |
|---|---|---|
| Manual, 295–307 | Dos Panel.Suspend con reactivación intermedia. Termina manual=1 y cero altas. | Pausa acreditada. El origen del comando durante el intento es el panel. Hotkey.Suspend aparece en preparación. |
| Bloqueo, 308–314 | lock/unlock, generaciones 81/82, manual=1 y cero altas en ambos. resume explícito en 83, dos altas recuperadas, Toggle y Escape. | Pausa persistente y recuperación verificadas. |
| Energía, 315–326 | Kernel-Power 506 a las 18:15:37 y 507 a las 18:16:11 confirman entrada y salida de Modern Standby. El proceso registra Toggle, navegación, confirmación y cancelación. | P humano. Faltan sleep/wake en la traza y se mantiene la generación 84 hasta el cambio de foco. La liberación y recuperación interna de registros por energía y el descarte de trabajo anterior a esa transición quedan NOT MEASURED. |
| Escritorio y cierre | C11-native P sin filas nuevas. Fila 327 exit con 183 recibidos y ejecutados, cero errores/rechazos, hotkeys=0, subscriptions=0, wts=0. | Inicio y Alt+Tab observados por el propietario. EXIT normal del asistente exige ExitCode=0. Código deducido de esa comprobación. |

Se reutilizan las dos terminaciones forzadas y recuperaciones previas de ambas altas. En Modern Standby se acreditan la transición del sistema y el uso posterior comunicado. La ausencia de notificación observada impide afirmar protección verificada en esa frontera. Queda como excepción de seguridad explícita para decisión del propietario. La evidencia carece de comandos obsoletos identificados o interferencia persistente.

## Matriz consolidada D37

| Criterio | Resultado propuesto | Evidencia y alcance |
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

C06 pasó de 99 a 99 handles en 30 ciclos. En el reposo original, 30 s de estabilización y 122,355433 s entre lecturas, CPU normalizada 0 % a la resolución del contador (objetivo ≤0,1 %), working set privado 1,6602→1,5703 MiB (≤20), compromiso privado 2,3711→2,1836 MiB (≤32), working set total 15,4492→15,3633 MiB y handles 180→178. C07, 25 Toggle incluidos los intervalos ambiguos, T2−T0 interno por rango más próximo: p95 0,6072 ms (≤10), p99 y máximo 0,6764 ms (≤25). Los objetivos se aplican a las muestras históricas, anteriores a la retención del controlador de ce5b690. El efecto sobre reposo tras usar el nuevo controlador queda sin medir. [Mediciones originales](PHASE_01C_RESULTS.md).

## Pendiente de decisión

Al momento de esta auditoría, Fedora 44 nativo seguía NOT MEASURED para 01C. La ejecución posterior se documenta en el [complemento de D46](PHASE_01C_RESULTS.md#validación-portable-en-fedora-44-nativo). El registro portable existente corresponde a ensayos anteriores. Desde la raíz en Fedora físico, código auditado, guardar la salida y la revisión.

```bash
cmake --preset fedora-release && cmake --build --preset fedora-release --target input_tests && ctest --preset fedora-release -R '^input\.' --no-tests=error
```

La campaña disponible permite decidir sobre el uso experimental con las excepciones descritas. [Propuesta al propietario](PHASE_01C_CLOSURE_PROPOSAL.md).
