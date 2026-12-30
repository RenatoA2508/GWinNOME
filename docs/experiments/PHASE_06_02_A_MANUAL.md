# G16 · demostración física de apertura controlada

Usa la ASUS ROG Strix G16 vinculada, Windows 11 x64 26300.10251 y una sesión local estándar con Explorer. Cierra cualquier fixture de esta demostración que ya esté abierto. El build experimental está en el directorio original indicado abajo. Empieza después de comprobar los resultados dirigidos de Release y Debug.

Desde la raíz del repositorio, en PowerShell estándar:

```powershell
$build = (Resolve-Path -LiteralPath 'out/phase062a').Path
$log = Join-Path $build ('06-02-a-physical-' + [DateTime]::UtcNow.ToString('yyyyMMddTHHmmssZ') + '.log')
& "$build/tests/Release/gwin-core-native-tests.exe" launch-pilot-physical "$build/app/Release/gwinnome.exe" 2>&1 |
    Tee-Object -FilePath $log
```

1. En el Inspector del PID que imprime el banco, abre **Actividades → Aplicaciones**. Busca `GWinNOME Launch Fixture`.
2. Selecciona la tarjeta. Enter y doble clic sobre la tarjeta seleccionan. Comprueba que **Abrir** queda habilitado.
3. Pulsa **Abrir** una sola vez, con el ratón, o con Enter/Espacio después de llegar al botón con Tab. Comprueba la ventana **GWinNOME - Controlled Launch Fixture**. Windows decide el primer plano. La cuadrícula informa del efecto observado aunque la ventana se abra detrás.
4. Cuando el banco imprima el PID del fixture, cierra esa ventana con X o Escape. El banco verifica la salida, el estado de Explorer y el cierre del Inspector. Conserva el registro.

Para la salida manual, Escape vuelve de la cuadrícula a Actividades y otro Escape regresa al Inspector. Cierra el Inspector con X. Si el Inspector queda bloqueado, usa Administrador de tareas y termina exclusivamente el PID de `gwinnome.exe` que imprimió el banco. Si el fixture necesita recuperación, comprueba el PID indicado, el nombre y la imagen `gwin-launch-fixture.exe` en `app/Release/controlled-launch` antes de actuar sobre esa instancia. La salida de GWinNOME puede dejar vivo un fixture ya lanzado. Explorer y las demás instancias conservan sus controles ordinarios.

El arranque directo para un recorrido sin observador es `.\out\phase062a\app\Release\gwinnome.exe --es --experimental-controlled-launch`. La vista **Diagnósticos** ofrece la correlación de gesto, petición, retorno y ventana. La ejecución del comando supervisado genera un registro para revisión.
