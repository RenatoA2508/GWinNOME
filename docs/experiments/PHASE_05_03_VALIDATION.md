# 05.3 · O01–O12 y puerta de revisión

[Protocolo previo](PHASE_05_03_TEST_PROTOCOL.md) · [Resultados](PHASE_05_03_RESULTS.md) · [Recorrido físico](PHASE_05_03_MANUAL.md).

Los dictámenes corresponden a subcasos del banco y del código revisado. Renato cierra el incremento como **ACCEPTED WITH LIMITATIONS** tras auditoría independiente, 18/18 portables en Fedora 45 nativo comunicadas y recorrido Windows global satisfactorio comunicado. Los oráculos físicos individuales conservan sus límites. [Cierre](PHASE_05_03_CLOSURE.md).

| Caso | Verificación dirigida | Pendientes y límites |
|---|---|---|
| O01 | PASS. Ejecutable integrado, entrada por Inspector y arranque convencional en regresión, dos HWND visibles asociados al Inspector en la sesión Windows ensayada. | Recorrido global comunicado. Cobertura específica con solo la pantalla interna sin desglose. El caso de una pantalla tiene cobertura portable. |
| O02 | PASS. Topologías controladas de uno a tres, token obsoleto o duplicado tratado conservadoramente, monitor ausente/incongruente en la superficie de entrada, pertenencia observacional única y cambio de host del fixture en Windows. | Ventanas cotidianas, condiciones de reutilización indistinguible de Core y otras versiones de Windows. |
| O03 | PASS. Layout proporcional, paginación y vacíos independientes en portable. Comprobación Windows de áreas de trabajo, DPI y geometría efectiva dentro del cliente. | Inspección óptica en varias densidades y a escalas altas. |
| O04 | PASS. Cierre repetido, X, Escape, salida visible, fallo inyectado durante WM_CREATE con retirada completa y reapertura. Revocación de generaciones en portable. | Fallos nativos de creación no inyectados. |
| O05 | PASS dirigido. Dos destinos Windows con un solo host vinculado y transferencia con retiro. Protección, afinidad y registro fallido de 05.2 regresados. Política de plazo compartido y bloqueo por ocupación incierta en portable. | Óptica, fallo persistente nativo de retirada y temporización física. Continúa opt-in. |
| O06 | PASS dirigido. Dos monitores lógicos Windows no sintéticos, hosts a 120 y 96 DPI y barrera WM_DISPLAYCHANGE de prueba. Geometrías negativas, pantalla superior e identificación de clones en portable. | Hot-plug, clonación, cambio de primario, orientación y cambio de DPI durante el uso físico. |
| O07 | PASS dirigido. Flecha y Tab cambian de host en Windows. Clic, Enter, foco nativo, Escape, F5 y estado local compartido. Cuatro direcciones portables. | Shift+Tab físico entre hosts. El banco comprueba el orden inverso nativo dentro de una superficie. |
| O08 | PASS dirigido para controles nativos de tarjeta y salida mediante UIA, selección textual y monitor vacío observado. | Narrador, contraste, texto ampliado y anuncio de foco entre hosts en el recorrido humano. |
| O09 | PASS. COM no disponible permite abrir y seleccionar en dos hosts. Regresiones de correlación portable, modo seguro y retirada con STA ocupado. | Cambio real de escritorio y cobertura de proveedor bajo uso cotidiano. |
| O10 | PASS. `core.authority` y comparación de geometría de fixtures antes y después de seleccionar. Relación DWM solo a destinos propios. | D22 y D44 siguen vigentes. |
| O11 | PASS dirigido. Bloqueo y suspensión simulados, revocación de topología, modo seguro, renderer Win32, recuperación por PID independiente y supervivencia de Explorer. El banco exige reapertura explícita después de la barrera. | Barreras físicas, Modern Standby y retirada incierta frente a fallo nativo. K09 y G12 general siguen REVIEW. |
| O12 | REVIEW. Tiempos internos de apertura, reparto, layout, transferencia y cierre. Muestras de memoria privada, handles, USER y GDI, 12 ciclos por perfil y comprobación del presupuesto DWM de 20. | Atribución de recursos retenidos, GPU, wakeups, duración prolongada y latencia de imagen física. D25, D26 y K14 conservan su estado. |

ADR 0020 sigue Proposed. El [mandato separado de 05.4](PHASE_05_04_OWNER_MANDATE.md) conserva D22, D44 y D154. [Handoff](GWinNOME-FASE-05-03-HANDOFF.md).
