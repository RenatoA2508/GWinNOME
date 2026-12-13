# Evidencia de Window Events and State

[Protocolo](../../PHASE_01B_TEST_PROTOCOL.md) · [Ejecución](../../../WINDOWS_DEVELOPMENT.md) · [Diseño](../../PHASE_01B_WINDOW_EVENTS.md)

## Custodia local

Cada serie automatizada queda en una carpeta nueva bajo `out/01b-trials`. La raíz de cada ejecución es N-modo-repetición. Stock mantiene las mismas fuentes sin observador. El prefijo A identifica modo reactivo y B incluye salud cada cinco segundos. Conservar también la salida y código de proceso, ambos `Testing/Temporary/LastTest.log`, las carpetas `state-tests` por configuración y `manual.csv`. En pruebas manuales añadir versión de Windows y UBR, Git, SHA-256 de binarios, modo, esquema de alimentación, pantallas, DPI, refresco y limitaciones de cada serie. No guardar capturas ni contenido personal. Las rutas de equipo en registros de compilación se quedan fuera del repositorio.

| Archivo por serie o prefijo | Qué conserva y cómo leerlo |
|---|---|
| manifest.json y complete.txt | Revisión, hashes, entorno y finalización del lanzador. Sin marcador final, tratar como incompleta. No equiparar fin de ejecución a aceptación. |
| .fixture.csv | T0 request y confirm en ticks QPC, hz, etiqueta del ensayo, acción, readback, visible, show, ownerTag y rectángulo. Confirm es fin del intento si ok=0. Las marcas ready, idleStart, activeStart, burstStart, burstEnd y minute no son operaciones. |
| .csv | Publicaciones, sesión, filas, desconocidos, denegaciones de identidad, cola, pérdidas detectadas, overflow por lote, resincronizaciones, lecturas degradadas, diferencias con el mismo proveedor, deuda de hooks y WTS. stop corresponde al cierre, no es una nueva publicación. ownForeground indica foco propio cuando se pudo identificar. |
| .csv.events.csv | Secuencia inicial de recepción filtrada, Kind (orden de state.hpp desde cero), tag de la fila al publicar o 0 si no se puede asociar, multiplicidad, T1 inicial y final, T2 y T3 del lote, versión y validez. Un evento de baja no identifica por sí solo la instancia retirada. |
| .csv.states.csv | Una fila por etiqueta sintética publicada y versión, instancia, generación, visible, estado (normal 0, minimizada 1, maximizada 2), máscara de cloak, primer plano, propietario, Reason y rectángulo. ID 0 sin identidad fiable. |
| .csv.audit.csv | Segunda enumeración sin filtro de elegibilidad. missing y extra frente al registro, different para atributos y foco, unknown para comparaciones incompletas. Columnas synthetic limitadas a fuentes marcadas. Probe opcional por ventana preexistente (0 ausente, 1 incierta, 2 coincide, 3 difiere). |
| .resources.csv | QPC, rol, tiempo de CPU acumulado en unidades de 100 ns, working set, residente y compromiso privados en bytes, handles, hilos y errores. system registra tiempo ocupado de máquina. No hay estimación de wakeups a partir de eventos. |
| apps.csv | Resumen de las sondas pasivas de aplicaciones autorizadas. Una fila vacía significa que no hubo destino, sin certificar que la aplicación falte del equipo. |
| runs.csv, usage.csv, latency.csv y pairs.csv | Derivados por ejecución del lector. CPU en porcentaje de máquina y core-ms/s, picos en bytes, latencias en ms. Punto decimal. Las dos últimas tablas se generan cuando hay parejas. |

El lector selecciona muestras dentro de cada tramo, calcula CPU entre extremos y marca como ausente una duración sin dos puntos. burstBracket incluye los bordes de muestreo y puede contener reposo o actividad adyacente. El script cuenta controles de auditoría con alguna diferencia, incluidos transitorios. Inspeccionar sus tiempos y el estado por versión antes de declarar residuales. La suma de eventos no recupera descartes invisibles al callback. Las identidades no observables se mantienen aparte. En pruebas por ciclos comparar tags únicos confirmados, publicados y retirados.

## Entrega

Al propietario se le entregan solo resúmenes revisados, hashes, entorno anonimizado, códigos de error y notas de pasos manuales. Conservar originales localmente hasta su revisión. No añadir registros crudos, ETL, nombres de usuario, rutas locales, HWND, PID/TID, marcas de nacimiento de procesos, títulos, capturas o contenido a Git. Un push requiere permiso independiente.

## Derivados revisados del 12–13 de diciembre de 2026

[Resultados](../../PHASE_01B_RESULTS.md) · [123 ejecuciones](runs.csv) · [Distribuciones](latency.csv) · [Eventos con y sin etiqueta](all-events.csv) · [Latencia interna individual](internal-by-run.csv) · [Recursos](resources.csv) · [Estabilidad](plateau.csv) · [Manifiestos](manifests.csv).

Series finales locales en `out/01b-trials` con prefijos Lifecycle-24b2, Overflow-6e29, Cycles-203f, Matrix-35d0, Idle-6fb3 y Soak-1e91. Revisión `5470d7d3ea7afe8a127585c973e2e6788d7e72bc`. No mezclar con las series iniciales Lifecycle-9861, Overflow-4bd2, Cycles-cb97 y Matrix-ac19. La sonda pasiva está en Apps-ce5f. Las trazas del monitor están en `out/monitor-en.csv`, `out/monitor-es.csv` y `out/focus-check.csv` con sus archivos asociados.

| Componente final | SHA-256 |
|---|---|
| gwin-window-observer.exe | 79F0D5F7EAABE6BA858BD6D2FA4B065FF9558D017061403E74580E6CB846CBC2 |
| gwin-window-fixture.exe | 1CE1EAAF50624B701AA879F11E2A06C84198B8139773FADBAE7C706C956D117B |
| Measure-GWinNOME01B.ps1 | 3C2011A44190F35432EB13597AD20E997697F3CF479E72576409A7F9A1F59D73 |

Para reproducir el digest de cada carpeta, excluir runs.csv, usage.csv, pairs.csv y latency.csv. Ordenar por nombre de archivo ordinal, concatenar por archivo el nombre base con extensión en UTF-8, un byte nulo y los 32 bytes del SHA-256 del contenido original. Calcular SHA-256 de esa concatenación. Incluye manifest.json y complete.txt.

Para recalcular, aplicar el lector de PowerShell a cada carpeta completa. El control independiente local usó también Python 3.14 con biblioteca estándar para agrupar estos derivados. Ningún binario, compilación ni lanzador requiere Python.

- Unir runs.csv de cada carpeta añadiendo trial. Para Matrix e Idle agrupar pairs.csv por tamaño y modo. Ordenar cada métrica y tomar las posiciones de base uno ceil(n × p), más el máximo. internal-by-run extrae la métrica internal de latency.csv por lanzamiento.
- Para all-events.csv a N=20 agrupar por serie y modo todas las filas de eventos con activeStart.request ≤ t1 < burstStart.request. Sumar count para el total recibido. Contar filas degradadas por separado. Aplicar el mismo rango superior a T3−T1 en ms por fila válida, usando el primer callback de cada grupo.
- Agrupar usage.csv por serie, tamaño, modo, tramo y rol. Sumar muestras y contar ejecuciones con CPU calculable. Reportar mínimos, medianas y máximos de CPU, mediana de core-ms/s y máximos de memoria y recursos. Los campos vacíos no participan.
- Para plateau ordenar por recepción las filas observer de resources del fixture de ciclos y estabilidad, cortar en índices floor(n × i / 4) para i de 0 a 4 y obtener medianas. Para Soak tomar la última publicación hasta confirm + hz/2 por movimiento y comparar su fila con readback. Para Lifecycle tomar la primera auditoría a partir de ese instante. Para identificar cambios de token agrupar por tag dentro de cada ejecución, comparar instancias sucesivas y cruzar CREATE por versión y tag.
