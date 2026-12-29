# Fase 05 · diseño aprobado y alcance de 05.1

[Mandato y D139–D164](PHASE_05_OWNER_APPROVAL.md) · [ADR 0020](../adr/0020-activities-overview.md) · [Protocolo previo](PHASE_05_01_TEST_PROTOCOL.md)

El primer incremento agrega Activities Overview al ejecutable de Core. El Inspector abre la superficie y conserva sus funciones de diagnóstico y recuperación. Desde línea de comandos, --overview representa una intención inicial única, consumida al primer inventario publicable o ante una barrera. Después de una barrera la reapertura exige una acción explícita.

| Incremento | Alcance |
|---|---|
| 05.1 | Primera superficie funcional. Snapshots de Core, tarjetas propias, placeholders, selección y navegación locales, invalidación y recuperación. |
| 05.2 | Miniaturas DWM, resolución observacional interna, elegibilidad, límite inicial de 20 relaciones y retirada conservadora. Requiere mandato. |
| 05.3 | Coordinación simultánea por monitor, navegación común y ampliación de casos físicos de topología y DPI. Requiere mandato. |
| 05.4–05.5 | Consolidación y validación de Fase 05. Cada capacidad de actuación sobre ventanas reales exige su propia puerta, incluida activación y, separadamente, restauración y cierre. Requieren mandatos. |

## Diseño de 05.1

El escritor de Core publica snapshots inmutables. Una proyección portable admite ventanas candidatas y dependientes de acceso conocido, con visibilidad confirmada y cloaking descartado por Core. Presenta información limitada y no seleccionable cuando falta el token. Las ventanas del proceso y las no elegibles quedan fuera. Una tarjeta muestra número lógico y estado observado. Los datos de relación, geometría y monitor proceden exclusivamente de Core. Las etiquetas son genéricas.

La selección depende del token completo, la época, la continuidad y la vigencia de las observaciones necesarias. La revisión y la generación global de identidad pueden avanzar por cambios en otras ventanas. Si la identidad sigue vigente se conserva la selección. La membresía es independiente de la selección. Los resultados correlacionados por Core son utilizables con proveedor Ready y frescura Current o, para filas observadas, Partial y Degraded. Los datos stale se muestran como obsoletos y el resto como desconocidos. Se distinguen también pertenencia actual, otra, restringida e inconsistente.

Un controlador portable posee únicamente estado de presentación y una generación de apertura. Rechaza publicaciones antiguas y purga modelo y selección al revocar o cerrar. El host usa el monitor de apertura, identificado con los límites y área de trabajo observados. Distribuye en esa superficie las tarjetas elegibles de Core y conserva su monitor como metadato. Comprueba generación de topología, cierra ante invalidación y adapta el layout en DIP al cliente. El mensaje DPI del host usa la ruta de topología existente.

La geometría evalúa rejillas acotadas, preserva proporciones legibles y emplea un rectángulo genérico cuando la geometría no cabe de forma legible. Usa un máximo de 20 tarjetas por página y un orden por identidad lógica. Botones nativos materializan los mismos rectángulos para dibujo y hit testing. Tab y Shift+Tab recorren controles, las flechas navegan por centros y Enter confirma la selección local. Se reutiliza Cards para Direct2D/DirectWrite y Win32. Los controles y los rótulos son originales y bilingües. Safe mode usa Win32 y F5 con el Core que ya existe. Se mantienen las limitaciones de la retirada de COM documentadas en ADR 0019.

El código reúne proyección y ciclo de vida en `overview_model`, y mantiene navegación junto al algoritmo geométrico en `overview_layout`. La frontera Win32 vive en `overview_host`. Esta separación permite compilar los dos primeros módulos y sus pruebas con CMake sin la plataforma Windows. En 05.1 el host ocupa inicialmente el 90 % del área de trabajo del monitor de entrada y las tarjetas siguen disponibles en un solo catálogo paginado. Un cambio de monitor durante el movimiento que deja la superficie en otro monitor provoca cierre al finalizar el movimiento. Volver a pulsar el botón con el host abierto recupera la superficie propia por la vía normal de activación de ventana Win32.
