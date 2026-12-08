# GWinNOME · Informe de la Fase 00

## Resumen ejecutivo

**Es viable diseñar un shell complementario de alta fidelidad para Windows 11 x86-64. La equivalencia completa con GNOME sigue abierta, sobre todo en los espacios de trabajo.** La barra, el Dash, la cuadrícula, los menús, la búsqueda y buena parte de la navegación dependen de superficies que GWinNOME puede controlar. Overview puede enumerar ventanas reales y solicitar miniaturas al compositor de Windows. La frescura de esas miniaturas, su orden respecto a los controles y su coste en la GPU del propietario requieren una prueba física. [Viabilidad por función](FEASIBILITY.md) · [APIs de Windows](WINDOWS_APIS.md)

Fedora Workstation 44 incluye GNOME 50. La instalación disponible contiene **GNOME Shell 50.6-1.fc44 y Mutter 50.6-2.fc44**. Se estudiaron los tags 50.6 de ambos proyectos. La configuración de sesión distribuida en esta máquina activa los escritorios dinámicos y el cambio de espacios únicamente en el monitor principal. Se documentaron la reserva de un espacio vacío, las excepciones para el espacio activo y los diálogos, el orden de Escape, las proporciones de las miniaturas y las duraciones de transición. [Fuentes y revisiones](SOURCES.md) · [Diseño visual](DESIGN_SYSTEM.md)

Mutter puede componer directamente el contenido de las ventanas, recibir gestos globales y coordinar foco y cambio de espacio. Windows deja esas funciones repartidas entre DWM, el shell y las aplicaciones. Su interfaz pública IVirtualDesktopManager permite consultar pertenencia y realizar movimientos limitados, pero carece de operaciones para crear, eliminar, enumerar o activar escritorios. Windows también puede denegar el foco, reservar Super y Alt+Tab, retener gestos de tres dedos o excluir contenido de captura. Una clase no disponible debe tener una salida reconocible, como Task View, una miniatura con icono o un atajo configurable. [Gestor de espacios](WORKSPACE_MANAGER.md)

Seelen UI se estudió en `master`, commit `442866b44df1357ae8aa15e4ba86015336aefe1d`. En esa revisión usa relaciones DWM para previsualizaciones en vivo y una ruta distinta de captura estática con búferes de píxeles. Su gestor mantiene espacios propios por monitor y minimiza/restaura ventanas. Distingue las minimizadas por el usuario de las minimizadas al cambiar de espacio. También recurre a un proceso auxiliar y a detalles internos de Explorer para funciones como la bandeja. Los fallos de restauración y los conflictos de orden de ventanas documentados por el proyecto motivan pruebas concretas. [Matriz de mecanismos y referencias exactas](SEELEN_ANALYSIS.md)

## Decisiones técnicas propuestas

La base recomendada es **C++20 con MSVC x64 y Windows SDK**, Win32 para ventanas y eventos, COM y C++/WinRT solo donde la API lo exige. Para la interfaz persistente se propone Direct2D, DirectWrite y DirectComposition. D3D11/DXGI se añade al necesitar superficies o texturas GPU. Un proceso de usuario mantiene el estado con un único escritor, un hilo de interfaz STA con bucle de mensajes y trabajadores cancelables bajo demanda. La recuperación externa debe funcionar aunque la interfaz principal falle. Se propone CMake Presets y Ninja, sin gestor de paquetes inicial. La primera opción de licencia para revisión es conservar la MIT existente. [Arquitectura y nueve diagramas](ARCHITECTURE.md) · [Matriz ponderada](TECH_STACK.md) · [ADRs](adr/README.md)

En reposo, las superficies estáticas solo se actualizan al cambiar datos. Al cerrar Overview se liberan las capturas y las relaciones DWM. Los tres perfiles comparten interfaz y modelo de estado. Se propone medir <100 MB de memoria residente privada en reposo, <200 MB en Overview, <0,5 % de CPU total en reposo y primera respuesta visual p95 <100 ms. Son objetivos preliminares. Un solo búfer BGRA8 4K consume unos 31,6 MiB antes de sobrecostes. Por eso se registrarán por separado memoria privada, compartida, VRAM, DWM y procesos auxiliares. Los presupuestos físicos por fotograma son 16,67/8,33/6,94 ms a 60/120/144 Hz. [Protocolo reproducible](PERFORMANCE.md)

## Riesgos por orden de prioridad

| Orden | Riesgo e impacto dominante | Condición de avance |
|---:|---|---|
| 1 | Espacios dinámicos incompatibles con el contrato público. Afecta fidelidad, compatibilidad y mantenimiento. Ocultar ventanas propias de otras aplicaciones puede dejarlas inaccesibles. | Comparar A/B/C y demostrar recuperación sin alterar ventanas del usuario. |
| 2 | Fallo de Explorer o del shell tras ocultar controles. Afecta estabilidad y capacidad de recuperación. | Mantener bandeja y escritorio originales accesibles, probar recuperación externa tras terminación. |
| 3 | Miniatura obsoleta, protegida o con capas mal ordenadas. Afecta seguridad y utilidad de Overview. | Verificar movimiento visible en una ventana real y degradación segura en cada caso denegado. |
| 4 | Saturación de iGPU, memoria compartida o ancho de banda en 4K/multimonitor. Afecta rendimiento y latencia. | Medir todas las superficies y comparar con Windows convencional en el mismo equipo. |
| 5 | Conflictos con foco, Super, Alt+Tab y gestos globales. Afecta fidelidad y acceso al escritorio. | Entrada por clic y teclado disponible incluso si Windows se reserva el gesto o el atajo. |
| 6 | Eventos desordenados, cambios de DPI, identificadores reutilizados o desconexión de monitor. Afecta estabilidad. | Probar resincronización, cancelar acciones antiguas y salir sin dejar ventanas fuera de pantalla. |

El registro ampliado incluye accesibilidad, licencias, extensiones y recuperación del inicio de sesión para el nivel 2. [Registro de riesgos](RISKS.md)

## Decisiones del propietario

Ya están aceptados C++ como lenguaje principal, el nivel 1 con Explorer/DWM y las condiciones para investigar APIs privadas. **Para comenzar la Fase 01 solo hace falta autorizar el alcance de la prueba, las herramientas que utilizará y el entorno Windows de ensayo.** Las elecciones de producto dependientes de resultados deben permanecer propuestas. La tabla explicita qué opción ensayar y qué se gana o se arriesga frente a sus alternativas.

| Elección | Recomendación y ventaja | Alternativa y contrapartida | Validación para decidir |
|---|---|---|---|
| Estándar | C++20, suficiente para RAII y cancelación, compatible con más toolsets | C++23 ofrece std::expected y otras mejoras, exige fijar soporte exacto de compilador/biblioteca | Compilar con MSVC y el compilador de Fedora. |
| Framework | Win32 y dibujo nativo para las superficies residentes, control sobre memoria y activación | WinUI 3 reduce trabajo de formularios/UIA, Qt Quick facilita composición declarativa; ambos añaden runtime y pruebas de integración | Comparar inicio, RAM, DPI, Narrator y capas. |
| Composición | DComp + D2D/DirectWrite, D3D11 para texturas justificadas | Escena propia en D3D11/12 ofrece más control y mayor coste de sincronización, mantenimiento y recuperación | Medir animaciones, GPU integrada y pérdida de dispositivo. |
| Previsualización | DWM primero, por su actualización sin lectura de píxeles por la aplicación | WGC permite recorte/efectos propios, con pools de memoria, permisos y copias potenciales. Icono si falta contenido | Prueba de frescura, privacidad y orden de capas. |
| Espacios | C híbrida con pertenencia nativa observada, política propia y controles condicionados | A nativa conserva semántica pero exige ABI privada para control completo. B propia permite espacios por monitor pero altera el estado de apps | Fase 03 con escritorios reales, diálogos, caída y restauración. |
| Procesos | Un proceso modular y recuperación invocable externamente, menor carga basal | Multiproceso aísla fallos y añade IPC, memoria y arranque. Guardián justificado mientras exista una mutación peligrosa | Coste total y prueba de terminación forzada. |
| Concurrencia | STA para interfaz/estado y trabajadores acotados para E/S, sin bloqueo del bucle | Un hilo por módulo reduce algunas esperas locales pero multiplica carreras; un único hilo bloqueante perjudica la latencia | Saturación de eventos y p95 de respuesta. |
| Integración | Mantener Explorer accesible, usar AppBar propia y un atajo libre | Suprimir la barra nativa o usar interfaces internas sube fidelidad aparente y fragilidad. Shell Launcher queda para ediciones aptas y otra fase | Reinicio de Explorer, retorno de bandeja y sesión segura. |
| Compilación | CMake Presets, Ninja, MSVC/SDK fijados; facilita repetir en CI | Proyectos exclusivos de Visual Studio facilitan edición local, complican el núcleo portable | Construcción limpia en Windows y pruebas puras en Fedora. |
| Dependencias | SDK primero; vcpkg con baseline si surge una necesidad concreta | Conan facilita perfiles binarios, añade infraestructura. Ambos exigen inventario de licencias | Repetibilidad e impacto justificado por paquete. |
| Extensiones | Reservar comandos/eventos; evaluar contribuciones declarativas antes de ejecutar código ajeno | Procesos aislados o Wasm amplían capacidad con coste. Una DLL interna comparte el destino y permisos del shell | Posponer SDK hasta probar permisos, tiempos y desactivación. |
| Presupuestos | Mantener objetivos preliminares y perfil Balanced como punto de comparación | Un límite único simplifica aceptación pero oculta VRAM y privilegia un solo equipo; máxima fidelidad puede superar recursos | Revisar con trazas, memoria total atribuible y pruebas de batería. |
| Licencia y nombre | Confirmar MIT para trabajo original, mantiene la concesión existente | Apache-2.0 aporta concesión expresa de patentes; GPL/AGPL añaden reciprocidad. Ninguna resuelve por sí sola los derechos sobre iconos o marcas | Revisar activos y nombre GWinNOME antes de publicar. |

## Próxima fase propuesta

La primera prueba debe responder una pregunta verificable: **¿puede un proceso de usuario mostrar una miniatura que cambie en vivo, conserve proporciones y desaparezca limpiamente sin interferir con Explorer?** Se propone un destino HWND sencillo, una ventana de prueba con contenido cambiante y ventanas Win32/empaquetadas reales. Enumerar con EnumWindows, observar con SetWinEventHook y registrar, actualizar y liberar miniaturas con la familia Dwm*Thumbnail. Probar también minimización, denegación de foco, cierre y fuentes no capturables.

Medir latencia de primera respuesta y primer fotograma vivo por separado, consumo de memoria privada y GPU, y recursos liberados tras 30 aperturas/cierres. El resultado mínimo es una vista en vivo de fuentes ordinarias, marcador identificable cuando falla, salida accesible y escritorio convencional operativo incluso al terminar el proceso. Las pruebas de Super, touchpad y negociación reversible de AppBar vienen después en la misma fase. El plan fija métricas, riesgos y condiciones de avance. [Prueba de concepto propuesta](ROADMAP.md)

## Estado del repositorio y grado de validación

- **Modificado:** README.md, que sirve de índice internacional.
- **Creados en la raíz:** AGENTS.md con las 30 reglas permanentes y CHANGELOG.md.
- **Creados en docs/:** PROJECT_SCOPE, REQUIREMENTS, SEELEN_ANALYSIS, GNOME_ANALYSIS, FEASIBILITY, WINDOWS_APIS, TECH_STACK, ARCHITECTURE, RENDERING, WORKSPACE_MANAGER, DESIGN_SYSTEM, PERFORMANCE, SECURITY, COMPATIBILITY, EXTENSIBILITY, LICENSING, DEVELOPMENT, TESTING, RISKS, ROADMAP, SOURCES y este RESUMEN_FASE_00, todos en Markdown. docs/adr/ contiene un índice y quince decisiones.
- **Git de partida:** rama main, commit 8417c11, árbol limpio con README.md y LICENSE. La licencia MIT existente se conserva. Por indicación del propietario, el commit incluye también el [brief original](PROJECT_BRIEF.md) tal como fue aportado.
- **Evidencia documental:** versiones RPM locales, tres revisiones upstream, rutas y símbolos, contratos públicos de Microsoft, guía de GNOME, documentación de frameworks, incidencias de Seelen y políticas de licencia. La comprobación del entregable comprende enlaces locales, rutas y líneas de fuentes fijadas, estados ADR, alcance del diff y ausencia de archivos de implementación. [Fuentes](SOURCES.md)
- **Validación pendiente:** no hubo una sesión Windows 11 de ensayo, benchmarks, reproducción local de incidencias ni comparación de capturas Fedora/Windows. Se necesita el equipo objetivo o laboratorio autorizado, GPU/touchpad físicos, edición y compilación exactas de Windows, y autorización expresa de la Fase 01. El dossier cubre el alcance documental de la Fase 00; la viabilidad de extremo a extremo y los presupuestos siguen abiertos.
