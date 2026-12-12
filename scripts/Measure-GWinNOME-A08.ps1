[CmdletBinding()]
param(
    [ValidateRange(1,20)][int]$Repetitions=1,
    [ValidateRange(0,600)][int]$StabilizeSeconds=30,
    [ValidateRange(1,600)][int]$SampleSeconds=60,
    [switch]$SkipGpu,
    [string]$Bin="$PSScriptRoot/../out/01a-r2/bin",
    [string]$OutputRoot="$env:LOCALAPPDATA/GWinNOME/metrics"
)
# Controlled N=1 replication uses the same collector and internal telemetry as A09.
& "$PSScriptRoot/Measure-GWinNOME-A09.ps1" -Counts 1 -Repetitions $Repetitions -Bin $Bin -OutputRoot $OutputRoot -StabilizeSeconds $StabilizeSeconds -SampleSeconds $SampleSeconds -SkipGpu:$SkipGpu
