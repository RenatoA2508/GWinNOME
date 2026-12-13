# Run from the repository root in standard 64-bit Windows PowerShell.
[CmdletBinding()]
param([switch]$Automated, [switch]$IncludeAutomated)
$ErrorActionPreference = 'Stop'
if ((New-Object Security.Principal.WindowsPrincipal([Security.Principal.WindowsIdentity]::GetCurrent())).IsInRole(
    [Security.Principal.WindowsBuiltInRole]::Administrator)) { throw 'Use una consola sin elevar.' }
$bin = (Resolve-Path 'out/01c/experiments/01c/Release').Path
$exe = (Resolve-Path "$bin/gwin-input-lab.exe").Path
$tests = (Resolve-Path "$bin/input_tests.exe").Path
$run = New-Item -ItemType Directory -Path ("out/01c-lab/" + [guid]::NewGuid().ToString('N'))
Write-Host "Evidencia local en $run"
$os = Get-CimInstance Win32_OperatingSystem
$cv = Get-ItemProperty 'HKLM:\SOFTWARE\Microsoft\Windows NT\CurrentVersion'
$cores = [Environment]::ProcessorCount
$manifest = [ordered]@{
    head = (git rev-parse HEAD)
    dirty = [bool](git status --porcelain)
    date = (Get-Date -Format o)
    automated = [bool]$Automated
    includeAutomated = [bool]$IncludeAutomated
    session = if ($env:SESSIONNAME -eq 'Console') {'Console'} else {'Remote or unknown'}
    elevated = $false
    windows = "$($os.Caption) $($os.OSArchitecture) $($cv.DisplayVersion) $($os.Version).$($cv.UBR)"
    processor = (Get-CimInstance Win32_Processor).Name
    logical = $cores
    visibleKiB = $os.TotalVisibleMemorySize
    gpu = @(Get-CimInstance Win32_VideoController | Select-Object Name,DriverVersion)
    keyboards = @((Get-WinUserLanguageList).InputMethodTips)
    touchpad = @(Get-CimInstance Win32_PnPSignedDriver | Where-Object DeviceName -Match 'Touchpad|panel t.ctil' |
        Select-Object DeviceName,DriverVersion)
    hashes = @(Get-FileHash $exe,$tests | Select-Object @{n='binary';e={Split-Path $_.Path -Leaf}},Hash)
}
$manifest | ConvertTo-Json -Depth 5 | Set-Content "$run/manifest.json" -Encoding UTF8
$process = $null
$restore = $false
$trace = $null

function Write-LabMark($id,$status) {
    "$(Get-Date -Format o) $id $status" | Add-Content "$run/session.txt"
    Write-Host "$id $status"
}
function Read-LabRows {
    if ($script:trace -and (Test-Path $script:trace)) {
        Get-Content -LiteralPath $script:trace | ConvertFrom-Csv
    }
}
function Start-LabWindow($id, $arguments = '--es --trace') {
    $folder = New-Item -ItemType Directory "$run/$id"
    $script:trace = "$folder/commands.csv"
    Write-LabMark $id "START $arguments"
    $script:process = Start-Process -FilePath $exe -ArgumentList $arguments -WorkingDirectory $folder.FullName -PassThru
    if (!$script:process.WaitForInputIdle(10000)) { throw 'Sin respuesta del panel' }
    $start = Read-LabRows | Select-Object -First 1
    if ($start.event -ne 'start') { throw 'Falta el inicio instrumentado' }
    Write-LabMark $id "hotkeys=$($start.hotkeys) wts=$($start.wts) pad=$($start.pad)"
}
function Stop-LabWindow {
    if (!$script:process -or $script:process.HasExited) { return }
    [void]$script:process.CloseMainWindow()
    if (!$script:process.WaitForExit(5000)) { throw 'Cierre el panel de GWinNOME, o use el Administrador de tareas.' }
    $end = Read-LabRows | Select-Object -Last 1
    if ($script:process.ExitCode -ne 0 -or $end.event -ne 'exit' -or $end.hotkeys -ne '0' -or
        $end.wts -ne '0' -or $end.subscriptions -ne '0') { throw 'Salida incompleta. Revisar commands.csv' }
    Write-LabMark 'EXIT' 'normal, remaining=0'
}
function Assert-LabKeys {
    $row = Read-LabRows | Select-Object -Last 1
    if ($row.hotkeys -ne '2' -or $row.wts -ne '1') { throw 'Se requieren dos altas reales y WTS en este control.' }
}
function Measure-LabPoint($point) {
    $private = 'NOT MEASURED'
    try {
        $counter = Get-CimInstance Win32_PerfRawData_PerfProc_Process -Filter "IDProcess=$($process.Id)"
        if ($null -ne $counter.WorkingSetPrivate) { $private = $counter.WorkingSetPrivate }
    } catch { Write-LabMark $point 'private WS unavailable' }
    $process.Refresh()
    $cpu = $process.TotalProcessorTime.TotalSeconds
    $time = [Diagnostics.Stopwatch]::GetTimestamp()
    $row = Read-LabRows | Select-Object -Last 1
    $sample = [pscustomobject]@{
        point=$point; ticks=$time; hz=[Diagnostics.Stopwatch]::Frequency; cpuSeconds=$cpu
        workingSet=$process.WorkingSet64; privateWS=$private; privateBytes=$process.PrivateMemorySize64
        handles=$process.HandleCount; threads=$process.Threads.Count; hotkeys=$row.hotkeys
        wts=$row.wts; subscriptions=$row.subscriptions; received=$row.received
        executed=$row.executed; rejected=$row.rejected; repeats=$row.repeats; errors=$row.errors
    }
    $sample | Export-Csv "$run/resources.csv" -NoTypeInformation -Append
    return $sample
}
function Invoke-LabAutomatic {
    Start-LabWindow 'C01' '--safe-mode --en --trace'
    $first = Read-LabRows | Select-Object -First 1
    if ($first.hotkeys -ne '0' -or $first.pad -ne '1') { throw 'Safe mode failed' }
    Stop-LabWindow
    Start-LabWindow 'C11-1'
    foreach ($n in 1,2) {
        Assert-LabKeys
        Write-LabMark "C11-$n" 'FORCED'
        $script:process.Kill()
        if (!$script:process.WaitForExit(5000)) { throw 'Timeout' }
        Start-LabWindow "C11-$($n+1)"
        Assert-LabKeys
        Write-LabMark "C11-$n" 'END re-registered=2'
    }
    Stop-LabWindow
    Start-LabWindow 'C12'
    Assert-LabKeys
    Write-LabMark C12 '30 s + 120 s. No interactuar con el laboratorio.'
    Start-Sleep -Seconds 30
    $a = Measure-LabPoint start
    Start-Sleep -Seconds 120
    $b = Measure-LabPoint end
    $elapsed = ($b.ticks - $a.ticks) / $a.hz
    $percent = 100 * ($b.cpuSeconds - $a.cpuSeconds) / $elapsed / $cores
    Write-LabMark C12 "seconds=$elapsed CPU=$percent%"
    Stop-LabWindow
    if ($b.received -ne '0' -or @(Read-LabRows).Count -ne 2) { throw 'Reposo interrumpido, conservar evidencia.' }
    Write-LabMark C12 'END'
}

function Read-LabObservation($id,$instruction) {
    if ($script:process.HasExited) { throw 'Salida inesperada' }
    $before = @(Read-LabRows).Count
    Write-LabMark $id "START rows=$before $instruction"
    Write-Host $instruction
    $map = @{p='PASS'; f='FAIL'; o='NOT OBSERVED'; m='NOT MEASURED'; a='NOT APPLICABLE'}
    do { $answer = Read-Host 'p correcto / f fallo / o no observado / m sin medir / a no aplica / x detener' }
    until ($answer -eq 'x' -or $map.ContainsKey($answer))
    if ($answer -eq 'x') { throw 'Interrumpido por el propietario' }
    $rows = @(Read-LabRows)
    $new = @($rows | Select-Object -Skip $before)
    $opens = @($new | Where-Object { $_.source -eq 'Hotkey' -and $_.command -eq 'Toggle' -and $_.event -eq 'command' })
    $observed = $rows[-1]
    $extra = 'NOT MEASURED'
    if (($id -like 'C07-*' -or $id -like 'C09-native-up-*') -and $answer -in 'p','f','o') {
        $extra = [Math]::Max(0, $opens.Count - 1)
        if ($opens.Count -ne 1 -or $opens[0].visible -ne '1') {
            Write-Warning 'El registro no demuestra una unica apertura. Conservar y revisar este intervalo.'
        }
    }
    $entry = [pscustomobject]@{
        id=$id; expected=$instruction; human=$map[$answer]; firstRow=$before+1; lastRow=$rows.Count
        hotkeyToggles=$opens.Count; visible=($opens.visible -join '/'); focus=($opens.focused -join '/')
        extraToggles=$extra; finalVisible=$observed.visible; finalFocus=$observed.focused
        received=[int]$observed.received-[int]$rows[$before-1].received
        rejected=[int]$observed.rejected-[int]$rows[$before-1].rejected
        repeats=[int]$observed.repeats-[int]$rows[$before-1].repeats
        events=[int]$observed.events-[int]$rows[$before-1].events
        executed=[int]$observed.executed-[int]$rows[$before-1].executed
        errors=$observed.errors; active=$observed.hotkeys
        trace=($new.event -join '/'); commands=($new.command -join '/')
    }
    $entry | Export-Csv "$run/manual.csv" -Append -NoTypeInformation -Encoding UTF8
    Write-LabMark $id "END human=$($entry.human) rows=$($rows.Count) toggles=$($opens.Count) events=$($entry.events)"
    if ($script:process.HasExited) { throw 'Salida inesperada' }
    if ($answer -eq 'f') { throw 'Fallo. Recuperar y revisar antes de continuar.' }
}
function Invoke-LabManual {
    Start-LabWindow 'physical'
    Write-Host 'Use solo datos ficticios. Ante interferencia, x y Enter, cierre el panel y restaure cualquier gesto.'
    Read-LabObservation 'Setup' 'Verifique dos altas. Si hay conflicto, seleccione otra F y pulse Aplicar. Recuerde el atajo activo.'
    foreach ($context in 'panel','externo') {
        foreach ($n in 1..10) {
            $app = if ($context -eq 'panel') { 'panel' } else { @('editor','navegador','terminal')[($n-1)%3] }
            $hold = if ($n -eq 1 -and $app -eq 'panel') {'Mantenga el atajo un segundo.'} else {''}
            Read-LabObservation "C07-$context-$n" "En $app con foco y lista oculta, abra una vez con el atajo. $hold Compruebe foco o Alt+Tab, cierre con Esc y verifique escritura normal."
        }
    }
    Read-LabObservation C08 'Super, Inicio, Alt+Tab, Win+Tab, escritura, copiar/pegar ficticio y atajo libre. Repita tras Suspender y luego reactive.'
    if ((Read-Host 'C09. Si el panel indica disponible, marque Tres dedos. Escriba SI para probar la ruta directa') -eq 'SI') {
        foreach ($direction in 'arriba','abajo','izquierda','derecha') {
            foreach ($n in 1..5) {
                $detail = switch ($n) {
                    3 {'Invierta antes de soltar y compruebe la direccion final.'}
                    4 {'Cancele antes del umbral. Ninguna accion.'}
                    5 {'Cambie el foco durante el gesto. Ninguna accion tardia.'}
                    default {'Compruebe progreso y un paso.'}
                }
                Read-LabObservation "C09-direct-$direction-$n" "Lista enfocada, tres dedos hacia $direction. $detail"
            }
        }
        Read-LabObservation C09-background 'Con otra app en primer plano compruebe el gesto nativo y ausencia de comando directo. Desmarque Tres dedos y pruebe de nuevo.'
    } else { Write-LabMark C09-direct 'NOT MEASURED' }
    Write-Host 'Configuracion > Bluetooth y dispositivos > Panel tactil > Gestos avanzados > tres dedos arriba.'
    Write-Host 'Antes de cambiar nada anote en privado la accion original exacta y su atajo si existe.'
    if ((Read-Host 'Solo si permite atajo personalizado y guardo el original, escriba SI') -eq 'SI') {
        $script:restore = $true
        Write-LabMark C09-original 'Owner reports original saved privately. RESTORE REQUIRED.'
        Write-Host 'Asigne manualmente el atajo de apertura activo. No cierre el asistente hasta restaurar.'
        foreach ($n in 1..5) {
            Read-LabObservation "C09-native-up-$n" 'Otra app al frente, lista oculta, deslice tres dedos arriba. Compruebe una apertura, efecto nativo y cierre con Esc.'
        }
        if ((Read-Host 'Restaure el valor original en Configuracion y compruebelo. Escriba RESTAURADO solo si lo verifico') -ne 'RESTAURADO') {
            throw 'Restauracion sin confirmar. Bloqueante.'
        }
        $script:restore = $false
        Write-LabMark C09-restore 'Owner confirmed restoration'
    } else {
        $reason = if ((Read-Host 'Si falta la opcion personalizada escriba AUSENTE, si no pulse Enter') -eq 'AUSENTE') {
            'NOT APPLICABLE. Owner reports no custom shortcut.'
        } else { 'NOT MEASURED. Sin cambio solicitado.' }
        Write-LabMark C09-native $reason
    }
    foreach ($lang in 'ES','EN') {
        Read-LabObservation "C10-$lang" "Cambie a $lang. Sin touchpad, pruebe Tab, flechas, Enter, Escape, foco y etiquetas de todos los controles."
        Read-LabObservation "C10-$lang-auto" 'Narrador. Indique si hubo lectura espontanea comprensible.'
        Read-LabObservation "C10-$lang-navigation" 'Narrador. Compruebe lectura al navegar explicitamente. Devuelva Narrador al estado anterior.'
    }
    Read-LabObservation C11-manual 'Abra la lista y suspenda con el atajo de suspension. Verifique lista oculta y cero registros. Mantenga suspendido.'
    Read-LabObservation C11-lock 'Solo si esta listo, bloquee y desbloquee una vez. Verifique suspension manual persistente, reactive y pruebe apertura y Esc.'
    Read-LabObservation C11-sleep 'Solo si esta listo, suspenda Windows y reanude una vez. Compruebe ausencia de comandos antiguos y acceso local.'
    Read-LabObservation C11-native 'Compruebe Inicio y Alt+Tab. Cierre la lista con Esc, deje abierto el panel.'
    Stop-LabWindow
    $data = @(Read-LabRows)
    $samples = foreach ($trial in (Import-Csv "$run/manual.csv" | Where-Object id -Like 'C07-*')) {
        for ($i=[int]$trial.firstRow; $i -le [int]$trial.lastRow; ++$i) {
            $r = $data[$i-1]
            if ($r.event -eq 'command' -and $r.source -eq 'Hotkey' -and $r.command -eq 'Toggle') {
                1000.0 * ([long]$r.t2 - [long]$r.t0) / [long]$r.hz
            }
        }
    }
    $sorted = @($samples | Sort-Object)
    $n = $sorted.Count
    if ($n) {
        Write-LabMark C12 "C07 n=$n ms p95=$($sorted[[math]::Ceiling(.95*$n)-1]) p99=$($sorted[[math]::Ceiling(.99*$n)-1]) max=$($sorted[-1])"
    } else { Write-LabMark C12 'latency NOT MEASURED' }
}
try {
    if ($Automated -or $IncludeAutomated) { Invoke-LabAutomatic }
    if (!$Automated) { Invoke-LabManual }
    Write-LabMark SESSION 'END. Revisar discrepancias antes de calificar.'
} catch {
    Write-LabMark SESSION "INCOMPLETE $($_.Exception.Message)"
    throw
} finally {
    if ($restore) { Write-Warning 'RESTAURE AHORA el gesto original en Configuracion, aunque el programa haya terminado.' }
    if ($process -and !$process.HasExited) { Stop-LabWindow }
    if (Test-Path "$run/manual.csv") {
        Import-Csv "$run/manual.csv" | Group-Object human | Select-Object Name,Count |
            Export-Csv "$run/summary.csv" -NoTypeInformation
    }
    Write-Host "Resumen local $run/session.txt"
}
