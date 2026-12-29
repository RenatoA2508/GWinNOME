# 05.3 · protocolo previo O01–O12

[Mandato](PHASE_05_OWNER_APPROVAL.md#aceptación-de-052-y-mandato-independiente-para-053) · [Diseño](PHASE_05_DESIGN.md).

Ejecutar Release y Debug en Windows con fixtures y las pruebas portables en Linux. Registrar revisión, entorno, resultado de CTest por caso nuevo y toda repetición. Usar contenido sintético no sensible. Una topología portable describe valores controlados. Los HWND y mensajes de prueba comprueban comportamiento nativo en el escritorio de la ejecución. DPI mixto, hot-plug, bloqueo, suspensión y capas ópticas requieren su propia evidencia física.

| Caso | Cantidad y oráculo |
|---|---|
| O01 | Una apertura convencional y una mediante el Inspector. Comprobar conteo de hosts contra pantallas observadas, ventana propia por superficie, disponibilidad de Inspector y salida conjunta. Caso Windows dirigido adicional con dos pantallas lógicas vigentes cuando estén disponibles. |
| O02 | Probar faltante, desconocido, ajeno a la generación, o geométricamente incongruente, duplicado por instancia y cambio de pertenencia para una selección vigente. Esperar una sola tarjeta válida por identidad y etiqueta accesible de pertenencia desconocida en el monitor de entrada. |
| O03 | En portable, 1/2/3 monitores, negativos, orientación mixta, diferentes tamaños/DPI, monitor vacío y 21 tarjetas en una superficie frente a dos en otra. Verificar páginas independientes, relación de aspecto y contenido dentro de los límites. En Windows, comparar rectángulos reales cliente, monitor, tarjeta y controles. |
| O04 | Probar doble cierre y revocación, publicación pasada, cambio de época y topología y reapertura con nueva generación. Windows comprueba un fallo inyectado de creación después de crear controles, cierre desde un host y ausencia de HWND propios residuales. |
| O05 | Reusar regresiones de afinidad, identidad, protección, pérdida de primer plano y opt-in. En dos destinos propios, primero retirar al perder primer plano y comprobar nueva relación solamente con el otro en primer plano. Si Windows deniega el foco o el entorno carece de monitores, registrar el bloqueo del subcaso. Probar plazo compartido a 59/60 s con reloj controlado. |
| O06 | Verificar monitor en cada HWND, una superficie para rectángulos de clonación equivalentes, DPI local y revocación de todas las superficies al recibir WM_DISPLAYCHANGE. Usar la guía para DPI, posición, primario, clonación y conexión física. |
| O07 | Cuatro direcciones en portable con centros físicos y empate estable. En Windows comprobar clic, Enter, flechas, Tab y Shift+Tab, F5, Escape desde superficies propias y estado compartido cuando se pueda probar con múltiples monitores. |
| O08 | Reusar oráculos de nombres, foco y salida de los controles UIA. Comprobar etiqueta de monitor desconocido y una superficie sin tarjetas. Narrador, escala, contraste y legibilidad son físicos. |
| O09 | Abrir con COM simulado no disponible. Mantener selección local y presentación de pertenencia desconocida. Reusar correlación portable y regresión de salida con STA ocupado. |
| O10 | Ejecutar `core.authority` e inspeccionar las rutas nuevas. HWND de destino propios y fixture ajeno preservado. D22 y D44 siguen vigentes. |
| O11 | Simular bloqueo, suspensión y topología. Verificar que desaparece el conjunto, se retiran miniaturas y una recuperación exige reapertura explícita. Reusar modo seguro, fallback Win32, PID y supervivencia de Explorer. |
| O12 | Registrar una muestra cerrada, una navegable y una final, más 12 ciclos, con bytes privados, handles, USER y GDI. Registrar proyección y reparto, creación y layout por monitor, tiempo hasta controles navegables, cierre y transferencia cuando se ejercite. Reusar el perfil DWM de 20 relaciones con página siguiente y comprobar activos + inciertos ≤20 y cero al cierre normal. O12 sigue REVIEW sin evidencia para GPU, latencia física y duración prolongada. |

Ejecutar las regresiones de Core y 05.1/05.2 ya integradas en CTest por su impacto en publicación, foco y retirada. La aceptación de un subcaso requiere cumplir el oráculo sin errores ni residuos. El caso físico de dos monitores y el óptico quedan abiertos si el entorno no permite observarlos. La matriz final distingue PASS dirigido, REVIEW y NOT MEASURED.
