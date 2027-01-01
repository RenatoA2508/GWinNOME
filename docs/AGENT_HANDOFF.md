# GWinNOME · Incorporación y continuidad

GWinNOME es un shell complementario nativo para aplicaciones reales de Windows 11 x86-64, inspirado en Fedora 44 GNOME Shell y Mutter. Prioriza fidelidad, respuesta rápida, bajo consumo de reposo, ES/EN, accesibilidad y recuperación. El producto funciona en Nivel 1 con Explorer y DWM activos. Renato es el propietario de [RenatoA2508/GWinNOME](https://github.com/RenatoA2508/GWinNOME). Las reglas de trabajo están en [AGENTS.md](../AGENTS.md).

## Estado y siguiente tarea autorizada

**Última fase cerrada: 07, ACCEPTED WITH LIMITATIONS.** D258–D259 formalizan 07.1 y 07.1-B y el alcance aceptado de ADR 0028. D267–D269 cierran 07.2 y Fase 07 y aceptan ADR 0029 en el alcance acreditado. [Aprobación](experiments/PHASE_07_OWNER_APPROVAL.md) · [Cierre](experiments/PHASE_07_CLOSURE.md) · [Handoff de Fase 07](experiments/GWinNOME-FASE-07-HANDOFF.md).

**08.1 y 08.1-R cerrados como ACCEPTED WITH LIMITATIONS.** La revisión de código probada es `00eca86`. D288 acepta ADR 0030 dentro del alcance observacional integrado. D289–D292 autorizan el análisis de 08.2 y la mejora de favoritas del Dash. La calificación operativa, 08.3, 08.4 y Fase 09 mantienen puertas independientes. [Cierre](experiments/PHASE_08_01_CLOSURE.md) · [Aprobación](experiments/PHASE_08_01_OWNER_APPROVAL.md#cierre-definitivo)

| Fase | Estado y expediente |
|---|---|
| 00 | Investigación y diseño completados. [Informe y decisiones iniciales](RESUMEN_FASE_00.md). |
| 01A | ACCEPTED WITH DOCUMENTED EXCEPTIONS. [Cierre y D01–D03](experiments/PHASE_01A_CLOSURE.md). |
| 01B, 01C, 01D | ACCEPTED WITH LIMITATIONS para cada experimento. [Eventos](experiments/PHASE_01B_CLOSURE.md) · [Entrada](experiments/PHASE_01C_CLOSURE.md) · [Explorer](experiments/PHASE_01D_CLOSURE.md). |
| 02, 03, 04 | ACCEPTED WITH LIMITATIONS en sus alcances respectivos. [Composición](experiments/PHASE_02_CLOSURE.md) · [Workspace Explorer](experiments/PHASE_03_CLOSURE.md) · [Core observacional](experiments/PHASE_04_CLOSURE.md). |
| 05, 06, 07 | ACCEPTED WITH LIMITATIONS. Los cierres consolidados enlazan los incrementos, resultados y revisiones. [05 Activities](experiments/PHASE_05_CLOSURE.md) · [06 Aplicaciones](experiments/PHASE_06_CLOSURE.md) · [07 Top Bar, Dash y AppBar](experiments/PHASE_07_CLOSURE.md). |
| 08.1 y 08.1-R | ACCEPTED WITH LIMITATIONS. Selección visual de grupos observados y tarjetas estáticas de otros escritorios. Los casos nativos de pantallas y ciclo de miniaturas reprodujeron en la base el fallo de primer plano en Release y Debug. [Validación WM01–WM10](experiments/PHASE_08_01_VALIDATION.md) · [Repetición controlada](experiments/PHASE_08_01_RESULTS.md#repetición-controlada-de-multimonitor-y-miniaturas). |
| 08.2 | Retirada de favoritas integrada en `gwinnome.exe`, con revisión de código `7f03f41` y recorrido físico preparado. [Resultados](experiments/PHASE_08_02_DASH_RESULTS.md) · [Recorrido G16](experiments/PHASE_08_02_DASH_MANUAL.md) · [Plan C01–C15](experiments/PHASE_08_02_PLAN.md) · [ADR 0031 Proposed](adr/0031-native-workspace-capability-qualification.md). La próxima puerta operativa requiere aprobación y revisión de los contratos de lectura para C01–C03 en la build exacta de G16. |

## Qué verificar en cada sesión

Desde el checkout inspeccionar el repositorio, el remoto oficial, la rama, los cambios locales y la revisión. La configuración local puede llamar `origin` al remoto. Usar su nombre real después de identificarlo.

```text
git rev-parse --show-toplevel
git remote -v
git status --short --branch
git branch --show-current
git rev-parse HEAD
git log -8 --oneline
git ls-remote origin refs/heads/main
```

`git ls-remote` consulta GitHub sin publicar ni modificar el checkout. La referencia local `origin/main` puede estar desactualizada. Si GitHub es inaccesible o difiere del checkout, registrar qué se verificó y examinar el historial y los cambios locales antes de actuar. Conservar los cambios de Renato. Si la divergencia impide acreditar el mandato de la tarea, detener ese trabajo y resolver la situación con el propietario.

La visión, la estructura por capas y la política de autorización son referencias estables. Rama, HEAD, divergencia, archivos modificados, versiones de herramientas, compilaciones y disponibilidad de capacidades se comprueban cada vez. Obtener las revisiones auditadas de las matrices y cierres. Por ejemplo, 07.2 cita `302d79a` para el ejecutable acreditado. Para localizar el commit que introdujo el cierre, usar `git log --diff-filter=A -- docs/experiments/PHASE_07_CLOSURE.md`. Acreditar equivalencia de código explícitamente si se reutiliza evidencia de otra revisión. [Verificación y custodia](EVIDENCE_POLICY.md).

## Arquitectura y mapa del código

La aplicación integrada usa un proceso de interfaz, un escritor lógico y snapshots observacionales. El Core portable reduce eventos y conserva generaciones. Los adaptadores Windows proporcionan observaciones y completan trabajo acotado por valor. El STA de escritorios es opcional y el catálogo, la búsqueda y el lanzamiento usan proveedores especializados cuando corresponde. Las superficies Win32 propias proyectan el modelo, con Direct2D/DirectWrite y rutas nativas de respaldo según el componente. La AppBar tiene un propietario aislado bajo demanda y una invocación independiente para comprobar restitución. [Arquitectura](ARCHITECTURE.md) · [ADR 0019–0029](adr/README.md).

| Ruta | Qué localizar |
|---|---|
| [app/](../app/) | `main.cpp` coordina arranque, eventos, Inspector, Overview y recuperación. `CMakeLists.txt` define `gwinnome` y la variante de comprobación. El registro `launch-profiles.txt` y el fixture integran el build opt-in de 06.2. |
| [core/](../core/) | Inventario y ciclo de vida en `state.*`, cola de eventos, observación de escritorios, reglas de previews, permisos, catálogo y organización, ranking, lanzamiento y política AppBar. |
| [platform/windows/](../platform/windows/) | Eventos e inventario, pertenencia mediante `workspaces.*`, miniaturas DWM, AppsFolder, Windows Search, persistencia, activación y lanzamiento controlados, AppBar y diario de recuperación. |
| [ui/](../ui/) | Inspector, proyección, dibujo de tarjetas, Top Bar y `activities_overview/` con hosts, layout, control, Grid, Dash y búsqueda. |
| [experiments/](../experiments/) | Laboratorios 01A–03. Para Fase 08, [experiments/03](../experiments/03/) conserva Workspace Explorer y una política dinámica sobre datos propios. El Core reutiliza las consultas públicas acreditadas dentro de su alcance. |
| [tests/](../tests/) | `unit/` para lógica portable y `windows/` para integración, fallos y fixtures. [Registro CTest](../tests/CMakeLists.txt) con etiquetas `portable`, `windows`, `core`, `overview`, `interaction`, `activation`, `catalog`, `launch`, `companion` y `appbar` según el caso. Los experimentos registran sus propias pruebas. |
| [scripts/](../scripts/) | Preparación local MSVC y bancos de laboratorio. Los protocolos determinan qué guiones son adecuados para cada entorno. |

## Capacidades y límites de uso

| Capacidad existente | Límite operativo y fuente |
|---|---|
| Session Inspector bilingüe | Inventario, monitores, pertenencia observada y diagnóstico. F5 actualiza. `--safe-mode` conserva observación manual. Las pertenencias desconocidas o parciales siguen explícitas. [04](experiments/PHASE_04_CLOSURE.md). |
| Activities Overview multimonitor | Abrir desde Inspector o con `--overview`. Tarjetas con placeholders por defecto, selección local, teclado y Escape. Previews DWM con `--experimental-dwm-previews`, host propio en primer plano, máximo agregado de 20 relaciones y plazo por apertura. [05](experiments/PHASE_05_CLOSURE.md) · [ADR 0020](adr/0020-activities-overview.md). |
| Evaluación y activación de ventana | Evaluación experimental observacional. El único piloto de activación acreditado es el de fixtures, bajo D168 y el mandato 05.5-B. Ventanas cotidianas, restauración, cierre y movimiento requieren decisiones propias. [Piloto y límites](experiments/PHASE_05_05_B_CLOSURE.md). |
| Cuadrícula, catálogo, organización y búsqueda | AppsFolder del usuario, iconos, ranking local, favoritos persistentes, carpetas de un nivel, orden manual y búsqueda local de apps, archivos indizados y temas de configuración. Rutas observacionales y estado por proveedor. [06](experiments/PHASE_06_CLOSURE.md). |
| Lanzamiento desde Grid y Dash | Autoridad experimental opt-in, vinculada al build y a la G16, con perfiles, gesto y permiso temporal. D254 conserva los destinos y barreras de 06.2. VS Code en la instalación por usuario evaluada sigue observacional. [06.2](experiments/PHASE_06_02_CLOSURE.md) · [07.1](experiments/PHASE_07_01_CLOSURE.md). |
| Top Bar flotante y Dash | Top Bar del monitor principal desde Inspector, con Activities, reloj y estado básico. Dash con arrastre y reordenamiento por teclado. Selección por clic y botón contextual para quitar la favorita de la organización compartida. [07.1](experiments/PHASE_07_01_CLOSURE.md) · [08.2](experiments/PHASE_08_02_DASH_RESULTS.md). |
| AppBar y Native Tray | La reserva explícita de 42 DIP en el monitor principal arranca desactivada. La barra flotante y las rutas nativas siguen disponibles. El icono es propio y de sesión bajo Explorer, con cobertura física pendiente en el cierre. [07.2](experiments/PHASE_07_02_CLOSURE.md). |

## Compilar y comprobar

Desde la raíz en Windows 11 x64, con PowerShell, Visual Studio 2022 Build Tools, MSVC v143, Windows SDK y CMake/CTest 3.21 o posterior. `vswhere.exe -products '*' -find '**\cmake.exe'` localiza el CMake incluido en Build Tools si falta en PATH. El CTest correspondiente está en el mismo directorio. Reconfigurar después de cambiar de revisión para actualizar el identificador del build. [Preparación Windows](WINDOWS_DEVELOPMENT.md) · [Presets](../CMakePresets.json).

```powershell
cmake --preset windows-x64-release
cmake --build --preset windows-x64-release
ctest --preset windows-x64-release -N
ctest --preset windows-x64-release
cmake --build out/windows-x64-release --config Debug
ctest --test-dir out/windows-x64-release -C Debug --output-on-failure
& .\out\windows-x64-release\app\Release\gwinnome.exe --safe-mode --es
```

Los comandos son para una caché ordinaria, sin vínculo G16 ni lanzamiento controlado. Si ya existe esa carpeta, comprobar su configuración o usar un directorio nuevo con `cmake -S . -B <directorio> -G "Visual Studio 17 2022" -A x64`. Para revisión dirigida, seleccionar el conjunto aplicable con `-L` o `-R` después de enumerar con `-N`. Ejecutar pruebas nativas en una sesión interactiva estándar, desbloqueada, con las condiciones del caso. `SKIP` se informa con su motivo. Las guías de piloto requieren las pruebas dirigidas Release y Debug y aprobación operativa antes de una llamada real. [Pruebas](TESTING.md) · [Mandato de activación](experiments/PHASE_05_05_B_OWNER_MANDATE.md) · [Lanzamiento acreditado](experiments/PHASE_06_02_CLOSURE.md).

En Linux con GCC, Make, CMake y CTest, el preset portable es:

```sh
cmake --preset fedora-release
cmake --build --preset fedora-release
ctest --preset fedora-release
```

Fedora 44 GNOME es la referencia de diseño y entorno de comprobaciones nativas históricas. Fedora 45 nativo tiene evidencia portable en fases posteriores y WSL2 tiene sus propias campañas. La G16 de Renato es el equipo físico objetivo. El expediente 07.2 identifica Windows x64 26300.10251, MSVC 19.44.35230.0 y SDK 10.0.26100.0, además de la campaña WSL2 Ubuntu con GCC 13.3.0. Cada prueba conserva su entorno y alcance. Las pruebas Linux acreditan lógica portable. [Resultados 07.2](experiments/PHASE_07_02_RESULTS.md) · [Entorno histórico](DEVELOPMENT.md).

## Riesgos y recuperación

- **Autoridad y energía.** Mantener D22, D44, D154, D158, D166 y la excepción acotada D168. La barrera causal física de Modern Standby permanece abierta fuera de D168. Windows conserva la autoridad sobre foco y escritorios. La identidad observada, la entrega de avisos y la cancelación física tienen límites. [Decisiones](DECISIONS.md#decisiones-de-consulta-frecuente) · [D168](experiments/PHASE_05_05_A_CLOSURE.md).
- **Validaciones abiertas.** D25 y D26, K09, K14, O12 y G12 general conservan sus ámbitos. En 07.2 faltan la recuperación integrada tras caída o bloqueo, Explorer con reserva activa, retirada ordinaria instrumentada, fullscreen físico y Native Tray físico. Semi-R2 conserva REVIEW. Narrador, DPI físico, estabilidad prolongada y Modern Standby siguen sin acreditar para ese alcance. [Riesgos](RISKS.md) · [Cierre 07.2](experiments/PHASE_07_02_CLOSURE.md).
- **Sin reserva activa.** Usar Escape, cerrar desde Inspector o Windows y conservar las rutas nativas. Para un bloqueo, identificar por PID la instancia exacta de GWinNOME según la guía y comprobar la recuperación antes de reanudar. Usar `--safe-mode` para arrancar de forma conservadora. [Recuperación del Core](experiments/PHASE_04_MANUAL.md).
- **Con reserva activa o incierta.** Desde Administrador de tareas → Ejecutar nueva tarea, en la misma sesión estándar sin elevación, iniciar el mismo ejecutable como `"C:\ruta\gwinnome.exe" --recover --es`. El código 0 acredita restitución respecto a la base registrada. Los códigos 2, 3 y 4 requieren interpretar diario ausente, recuperación no disponible o restitución sin verificar según la guía. Para el propietario bloqueado y un diario inequívoco, `--recover --terminate-owner --es` ofrece la vía explícita tras comprobar sesión, usuario, ejecutable, PID y creación. Verificar también la restitución de las áreas útiles tras finalizar el proceso. Conservar el diario privado y detener el ensayo ante conflicto. [Procedimiento 07.2 y códigos](experiments/PHASE_07_02_RECOVERY.md).

Al finalizar, dejar la tarea realizada, mandato, revisión probada, resultados y límites, riesgos residuales y próxima puerta en el handoff o expediente enlazado. Conservar el registro de [actuaciones y auditoría](EVIDENCE_POLICY.md), revisar los archivos staged y hacer un commit local descriptivo en `main`.
