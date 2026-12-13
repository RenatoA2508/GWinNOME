# 01C · Protocolo previo de calificación

[D37](PHASE_01C_OWNER_APPROVAL.md) · 13 de diciembre de 2026. Una compilación y ejecución pertinente en Windows x64 Release y Debug, una portable Fedora 44 nativa cuando esté disponible. Limitar destinos y CTest a 01C. C04 entre procesos y los 30 ciclos C06 en Release una sola vez. Conservar fallos, interrupciones y repeticiones motivadas por correcciones. Sin ensayos de fases anteriores.

| Caso | Acción y oráculo |
|---|---|
| C01 | Validar asociaciones válidas, inválidas, prohibidas, duplicadas, deshabilitadas y modo seguro. Sin persistencia, corrupción de archivo no aplica. Mantener acceso local. |
| C02 | Comprobar correspondencia, visibilidad, navegación, confirmación, cancelación, contexto y rechazo de comandos desconocidos. Solo estado propio. |
| C03 | Repetición, duplicados, reconfiguración efectiva y fallida, generaciones, entrega tardía de ID retirado. Ninguna acción indebida. Distinguir simulación de tecla sostenida real. |
| C04 | Duplicado interno y colisión real con otro proceso temporal. Alta parcial, alternativa local, conservación anterior, recuperación tras liberar y fallo al recuperar. Mostrar conflicto. |
| C05 | Datos sintéticos. Inicio, ruido, ambigüedad, eje, progreso acotado, inversión, cancelación, pérdida de contexto, evento tardío y doble fin. Solo una acción por gesto válido. |
| C06 | 30 ciclos nativos de alta y baja, recursos antes y después. Alta parcial, indisponibilidad opcional, suscripción y revocación si procede, suspensión, generaciones, salida y limpieza ante error. Cero registros propios al cierre. |
| C07 | 10 aperturas desde el panel y 10 desde otra aplicación repartidas entre editor, navegador y terminal. Por intento anotar recepción única, ejecución, visibilidad, foco o alternativa, ocultación y escritura normal. Incluir pulsación mantenida. |
| C08 | Probar físicamente Super, Inicio, Alt+Tab, Win+Tab, escritura inocua, combinaciones habituales y libres durante y tras desactivar. Sin interferencia. |
| C09 | Identificar dispositivo, controlador y ruta. Cinco intentos por dirección evaluada, arriba, abajo, izquierda y derecha. Con foco observar progreso, inversión, cancelación, pérdida de foco y desactivación. Agrupar control en segundo plano y atajo nativo, cinco hacia arriba si disponible. Registrar contexto, eventos, comando, efecto propio y nativo. Ausencia directa en segundo plano esperada. Guardar antes y confirmar restauración manual. |
| C10 | Tab, flechas, Enter, Escape, foco visible, controles esenciales sin touchpad, etiquetas ES/EN y Narrador. Separar lectura espontánea y navegación explícita. Sin certificación integral. |
| C11 | Un bloqueo/desbloqueo y una suspensión/reanudación por el propietario. Suspensión manual persistente y reactivación explícita, cierre normal, dos terminaciones forzadas con relanzamiento. Verificar altas reales después y escritorio nativo. Una salida abrupta no demuestra ejecución de destructores. |
| C12 | Una muestra del laboratorio Release tras 30 s de estabilización y 120 s de reposo. Reutilizar C06 y C07. Separar observador y aplicación. |

## Medición

CPU media = 100 × incremento de segundos CPU del proceso / segundos reales / procesadores lógicos disponibles. Objetivo ≤0,1 % de la máquina. Registrar al inicio y final working set total (incluye páginas compartidas), working set privado (residente, ≤20 MiB si fiable), private bytes (compromiso, ≤32 MiB), handles e hilos. Conservar registros, suscripciones, recibidos, ejecutados, duplicados, rechazados y errores. Los extremos y 30 ciclos no descartan fugas.

QPC y frecuencia del equipo. T0 al recibir el mensaje o evento, T1 al validar y producir la intención, T2 al aplicar el estado propio. Medir T2−T0 antes de pintar o exportar. Separar progreso de confirmación. Informar n, máximo y rango más próximo ordenado (índice desde 1 = techo de p × n), p95 ≤10 ms y p99 ≤25 ms. Colas inciertas con pocas muestras. Excluye entrada física previa y presentación. No repetir para mejorar cifras ni descartar extremos. Investigar desviaciones y separar diagnóstico y actividad externa. Indicadores de revisión experimental.

## Dictamen y custodia

PASS, PASS WITH LIMITATIONS, FAIL, NOT MEASURED o NOT APPLICABLE por criterio. NOT OBSERVED solo como observación humana. Conservar bajo out revisión, SHA-256, entorno, fecha, configuración, caso, repetición, expectativa, resultado, fuente y límites. No exportar contenido, teclas, identificadores personales ni capturas. Revisar derivados antes de incorporarlos.

Interrumpir y recuperar ante pérdida de entrada o interferencia. Bloquean aceptación la pérdida, interferencia persistente, escritorio irrecuperable, imposibilidad de salir, acciones antiguas, duplicación indebida, actuaciones externas, captura sensible, registros pendientes al cierre normal, cambios no autorizados, restauración fallida o cruce de privilegios, escritorio o sesión. Tolerancia cero. Restricciones de foco, hardware, SDK, Super, gestos, colisiones controladas, cobertura parcial y desviaciones justificadas requieren revisión del propietario. Sin camino físico de gestos probado, pedir resolución expresa antes de recomendar cierre. Aceptación siempre separada.
