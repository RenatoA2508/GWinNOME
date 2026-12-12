[CmdletBinding()]
param(
    [ValidateSet(1,5,10,20)][int]$Count = 5,
    [ValidateSet(30,100,1000)][int[]]$Cycles = @(30,100,1000),
    [string]$Bin = "$PSScriptRoot/../out/01a-r2/bin",
    [string]$OutputRoot = "$env:LOCALAPPDATA/GWinNOME/stability"
)
. "$PSScriptRoot/Experiment-01A.ps1"
$run = New-TrialDirectory $OutputRoot
Write-Host "Stability time series: $run"
$sources = @()
$viewer = $null
try {
    $sources = @(Start-TrialSources $Bin $Count $run 'live')
    foreach ($n in $Cycles) {
        $file = Join-Path $run "cycles-$n.csv"
        $viewer = Start-TrialGrid $Bin $sources $file -Cycles $n
        if (!$viewer.WaitForExit(180000) -or $viewer.ExitCode -ne 0) { throw "Failed at $n cycles" }
        $rows = @(Import-Csv $file)
        $last = $rows[-1]
        if ($rows[0].Outstanding -ne '0' -or $last.Event -ne 'exit' -or $last.Outstanding -ne '0' -or
            $last.PendingRelease -ne '0' -or [int]$last.Registered -ne $n*$Count -or
            $last.Released -ne $last.Registered -or [int]$last.Cycle -ne $n) { throw "Unbalanced $n cycles" }
        $shows = @($rows | Where-Object Event -eq 'show')
        $hides = @($rows | Where-Object Event -eq 'hide')
        if ($shows.Count -ne $n -or $hides.Count -ne $n -or
            @($shows | Where-Object { [int]$_.Submitted -ne $Count }).Count -or
            @($hides | Where-Object { $_.Outstanding -ne '0' }).Count) { throw "Incomplete cycle history" }
        Stop-TrialProcesses $viewer
        $viewer = $null
    }
    $file = Join-Path $run 'viewer-terminated.csv'
    $viewer = Start-TrialGrid $Bin $sources $file
    $null = Wait-TrialState $viewer $file $Count $Count
    $viewer.Kill()
    if (!$viewer.WaitForExit(5000)) { throw 'Owned grid did not terminate' }
    $viewer.Dispose()
    $viewer = $null
    # Reopen against the exact same source processes after ungraceful destination loss.
    $file = Join-Path $run 'unexpected-exit.csv'
    $viewer = Start-TrialGrid $Bin $sources $file
    $null = Wait-TrialState $viewer $file $Count $Count
    $sources[0].Kill()
    $sources[0].WaitForExit()
    $null = Wait-TrialState $viewer $file ($Count-1) ($Count-1)
    $null = $viewer.CloseMainWindow()
    if (!$viewer.WaitForExit(5000) -or $viewer.ExitCode -ne 0 -or (Get-TrialState $file).Outstanding -ne '0') {
        throw 'Failed recovery after source loss'
    }
} finally {
    Stop-TrialProcesses $viewer
    Stop-TrialProcesses $sources
    $trialJob.Dispose()
}
