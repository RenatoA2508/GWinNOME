# 05.1 · validación dirigida

[Protocolo previo](PHASE_05_01_TEST_PROTOCOL.md) · [Resultados por entorno](PHASE_05_01_RESULTS.md) · [Demostración G16](PHASE_05_01_MANUAL.md)

Cada resultado se limita al subcaso y a su oráculo. Las pruebas de Windows fueron automatizadas en la G16. Las observaciones humanas y la aceptación independiente siguen pendientes.

| Caso | Evidencia de 05.1 | Pendiente o diferido |
|---|---|---|
| O01 · Integración | PASS dirigido. Apertura por botón y argumento, inventario de HWND de fixture leído por Core, relación propietaria, cambio a minimizada y retirada, Inspector y regresiones. | REVIEW para recorrido con aplicaciones de uso diario y exportación física con una instancia de prueba. |
| O02 · Identidad | PASS portable y dirigido. Tokens completos, generaciones, revisiones, pérdida de continuidad, filas sin identidad, selección conservada durante F5 compatible. | Persisten límites de observabilidad de Core. |
| O03 · Layout | PASS portable. Rejillas deterministas, 0–1024 tarjetas, varios formatos, proporciones, rectángulos inválidos, coordenadas negativas, páginas y límites. | REVIEW para percepción de etiquetas a escala y densidad altas. |
| O04 · Ciclo de vida | PASS lógico y dirigido. Escape, botón, X, retirada por mensajes de sesión, suspensión y topología de prueba, reapertura explícita. | NOT MEASURED para señales físicas de bloqueo, energía y suspensión de 05.1. D44 sigue vigente. |
| O05 · Vistas previas | PASS para placeholders y dibujo D2D/DirectWrite y Win32. | NOT APPLICABLE a miniaturas dinámicas en 05.1. Mandato posterior para 05.2. |
| O06 · Multimonitor | PASS para geometría portable con orígenes negativos y retirada al invalidar topología en Windows. | NOT MEASURED para DPI mixto, hot-plug y colocación física en cada pantalla. Hosts concurrentes en 05.3. |
| O07 · Navegación | PASS para clic, flechas, Enter local, Tab y reversibilidad del orden nativo, F5 y Escape. | REVIEW para gesto real Shift+Tab y paginador físico denso. |
| O08 · Accesibilidad | PASS dirigido para nombres de acceso, tarjetas y salida, y propiedad UIA de foco posible en controles comprobados. Selección textual comprobada. | REVIEW para anuncios de Narrador, foco visible conforme a uso humano, alto contraste y texto ampliado. |
| O09 · Escritorios | PASS lógico para estados de membresía y generaciones. Windows ejercitó fallo, cuarentena, modo seguro y salida del host con STA ocupado. | REVIEW para escritorio real cambiado desde Task View durante el recorrido físico. |
| O10 · Autoridad | PASS dirigido en Core, comprobación del fixture e inspección de producción. Las intenciones externas siguen bloqueadas. | NOT APPLICABLE a ejecutores de activación, restauración o cierre. Requieren mandatos específicos. |
| O11 · Seguridad y recuperación | PASS para ruta simulada, modo seguro, fallback, terminación de la instancia hija de prueba y supervivencia de Explorer y del fixture. | REVIEW para Administrador de tareas y Task View observados por Renato; K09 y G12 general siguen REVIEW. |
| O12 · Rendimiento | Caracterización dirigida de tiempos internos y recursos de proceso con uno y cinco fixtures, 12 ciclos y control Win32. | REVIEW para coste retenido y atribución a componentes. NOT MEASURED para GPU, wakeups, latencia física y estabilidad prolongada. |

05.1 queda preparada para auditoría independiente y revisión del propietario. La aprobación del diseño y la ejecución de CTest no constituyen aceptación del incremento ni cierre de Fase 05.

## Dictamen consolidado del incremento

**05.1 · ACCEPTED WITH LIMITATIONS.** Renato comunicó un recorrido físico satisfactorio y 15/15 portables en Fedora 45 nativo. La auditoría independiente de ChatGPT recomendó aceptar el alcance observacional y comunicó 15/15 en Linux. El informe global del propietario complementa la matriz dirigida, cuyos subcasos históricos se conservan. O12 continúa REVIEW. [Resultados consolidados](PHASE_05_01_RESULTS.md#consolidación-de-051-para-la-puerta-052) · [Autorización de 05.2](PHASE_05_OWNER_APPROVAL.md#aceptación-de-051-y-mandato-independiente-para-052).
