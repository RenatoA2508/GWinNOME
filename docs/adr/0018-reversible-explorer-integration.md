# ADR 0018 · Reversible Explorer Integration

**Status:** Accepted · exclusivamente para la arquitectura experimental validada en 01D y sus limitaciones, 2026-12-27.

## Contexto y decisión experimental

[D49–D58](../experiments/PHASE_01D_OWNER_APPROVAL.md) permiten probar una AppBar superior de 32 DIP en la pantalla principal. El panel ordinario es el punto de entrada y la alternativa cuando falla la negociación. La utilidad propuesta se comprueba con una demo maximizada, área útil por monitor y pantalla completa. Solo el propietario puede aceptar la fase.

Un hilo dedicado crea y bombea el HWND superior. Una llamada al Shell puede bloquearse y su vencimiento externo no la cancela. El panel usa un buzón de un comando con prioridad de salida, un número de operación y un evento separado de retirada. El propietario serializa llamadas y observa también la muerte del proceso Shell por handle. El proceso de verificación toma dos muestras de todos los monitores para comparar la baja. Las pruebas que matan un proceso están limitadas al hijo creado por el observador.

## Alternativas y consecuencias

Un panel flotante es reversible y sigue siendo el respaldo, pero carece de reserva útil. Ejecutar SHAppBarMessage en la interfaz compromete el acceso al panel ante una espera. Un servicio o guardián residente añade otro ciclo de vida. Escribir directamente el área útil perdería la negociación con otras barras. El registro previo implica E/S síncrona acotada en tamaño y dependiente del almacenamiento. El escritor único conserva la propiedad conocida hasta la retirada o pérdida corroborada del Shell. Una colisión o un cambio externo bloquea una nueva alta sobre base dudosa.

La implementación limita la topología a ocho monitores, exige coincidencia exacta y hace como máximo una negociación de reposición después de verificar la nueva base. Los únicos temporizadores de reconciliación corresponden a sustitución de Shell en curso. La franja cede su orden Z ante ABN_FULLSCREENAPP. Modern Standby conserva el límite D44.

## Evidencia y pendientes

[Protocolo](../experiments/PHASE_01D_TEST_PROTOCOL.md) · [Resultados y límites](../experiments/PHASE_01D_RESULTS.md) · [Guía de rescate](../experiments/PHASE_01D_WINDOWS.md). Renato aceptó el alcance probado en cuenta estándar desechable, con los límites de sesión y energía, instrumentación de pantalla completa, compatibilidad y estabilidad prolongada. La recuperación ante bloqueo del propietario requirió terminar el hijo experimental tras el timeout. Los ADR generales 0007, 0008 y 0015 siguen Proposed. [Validación final](../experiments/PHASE_01D_FINAL_VALIDATION.md) · [Cierre formal](../experiments/PHASE_01D_CLOSURE.md).

[Phase 02 closure](../experiments/PHASE_02_CLOSURE.md#orientaciones-experimentales-y-estado-de-adr) records the experimental findings and confirms the status and scope of this ADR.
