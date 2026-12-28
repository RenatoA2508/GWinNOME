[CmdletBinding()]
param(
    [Parameter(Mandatory)][string]$CampaignDirectory,
    [Parameter(Mandatory)][string]$Output
)
$ErrorActionPreference = 'Stop'
$culture = [Globalization.CultureInfo]::InvariantCulture

function Read-Fields([string]$Line) {
    $fields = @{}
    foreach ($field in [regex]::Matches($Line, '(\w+)=([^ ]+)')) {
        $fields[$field.Groups[1].Value] = $field.Groups[2].Value
    }
    $fields
}
function Read-Number($Fields, [string]$Key) {
    if ($Fields.ContainsKey($Key)) { [double]::Parse($Fields[$Key], $culture) }
}
function Read-DwmPerf($First, $Last, [double]$Logical) {
    $result = @{ interval = $null; core = $null; normalized = $null }
    if ($First.identity -and $First.identity -ceq $Last.identity -and $First.id -eq $Last.id -and
        [decimal]$Last.t100ns -gt [decimal]$First.t100ns -and [decimal]$Last.cpu100ns -ge [decimal]$First.cpu100ns) {
        $span = [decimal]$Last.t100ns - [decimal]$First.t100ns
        $core = 1000*([decimal]$Last.cpu100ns - [decimal]$First.cpu100ns)/$span
        $result.interval = ($span/10000000).ToString('F6',$culture)
        $result.core = $core.ToString('F6',$culture)
        if ($Logical -gt 0) { $result.normalized = ($core/($Logical*10)).ToString('F6',$culture) }
    }
    $result
}
$directory = (Resolve-Path -LiteralPath $CampaignDirectory).Path
$environment = Join-Path $directory 'environment.json'
$hostLogical = if (Test-Path -LiteralPath $environment) {
    ((Get-Content -Raw -LiteralPath $environment | ConvertFrom-Json).cpu |
        Measure-Object NumberOfLogicalProcessors -Sum).Sum
}
$rows = foreach ($file in Get-ChildItem -LiteralPath $directory -Filter '*.pass' -File | Sort-Object Name) {
    $marker = Get-Content -Raw -LiteralPath $file.FullName | ConvertFrom-Json
    if ([IO.Path]::GetFileName($marker.trace) -cne $marker.trace) { throw "Invalid marker $($file.Name)." }
    $trace = Join-Path $directory $marker.trace
    if ((Get-FileHash -LiteralPath $trace -Algorithm SHA256).Hash -cne $marker.traceSHA256) {
        throw "Trace hash mismatch for $($file.Name)."
    }
    $row = [ordered]@{
        case=$marker.case; phase=$null; elapsed_s=$null; cpu_pct_machine=$null; core_ms_s=$null
        ws_bytes=$null; private_ws_bytes=$null; private_bytes=$null; handles=$null; user=$null; gdi=$null
        dwm_relations=$null; wgc_sessions=$null; pool_nominal_bytes=$null
        draws_delta=$null; presents_delta=$null; commits_delta=$null; wgc_frames_delta=$null
        fixture_paint_ms_total=$null; trace_sha256=$marker.traceSHA256
        dwm_interval_s=$null; dwm_core_ms_s=$null; dwm_cpu_pct_machine=$null
        dwm_ws_bytes=$null; dwm_private_ws_bytes=$null; dwm_private_bytes=$null
    }
    if ($marker.arguments -eq 'windows-without-lab') {
        $baseline = Get-Content -Raw -LiteralPath $trace | ConvertFrom-Json
        $row.phase = 'windows_no_lab'
        $row.elapsed_s = ($baseline.measurementEnd-$baseline.measurementStart).ToString('F6',$culture)
        $firstDwm = $baseline.dwmBefore
        $lastDwm = $baseline.dwmAfter
        $logical = $hostLogical
    } else {
    $lines = Get-Content -LiteralPath $trace
    $envLine = $lines | Where-Object { $_ -like 'environment *' } | Select-Object -First 1
    $begin = $lines | Where-Object { $_ -match '^sample phase=(visible|idle_start|baseline_start) ' } | Select-Object -First 1
    $end = $lines | Where-Object { $_ -match '^sample phase=(active|idle_end|baseline_end) ' } | Select-Object -First 1
    if (!$envLine -or !$begin -or !$end) { continue }
    $startFields = Read-Fields $begin
    $endFields = Read-Fields $end
    $logical = Read-Number (Read-Fields $envLine) 'logical_cpu'
    $duration = (Read-Number $endFields 't') - (Read-Number $startFields 't')
    $coreMs = if ($duration -gt 0 -and $endFields.ContainsKey('cpu_100ns') -and $startFields.ContainsKey('cpu_100ns')) {
        ((Read-Number $endFields 'cpu_100ns') - (Read-Number $startFields 'cpu_100ns')) / (10000*$duration)
    }
    $cpuPct = if ($null -ne $coreMs -and $logical -gt 0) { $coreMs / ($logical*10) }
    $labValues = [ordered]@{
        case = $marker.case
        phase = $endFields.phase
        elapsed_s = $duration.ToString('F6',$culture)
        cpu_pct_machine = if ($null -ne $cpuPct) { $cpuPct.ToString('F6',$culture) }
        core_ms_s = if ($null -ne $coreMs) { $coreMs.ToString('F6',$culture) }
        ws_bytes = $endFields.ws_bytes
        private_ws_bytes = $endFields.private_ws_bytes
        private_bytes = $endFields.private_bytes
        handles = $endFields.handles
        user = $endFields.user
        gdi = $endFields.gdi
        dwm_relations = $endFields.dwm
        wgc_sessions = $endFields.wgc
        pool_nominal_bytes = $endFields.pool_nominal_bytes
        draws_delta = (Read-Number $endFields 'draws') - (Read-Number $startFields 'draws')
        presents_delta = (Read-Number $endFields 'presents') - (Read-Number $startFields 'presents')
        commits_delta = (Read-Number $endFields 'commits') - (Read-Number $startFields 'commits')
        wgc_frames_delta = (Read-Number $endFields 'frames') - (Read-Number $startFields 'frames')
        fixture_paint_ms_total = $endFields.fixture_paint_ms
        trace_sha256 = $marker.traceSHA256
    }
        foreach ($field in $labValues.Keys) { $row[$field]=$labValues[$field] }
        $firstDwm = $null
        $lastDwm = $null
        if (@($marker.dwmSamples).Count -eq 2) {
            $firstDwm = $marker.dwmSamples[0].perf
            $lastDwm = $marker.dwmSamples[1].perf
        }
    }
    $dwm = Read-DwmPerf $firstDwm $lastDwm $logical
    $row.dwm_interval_s=$dwm.interval
    $row.dwm_core_ms_s=$dwm.core
    $row.dwm_cpu_pct_machine=$dwm.normalized
    $row.dwm_ws_bytes=$lastDwm.wsBytes
    $row.dwm_private_ws_bytes=$lastDwm.privateWsBytes
    $row.dwm_private_bytes=$lastDwm.privateBytes
    [pscustomobject]$row
}
$rows | Export-Csv -LiteralPath $Output -Delimiter "`t" -Encoding UTF8 -NoTypeInformation -NoClobber
