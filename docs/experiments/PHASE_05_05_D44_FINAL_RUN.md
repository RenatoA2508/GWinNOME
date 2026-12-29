# G16 · prueba física dirigida de D44

Usa una sesión local de usuario estándar y el Release preparado. Trabaja desde la raíz del repositorio. Guarda tu trabajo y mantén el plan de energía existente. El botón físico de la G16 estaba configurado como **Suspender** tanto en corriente como en batería. Para este intento usa placeholders.

## 1. Abrir el fixture y GWinNOME

Ejecuta en PowerShell estándar. Conserva esta misma terminal para la recolección posterior.

```powershell
$attempt = Join-Path (Get-Location) ('out/overview055/evidence/' + [datetime]::UtcNow.ToString('yyyyMMddTHHmmssfffffffZ'))
New-Item -ItemType Directory -Path $attempt | Out-Null
$exe = (Resolve-Path 'out/overview055/d44/app/Release/gwinnome.exe').Path
$fixture = (Resolve-Path 'out/overview055/d44/tests/Release/gwin-core-native-tests.exe').Path
Start-Process -FilePath $fixture -ArgumentList '--d44-fixture'
$start = [datetimeoffset]::UtcNow
Start-Process -FilePath $exe -ArgumentList '--es','--experimental-activation-assessment','--overview-fixtures-only'
Join-Path $attempt 'gwinnome-diagnostics.txt'
```

El banco existente abre una ventana titulada **GWinNOME synthetic fixture**, normal, visible, sin propietaria ni dependientes modales. En GWinNOME, abre **Diagnósticos**, espera a que el inventario esté vigente y comprueba **Solicitud pendiente 0** antes de abrir **Actividades**. Elige la única tarjeta **Ventana de prueba** en el monitor del fixture, mediante clic o foco y Enter. Pulsa **F8** una vez. El pie debe empezar por **Intención pendiente**, aunque el candidato pueda mostrar pertenencia incierta. La autoridad seguirá bloqueada.

## 2. Suspender y exportar

1. Sin cambiar de aplicación, selección ni monitor, pulsa brevemente el botón físico configurado para suspender, enseguida después de ver **Intención pendiente**. Con la pantalla apagada, espera unos 25 segundos y reanuda localmente con el teclado. SleepStudy corroborará la fase real. No bloquees previamente con Win+L y evita abrir el menú Inicio durante esta secuencia.
2. Al volver, deja el Overview cerrado si fue retirado. Usa el Inspector para exportar **Diagnósticos → Exportar diagnóstico local** al `gwinnome-diagnostics.txt` mostrado en la terminal. Exporta antes de pulsar F8, reabrir el Overview, usar F5, cerrar la app o reiniciar. Comprueba que el archivo existe y contiene `causal_version=1`.
3. Si el pie nunca llega a mostrar **Intención pendiente** o cambia a **Sin intención pendiente** antes de suspender, exporta ese intento y anota qué se observó. Si el contexto ya estaba revocado, la muestra sirve para diagnosticar la causa. Evita repetir la suspensión hasta revisar el registro.

## 3. Conservar la evidencia del mismo intento

En la terminal estándar del paso 1, después de exportar:

```powershell
$end = [datetimeoffset]::UtcNow
Get-WinEvent -FilterHashtable @{
    LogName='System'; ProviderName='Microsoft-Windows-Kernel-Power'; Id=506,507
    StartTime=$start.LocalDateTime; EndTime=$end.LocalDateTime
} -ErrorAction Stop | Sort-Object TimeCreated |
    Select-Object @{n='UTC';e={$_.TimeCreated.ToUniversalTime().ToString('o')}},ProviderName,Id |
    Export-Csv -LiteralPath (Join-Path $attempt 'kernel-power.csv') -NoTypeInformation -NoClobber
[ordered]@{
    repositoryHead = (git rev-parse HEAD)
    startUtc = $start.UtcDateTime.ToString('o')
    endUtc = $end.UtcDateTime.ToString('o')
    configuration = 'Release'
    exeSha256 = (Get-FileHash -LiteralPath $exe -Algorithm SHA256).Hash
    plannedMethod = 'Configured physical power button'
} | ConvertTo-Json | Set-Content -LiteralPath (Join-Path $attempt 'capture.json') -Encoding utf8
'powercfg /sleepstudy /duration 1 /output "' + (Join-Path $attempt 'sleepstudy.html') + '"'
```

Ejecuta solo la última línea impresa, que es una consulta de Windows para guardar `sleepstudy.html`, en una terminal elevada si Windows la exige y has autorizado la consulta. Si falta un par 506/507 o una fase Sleep del mismo intervalo, conserva el intento y el error. Anota en `oracle.txt` si estabas en batería o corriente, los monitores activos y qué viste en el pie. Conserva los cuatro originales en la subcarpeta ignorada, separados de otros intentos, y registra sus SHA-256 según la [guía de custodia](PHASE_05_05_EVIDENCE.md). Cierra el fixture con la X de su ventana al terminar.

Para la revisión, indica la ruta de la subcarpeta. El [protocolo oficial](PHASE_05_05_D44_PROTOCOL.md) sigue exigiendo una señal física con `before pending=1`, transición `1→0`, `revoked=1`, retirada propia, ausencia de reproducción automática y Sleep corroborado por Windows.
