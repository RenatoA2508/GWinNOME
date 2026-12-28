[CmdletBinding()]
param(
    [Parameter(Mandatory)][string]$InputCsv,
    [Parameter(Mandatory)][string]$Output
)
$ErrorActionPreference = 'Stop'
$culture = [Globalization.CultureInfo]::InvariantCulture
$period = 1000.0/60
$rows = @(Import-Csv -LiteralPath $InputCsv)
if (!$rows.Count) { throw 'No timing observations. Leave the corresponding result NOT MEASURED.' }
$seen = @{}
$groups = @{}
foreach ($row in $rows) {
    if ($row.variant -notmatch '^[ABCD]$' -or
        $row.metric -notin 'display_interval','visible_response','first_image_cold','first_image_warm' -or
        $row.method -notin 'optical','attributed_etw' -or
        ($row.method -eq 'attributed_etw' -and $row.metric -ne 'display_interval') -or
        [string]::IsNullOrWhiteSpace($row.observation)) {
        throw 'Expected variant, metric, method, observation and ms for a qualified display event or optical observation.'
    }
    $ms = [double]::Parse($row.ms, $culture)
    if ($ms -lt 0 -or [double]::IsNaN($ms) -or [double]::IsInfinity($ms) -or
        ($row.metric -eq 'display_interval' -and $ms -eq 0)) { throw 'Invalid observed duration.' }
    $group = "$($row.variant)/$($row.metric)/$($row.method)"
    $id = "$group/$($row.observation)"
    if ($seen.ContainsKey($id)) { throw "Duplicate observation $id." }
    $seen[$id] = $true
    if (!$groups.ContainsKey($group)) { $groups[$group] = [System.Collections.Generic.List[double]]::new() }
    $groups[$group].Add($ms)
}
$sourceHash = (Get-FileHash -LiteralPath $InputCsv -Algorithm SHA256).Hash
$summary = foreach ($key in $groups.Keys | Sort-Object) {
    $variant,$metric,$method = $key -split '/'
    $values = @($groups[$key] | Sort-Object)
    $n = $values.Count
    $cadence = $metric -eq 'display_interval'
    [pscustomobject][ordered]@{
        variant=$variant; metric=$metric; method=$method; n=$n
        p50_ms=$values[[int][Math]::Ceiling(.50*$n)-1].ToString('F4',$culture)
        p95_ms=$values[[int][Math]::Ceiling(.95*$n)-1].ToString('F4',$culture)
        p99_ms=$values[[int][Math]::Ceiling(.99*$n)-1].ToString('F4',$culture)
        pct_within_1_5_periods=if ($cadence) {
            (100.0*@($values | Where-Object { $_ -le 1.5*$period }).Count/$n).ToString('F4',$culture)
        }
        slots_skipped_estimate=if ($cadence) {
            ($values | ForEach-Object { [Math]::Max(0,[Math]::Floor($_/$period+.5)-1) } | Measure-Object -Sum).Sum
        }
        input_sha256=$sourceHash
    }
}
$summary | Export-Csv -LiteralPath $Output -Delimiter "`t" -Encoding UTF8 -NoTypeInformation -NoClobber
