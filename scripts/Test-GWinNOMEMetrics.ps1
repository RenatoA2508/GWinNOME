param([Parameter(Mandatory)][string]$OutputRoot)
$ErrorActionPreference='Stop'
. "$PSScriptRoot/Experiment-01A.ps1"
. "$PSScriptRoot/Trial-Metrics.ps1"
$thread = [Threading.Thread]::CurrentThread
$original = $thread.CurrentCulture
try {
    foreach ($name in 'en-US','es-EC','de-DE') {
        $thread.CurrentCulture = [Globalization.CultureInfo]::GetCultureInfo($name)
        $dir = New-TrialDirectory $OutputRoot
        $row = [pscustomobject]@{N=1; Rep=1; Stage='E2'; Order=1; Slot=1; Role='viewer';
            CpuCorePct=15.6172; CpuTotalPct=0; GpuMaxEnginePct=$null}
        $json = Join-Path $dir 'sample.jsonl'
        $csv = Join-Path $dir 'summary.csv'
        Write-JsonLine $json $row
        $decoded = Get-Content $json | ConvertFrom-Json
        if ($decoded.CpuCorePct -ne 15.6172 -or $null -ne $decoded.GpuMaxEnginePct) { throw "JSON $name" }
        Export-TrialSummary @($decoded) $csv
        $summary = @(Import-Csv $csv)
        $cpu = $summary | Where-Object Metric -eq CpuCorePct
        $zero = $summary | Where-Object Metric -eq CpuTotalPct
        $missing = $summary | Where-Object Metric -eq GpuMaxEnginePct
        if ($cpu.Mean -ne '15.6172' -or $zero.Mean -ne '0' -or $missing.Mean -ne '' -or $missing.Valid -ne '0') {
            throw "Culture regression in $name"
        }
    }
} finally { $thread.CurrentCulture = $original; $trialJob.Dispose() }
