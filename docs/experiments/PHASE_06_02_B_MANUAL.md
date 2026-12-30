# G16 · recorrido supervisado de apertura Win32

Usa una sesión local estándar en la G16 acreditada con Explorer. Conserva las instancias y preferencias de ambas aplicaciones. Desde la raíz del repositorio, en PowerShell:

```powershell
$build = (Resolve-Path -LiteralPath 'out/phase062b').Path
$log = Join-Path $build ('06-02-b-physical-' + [DateTime]::UtcNow.ToString('yyyyMMddTHHmmssZ') + '.log')
& "$build/tests/Release/gwin-core-native-tests.exe" win32-physical "$build/app/Release/gwinnome.exe" 2>&1 |
    Tee-Object -FilePath $log
```

1. Abre **Actividades → Aplicaciones** en el Inspector del PID indicado. Busca **edge** o **me**, selecciona **Microsoft Edge** y pulsa **Abrir** una vez. Windows decide si abre una ventana nueva, reutiliza una instancia o deja el resultado sin observación. Consulta el mensaje de la cuadrícula.
2. Con Edge ya abierto, vuelve a la cuadrícula y comprueba una solicitud con Enter sobre su tarjeta enfocada, o con doble clic sobre la misma tarjeta. El campo Buscar conserva Enter para seleccionar. Un gesto genera como máximo un despacho.
3. Busca **vsc** o **vscode**. Comprueba la tarjeta de **Visual Studio Code** y su motivo de indisponibilidad con la instalación por usuario actual. Busca también **Calculadora** y confirma que no tiene autoridad.
4. Pulsa Escape para volver a Actividades y de nuevo para regresar al Inspector. Ciérralo con X. El banco registra solicitudes correlacionadas y salida ordinaria. Si se bloquea, termina exclusivamente el PID de GWinNOME iniciado por el banco. Las aplicaciones de usuario quedan bajo el control habitual de Windows.

Para abrir directamente la interfaz se usa `.\out\phase062b\app\Release\gwinnome.exe --es --experimental-win32-launch`. No se inicia una prueba de instancia fría cerrando sesiones de trabajo.
