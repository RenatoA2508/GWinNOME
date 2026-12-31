# 07.2 · Recorrido controlado en la G16

[Mandato](PHASE_07_02_OWNER_MANDATE.md) · [Recuperación independiente](PHASE_07_02_RECOVERY.md) · [Matriz](PHASE_07_02_RESULTS.md)

Desde la consola MSVC x64, configurar y compilar el objetivo integrado. Los ejecutables quedan en `out/phase072/app/Release` y `out/phase072/app/Debug`.

```powershell
cmake -S . -B out/phase072 -G 'Visual Studio 17 2022' -A x64 -DBUILD_TESTING=ON
cmake --build out/phase072 --config Release --target gwinnome
cmake --build out/phase072 --config Debug --target gwinnome
```

## Preparación

Usar una sesión de consola estándar en un entorno Windows desechable y controlado de la G16. Mantener abierto el Administrador de tareas por una ruta independiente y preparar la ruta absoluta del ejecutable para **Ejecutar nueva tarea**. Comprobar `gwinnome.exe --recover --es` en ese mismo entorno antes de activar una reserva. En un entorno nuevo debe informar que carece de diario. Registrar las áreas útiles iniciales de todos los monitores y comprobar Inicio, barra de tareas, Win+B y desbordamiento nativo cuando esté disponible. Detener el recorrido al perder acceso nativo o si la restitución queda incierta. Conservar observaciones y consultar el rescate antes de continuar.

## Recorrido

1. Abrir `gwinnome.exe --es`. Confirmar **Reserva desactivada**, el modo flotante y el acceso nativo. En otra ejecución, probar `--safe-mode`. Tab debe llegar a los controles disponibles en ambas traducciones.
2. Activar **Reservar borde superior**. Confirmar la barra con Actividades, reloj, Inspector y cierre. Verificar que el borde visible de una ventana maximizada propia de prueba se ajusta al área útil negociada y que los secundarios conservan sus áreas. Abrir Actividades, Dash y Aplicaciones desde la barra. Confirmar Inicio y bandeja.
3. Pulsar **Retirar reserva**. Esperar **Restitución verificada** y confirmar la geometría registrada antes de la prueba desde otro proceso. Repetir con Escape en la barra y con cierre normal del Inspector. Probar la petición de retirada durante una negociación que aún esté pendiente. Si el alta acaba antes de la pulsación, registrar una retirada normal y dejar la cancelación durante la llamada como pendiente.
4. Agregar **Icono de bandeja**. Usar el menú nativo y Win+B, comprobar tooltip, menú contextual, acceso al Inspector y retirada. Quitar el icono y comprobar su ciclo de vida. Repetir el recorrido breve en inglés. Explorer decide si se muestra en el desbordamiento.
5. Con una ventana propia a pantalla completa, comprobar que la barra cede el orden y se retira. Volver a la vista normal y comprobar que la reserva requiere una nueva petición.
6. En casos separados, invalidar por cambio de resolución, DPI, monitor principal o bloqueo de sesión. Restaurar el entorno original y ejecutar el rescate si la base quedó en conflicto. Con una reserva y un icono activos, reiniciar Explorer manualmente solo en el entorno de prueba. Verificar restitución, ausencia de reposición automática de la reserva, posible reaparición del icono e Inicio y Win+B. Si el icono no reaparece, registrar disponibilidad y detenerse si hay pérdida de acceso nativo.
7. En casos separados, terminar únicamente la instancia desechable y ejecutar `--recover`. Para una prueba de bloqueo, suspender solo el proceso propio en el entorno controlado mediante un depurador disponible y ejecutar primero el rescate cooperativo. Distinguir espera agotada, terminación propia, restitución y resultado del rescate. Seguir la [guía de recuperación](PHASE_07_02_RECOVERY.md) para la terminación verificada.

El recorrido de sesión y fullscreen no acredita Modern Standby, estabilidad prolongada ni compatibilidad general. La evidencia debe separar observación directa, decisión técnica y resultados históricos de 01D.
