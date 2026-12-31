# Recorrido de Renato · G16

Para retomar la prueba después del hallazgo de actividad e identidad, usa el
[recorrido dirigido y el binario corregido](PHASE_04_EVENT_FOLLOWUP.md#protocolo-del-recorrido-dirigido-en-la-g16).
La secuencia de esta página conserva el alcance del recorrido completo.

Realizar en una sesión estándar y con trabajo guardado. Registra revisión,
configuración, build, pasos observados y anomalías en términos de estados y
contadores. Usa aplicaciones de prueba sin documentos personales. Instrucciones
de compilación en [Windows](../WINDOWS_DEVELOPMENT.md#fase-04--gwinnome-core).

1. Ejecuta `./out/core04/app/Release/gwinnome.exe --es`. Abre Diagnóstico y
   anota revisión, PID de la instancia y estado del STA. Abre Ventanas.
2. Abre y cierra una aplicación común o el fixture sintético de 03.
   Comprueba alta y baja. Cerca del cambio pulsa F5 si observas incertidumbre.
3. Minimiza, restaura, maximiza y cambia el foco mediante Windows. Verifica
   estado y foco en el Inspector. El foco observado puede cambiar mientras
   vuelves a mirar el Inspector. Usa una segunda pantalla si está disponible.
4. Ejecuta `./out/core04/experiments/03/Release/gwin-workspace-explorer.exe --fixture`
   y abre el diálogo de prueba. Comprueba las filas de propietario, clase de
   diálogo y propietaria deshabilitada. Cierra el fixture convencionalmente.
5. Cambia de escritorio con **Win+Tab**, usando el fixture en ambos escritorios
   de prueba. Comprueba pertenencia observada y agrupación parcial. Confirma al
   menos una fila pertinente. Anota los casos de GUID ausente o discrepancia.
6. Mueve el Inspector entre pantallas y, si puedes, desconecta y reconecta una.
   Registra recuento, principal, coordenadas, área útil, DPI y generación.
7. Usa Tab y Mayús+Tab, activa los botones con Espacio y recorre la salida
   de texto con flechas/Page Up/Page Down. Prueba F5. Cambia a English, vuelve
   a Español y comprueba foco y lectura con Narrador en ambos idiomas.
8. Bloquea y desbloquea manualmente. Revisa generación y readmisión del
   inventario. Registra lo observado, incluida cualquier necesidad de F5.
9. Suspende y reanuda manualmente cuando te convenga. Anota si el inventario
   se revalida solo y prueba F5 si procede. G12 general conserva REVIEW.
10. En una instancia nueva, usa `--simulate-workspace-unavailable` y, opcionalmente,
    `--simulate-renderer-failure`. Comprueba inventario y controles funcionales.
11. Pulsa Escape dentro del Inspector y repite con la X o el botón Salir.
12. En una instancia desechable, toma el PID de Diagnóstico y sigue la recuperación
    independiente. Comprueba acceso a Windows mediante Win+E tras terminarla.
    Relanza con `--safe-mode --es`, actualiza y cierra.

## Recuperación independiente

Usa **Ctrl+Mayús+Esc → Detalles** en Windows. Identifica inequívocamente
`gwinnome.exe` mediante el PID anotado y el directorio de `gwinnome.exe` si hay
varias instancias. Si persiste el bloqueo, finaliza solo esa instancia. Esto
es terminación de emergencia. A continuación abre el binario con
`--safe-mode --es` desde PowerShell estándar. En la ruta simulada lenta
el STA vuelve por sí mismo tras un retraso finito. En un bloqueo nativo puede
no volver. El Inspector mantiene mensaje de salida pendiente y muestra el PID
cuando la espera supera 800 ms. Finaliza tus fixtures mediante sus propios
controles. Explorer, DWM y el estado de otras aplicaciones siguen a cargo de Windows.

La exportación se inicia desde Exportar, eligiendo un archivo nuevo en disco
local. Solo incluye diagnóstico agregado y valores del proceso de GWinNOME.
Una cancelación del diálogo no produce archivo. Evita elegir ubicaciones
compartidas o sincronizadas si vas a conservar la evidencia localmente.
