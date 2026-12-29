# Fase 04 · implementación y resultados disponibles

GWinNOME Core inicia como aplicación convencional y publica un inventario de
ventanas, monitores, capacidades y diagnóstico en un Inspector ES/EN. El
proveedor público de escritorios dio un resultado **parcial** en Release y
Debug. Un fallo, una demora o una revocación de ese proveedor dejan disponible
el inventario principal. [Diseño](PHASE_04_DESIGN.md) · [Matriz K01–K14](PHASE_04_VALIDATION.md).

## Revisión, entorno y resultados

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

## Caracterización de recursos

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

## Restricciones y desviaciones de detalle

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

Quedan para Renato y la auditoría los pasos físicos de sesión, Task View,
Narrador, hotplug, exportación con nombre personalizado y acceso a Windows durante la
recuperación, además de Fedora 45 nativo. El binario Release está listo para
el recorrido. [Ejecución](../WINDOWS_DEVELOPMENT.md#fase-04--gwinnome-core) ·
[Handoff y gate posterior](GWinNOME-FASE-04-HANDOFF.md).
