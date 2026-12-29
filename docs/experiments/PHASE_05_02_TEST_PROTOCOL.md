# 05.2 · protocolo dirigido de vistas previas DWM

[Autorización](PHASE_05_OWNER_APPROVAL.md#aceptación-de-051-y-mandato-independiente-para-052) · [ADR 0020](../adr/0020-activities-overview.md)

Ejecutar casos portables y Windows Release/Debug sobre la revisión registrada. Usar gwinnome.exe normal y en modo experimental, y los fixtures del banco existente. Los diagnósticos contienen solo contadores, estados y tiempos. No se guardan píxeles ni títulos ni se envían acciones a ventanas ajenas. Separa aceptación de la llamada DWM, verificación de geometría, observación óptica y seguridad de sesión física.

| Caso | Oráculo dirigido |
|---|---|
| O01 | Arranque por Inspector, Overview integrado y regreso al Inspector. Los mismos fixtures Win32 se reflejan en el registro existente. Probar modo ordinario y opción experimental. |
| O02 | Token, época, generación y topología actuales. Retirar al destruir y recrear; la nueva observación debe usar otra instancia. Token viejo, inventario obsoleto y continuidad rota producen fallback. |
| O03 | Ajustar horizontal/vertical preservando proporción y rechazar dimensiones cero. El destino permanece dentro del espacio de contenido, separado del pie y de los controles. Cambiar tamaño, paginar y validar DPI en la revisión física. |
| O04 | Cerrar con Escape, perder elegibilidad y minimizar fuente/destino. Comprobar retirada, restauración de fuente por Windows y reapertura explícita tras barrera. Medir retirada con contadores nativos. |
| O05 | Vincular una fuente controlada, mostrar un estado interno identificado y continuar con placeholders ante fallo, restricción o protección desconocida. Ventana controlada con WDA_EXCLUDEFROMCAPTURE. Inspección óptica por el propietario solo con contenido consentido. |
| O06 | Un HWND top-level propio como destino, geometría cliente en píxeles físicos y barrera por cambio de DPI/topología. El salto entre pantallas físicas queda separado. |
| O07 | Footer nativo conserva selección y Tab, interacción en región de contenido y Escape. Verificar que una relación no cambia estado, geometría ni foco de la fuente como acción del usuario. |
| O08 | Nombre de tarjeta y de salida, foco y selección accesibles. Posición de etiquetas/bordes por inspección de geometría y recorrido físico para capas/Narrador. |
| O09 | Continuidad con proveedor COM no disponible. Desktop switch invalida las relaciones. El estado de escritorio sigue observacional. |
| O10 | Ejecutar core.authority e inspeccionar la frontera. Las operaciones DWM usan fuente en solo lectura y destino perteneciente a la instancia. |
| O11 | Simular bloqueo y suspensión mediante las rutas del Inspector; confirmar retirada sin reactivación automática. Modo seguro y fallback forzado carecen de relaciones. Probar recuperación por PID del fixture de proceso. Modern Standby real se mantiene separado y exige opt-in. |
| O12 | Medir 1, 5, 10 y 20 fuentes controladas. Tomar base cerrada, abierta en 05.1 y abierta con DWM; incluir Win32 si aplica. Registrar registros, updates, retiradas, inválidos, errores y reintentos, tiempo acumulado de llamadas, primer enlace interno, CPU, bytes privados, handles, USER y GDI. Probar >20 fuentes y cambio de página. GPU, memoria gráfica y primera imagen visible requieren oráculo propio. |

Las pruebas automatizadas pueden alterar solamente ventanas fixture propias del banco. Clasificar las pruebas físicas y ópticas desde la guía. Conservar excepciones, estados NOT MEASURED y el REVIEW de O12 de 05.1. No extrapolar la afinidad ni la escala de fixtures a aplicaciones sin observación.

### Control de foco del banco

Tras una denegación de primer plano en la campaña preliminar, repetir O12 con un proceso por perfil y conservar su Inspector entre densidades. Abrir y cerrar el Overview en el mismo proceso para cada una. En ambas series, los fixtures aumentan de 1 a 5, 10 y 20 y se comprueba el inventario antes de medir. El modo DWM se mide primero. Las muestras mayores pueden incluir calentamiento de aperturas previas. El oráculo exige primer plano del host hijo para el perfil DWM y mantiene la restricción de Windows si no se concede.
