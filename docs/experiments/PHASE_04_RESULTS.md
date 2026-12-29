# Fase 04 · resultados consolidados y auditados

GWinNOME Core inicia como aplicación convencional y publica un inventario de
ventanas, monitores, capacidades y diagnóstico en un Inspector ES/EN. El
proveedor público de escritorios dio un resultado **parcial** en Release y
Debug. Un fallo, una demora o una revocación de ese proveedor dejan disponible
el inventario principal. [Diseño](PHASE_04_DESIGN.md) · [Matriz K01–K14](PHASE_04_VALIDATION.md).

## Revisión original · entorno y resultados

Base autorizada `c263ff38ad52c4c12075a124e845c600d0cb2e3b`. Código ensayado
`07c28f68a705333141faa55802106e490aabfc47`. El commit documental posterior se
identifica con `git log -1 --diff-filter=A -- docs/experiments/PHASE_04_RESULTS.md`.
ASUS ROG Strix G16 G614PM, AMD Ryzen 9 8940HX, 32 procesadores lógicos, BIOS
G614PM.316, Windows 11 Pro 26300.10251 x64 en sesión interactiva estándar,
MSVC 19.44.35230, MSBuild 17.14.60, Windows SDK 10.0.26100.0 y CMake/CTest
3.31.6-msvc6. Ambos builds de la raíz, incluidos los experimentos, salieron 0.

| Configuración | Core portable (CTest) | Core Windows (CTest) | 01B | 03 |
|---|---:|---:|---:|---:|
| Windows Release | 10/10 | 4/4 | 10/10 aisladas | 4/4 |
| Windows Debug | 10/10 | 4/4 | 10/10 | 4/4 |
| Ubuntu 24.04.4 x86-64 bajo WSL, GCC 13.3.0 `-O2` | 10/10 ejecución directa | — | — | — |
| Fedora 45 nativo | NOT MEASURED | — | Histórica | Histórica |

La primera tanda combinada Release informó 28/28, pero los objetivos
históricos 01B usan `bin/` compartido por configuraciones y el build Debug
se había ejecutado después. Se conservó el original y se repitió **solo 01B
Release** en `out/core04-reg-release`. Core y 03 conservan rutas de salida
por configuración. WSL carece de CMake en la instalación disponible. El
primer intento falló en el paso de argumentos por PowerShell. Se ejecutó
el mismo conjunto portable con GCC y un script de shell, código 0. El
resultado WSL queda identificado como prueba adicional. [Originales y
SHA-256](evidence/04/README.md).

K07 inyectó ausencia `E_FAIL` y demora física simulada de 4,5 s. La demora
permitió F5 y culminó en cuarentena lógica a 2 s. El Inspector siguió operativo.
K12 cerró el Inspector mientras el STA simulado seguía ocupado, comprobó el
aviso con la ruta de recuperación, terminó únicamente el proceso lanzado por
el fixture (código 91), comprobó el Shell y la ventana sintética superviviente
y reinició en modo seguro. Los cierres convencionales probados salieron 0.
La simulación no prueba que Windows pueda cancelar una llamada COM nativa
indefinida. [Procedimiento para la G16](PHASE_04_MANUAL.md).

## Caracterización de recursos de la revisión original

Muestras de una sola instancia visible, iniciada sin tomar el foco en una
sesión activa. 1,8 s de estabilización y unos 12 s por muestra. Las lecturas de
CPU se normalizan por los 32 procesadores lógicos. Las muestras con eventos de
la sesión quedan identificadas. Memoria privada en MiB.

| Muestra | ms | MiB inicial → final | CPU del equipo | Eventos / revisiones de inventario |
|---|---:|---:|---:|---:|
| Release, batería | 12036 | 53,98 → 54,00 | 0,0365 % | 10 / 3 |
| Release, repetición 1 | 12023 | 54,56 → 54,78 | 0,0487 % | 5 / 4 |
| Release, repetición 2 | 12029 | 55,27 → 55,27 | 0 % a resolución del contador | 0 / 0 |
| Release, repetición 3 | 12027 | 55,56 → 55,56 | 0 % a resolución del contador | 0 / 0 |
| Debug, batería | 12037 | 55,72 → 55,72 | 0 % a resolución del contador | 0 / 0 |

Las cinco muestras registraron 385 handles, 13 objetos GDI, 36 USER y 18
hilos de proceso en ambos extremos. Los hilos que crea el código del producto
son el principal y el STA opcional. El origen de los hilos adicionales del
proceso queda sin clasificar.

Release midió 249–271 ms desde la construcción de la aplicación hasta la
interfaz propia y 308–332 ms hasta publicar el primer inventario en estas
muestras. El primer lanzamiento del bloque de integración dio 923 ms hasta
la sonda de controles y 1014 ms hasta que la sonda vio el inventario. Ambos
son tiempos de prueba, sin control de caché fría. La actualización del fixture
se observó a los 70 ms en Release y 54 ms en Debug, con muestreo por sonda.
Las últimas lecturas Release registraron 8,94–12,53 ms de reconciliación,
26,86–49,09 ms de trabajo STA y 0,78–9,81 ms de proyección/actualización de la
interfaz. Estos son costes de muestras, sin percentiles ni atribución aislada
a Diagnóstico. Cierre normal de las muestras de reposo 35–42 ms en Release y
36 ms en Debug. En los casos de trabajador lento se observó espera adicional
de 544 ms en Release y 2509 ms en Debug desde la orden de cierre.

Se mantienen D25 y D26. Las mediciones registran handles, degradación COM
y renovaciones lógicas en las pruebas dirigidas. Wakeups físicos, actividad
gráfica atribuible, coste aislado de auditoría, estabilidad larga y fugas
quedan sin dictamen. Los objetivos históricos de
[rendimiento](../PERFORMANCE.md) se conservan. [Trazas](evidence/04/README.md).

## Alcance y desviaciones documentados para la revisión original

- El registro grande, la cola y el buzón usan límites explícitos. La presentación
  es un panel Win32 de texto estructurado con selección local, accesibilidad
  del sistema y encabezado opcional acelerado. No expone HWND ni nombres o
  títulos de ventanas. El foco representa la ventana superior en primer plano.
- DPI efectivo del monitor mediante HWND propio invisible y temporal en PMv2.
  DPI de la ventana según su conciencia DPI. Se conserva la posibilidad de
  valor desconocido. Cambios físicos de topología pendientes.
- La política sintética sigue en 03. Las agrupaciones reales son parciales y
  solo representan GUID observados. Un fallo puede dejar pertenencia obsoleta,
  etiquetada separadamente del estado del inventario.
- Safe mode desactiva WinEvent, COM y D2D. Las actualizaciones manuales
  renuevan IDs cuando falta cobertura de ciclo de vida. La pantalla inicial
  funciona aun si la sesión impide publicar filas.
- En Release se observó D2D/DirectWrite y se verificó la exportación por el
  diálogo con el nombre por defecto. La sonda de nombre personalizado no se
  pudo confirmar. [Registro de la exportación](evidence/04/export-observed-Release.log).
- Pérdida silenciosa, reuso indistinguible y orden global de Windows quedan
  fuera de las garantías. D22, D44, C04 histórico, REVIEW general de G12 y los
  límites W02/W08 siguen vigentes.
- La ausencia de mutaciones externas se verificó en fuentes, contratos y
  llamadas. La tabla de imports Release incluye `TerminateProcess` del arranque
  y manejo de fallos de seguridad de MSVC. Se contrastó con
  `VC/Tools/MSVC/14.44.35207/crt/src/vcruntime/gs_report.c`,
  `__raise_securityfailure` (consulta 28-12-2026). La terminación de un hijo
  exacto está en el ejecutable de pruebas. La aplicación ofrece un aviso de
  salida pendiente y la ruta independiente del sistema.

## Revisión corregida · evidencia consolidada

| Revisión y procedencia | Resultado |
|---|---|
| `c263ff38ad52c4c12075a124e845c600d0cb2e3b` | Cierre de Fase 03 y base autorizada para Core. |
| `07c28f68a705333141faa55802106e490aabfc47` | Primera entrega ensayada. La matriz histórica, el problema de actividad e identidad y la salida WSL se conservan con esta revisión. |
| `8181c3ddfd2431d3209ffc22b931771688771da9` | Windows x64 Release **24/24** y Debug **24/24**, 16 casos de Core y 8 regresiones dirigidas por configuración. Release SHA-256 `66c7c0fb86c1324477b66a5ab84ac27bd0e04913cb174c8149bfafcaf2d3c383`. Recorrido físico del propietario **PASS WITH LIMITATIONS**. |
| `ea6b8140125ef2de41cccad8a199a42efc566d7c` | Revisión documental sobre el código corregido y HEAD comunicado de Fedora 45 nativo Release. **11/11 PASS** corroborados por el log recuperado. Renato comunicó 0 fallidas y 0,04 s de tiempo total real. También fue la base limpia local y remota verificada antes de esta consolidación. |

La secuencia dirigida de 24 eventos bajó de 8 a 0 lecturas completas,
subió de 0 a 8 incrementales, pasó de +208 a 0 en la generación de
identidad y de 24 a 8 publicaciones. Son resultados de esa secuencia.
El exportado físico corregido con 17 lecturas completas y ninguna incremental
refleja otra carga, sin desglose que permita atribuir sus causas. Las
muestras automatizadas de unos 12 s y el intento físico de reposo, perturbado
por las herramientas de captura, quedan como coberturas distintas. El
reposo físico controlado de 60 s queda **NOT MEASURED**.
[Ensayo dirigido](PHASE_04_EVENT_FOLLOWUP.md) · [Originales y huellas](evidence/04/README.md).

El relato físico cubre ciclo de vida sin F5, ventanas modales, propiedad,
Task View, monitores/DPI, teclado, uso ES/EN y Narrador, sesión/energía,
degradación, exportación y recuperación. En la secuencia #350 se conservó
la identidad y se observó el enmascaramiento con pertenencia y grupo GUID
desconocidos. En un arranque normal se observó una cuarentena espontánea
del STA con inventario vigente. La implementación asigna localmente el
HRESULT de cuarentena y conserva la duración del último resultado aplicado.
El registro distingue la continuidad del inventario de la cancelación
física y señala las rutas que comparten el mismo diagnóstico.
[Registro, transcripciones y revisión del código](PHASE_04_PHYSICAL_PORTABLE.md).

## Límites, riesgos y resultados abiertos

| Clase | Alcance para auditoría |
|---|---|
| Limitaciones históricas aceptadas | D22 restringe identidades e inventario a observación. D44 mantiene la barrera de Modern Standby para operar sobre ventanas reales. C04 histórico sigue FAIL. G12 conserva FAIL original, PASS dirigido y REVIEW general. D98–D102 conservan el alcance experimental de ADR 0006, la agrupación parcial W02, F5 tras suspensión en W08 y las limitaciones de Narrador, build, recursos y recuperación en 03. D46 corresponde solo a 01C. |
| Riesgos residuales de Core | Pérdida silenciosa, vidas breves, reciclaje indistinguible, incertidumbre de GUID y lecturas concurrentes. Trabajo COM síncrono puede retener el STA e impedir salida limpia. Cuarentena con diagnóstico agregado que no identifica disparador ni trabajo físico. Nivel 1, usuario estándar, Explorer y DWM activos, Windows como autoridad de escritorios reales y recuperación independiente. |
| NOT MEASURED | Bloqueo COM nativo indefinido y su salida limpia, frecuencia y causa de cuarentena, barrera de Modern Standby, reposo físico controlado de 60 s, recursos y estabilidad prolongados, fugas, wakeups, coste independiente del diagnóstico y actividad gráfica atribuible. Compatibilidad circunscrita a los entornos y rutas probados. |
| Sin especificar en la evidencia física | Necesidad de F5 tras suspensión, estado del proveedor después del último reinicio, métricas de transiciones y detalle de Narrador por lengua/control. Las tres capturas y el exportado se conservan aquí como transcripción de los datos suministrados. |
| Dictamen independiente | 5 PASS, 7 PASS WITH LIMITATIONS, 2 REVIEW y 0 FAIL. K09 y K14 conservan REVIEW y sus barreras. D79 y D103 orientan reutilización y pruebas proporcionales. |

ChatGPT verificó los resultados de los CTest publicados y las siete
huellas de las trazas versionadas en el expediente auditado. La custodia
de los originales locales y el SHA-256 de referencia del ejecutable Windows
conservan la procedencia registrada antes de la auditoría.
[Verificación y custodia](PHASE_04_CLOSURE.md#revisiones-y-verificación).

**PHASE 04 — ACCEPTED WITH LIMITATIONS.** D22 y D44 permanecen vigentes.
Fase 05 y posteriores permanecen sin autorización.
[Cierre formal](PHASE_04_CLOSURE.md) · [Matriz definitiva e histórica](PHASE_04_VALIDATION.md) ·
[Handoff](GWinNOME-FASE-04-HANDOFF.md).
