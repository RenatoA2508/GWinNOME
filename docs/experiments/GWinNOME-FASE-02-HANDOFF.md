# Entrega 02 · Render and Composition Experiment

**Dictamen vigente.** [Validación final para auditoría independiente](PHASE_02_FINAL_VALIDATION.md). La campaña multimonitor quedó en 14/18, con piloto separado de 2/2. El recorrido físico terminó y Fedora 45 nativo acreditó 3/3 pruebas. La retirada durante Modern Standby sigue como bloqueo para recomendar la aceptación. Las alternativas de intervención de G12 quedan para revisión del propietario.

**Complemento del 28 de diciembre.** [Diagnóstico de C04, memoria B/C y matriz G01–G12](PHASE_02_COMPLEMENT.md). [Secuencia para Renato a 60 Hz, recorrido físico y Fedora 45](PHASE_02_VALIDATION_60HZ.md).

PresentMon CLI 2.6.1 x64 portable fue verificado y ejecutado en usuario estándar con PID propio. ETW devolvió acceso denegado. La ruta preparada utiliza el asistente de 60 Hz y reúne las tomas ópticas en los mismos pasos del recorrido físico. [Preflight y evidencia](evidence/02/README.md#presentmon-cli--28-de-diciembre-de-2026).

Renato autorizó expresamente D59–D74 sobre la revisión `ff7b8c3f62c5352a40a35a7f9d16f0901631fef2`. El índice y el árbol de trabajo estaban limpios y main local, origin/main y la punta oficial coincidían. La fase queda pendiente de auditoría y aceptación final del propietario. Fase 03 y posteriores sin autorización.

El laboratorio nativo está en [experiments/02](../../experiments/02). A dibuja con Direct2D y DirectWrite. B agrega DirectComposition con cambios retenidos. C agrega miniaturas DWM sobre el destino HWND. D integra la textura de hasta dos fixtures WGC elegidos explícitamente. La recuperación de prueba termina exclusivamente el hijo experimental que crea el supervisor. [Diseño](PHASE_02_DESIGN.md) · [Mandato](PHASE_02_OWNER_APPROVAL.md).

La revisión de la matriz corta fue `43eac4d6a3a12eb5eaad0e16a716d2422e9e6e73`. Conserva el arreglo del cierre de una fuente WGC con captura activa, y el bloqueo previo queda en el expediente. El código de `fc57b0b11aa14c1aac4e74e2e3a201f5fa1d057f` aporta la pareja de reposo y la estabilidad C. El código entregado en `9c94dc00cc879cb87ee38d4905b51b3ace1f724f` pasó el humo final, CTest de 02 en ambas configuraciones, UIA y Escape. Consultar los manifiestos y hashes de binario por ventana. C04 del experimento 01C registra un fallo en código anterior a 02. [Resultados y alcance G01–G12](PHASE_02_RESULTS.md) · [Evidencia](evidence/02/README.md).

[Guía Windows y Fedora](PHASE_02_WINDOWS.md). El siguiente bloque manual cubre revisión visual ES/EN, Narrador, orden/frescura DWM, DPI mixto restante, captura autorizada y transiciones de sesión. Para presupuestos de presentación se requiere observación a 60 Hz y una fuente atribuible de intervalos. Queda pendiente la barrera interna de Modern Standby del D44, y D22 conserva la prohibición de extrapolar tokens a operaciones sobre ventanas reales.

Los ADR 0003/0004/0007/0008/0015 siguen Proposed. ADR 0005 conserva su alcance histórico Accepted. ADR 0016–0018 mantienen alcance exclusivo de sus experimentos. D60 amplía las decisiones de herramientas 0002, 0011 y 0012 al alcance de 02. Propuesta de auditoría en el [dictamen técnico](PHASE_02_RESULTS.md#propuesta-para-el-propietario).
