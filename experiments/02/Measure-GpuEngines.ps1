[CmdletBinding()]
param(
    [Parameter(Mandatory)][int]$LabProcessId,
    [Parameter(Mandatory)][string]$Output,
    [ValidateRange(2, 30)][int]$Samples = 10,
    [ValidateRange(500, 10000)][int]$IntervalMs = 2000
)
$ErrorActionPreference = 'Stop'
$lab = Get-Process -Id $LabProcessId
$observer = Get-Process -Id $PID
if ($lab.ProcessName -ne 'gwin-render-lab' -or $lab.SessionId -ne $observer.SessionId) {
    throw 'Select the render lab process in the current session.'
}
$dwm = @(Get-Process -Name dwm | Where-Object SessionId -eq $lab.SessionId)
$roles = @{}
$roles[$lab.Id] = 'lab'
foreach ($compositor in $dwm) { $roles[$compositor.Id] = 'dwm' }
$frequency = [Diagnostics.Stopwatch]::Frequency
$enginePattern = '^pid_(\d+)_luid_(0x[0-9a-f]+_0x[0-9a-f]+)_phys_(\d+)_eng_(\d+)_engtype_([^#]+)'
$rows = for ($i = 0; $i -lt $Samples; $i++) {
    if ($lab.HasExited) { throw 'The render lab exited before the sample series completed.' }
    $start = [Diagnostics.Stopwatch]::GetTimestamp()
    $observer.Refresh()
    $cpuStart = $observer.TotalProcessorTime.TotalMilliseconds
    $counterError = $null
    $counters = @()
    try {
        $counters = @(Get-CimInstance -ClassName Win32_PerfFormattedData_GPUPerformanceCounters_GPUEngine -Property Name,UtilizationPercentage -OperationTimeoutSec 4)
    } catch {
        $counterError = $_.Exception.Message
    }
    $end = [Diagnostics.Stopwatch]::GetTimestamp()
    $observer.Refresh()
    $cpuMs = $observer.TotalProcessorTime.TotalMilliseconds-$cpuStart
    $utc = [DateTimeOffset]::UtcNow.ToString('o')
    $found = @{}
    foreach ($counter in $counters) {
        if ($counter.Name -notmatch $enginePattern) { continue }
        $enginePid = [int]$Matches[1]
        if (!$roles.ContainsKey($enginePid)) { continue }
        $found[$roles[$enginePid]] = $true
        [pscustomobject][ordered]@{
            sample=$i; role=$roles[$enginePid]; utc=$utc; qpc_start=$start; qpc_end=$end; qpc_hz=$frequency
            observer_query_cpu_ms=$cpuMs; adapter_luid=$Matches[2]; node=$Matches[3]; engine=$Matches[4]
            engine_type=$Matches[5]; utilization_pct=$counter.UtilizationPercentage; counter_error=$null
        }
    }
    foreach ($role in @('lab','dwm')) {
        if ($found.ContainsKey($role)) { continue }
        [pscustomobject][ordered]@{
            sample=$i; role=$role; utc=$utc; qpc_start=$start; qpc_end=$end; qpc_hz=$frequency
            observer_query_cpu_ms=$cpuMs; adapter_luid=$null; node=$null; engine=$null
            engine_type=$null; utilization_pct=$null; counter_error=$counterError
        }
    }
    if ($i -lt $Samples-1) { Start-Sleep -Milliseconds $IntervalMs }
}
$rows | Export-Csv -LiteralPath $Output -Delimiter "`t" -Encoding UTF8 -NoTypeInformation -NoClobber
