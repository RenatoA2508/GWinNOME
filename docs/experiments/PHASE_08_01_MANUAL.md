# 08.1-R · Recorrido físico compacto para Renato

Una pasada en la G16, con sesión estándar, ambos monitores y una ventana de prueba en el otro escritorio, comprobada en Vista de tareas. Meta aproximada de cuatro minutos. [Revisión probada](PHASE_08_01_RESULTS.md#correcciones-081-r) · [Huellas](evidence/08.1-r/build.sha256)

1. Ejecuta `& .\out\phase08-r\app\Release\gwinnome.exe --es` y abre **Actividades**. Haz clic dentro de cada host. Comprueba que las dos superficies permanecen y la selección es compartida. Haz clic en otra aplicación visible para que Windows le dé el foco y confirma que se retiran ambos hosts. Reabre **Actividades**.
2. Selecciona **Vista general** y alterna con los grupos disponibles por puntero y flechas. Confirma los nombres y el estado marcado en las dos pantallas. Contrasta en Vista de tareas la ventana del otro escritorio y vuelve a abrir **Actividades**. Si aparece su grupo, verifica que la tarjeta es estática. Si falta, usa F5 una vez y anota si la lectura permanece parcial o si aparece la tarjeta. El filtro de Activities conserva el escritorio real.
3. Revisa los iconos de favoritas, el contorno del foco con Tab y el espacio entre las tarjetas y el Dash. Confirma si desaparecieron los fondos o halos ajenos al icono. Abre **Aplicaciones**, vuelve con Escape y comprueba que Activities conserva sus superficies. Pulsa Escape de nuevo y confirma que ambas se cierran.

Indica si cada paso se cumplió y cualquier excepción, en especial la tarjeta remota y la transparencia. Basta el resumen saneado de esta pasada. Si quedara una reserva previa incierta, sigue la [recuperación de 07.2](PHASE_07_02_RECOVERY.md). El procedimiento anterior permanece en la revisión `ceb98cd`.
