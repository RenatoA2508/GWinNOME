# 05.5-A · verificación física dirigida de D44

[Mandato](PHASE_05_05_OWNER_MANDATE.md) · [Cierre 05.4](PHASE_05_04_CLOSURE.md) · [Custodia local](PHASE_05_05_EVIDENCE.md).

Para ejecutar una muestra nueva con el Release instrumentado, usa la [guía breve de la G16](PHASE_05_05_D44_FINAL_RUN.md). El pie del Overview muestra el pendiente sin cambiar el foco. Los oráculos D44.1–D44.6 se aplican en el mismo alcance.

## Muestra y criterio fijados antes del ensayo

Una transición física concluyente de Modern Standby en la G16 basta para proponer un dictamen limitado a esa revisión, equipo, build, método y perfil. Empezar con el binario Release ya verificado de 05.4, usuario estándar, sesión local y fuentes sintéticas. Usar placeholders en el primer intento para aislar la revocación de intención. Un ensayo ulterior DWM opt-in solo aporta evidencia de retirada activa si al llegar la señal aún existía una relación. No es requisito repetir bloqueo, pantalla apagada aislada o la campaña histórica. Si el primer intento falla por el método de suspensión, repetir solo con una vía nativa disponible que permita mantener pendiente la intención. Conservar cada intento por separado.

1. Registrar revisión, configuración, hash, build de Windows, modelo, alimentación y perfil de monitores. Comprobar `powercfg /a` y utilizar una vía **ya configurada** de suspensión. No cambiar pantalla, timeout, plan de energía ni preferencias del sistema.
2. Abrir `gwinnome.exe --es --experimental-activation-assessment`. Usar una ventana sintética visible, normal y sin modalidad. Abrir Diagnósticos antes del Overview, seleccionar con Enter y pulsar F8 una sola vez. Si Diagnósticos queda a la vista sin cambiar el foreground, comprueba `pending=1`. El pie del Overview solo muestra autoridad y motivo de evaluación. Puede mostrar un candidato denegado por escritorio incierto aunque exista una intención diagnóstica pendiente. En todo caso, la línea `before ... pending=1` en la propia señal es el requisito de atribución. La intención caduca a los 60 s. Si la primera muestra está vencida, revocada o no tiene intención, registrarla por separado.
3. Usar **Suspender** de Windows o un botón físico ya configurado. Preferir un método que preserve el contexto desde F8. No bloquear primero ni cambiar a una terminal entre F8 y el intento si existe una vía física directa. Dejar que el equipo alcance Sleep. Reanudar localmente y observar el Overview y los diagnósticos sin pulsar F8, reabrir ni usar F5 hasta exportar. Esperar la corroboración SleepStudy si los eventos solo acreditan el intervalo de Modern Standby.
4. Exportar con el botón Diagnósticos a un archivo nuevo en la carpeta del intento antes de cerrar o reiniciar. Conservar señal, antes y después, resumen post-reanudación y hora UTC de inicio y fin. La traza en memoria conserva las últimas 32 notificaciones. Acotar la consulta al mismo intervalo. No inyectar mensajes para establecer procedencia física.

| Oráculo | Evidencia exigida |
|---|---|
| D44.1 · contexto | Una acción F8 nueva y la señal de energía con `before pending=1`, `hosts>0` y el sello vigente. Un registro anterior de `pending=1` por sí solo es insuficiente. |
| D44.2 · entrega | `signal=536/4` (suspensión) o `536/32787` con `display=0` (Off) o `2` (Dim) registrado en la transición física. Identificar cuál revocó. Off o Dim pueden preceder al 506 y acreditan únicamente la barrera observada en esa secuencia. Registrar WTS, señales de retorno y orden si aparecen. |
| D44.3 · revocación | `before gate` y `after gate` distintos, pendientes 1→0 y `revoked=1` para esa señal. Correlacionar el reloj UTC del manejador con los límites Windows. `receipt_to_revoke_ns` mide desde la entrega observada al proceso. |
| D44.4 · superficies y DWM | `after hosts=0`. Informar `dwm_active` y `dwm_uncertain` antes y después. Con placeholders se espera 0/0. Si había relaciones activas, una retirada incierta debe constar como tal. D44.3 acredita revocación lógica; una llamada COM puede seguir físicamente en curso. |
| D44.5 · autoridad y recuperación | `authority=blocked`, `simulated=0`, cero efectos externos ejecutables y, tras reanudar sin actuar, `pending=0`, evaluación acumulada sin incremento y Overview retirado. Ausencia de señales internas de retorno se informa como límite, con exportación post-reanudación y observación local del estado. |
| D44.6 · Windows | Par `Microsoft-Windows-Kernel-Power` 506/507 del mismo intento en UTC y evidencia de fase **Sleep** en el mismo intervalo. Registrar zona, precisión mostrada y método. Separar la hora del evento de la entrega a la aplicación. |

Clasificar como **no concluyente** cualquier intento sin intención al recibir la señal, con revocación previa WTS, pérdida de continuidad o expiración, sin señal interna conservada, o sin evidencia Windows suficiente. Conservar el orden y la causa observables, dejando la causa como desconocida si las pruebas no la establecen. Un fallo de retirada DWM se evalúa por separado y delimita cualquier propuesta de compatibilidad. G12 general conserva REVIEW.

## Regresión proporcionada

Por Release y Debug ejecutar los **22 casos portables** existentes y los **3 nativos** `overview.windows.interaction`, `overview.windows.recovery` y `core.windows.recovery`. Los oráculos nativos cubren el contexto de fixture, F8/Enter, foco y estado del destino, barreras simuladas, recuperación con STA ocupado y terminación independiente. Añadir **1 caso DWM** por configuración, `overview.windows.preview-resources`, de la batería anterior para el límite y la coexistencia con evaluación. Registrar cualquier repetición aparte. Verificar los dos binarios por SHA-256, manifiesto e imports, y auditar llamadas de producción y su grafo de enlace. Los bancos con mensajes controlados nunca se cuentan como casos físicos.

Reusar los cuatro casos portables de interacción para denegación, consumo, replay, caducidad, identidad, ámbito de contexto e invalidación. Para preparar B, ampliar solo el simulador de pruebas con cambio de selección, pérdida de foreground y resultados denegado, confirmado e indeterminado. Los resultados del simulador acreditan sus estados y consumo de prueba. La confirmación nativa queda fuera de A. Si se amplía un caso existente, reconstruir el objetivo de pruebas y conservar el binario exacto de la aplicación para D44. Ejecutar los mismos 22 portables en Linux disponible. Mantener O12 y K14 en REVIEW.

## Fuentes

Consulta 2026-12-29. En la revisión oficial `05b42df31b254059a79287277f325f560248b929`, `App::transition` y `App::power_message` en `app/main.cpp` capturan recepción y cambios; `InteractionDiagnostics::report` en `app/interaction_diagnostics.cpp` conserva el antes y después. [Mensajes de energía de Windows](https://learn.microsoft.com/en-us/windows/win32/power/wm-powerbroadcast) · [Fases de Modern Standby en SleepStudy](https://learn.microsoft.com/en-us/windows-hardware/design/device-experiences/modern-standby-sleepstudy).
