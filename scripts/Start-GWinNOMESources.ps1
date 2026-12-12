[CmdletBinding()]
param(
    [ValidateSet(1,5,10,20)][int]$Count = 5,
    [ValidateSet('live','static','protected','tool')][string]$Mode = 'live',
    [switch]$Grid, [switch]$HiddenGrid, [switch]$ObserveMinimized,
    [int]$Left=20, [int]$Top=20, [ValidateRange(1,65535)][int]$Width=480,
    [ValidateRange(1,65535)][int]$Height=300, [int]$StepX=48, [int]$StepY=48,
    [string]$Bin = "$PSScriptRoot/../out/01a-r2/bin",
    [string]$OutputRoot = "$env:LOCALAPPDATA/GWinNOME/trials"
)
. "$PSScriptRoot/Experiment-01A.ps1"
$run = New-TrialDirectory $OutputRoot
$sources = @()
$viewer = $null
try {
    $sources = @(Start-TrialSources $Bin $Count $run $Mode $Left $Top $Width $Height $StepX $StepY)
    Write-Host "Sources and PID manifest: $run"
    if ($Grid) {
        $viewer = Start-TrialGrid $Bin $sources (Join-Path $run 'internal.csv') -HiddenGrid:$HiddenGrid -ObserveMinimized:$ObserveMinimized
    }
    $null = Read-Host 'Press Enter to close this trial'
} finally {
    Stop-TrialProcesses $viewer
    Stop-TrialProcesses $sources
    $trialJob.Dispose()
}
