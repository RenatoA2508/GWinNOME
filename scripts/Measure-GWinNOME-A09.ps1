[CmdletBinding()]
param(
    [ValidateSet(1,5,10,20)][int[]]$Counts = @(1,5,10,20),
    [ValidateRange(1,20)][int]$Repetitions = 3,
    [ValidateRange(0,600)][int]$StabilizeSeconds = 30,
    [ValidateRange(1,600)][int]$SampleSeconds = 60,
    [switch]$SkipGpu, [switch]$Static, [switch]$Smoke,
    [string]$Bin = "$PSScriptRoot/../out/01a-r2/bin",
    [string]$OutputRoot = "$env:LOCALAPPDATA/GWinNOME/metrics"
)
. "$PSScriptRoot/Experiment-01A.ps1"
. "$PSScriptRoot/Trial-Metrics.ps1"
$run = New-TrialDirectory $OutputRoot
Write-Host "A09 output: $run"
$session = (Get-Process -Id $PID).SessionId
$logical = [Environment]::ProcessorCount
$dwm = @(Get-Process -Name dwm | Where-Object SessionId -eq $session)
if ($dwm.Count -ne 1) { throw 'Expected one session compositor' }
$dwmBirth = $null
$background = @(Get-Process -Name gwin-grid,gwin-preview,gwin-counter -ErrorAction SilentlyContinue |
    Where-Object SessionId -eq $session)
if ($background.Count -and !$Smoke) {
    throw 'A previous experiment is open in this session. Close it before measuring the E0 baseline.'
}
$os = Get-ItemProperty 'HKLM:\SOFTWARE\Microsoft\Windows NT\CurrentVersion'
$mode = if ($Static) { 'static' } else { 'live' }
$meta = [ordered]@{
    Status='IN_PROGRESS'; StartUtc=[datetime]::UtcNow.ToString('o'); Counts=$Counts
    Repetitions=$Repetitions; StabilizeSeconds=$StabilizeSeconds; SampleSeconds=$SampleSeconds
    Smoke=[bool]$Smoke; BackgroundPrototypes=@($background | ForEach-Object ProcessName)
    Mode=$mode; LogicalProcessors=$logical; Windows="$($os.EditionID) $($os.DisplayVersion) $($os.CurrentBuild).$($os.UBR)"
    Session=$session; Remote=[TrialMetrics]::GetSystemMetrics(0x1000); PowerScheme=(& powercfg /getactivescheme | Out-String).Trim()
    PowerLine=[Windows.Forms.SystemInformation]::PowerStatus.PowerLineStatus.ToString()
    Adapters=@(Get-CimInstance Win32_VideoController | Select-Object Name, DriverVersion, CurrentHorizontalResolution, CurrentVerticalResolution, CurrentRefreshRate)
    Screens=@([Windows.Forms.Screen]::AllScreens | ForEach-Object { "$($_.DeviceName) $($_.Bounds)" })
    Commit=(& git -C "$PSScriptRoot/.." rev-parse HEAD); GPURequested=!$SkipGpu
    GridSHA256=(Get-FileHash (Join-Path $Bin 'gwin-grid.exe')).Hash
    CounterSHA256=(Get-FileHash (Join-Path $Bin 'gwin-counter.exe')).Hash
}
function Save-Metadata { $meta | ConvertTo-Json -Depth 5 | Set-Content (Join-Path $run 'metadata.json') -Encoding UTF8 }
Save-Metadata
$order = 0
$series = Join-Path $run 'samples.jsonl'
$engines = Join-Path $run 'gpu.jsonl'
$summary = Join-Path $run 'summary.csv'
$errors = Join-Path $run 'collection-errors.jsonl'
$sources = @()
$viewer = $null
try {
    for ($rep = 0; $rep -lt $Repetitions; $rep++) {
        for ($j = 0; $j -lt $Counts.Count; $j++) {
            $n = $Counts[($j + $rep) % $Counts.Count]
            $block = New-TrialDirectory $run
            $sources = @(Start-TrialSources $Bin $n $block $mode)
            for ($k = 0; $k -lt 3; $k++) {
                $stage = ($k + $rep + [array]::IndexOf($Counts,$n)) % 3
                $order++
                $file = Join-Path $block "E$stage-internal.csv"
                $targets = @{}
                $targets[$PID]='meter'
                $targets[$dwm[0].Id]='dwm'
                foreach ($source in $sources) { $targets[$source.Id]='source' }
                $submitted = if ($stage -eq 2) { $n } else { 0 }
                if ($stage) {
                    $viewer = Start-TrialGrid $Bin $sources $file -HiddenGrid:($stage -eq 1)
                    $targets[$viewer.Id]='viewer'
                    $null = Wait-TrialState $viewer $file $submitted $n
                }
                $dpi = [TrialMetrics]::GetDpiForWindow($sources[0].MainWindowHandle)
                $case = [ordered]@{Order=$order; N=$n; Rep=$rep+1; Stage="E$stage"; SourceDpi=$dpi;
                    Block=(Split-Path $block -Leaf); StartedUtc=[datetime]::UtcNow.ToString('o')}
                Write-JsonLine (Join-Path $run 'order.jsonl') $case
                Write-Host "Run $order : N=$n E$stage repetition $($rep+1)"
                Start-Sleep -Seconds $StabilizeSeconds
                $previous = @{}
                $clock = [Diagnostics.Stopwatch]::StartNew()
                $points = [Collections.Generic.List[object]]::new()
                $filter = ($targets.Keys | ForEach-Object { "IDProcess=$_" }) -join ' OR '
                $next = 0
                while ($next -le $SampleSeconds) {
                    $wait = $next - $clock.Elapsed.TotalSeconds
                    if ($wait -gt 0) { Start-Sleep -Milliseconds ([int][math]::Ceiling(1000*$wait)) }
                    foreach ($p in $sources) { if ($p.HasExited) { throw 'Measured source exited' } }
                    if ($viewer -and $viewer.HasExited) { throw 'Measured viewer exited' }
                    $raw = @(Get-CimInstance Win32_PerfRawData_PerfProc_Process -Filter $filter)
                    if ($raw.Count -ne $targets.Count) { throw 'Process identity or counter provider unavailable' }
                    $gpu = @{}
                    $gpuStatus = 'skipped'
                    if (!$SkipGpu -and $next -gt 0) {
                        try {
                            $gpuStatus = 'queried'
                            foreach ($e in (Get-CimInstance Win32_PerfFormattedData_GPUPerformanceCounters_GPUEngine -Property Name,UtilizationPercentage -OperationTimeoutSec 5)) {
                                if ($e.Name -notmatch '^pid_(\d+)_' -or !$targets.ContainsKey([int]$Matches[1])) { continue }
                                $id = [int]$Matches[1]
                                if ($null -eq $e.UtilizationPercentage) { continue }
                                $value = [double]$e.UtilizationPercentage
                                if (!$gpu.ContainsKey($id) -or $value -gt $gpu[$id]) { $gpu[$id]=$value }
                                Write-JsonLine $engines ([ordered]@{Order=$order; Slot=$next; Pid=$id; Engine=$e.Name; Percent=$value})
                            }
                        } catch {
                            $gpuStatus = 'failed'
                            $gpu.Clear()
                            Write-JsonLine $errors @{Order=$order; Slot=$next; Operation='GPU CIM'; Error=$_.Exception.Message}
                        }
                    }
                    foreach ($p in $raw) {
                        $id = [int]$p.IDProcess
                        if (!$targets.ContainsKey($id) -or !$p.ElapsedTime) { throw 'Unidentified process sample' }
                        if ($targets[$id] -eq 'dwm') {
                            if ($dwmBirth -and $p.ElapsedTime -ne $dwmBirth) { throw 'DWM restarted' }
                            $dwmBirth = $p.ElapsedTime
                        }
                        $old = $previous[$id]
                        $previous[$id] = $p
                        if (!$old) { continue }
                        if ($old.ElapsedTime -ne $p.ElapsedTime) { throw "Reused PID $id" }
                        $cpu = $null
                        $dt = [decimal]$p.Timestamp_Sys100NS - [decimal]$old.Timestamp_Sys100NS
                        if ($old.Timestamp_Sys100NS -and $dt -gt 0 -and
                            $null -ne $p.PercentProcessorTime -and $null -ne $old.PercentProcessorTime) {
                            $delta = [decimal]$p.PercentProcessorTime - [decimal]$old.PercentProcessorTime
                            if ($delta -ge 0) { $cpu = [double](100*$delta/$dt) }
                        }
                        $gui = [TrialMetrics]::Gui($id)
                        $row = [ordered]@{Order=$order; N=$n; Rep=$rep+1; Stage="E$stage"; Slot=$next
                            Elapsed=$clock.Elapsed.TotalSeconds; Utc=[datetime]::UtcNow.ToString('o')
                            Role=$targets[$id]; Pid=$id; Birth="$($p.ElapsedTime)"; CpuCorePct=$cpu
                            CpuTotalPct=$(if ($null -ne $cpu) { $cpu/$logical })
                            WorkingSet=$p.WorkingSet; WorkingSetPrivate=$p.WorkingSetPrivate; PrivateBytes=$p.PrivateBytes
                            Handles=$p.HandleCount; Threads=$p.ThreadCount; GDI=$gui[0]; USER=$gui[1]
                            GuiError=$gui[2]; GpuQuery=$gpuStatus; GpuMaxEnginePct=$gpu[$id]}
                        Write-JsonLine $series $row
                        $points.Add([pscustomobject]$row)
                    }
                    foreach ($source in $sources) { if ($source.HasExited) { throw 'Source lost during collection' } }
                    if ($viewer -and $viewer.HasExited) { throw 'Viewer lost during collection' }
                    # Capture the interval ending at the horizon even if CIM overran a slot.
                    if ($next -eq $SampleSeconds) { break }
                    $next = [math]::Min($SampleSeconds,[math]::Max($next+1, [math]::Floor($clock.Elapsed.TotalSeconds)+1))
                }
                if ($viewer) {
                    $null = Wait-TrialState $viewer $file $submitted $n
                    $null = $viewer.CloseMainWindow()
                    if (!$viewer.WaitForExit(5000) -or $viewer.ExitCode -ne 0) { throw 'Grid shutdown failed' }
                    $history = @(Import-Csv $file)
                    $started = $false
                    foreach ($r in $history) {
                        if ($r.Event -eq 'start') { $started=$true }
                        if ($started -and $r.Event -ne 'exit' -and ([int]$r.Submitted -ne $submitted -or [int]$r.Active -ne $n)) {
                            throw 'Scenario changed during measurement'
                        }
                    }
                    if ($history[-1].Event -ne 'exit' -or $history[-1].Outstanding -ne '0') { throw 'Missing clean exit record' }
                    Stop-TrialProcesses $viewer
                    $viewer = $null
                }
                Export-TrialSummary $points $summary
            }
            Stop-TrialProcesses $sources
            $sources = @()
        }
    }
    $meta.Status='COMPLETE'
} catch {
    Write-JsonLine $errors @{Order=$order; Operation='trial'; Error=$_.Exception.Message}
    throw
} finally {
    if ($meta.Status -ne 'COMPLETE') { $meta.Status='INCOMPLETE' }
    Stop-TrialProcesses $viewer
    Stop-TrialProcesses $sources
    $dwm[0].Dispose()
    $trialJob.Dispose()
    Save-Metadata
}
