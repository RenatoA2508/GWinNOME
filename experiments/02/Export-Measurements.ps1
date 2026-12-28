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
$directory = (Resolve-Path -LiteralPath $CampaignDirectory).Path
$rows = foreach ($file in Get-ChildItem -LiteralPath $directory -Filter '*.pass' -File | Sort-Object Name) {
    $marker = Get-Content -Raw -LiteralPath $file.FullName | ConvertFrom-Json
    if ([IO.Path]::GetFileName($marker.trace) -cne $marker.trace) { throw "Invalid marker $($file.Name)." }
    $trace = Join-Path $directory $marker.trace
    if ((Get-FileHash -LiteralPath $trace -Algorithm SHA256).Hash -cne $marker.traceSHA256) {
        throw "Trace hash mismatch for $($file.Name)."
    }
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
    [pscustomobject][ordered]@{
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
}
$rows | Export-Csv -LiteralPath $Output -Delimiter "`t" -Encoding UTF8 -NoTypeInformation -NoClobber
