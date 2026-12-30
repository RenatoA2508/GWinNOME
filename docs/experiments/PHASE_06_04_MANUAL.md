# 06.4 · Recorrido supervisado de cinco minutos

Desde la raíz de GWinNOME inicia Release en modo ordinario. El comando usa una organización de prueba propia y escribe un registro de observaciones. Anota solo resultados y evita nombres de documentos personales.

```powershell
$build = (Resolve-Path -LiteralPath 'out/phase064').Path
$stamp = [DateTime]::UtcNow.ToString('yyyyMMddTHHmmssZ')
$log = Join-Path $build "06-04-physical-$stamp.log"
$saved = $env:GWIN_ORGANIZATION_TEST
$env:GWIN_ORGANIZATION_TEST = [DateTime]::UtcNow.Ticks.ToString()
try {
    $app = Start-Process -FilePath "$build/app/Release/gwinnome.exe" -ArgumentList '--es' -PassThru
    "inspector_pid=$($app.Id)" | Tee-Object -FilePath $log
    $app.WaitForExit()
    "exit=$($app.ExitCode)" | Tee-Object -FilePath $log -Append
    $observed = Read-Host 'Anota pruebas y anomalías sin rutas o consultas privadas'
    "owner_observation=$observed" | Add-Content -LiteralPath $log
} finally {
    $env:GWIN_ORGANIZATION_TEST = $saved
}
```

1. Abre **Actividades**, escribe `calc` en **Buscar** y verifica Calculadora. Cambia a `sonido` y verifica el grupo de temas. El grupo de archivos puede estar vacío según el índice. Cambia rápido de consulta y pulsa Escape mientras la búsqueda de archivos está pendiente. Comprueba el regreso a Overview.
2. Abre **Aplicaciones**, favorita dos apps y abre **Favoritos**. Arrastra una sobre la otra. Repite con los botones **App antes / App después** de Organizar como alternativa accesible.
3. Crea una carpeta desde **Organizar**. Regresa a la raíz, arrastra una aplicación sobre la carpeta y ábrela con doble clic o Enter. Arrastra su miembro a **Volver a cuadrícula** y comprueba que vuelve a la raíz. Prueba el menú contextual y Escape para cancelar un arrastre.
4. Comprueba que estas acciones organizativas no abren aplicaciones. Regresa a Overview e Inspector y cierra normalmente.

Si la ventana se bloquea, conserva el PID impreso. Desde otra consola verifica la ruta con `(Get-Process -Id <PID>).Path` y termina solo el Inspector de esta ejecución si la ruta coincide con el binario de prueba.
