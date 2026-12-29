# G16 · demostración física de la activación de fixtures

Usar la G16 autorizada, Windows 11 x64 26300.10251, corriente alterna y sesión local estándar con Explorer y DWM. El recorrido se hace con placeholders y no requiere suspender, bloquear ni cambiar preferencias. Iniciar sólo después de que pasen las comprobaciones bloqueantes de Release y Debug.

Desde la raíz, en PowerShell estándar, ejecutar el banco observador integrado. El banco inicia el ejecutable Release con el opt-in, conserva los dos fixtures e identifica su Inspector por PID. La salida queda en una ruta ignorada.

```powershell
$build = 'out/overview055/windows-b'
$log = Join-Path $build ('piloto-' + [datetime]::UtcNow.ToString('yyyyMMddTHHmmssZ') + '.txt')
& "$build/tests/Release/gwin-core-native-tests.exe" fixture-pilot "$build/app/Release/gwinnome.exe" 2>&1 |
    Tee-Object -FilePath $log
```

1. En el Inspector del PID indicado, abre **Actividades**. Selecciona la tarjeta **Ventana de prueba** que indica **Ventana normal** (fixture A). Enter en la tarjeta sólo selecciona. Pulsa **Activar ventana** una vez, con clic o con Espacio desde el botón enfocado. Debe quedar al frente A y desaparecer Overview.
2. Cuando el banco lo pida, vuelve al mismo Inspector y reabre **Actividades**. Selecciona la tarjeta **Maximizada** (fixture B). Pulsa **Activar ventana** una vez. Debe quedar al frente B y desaparecer Overview.
3. Conserva el TXT. El banco verifica por separado qué fixture quedó al frente, los contadores, la geometría, el escritorio y el estado de ambos fixtures. Comprueba ausencia de reproducción y mide la recuperación al terminar únicamente el PID que arrancó. Una omisión, denegación, revocación o resultado indeterminado se registra como tal y detiene el recorrido.

Escape retira Overview. Si el banco o el Inspector quedan bloqueados, usa Administrador de tareas para terminar exclusivamente el `gwinnome.exe` del PID indicado. Windows libera las ventanas del fixture descartable al cerrar el job de esa instancia. Preservar Explorer, las demás instancias y cualquier aplicación cotidiana.

Para abrir el ejecutable sin el banco, usar `gwinnome.exe --es --experimental-fixture-activation` y la vista **Diagnósticos** del Inspector. Los ejecutables del expediente están vinculados a la unidad de Renato. El arranque ordinario y el modo seguro carecen de la acción de piloto.
