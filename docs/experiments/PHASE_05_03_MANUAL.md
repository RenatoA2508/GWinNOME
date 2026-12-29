# 05.3 · recorrido Windows en la G16

Usa Windows 11 x64 como usuario estándar, Explorer activo y ventanas con contenido sintético, por ejemplo dos documentos nuevos de Bloc de notas. Cierra las ventanas de prueba al terminar. Anota revisión, configuración y resultado de cada paso. Los diagnósticos exportados para el recorrido deben excluir información sensible.

```powershell
cmake -S . -B out/overview053 -G "Visual Studio 17 2022" -A x64 -DBUILD_TESTING=ON
cmake --build out/overview053 --config Release --target gwinnome gwin-core-native-tests gwin-core-tests gwin-overview-tests
ctest --test-dir out/overview053 -C Release -R '^(core|overview)\.' --output-on-failure
.\out\overview053\app\Release\gwinnome.exe --es --overview
```

Para Debug usa `--config Debug`, `-C Debug` y el directorio Debug. Si CMake está disponible solo desde Visual Studio Build Tools, abre el terminal de herramientas x64 o usa el CMake incluido en esa instalación. [Configuración de desarrollo](../WINDOWS_DEVELOPMENT.md).

1. Con la pantalla interna, comprueba la apertura inicial, las tarjetas, Enter, Escape, F5 y la reapertura por Actividades. Confirma que el Inspector sigue disponible.
2. Con Overview cerrado, conecta el monitor externo y usa el modo de escritorio extendido desde Windows. Anota el estado inicial para restituirlo tras el recorrido.
3. Sitúa con los controles de Windows una ventana sintética en cada monitor. Abre Actividades y verifica que cada pantalla presenta su propia superficie dentro del área de trabajo.
4. Comprueba una tarjeta por ventana, el reparto esperado y que ambas superficies indican la misma selección. Si una ventana atraviesa ambas, comprueba que sigue teniendo una única tarjeta. La ausencia de un monitor acreditado debe indicar «Monitor desconocido».
5. Si la configuración disponible usa resolución o escala distinta, verifica alineación, bordes, proporción y legibilidad de cada host. Si decides variar orientación, escala, monitor principal o duplicación desde Windows, verifica la revocación y reabre explícitamente después de recuperar el inventario. Restaura los valores iniciales al terminar.
6. Con una tarjeta elegible en cada host, usa Tab, Shift+Tab y flechas entre superficies. El marco de foco y la selección local tienen comportamientos distintos. Verifica que Enter conserva el carácter local.
7. Haz clic en una tarjeta en cada pantalla. Observa el indicador de selección en ambos hosts y verifica el estado y la geometría de los documentos sintéticos.
8. Con los controles nativos de Windows, mueve una de las ventanas de prueba al otro monitor. Observa que la tarjeta cambia de superficie. Usa F5 para reconciliar si hace falta. Si dejas un monitor sin ventanas elegibles, comprueba su indicación y salida.
9. Cierra la instancia. Inicia `gwinnome.exe --es --overview --experimental-dwm-previews`. Con fuentes de prueba elegibles y dentro de 60 s, verifica que solo la superficie en primer plano muestra miniaturas dinámicas. Cambia el foco durante la sesión. Deben retirarse las anteriores antes de aparecer las nuevas. Cambia el foco a una aplicación externa y observa la retirada. La variante ordinaria y las rutas que carecen de garantías muestran placeholders.
10. Pulsa Escape en uno de los hosts y comprueba que desaparecen ambos. Abre de nuevo y repite desde el otro host.
11. Con ambos hosts abiertos, desconecta el monitor externo mediante el cable de la pantalla de prueba.
12. Comprueba que desaparecen todas las superficies, que el Inspector se mantiene y que se exige Actividades de nuevo tras reconciliar. Si realizas un bloqueo o suspensión de prueba, usa los controles de Windows y verifica la misma revocación al volver. Registra qué transición se realizó y qué se observó.
13. Comprueba `gwinnome.exe --es --safe-mode --overview` en una instancia de prueba. Debe ofrecer controles Win32 y F5. Para recuperación independiente, anota el PID de esa instancia desde Diagnósticos o `Get-Process gwinnome`. Si no responde, confirma el PID, el ejecutable y la sesión, y termina exclusivamente esa instancia desde Administrador de tareas o con `Stop-Process -Id <PID>`. Verifica que Explorer y los documentos siguen abiertos.

Las pruebas `overview.windows.rollback` y `overview.windows.displays` automatizan condiciones con HWND reales. El banco controla sus propios fixtures y registra los tiempos internos. Las observaciones de imagen, hot-plug y energía de este recorrido se registran aparte.

## Fedora 45 nativo

Usa el directorio de esta revisión con GCC, CMake y Make disponibles.

```bash
git rev-parse HEAD
c++ --version
cmake --preset fedora-release
cmake --build --preset fedora-release --target gwin-core-tests gwin-overview-tests
ctest --preset fedora-release -L portable
```

El filtro selecciona 18 casos portables de Core y Overview. Registra el conteo y cualquier fallo. Los casos de Win32 requieren Windows.
