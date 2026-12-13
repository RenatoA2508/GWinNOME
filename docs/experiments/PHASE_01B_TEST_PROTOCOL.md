# 01B · Protocolo B01–B18 fijado antes de las pruebas

[Resultados](PHASE_01B_RESULTS.md) · [Mandato D10](PHASE_01B_OWNER_APPROVAL.md) · [Contratos](PHASE_01B_WINDOW_EVENTS.md) · [Método general](../PERFORMANCE.md)

## Condiciones e instrumentos

Windows 11 x64 interactivo, sesión local sin elevar. Registrar commit, SHA-256, build/UBR, CPU e hilos lógicos, RAM libre, GPU y drivers, pantallas/DPI, alimentación, actividad y versiones. MSVC x64, SDK 26100, Debug y Release para CTest, solo Release para medir. Sin cambios de configuración. Una instancia del fixture por ensayo. Detener ante bloqueo, presión de memoria (menos de 2 GiB libres), problemas de escritorio o solicitud del operador. No cerrar procesos ajenos.

A reactivo sin temporizador de salud. B añade una enumeración cada 5 s (configurable, compromiso experimental entre recuperación silenciosa y 0,2 despertares programados/s). Cola ordinaria 1024. En cada caso determinista una ejecución por configuración con reloj y proveedor inyectados. Salvo indicación distinta repetir cada secuencia manual tres veces por modo, con 1 s entre pasos. Comparar la última publicación antes del cambio, la primera posterior y la primera auditoría a partir de 500 ms sin más cambios de esa fuente. Tomar también control tras 6 s para pérdida silenciosa. Si hay otra operación antes, marcar intervalo no evaluable. El auditor de ensayo enumera aparte cada 250 ms y nunca actualiza el registro. Desactivarlo al medir recursos. Registrar por separado diferencias de otras ventanas, inestabilidad y campos desconocidos. No inferir igualdad a partir de dos lecturas fallidas.

Conservar CSV por ejecución de operaciones y lecturas propias (F), eventos y publicaciones con identidad local (E), auditoría independiente (V), muestras por rol (R), transcripción de CTest (T), observaciones manuales por índice sin títulos (M) y manifiesto. No enviar trazas crudas. Inyección, Windows automatizado y validación humana se califican por separado. En los casos manuales usar el fixture mixto y el monitor. Para B02–B07, B09 y B10 repetir además una vez en Explorador, Bloc de notas, Configuración, Terminal, navegador disponible y Administrador de tareas sin elevar. El operador abre instancias de prueba sin datos, alterna, minimiza, maximiza, restaura, mueve y cierra únicamente las que abrió sin datos sin guardar. Anotar operaciones no disponibles o delegadas a instancia existente.

| ID | Secuencia, referencia y criterio | Evidencia |
|---|---|---|
| B01 | Iniciar fixture antes del monitor y en orden inverso. Crear durante lectura inyectada. Tras estabilizar, mismo inventario sin duplicados. | F E V T M |
| B02 | Abrir lote normal con observador iniciado. Cada alta confirmada aparece una vez. | F E V M |
| B03 | Cerrar lote, esperar 1 s. Ausencia en ambas lecturas y token retirado. | F E V T M |
| B04 | Minimizar y restaurar fuente normal. Mantener instancia, comparar IsIconic y placement. | F E V T M |
| B05 | Maximizar y restaurar. Comparar IsZoomed y rectángulo sin cambiar identidad. | F E V T M |
| B06 | Alternar foco fuente, monitor, otra fuente y monitor con Alt+Tab. Verificar foreground propio y transitorio NULL inyectado. | E V T M |
| B07 | Ocultar y mostrar la fuente. La fila permanece con visibilidad correcta. | F E V T M |
| B08 | Inyectar cloak APP, SHELL, INHERITED, fallo y cero. Contrastar transiciones naturales si se observan, sin forzarlas en ventanas externas ni cambiar de escritorio. | E V T M |
| B09 | Mover y redimensionar, después ráfaga. Comparar rectángulo final y límites de agrupación. | F E V T M |
| B10 | Abrir mezcla con estática, oculta, minimizada, maximizada, propietario, diálogo y herramienta. Comparar relación y exclusión separadas del inventario. | F E V M |
| B11 | Una serie de 1000 pares crear/destruir propios y otra inyectada con HWND y huella idénticos. Variar un campo por vez. Rechazar token viejo. | F E V T R |
| B12 | Entregar dos altas, geometría, baja antigua tras recrear y show/hide invertidos. Descartar respuesta asíncrona antigua. | T |
| B13 | Omitir cambio de geometría y toda una recreación en replay. A conserva desvío hasta otra señal, B detecta el cambio observable a 5 s. Registrar el caso imposible. | T |
| B14 | Cola 1, ráfaga de movimientos de 20 fuentes, cinco lanzamientos por modo. Repetir overflow durante lectura inyectada. Medir desde última confirmación de ráfaga a primera publicación coincidente posterior con pérdida procesada, verificada a 500 ms. Sin overflow real, caso no medido. | F E V T |
| B15 | Aplicar la matriz y estadística siguientes. | F E R |
| B16 | Una sesión continua de 7200 s con 20 fuentes, modo B, actividad acotada, muestreo cada 5 s. Comparar extremos y medianas por cuartos, registrar pausas, errores y tendencia. | F E R M |
| B17 | Inyectar arranque fallido, acceso denegado, consulta parcial, enumeración fallida y no convergencia. Verificar desconocido, reintentos acotados y recuperación con lectura posterior. | T E |
| B18 | Cerrar normalmente, comprobar deuda cero. Terminar solo el observador recién creado por el ensayo y relanzar con las mismas fuentes. Verificar escritorio y nueva sesión. Simular cambio de sesión durante lectura. | E V T M |

## Carga y umbrales invariables

- Comparación inicial automatizada con N = 1, 5, 10, 20 (normal), 50 y 100 (estrés si es seguro). Cinco procesos independientes por celda, alternar orden de stock con fixture, A y B. En cada corrida usar idénticas ventanas estáticas sin activar, estabilizar 2 s, reposo 6 s, actividad 6 s a una operación de geometría cada 100 ms rotando fuentes, ráfaga de 10 vueltas sin pausa, reposo final de al menos 1 s. Registrar desviaciones de temporizador y muestras por segundo. Excluir arranque y ráfaga del cálculo de latencia normal. La serie corta caracteriza el PoC. Para calificar reposo prolongado repetir a N=20 con 120 s de estabilización y 300 s de reposo, cinco pares según PERFORMANCE. Separar la pasada con auditoría.
- R por proceso (observador, fixture, recolector) con tiempo CPU acumulado, core-ms/s = delta CPU ms / segundos reales, % máquina = core-ms/s / (10 × procesadores lógicos), working set, privado residente, compromiso privado en MiB, handles, hilos y wakeups si se dispone de traza autorizada. Reportar media temporal de CPU y picos de memoria, mediana y rango entre ejecuciones. Anotar muestras perdidas. Objetivos del observador en reposo ≤0,1 % normalizado, ≤20 MiB privados residentes y ≤32 MiB de compromiso privado. Examinar plateau en 1000 ciclos y dos horas.
- T0 solicitud antes de la llamada y confirmación tras readback, T1 entrada de callback, T2 comienzo del lote, T3 publicación. QPC en ticks, ms por 1000/frecuencia. Correlacionar primer LOCATIONCHANGE por fuente sintética desde solicitud hasta siguiente solicitud, con geometría publicada coincidente. Usar T0 solicitud como origen, conservar confirmación aparte. Reportar T1−T0, T2−T1, T3−T2, T3−T1 y T3−T0 con n, p50/p95/p99 de rango superior y máximo. Conservar primera y última recepción agrupada y contar extras, descartes, no confirmadas y sin pareja. T3−T1 normal p95 ≤50 ms, p99 ≤100 ms. No mide latencia visual.
- Convergencia B14 ≤500 ms. Cero divergencias residuales observables, instancias activas duplicadas, transferencias indebidas, referencias obsoletas aceptadas, hooks pendientes en cierre normal y fallos inesperados del observador. Reportar desconocidos aparte. Ausente nunca equivale a cero. Solo el propietario puede revisar objetivos o aceptar la fase.

## Ejecución y refinamiento del instrumento

[Comandos por caso y modo](../WINDOWS_DEVELOPMENT.md) · [Formatos y custodia](evidence/01b/README.md). El primer ciclo B11 inmediato se conserva como caso de vida breve. Se añade una segunda serie con 25 ms entre alta y baja y 10 ms hasta la siguiente alta para medir la cobertura de publicación. Permanecen los 1000 ciclos y los umbrales originales. Las marcas de tiempo reales prevalecen sobre la cadencia solicitada.

[Extensión R2](PHASE_01B_R2_TEST_PROTOCOL.md) bajo D13–D19. Se conserva este protocolo histórico.
