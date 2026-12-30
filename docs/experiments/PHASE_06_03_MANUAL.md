# 06.3 · Recorrido supervisado en la G16

Inicia el modo ordinario en PowerShell desde la raíz del repositorio. Este comando usa una carpeta de preferencias de prueba y registra ambos reinicios en el mismo archivo. Conserva ese archivo para la auditoría.

```powershell
$build = (Resolve-Path -LiteralPath 'out/phase063').Path
$stamp = [DateTime]::UtcNow.ToString('yyyyMMddTHHmmssZ')
$previousOrganizationTest = $env:GWIN_ORGANIZATION_TEST
$env:GWIN_ORGANIZATION_TEST = [DateTime]::UtcNow.Ticks.ToString()
$log = Join-Path $build "06-03-physical-$stamp.log"
try {
    "organization_test=$env:GWIN_ORGANIZATION_TEST" | Set-Content -LiteralPath $log
    foreach ($run in 1, 2) {
        $app = Start-Process -FilePath "$build/app/Release/gwinnome.exe" -ArgumentList '--es' -PassThru
        "run=$run inspector_pid=$($app.Id)" | Tee-Object -FilePath $log -Append
        $app.WaitForExit()
        "run=$run exit=$($app.ExitCode)" | Tee-Object -FilePath $log -Append
        if ($app.ExitCode -ne 0) { break }
        $note = Read-Host 'Anota los pasos observados y cualquier anomalía'
        "owner_observation=$note" | Add-Content -LiteralPath $log
    }
} finally {
    $env:GWIN_ORGANIZATION_TEST = $previousOrganizationTest
}
```

1. En la primera ejecución entra en **Actividades → Aplicaciones**. Escribe `niño acción`, pulsa Ctrl + Backspace y comprueba que queda `niño `. Prueba Ctrl + A, C, X, V, Z e Y y desplazamiento y selección por palabras. Usa texto de prueba con tildes y eñe, y tu IME habitual si está instalado.
2. Busca y marca dos favoritas. Borra la búsqueda, elige **Favoritos** y abre **Organizar**. Cambia su orden con **App antes** o **App después**. En **Nombre**, crea una carpeta y renómbrala.
3. Cambia a **Aplicaciones sin carpeta**, selecciona una aplicación, elige la nueva carpeta en **Destino** y pulsa **Mover app**. Abre la carpeta con el selector **Vista**. Retira y vuelve a añadir un miembro. Comprueba mediante búsqueda que el resultado indica la carpeta. Al borrar el filtro, recupera la vista seleccionada.
4. Espera a que termine **Guardando organización**. Pulsa Escape para volver a Activities, vuelve al Inspector y cierra normalmente. En la segunda ejecución comprueba favoritos, orden y pertenencia, elimina la carpeta y verifica que sus miembros vuelven a la raíz. Cierra normalmente y anota el resultado.

La recuperación independiente queda en el Inspector y su PID impreso. Ante bloqueo, consulta `Get-Process -Id <PID>` desde otra consola y verifica que la ruta corresponde al ejecutable de prueba antes de terminar ese proceso. Registra cualquier recuperación por separado.
