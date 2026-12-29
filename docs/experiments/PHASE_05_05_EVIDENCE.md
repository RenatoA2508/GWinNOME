# 05.5-A · custodia local y correlación

Para el Release con historial causal y el fixture actual, empieza por la [guía física dirigida de la G16](PHASE_05_05_D44_FINAL_RUN.md). El bloque de inicio de esta página identifica el binario histórico de 05.4.

Usa una subcarpeta nueva para cada intento dentro de `out/overview055/evidence/`, ignorado por Git. Abre una terminal estándar en la raíz y prepara la carpeta **antes** de abrir el Overview. Conserva esa terminal para anotar el final del intervalo después de exportar.

```powershell
$root = Join-Path (Get-Location) 'out/overview055/evidence'
$attempt = Join-Path $root ([datetime]::UtcNow.ToString('yyyyMMddTHHmmssfffffffZ'))
New-Item -ItemType Directory -Path $attempt | Out-Null
$gwinExe = (Resolve-Path 'out/overview054/app/Release/gwinnome.exe').Path
$start = [datetimeoffset]::UtcNow
Start-Process -FilePath $gwinExe -ArgumentList '--es','--experimental-activation-assessment'
Join-Path $attempt 'gwinnome-diagnostics.txt'
```

Usa el [protocolo físico](PHASE_05_05_D44_PROTOCOL.md). La consulta en la G16 del 29 de diciembre de 2026 confirmó que una pulsación breve del botón físico tiene configurada la acción **Suspender** tanto en corriente alterna como en batería. Confirma que esa preferencia sigue vigente en el equipo del intento. Tras la reanudación exporta desde **Diagnósticos → Exportar diagnóstico local** al archivo mostrado. Usa un nombre nuevo porque la exportación no sobrescribe. Conserva la exportación completa localmente. Cierra o reinicia solo después de confirmar que el archivo existe y contiene la traza.

## Extracto mínimo y manifiesto local

El siguiente bloque usa el intervalo de la misma terminal. El registro contiene únicamente hora UTC, proveedor e ID seleccionados. Si Windows deniega la lectura o no encuentra eventos, conserva el error por separado y deja ese oráculo abierto. El manifiesto se puede generar aun si faltan eventos; excluye archivos inexistentes y no certifica por sí mismo la correlación.

```powershell
$end = [datetimeoffset]::UtcNow
$filter = @{
    LogName = 'System'
    ProviderName = 'Microsoft-Windows-Kernel-Power'
    Id = 506,507
    StartTime = $start.LocalDateTime
    EndTime = $end.LocalDateTime
}
Get-WinEvent -FilterHashtable $filter -ErrorAction Stop |
    Sort-Object TimeCreated |
    Select-Object @{n='UTC';e={$_.TimeCreated.ToUniversalTime().ToString('o')}},ProviderName,Id |
    Export-Csv -LiteralPath (Join-Path $attempt 'kernel-power.csv') -NoTypeInformation -Encoding utf8 -NoClobber
```

Usa SleepStudy del intervalo cuando esté disponible. Una consulta nueva que requiera elevación se ejecuta **solo** con autorización de Renato y solo para `powercfg /sleepstudy /duration 1 /output <ruta-local>`. Mantén `gwinnome.exe` en usuario estándar. Anota en `sleep-summary.txt` solo zona, sesión, fase, hora de comienzo y duración pertinente. Conserva el informe completo local si lo generas. Los eventos 506/507 no sustituyen la evidencia de fase Sleep.

```powershell
$runInfo = [ordered]@{
    repositoryHead = (git rev-parse HEAD)
    startUtc = $start.UtcDateTime.ToString('o')
    endUtc = $end.UtcDateTime.ToString('o')
    executable = [IO.Path]::GetFileName($gwinExe)
    exeSha256 = (Get-FileHash -LiteralPath $gwinExe -Algorithm SHA256).Hash
}
$runInfo | ConvertTo-Json | Set-Content -LiteralPath (Join-Path $attempt 'capture.json') -Encoding utf8
$files = Get-ChildItem -LiteralPath $attempt -File | Where-Object Name -ne 'sha256.csv'
$files | ForEach-Object {
    [pscustomobject]@{File=$_.Name; SHA256=(Get-FileHash -LiteralPath $_.FullName -Algorithm SHA256).Hash}
} | Export-Csv -LiteralPath (Join-Path $attempt 'sha256.csv') -NoTypeInformation -Encoding utf8
git check-ignore -- $attempt
```

El encabezado de Diagnósticos identifica la revisión de compilación y configuración, que pueden diferir de `repositoryHead`. Registra ambos. Añade `oracle.txt` con método, entorno, origen de las señales, filas before/after pertinentes, estado tras reanudar, filas Windows, Sleep y dictamen D44. Repite el cálculo de hashes después de añadir el resumen. Si la exportación falla, deja la aplicación abierta e intenta con un nombre nuevo. Si se pierde el intento, regístralo como no concluyente.

Los originales y hashes asociados quedan locales. Comparte solo extractos saneados y aprobados. Excluye títulos, handles, PID ajenos, nombres de cuenta, contenido de ventana e informes completos de energía. La terminación independiente por PID exacto de GWinNOME sigue siendo la recuperación de emergencia.
