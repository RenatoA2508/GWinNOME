# Loaded by Invoke-Campaign.ps1. Human observations have their own records and never make .pass files.
function Read-DisplayTiming {
    $tool = Join-Path (Split-Path -Parent $exe) 'gwin-dwm-timing.exe'
    $lines = @(& $tool)
    $exit = $LASTEXITCODE
    $configured = [regex]::Match(($lines -join "`n"), 'primary_configured_hz=(\d+) primary_pixels=(\d+x\d+)')
    $desktop = foreach ($line in $lines) {
        if ($line -match '^sample=\d+ refresh=(\d+)/(\d+) ' -and [int]$Matches[2] -gt 0) {
            [double]$Matches[1] / [double]$Matches[2]
        }
    }
    [ordered]@{
        utc = [DateTimeOffset]::UtcNow.ToString('o')
        toolSHA256 = Sha256 $tool
        exit = $exit
        primaryHz = if ($configured.Success) { [int]$configured.Groups[1].Value }
        primaryPixels = if ($configured.Success) { $configured.Groups[2].Value }
        desktopHz = @($desktop)
        raw = $lines
    }
}
function Test-Display60($Timing) {
    $rates = @($Timing.desktopHz)
    return $Timing.exit -eq 0 -and $Timing.primaryHz -eq 60 -and $rates.Count -eq 4 -and
        @($rates | Where-Object { $_ -lt 59 -or $_ -gt 61 }).Count -eq 0
}
function Read-PerfDwm {
    $session = (Get-Process -Id $PID).SessionId
    $dwm = @(Get-Process dwm -ErrorAction SilentlyContinue | Where-Object SessionId -eq $session)
    if ($dwm.Count -ne 1) { return $null }
    try {
        $row = Get-CimInstance Win32_PerfRawData_PerfProc_Process -Filter "IDProcess = $($dwm[0].Id)" -OperationTimeoutSec 4
        if (!$row) { return $null }
        @{
            id = [int]$row.IDProcess; identity = $row.ElapsedTime.ToString()
            t100ns = $row.Timestamp_Sys100NS.ToString(); cpu100ns = $row.PercentProcessorTime.ToString()
            wsBytes = $row.WorkingSet; privateWsBytes = $row.WorkingSetPrivate; privateBytes = $row.PrivateBytes
        }
    } catch { @{ error = $_.Exception.Message } }
}
function Get-CurrentLabCount {
    $session = (Get-Process -Id $PID).SessionId
    @(Get-Process gwin-render-lab -ErrorAction SilentlyContinue | Where-Object SessionId -eq $session).Count
}
function Invoke-WindowsBaseline([string]$Trace, [int]$SettleSeconds = 120, [int]$MeasureSeconds = 300) {
    # The campaign caller always uses the protocol defaults. Shorter intervals are useful for mock tests.
    $checkpoints = [System.Collections.Generic.List[object]]::new()
    $watch = [Diagnostics.Stopwatch]::StartNew()
    $measurementStart = $null
    try {
        while ($true) {
            $elapsed = $watch.Elapsed.TotalSeconds
            $active = Get-CurrentLabCount
            $checkpoints.Add(@{ elapsed = $elapsed; labCount = $active })
            if ($active -ne 0) { throw 'A render lab is open in this session.' }
            if ($elapsed -ge $SettleSeconds -and $null -eq $measurementStart) {
                $dwmBefore = Read-PerfDwm
                $measurementStart = $watch.Elapsed.TotalSeconds
            }
            if ($null -ne $measurementStart -and $elapsed-$measurementStart -ge $MeasureSeconds) { break }
            $nextBoundary = if ($null -eq $measurementStart) { $SettleSeconds } else { $measurementStart + $MeasureSeconds }
            $remaining = [Math]::Max(0.01, $nextBoundary - $watch.Elapsed.TotalSeconds)
            Start-Sleep -Milliseconds ([int](1000 * [Math]::Min(15, $remaining)))
        }
        $measurementEnd = $watch.Elapsed.TotalSeconds
        $dwmAfter = Read-PerfDwm
    } finally {
        [ordered]@{
            kind = 'Windows without lab'; settleSeconds = $SettleSeconds; measureSeconds = $MeasureSeconds
            measurementStart = $measurementStart; measurementEnd = $measurementEnd
            checks = @($checkpoints.ToArray()); dwmBefore = $dwmBefore; dwmAfter = $dwmAfter
        } | ConvertTo-Json -Depth 6 | Out-File -LiteralPath $Trace -Encoding utf8 -NoClobber
    }
}
function Test-WindowsBaseline([string]$Trace) {
    $record = Get-Content -Raw -LiteralPath $Trace | ConvertFrom-Json
    return $record.kind -eq 'Windows without lab' -and $record.settleSeconds -eq 120 -and
        $record.measureSeconds -eq 300 -and $record.measurementStart -ge 120 -and
        $record.measurementEnd - $record.measurementStart -ge 300 -and $record.checks.Count -ge 28 -and
        @($record.checks | Where-Object labCount -ne 0).Count -eq 0
}
function Invoke-PhysicalReview {
    $instructions = @{
        AB = @(
            'A y B: alterna fondos, alfa, recorte y texto. Comprueba bordes, halos, orden, solapamiento, acentos y elipsis.'
            'Anima, invierte a mitad, interrumpe y cambia el tamaño. Comprueba Tab, Mayús+Tab, foco, Escape y Narrador ES/EN.'
        )
        C = @(
            'C: alterna texto superpuesto, mover, alfa y recorte. Prueba minimizar y restaurar la fuente 1, y ocultar/mostrar la escena.'
            'Anota primera imagen reconocible en frío/caliente y si hay evidencia temporal. 1/5/10/20 y alta minimizada tienen cobertura automática histórica.'
        )
        D = @(
            'D con dos tarjetas: inicia ambas fuentes propias. Observa los indicadores, máscara redondeada, texto y composición.'
            'Redimensiona y cierra la fuente 1. Vuelve a mostrar y protege la fuente 1. Comprueba denegación y cero WGC al ocultar.'
        )
        session = @(
            'Mueve la escena al otro monitor y anota los DPI. Vuelve al de prueba. En D inicia una fuente propia y bloquea/desbloquea.'
            'Observa cero capturas y ausencia de reanudación. Repite con suspensión o desconexión solo si viable. Verifica escritorio y liberación final.'
        )
    }
    foreach ($name in $plan.Keys) {
        if ($Case -and $name -notin $Case) { continue }
        $marker = Join-Path $folder "$name.human.json"
        if (Test-Path -LiteralPath $marker) {
            $saved = Get-Content -Raw -LiteralPath $marker | ConvertFrom-Json
            if ($saved.kind -cne 'human observation' -or $saved.case -cne $name -or
                [IO.Path]::GetFileName($saved.trace) -cne $saved.trace -or
                [IO.Path]::GetFileName($saved.automaticCheck) -cne $saved.automaticCheck -or
                (Sha256 (Join-Path $folder $saved.trace)) -cne $saved.traceSHA256 -or
                (Sha256 (Join-Path $folder $saved.automaticCheck)) -cne $saved.automaticSHA256) {
                throw "Invalid physical evidence for $name."
            }
            Write-Output "$name observación conservada: $($saved.status)"
            continue
        }
        Write-Host "`n$name"
        $instructions[$plan[$name]] | ForEach-Object { Write-Host $_ }
        if ((Read-Host 'Enter para comenzar, P para pausar') -match '^p$') { return }
        $stamp = "$name-" + [DateTime]::UtcNow.ToString('yyyyMMddTHHmmssfffffffZ')
        $trace = Join-Path $folder "$stamp.trace"
        $p = Start-Process -FilePath $exe -ArgumentList ('--es --log "' + $trace + '"') -PassThru
        $exit = $null
        try {
            $null = $p.Handle
            while (!$p.WaitForExit(250)) {}
            $exit = $p.ExitCode
        } finally {
            if (!$p.HasExited) { $p.Kill(); [void]$p.WaitForExit(5000) }
            $p.Dispose()
        }
        if (!(Test-Path -LiteralPath $trace)) { throw "No trace for $name." }
        $content = Get-Content -Raw -LiteralPath $trace
        $closed = $exit -eq 0 -and $content -match 'phase=exit t=[0-9.]+ dwm=0 wgc=0 pool_nominal_bytes=0 animations=0'
        $evidence = [ordered]@{
            kind = 'automatic close check'; case = $name; exit = $exit; closed = $closed
            trace = [IO.Path]::GetFileName($trace); traceSHA256 = Sha256 $trace
        }
        $evidence | ConvertTo-Json | Out-File -LiteralPath (Join-Path $folder "$stamp.automatic.json") -Encoding utf8 -NoClobber
        do {
            $answer = (Read-Host 'Resultado humano P=PASS, L=CON LÍMITES, F=FAIL, R=REVIEW, N=NOT MEASURED, X=pausar').ToUpperInvariant()
        } until ($answer -in 'P','L','F','R','N','X')
        if ($answer -eq 'X') { return }
        $note = Read-Host 'Observación concreta y qué quedó pendiente. Solo contenido sintético'
        if ([string]::IsNullOrWhiteSpace($note)) { throw 'Se requiere una observación o el motivo de ausencia.' }
        $status = @{ P='PASS'; L='PASS WITH LIMITATIONS'; F='FAIL'; R='REVIEW'; N='NOT MEASURED' }
        [ordered]@{
            kind = 'human observation'; case = $name; utc = [DateTimeOffset]::UtcNow.ToString('o')
            status = $status[$answer]; note = $note; trace = $evidence.trace; traceSHA256 = $evidence.traceSHA256
            automaticCheck = "$stamp.automatic.json"; automaticSHA256 = Sha256 (Join-Path $folder "$stamp.automatic.json")
        } | ConvertTo-Json -Depth 4 | Out-File -LiteralPath $marker -Encoding utf8 -NoClobber
    }
}
