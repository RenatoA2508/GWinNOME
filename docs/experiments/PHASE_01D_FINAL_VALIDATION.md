# 01D · Validación final en la ASUS ROG Strix G16

La campaña final corresponde al 27 de diciembre de 2026, America/Guayaquil (UTC−05). Las marcas UTC de los registros son del 28 de diciembre, aproximadamente de 00:17 a 00:25 UTC (19:17 a 19:25 local). Revisión validada `7ca10a0fc1d4e45b91e2b26f77464fc02b52db22`, con `changes: []` en el manifiesto.

## Entorno y procedencia

| Campo | Configuración |
|---|---|
| Equipo | ASUS ROG Strix G16 G614PM_G614PM |
| Sistema | Windows 11 Pro 26H2 x64, build 26300.10251 |
| Compilación | Release, VS Build Tools 2022 17.14.47, MSVC toolset 14.44.35207, compilador x64 19.44.35230, Windows SDK 10.0.26100.0 |
| Herramientas | CMake y CTest 3.31.6-msvc6, Ninja 1.12.1, Git 2.56.1.windows.2 |
| Sesión | Cuenta local estándar desechable GWinLab, sin elevación |

El propietario informó que compiló el 26 de diciembre en el repositorio principal. Transfirió los ejecutables y una copia limpia de `main` mediante `git bundle` a la cuenta de validación, donde no se compiló. El ZIP acredita revisión, limpieza, edición, build, arquitectura, configuración, SDK, familia v143 y geometría. El modelo, la versión comercial, las versiones detalladas de herramientas y la preparación de la sesión proceden del propietario.

Los [resultados parciales de la TUF F15](PHASE_01D_RESULTS.md) conservan sus propias revisiones, entorno y ensayos de Fedora 35 bajo WSL. [D46 en Fedora 44 nativo](PHASE_01C_RESULTS.md#validación-portable-en-fedora-44-nativo) corresponde a 01C.

## Auditoría de integridad

PowerShell leyó íntegramente las 26 entradas del ZIP, con nombres únicos y sin rutas internas. SHA-256 del ZIP original `62e1fd0e9856ed66b1fb1ca6049fa0ed533086d9e68e6e20093078017d53d1e8`. Cada uno de los ocho `.pass` contiene el nombre exacto de su `.log.trace` y el SHA-256 coincidente de sus bytes. Los ocho `.log` enlazan el caso y la marca UTC del nombre con su inicio y registran `exit=0` al terminar. Ese código corresponde al observador del caso. Las trazas contienen códigos propios del recuperador.

La geometría de `environment.json` y las tres líneas de `final-snapshot.txt` coinciden exactamente, incluido el orden. Los SHA-256 del laboratorio, el fixture, el observador y el asistente PowerShell coinciden con las copias conservadas en el repositorio principal. Se leyeron los archivos para calcular hashes. El perfil de la cuenta experimental denegó el acceso desde la cuenta de cierre. El ZIP se conserva intacto tras revisar sus 26 entradas como texto técnico, sin credenciales, rutas privadas, identificadores sensibles ni contenido de ventanas. [Inventario y hashes](evidence/01d/g16-2026-12-27/README.md).

## Evaluación frente al protocolo previo

| Caso | Dictamen | Evidencia y alcance |
|---|---|---|
| E01 · Política y geometría | PASS | Política histórica de Windows y WSL, más 5/5 CTest comunicadas para la G16. Los DPI y topologías simulados conservan ese alcance. |
| E02 · Protección previa | REVIEW parcial | Cuenta estándar, modo seguro, duplicidad, almacenamiento privado, corrupción y permisos, recuperación concurrente y sin base. Quedan pendientes bloqueo o desconexión con reserva activa y la barrera interna de Modern Standby bajo D44. |
| E03 · Utilidad y reversibilidad | PASS | 10/10 ciclos, reserva superior de 32 DIP y restitución exacta en 296–328 ms, frente a 5000 ms aprobados. |
| E04 · Pantalla completa | PASS funcional con limitación de instrumentación | Demo propia, foco en entrada, cambio de orden Z de la franja, reserva estable, retorno y baja limpia. Avisos sintéticos identificados. Falta desglose independiente de cada callback real y llamada al Shell. |
| E05 · Caídas y bloqueos | PASS | Dos caídas, bloqueo del panel con recuperación cooperativa y bloqueo del propietario con timeout y terminación controlada del hijo. Recuperaciones independientes posteriores con `exit=0`. |
| E06 · Reinicio de Explorer | PASS | Un reinicio manual con reserva activa. Indisponibilidad observada de 313 ms, reposición a 609 ms de detectar el nuevo Shell y baja final en 282 ms desde Escape. |
| E07 · Accesibilidad y acceso nativo | PASS en el alcance ensayado | UIA ES/EN y Tab comunicados. Diez confirmaciones de acceso nativo archivadas, Escape verificado y acceso al recuperador vía Administrador de tareas confirmado por el propietario. |
| E08 · Reposo | PASS en el intervalo ensayado | Tres muestras durante 60 s con reserva activa. CPU acumulada, handles y llamadas al Shell se mantuvieron. |

El [protocolo previo](PHASE_01D_TEST_PROTOCOL.md) conserva sus criterios. La auditoría aplica las ventanas de 5000 ms para restitución y 15000 ms para reposición tras cambio de Shell, y deja explícitas las coberturas parciales. El observador exige geometría exacta en dos lecturas externas separadas por al menos 250 ms. La campaña final no reveló fallos críticos de reversibilidad en el alcance ensayado.

## E01, E02 y E07 · Salida comunicada por el propietario

En la G16, el propietario informó la siguiente salida de PowerShell de `ctest --preset windows-x64-release -R '^explorer\.' --no-tests=error`. Estas pruebas fueron anteriores al cierre.

| Prueba | Resultado | Tiempo |
|---|---|---:|
| explorer.geometry | PASS | 1,14 s |
| explorer.generations | PASS | 0,01 s |
| explorer.preflight | PASS | 0,01 s |
| explorer.private_journal | PASS | 0,71 s |
| explorer.native_snapshot | PASS | 0,50 s |
| Total comunicado | 5/5 PASS | 2,40 s |

La salida previa comunicada registra **Reservar** deshabilitado en modo seguro, cuatro botones en español y cuatro en inglés, roles UIA Button, foco disponible en los controles habilitados, `synthetic_tab=1`, dos recuperaciones previas con `exit=2` sin base registrada y `concurrent_recovery=1`. El propietario confirmó también que abrió el recuperador desde Administrador de tareas. Estas observaciones proceden de su comunicación. La traza de ciclos contiene además una comprobación propia inicial con `exit=2`.

La traza de reinicio registra cinco confirmaciones antes y cinco después del reinicio para Inicio, barra de tareas, bandeja y desbordamiento si existe, Alt+Tab y recorrido del panel con Tab y foco. Total `10/10 human_confirmed=1`. Escape liberó la reserva y la verificación externa dio `clean=1`. El alcance es el recorrido de laboratorio, con Tab sintético en la comprobación previa y Tab humano en la campaña.

## E03 · Geometría y tiempos

Dos monitores extendidos. Geometría inicial y final idénticas:

```text
monitors=2
(0, 0, 1920, 1080) work=(0, 0, 1920, 1032) dpi=96
(-1920, 0, 0, 1200) work=(-1920, 0, 0, 1140) dpi=120
```

El principal es 1920×1080 al 100 %; el secundario es 1920×1200 al 125 %, con origen horizontal negativo. El observador compara todas las áreas útiles y, durante el alta, solo espera que avance el borde superior del área útil principal a 32 px (32 DIP a 96 DPI). El área útil secundaria coincide con su base en las comparaciones verificadas.

Los diez ciclos registran `visible=(0, 32, 1920, 1032)` por DWM y `outer=(-8, 24, 1928, 1040)` por GetWindowRect. El rectángulo exterior incluye ocho píxeles de marco invisible por lado. El rectángulo visible de la demo maximizada empieza en el borde superior útil y queda dentro de esa área.

Tiempos en ms, `verification_tick − release_or_death_tick`, en orden: **297, 328, 328, 297, 328, 312, 313, 328, 296, 328**. Mínimo 296, media 315,5 y máximo 328 ms. El intervalo incluye la comprobación externa de estabilidad. La latencia aislada de SHAppBarMessage queda fuera de esta medición.

## E04 · Pantalla completa de la demo

En `observer.cpp`, `campaign` comprueba primero `simulated_inactive_restart=1` y luego `simulated_notifications=1`, con avisos TaskbarCreated y ABN_FULLSCREENAPP inyectados, geometría activa y generación conservada en la comprobación sintética. Después, el observador enfoca la demo y le envía dos mensajes de teclado F11. `demoProc` y `toggleDemo` en `lab.cpp` cambian realmente el estilo y tamaño de la ventana propia y restauran su colocación. El observador exige foco en la demo antes y durante la entrada, franja sin TOPMOST durante la transición y TOPMOST al salir, con reserva activa en ambos estados. El retorno se comprueba por orden Z y geometría. El código de salida 0 acredita esas condiciones y la baja limpia se verificó en 266 ms.

Las marcas sintéticas describen las inyecciones. El trazado disponible no detalla cada callback real ABN_FULLSCREENAPP ni cada llamada al Shell durante la transición. La observación se limita a la demo propia y no cubre videojuegos, aplicaciones protegidas, ventanas ajenas ni modos exclusivos.

## E05 y E06 · Recuperación

| Situación | Resultado | Restitución verificada |
|---|---|---|
| Caída tras SETPOS | Muerte del hijo confirmada por el observador. | 359 ms desde muerte confirmada. |
| Caída con reserva estable | Alta y registro aplicado comprobados antes de terminar el hijo. | 328 ms desde muerte confirmada. |
| Bloqueo del panel | Recuperación cooperativa por el canal independiente, `exit=0` en 563 ms medidos por la rutina del recuperador. | 829 ms desde el inicio instrumental de la recuperación. |
| Bloqueo del hilo propietario | Solicitud con `exit=4` a los 5015 ms, seguida de terminación controlada solo del hijo experimental. | 266 ms desde muerte confirmada. |
| Reinicio de Explorer | 313 ms de indisponibilidad observada. Reposición en 609 ms desde detectar otro proceso Shell, dentro del límite de 15000 ms. | 282 ms desde Escape, `clean=1` y caso con `exit=0`. |

Los 313 ms se cuentan desde la primera ausencia observada hasta detectar el nuevo Shell. El instante exacto de detención de Explorer queda fuera de la observación. En el caso de bloqueo del panel, el cronómetro externo arranca antes de invocar el recuperador. El timeout del hilo propietario limita la espera de la solicitud y no cancela una llamada nativa bloqueada. La observación acredita la restitución tras terminar el hijo, sin determinar el primer instante de desaparición de la reserva. Los ocho casos cierran con dos invocaciones independientes del recuperador con `exit=0` cada una.

## E08 · Reposo con reserva activa

Ticks comunes `3550078 / 3580078 / 3610078`, separados por 30000 ms, con 60000 ms entre el primero y el último. La CPU acumulada de 312500 unidades de 100 ns equivale a 31,25 ms en cada lectura y proceso.

| Proceso | CPU acumulada (100 ns) | Memoria privada (bytes) | Handles | USER | GDI |
|---|---|---|---|---|---|
| Laboratorio | 312500 / 312500 / 312500 | 2490368 / 2482176 / 2445312 | 205 / 205 / 205 | 22 / 21 / 21 | 14 / 12 / 12 |
| Observador | 312500 / 312500 / 312500 | 1695744 / 1671168 / 1671168 | 162 / 162 / 162 | 1 / 1 / 1 | 0 / 0 / 0 |

Llamadas acumuladas al Shell del laboratorio `4 / 4 / 4`. Los contadores acumulados de CPU, handles y llamadas al Shell no crecieron entre las muestras. La baja posterior se verificó en 281 ms. La medición caracteriza únicamente este intervalo y la resolución de sus contadores. Quedan fuera el consumo absoluto, las fugas a largo plazo y la estabilidad prolongada.

## Trazabilidad y límites del cierre

Se contrastó la revisión medida del [asistente](../../experiments/01d/Invoke-Campaign.ps1), [observador](../../experiments/01d/observer.cpp), [demo](../../experiments/01d/lab.cpp) e [hilo propietario](../../experiments/01d/owner.hpp) el 27 de diciembre de 2026 para interpretar `campaign`, `restored`, `active`, `frame`, `recovery`, `demoProc` y el tratamiento de ABN_FULLSCREENAPP. [Revisión oficial](https://github.com/RenatoA2508/GWinNOME/tree/7ca10a0fc1d4e45b91e2b26f77464fc02b52db22/experiments/01d).

El cierre auditó documentación y archivos. No reprodujo CTest, compilaciones, reservas, reinicios, cambios de sesión ni pruebas de energía. D22 y D44 siguen vigentes. El [dictamen formal](PHASE_01D_CLOSURE.md) recoge el alcance aceptado y la puerta de autorización siguiente.
