[CmdletBinding()]
param(
    [Parameter(Mandatory)][string]$Trace,
    [Parameter(Mandatory)][string]$Output
)
$ErrorActionPreference = 'Stop'
$hash = (Get-FileHash -LiteralPath $Trace -Algorithm SHA256).Hash
function Read-Fields([string]$Line) {
    $fields = @{}
    foreach ($item in [regex]::Matches($Line, '(\w+)=([^ ]+)')) {
        $fields[$item.Groups[1].Value] = $item.Groups[2].Value
    }
    $fields
}
$variant = $null
$cycle = 0
$records = [System.Collections.Generic.List[object]]::new()
$last = $null
foreach ($line in Get-Content -LiteralPath $Trace) {
    if ($line -match '^t=[\d.]+ variant=([12])$') {
        $next = if ($Matches[1] -eq '1') { 'B' } else { 'C' }
        if ($variant -and $variant -ne $next) { throw 'Trace changes variant.' }
        $variant = $next
    }
    if ($line -like 'sample phase=*') {
        $item = Read-Fields $line
        if ($item.phase -eq 'visible') { ++$cycle }
        $last = [ordered]@{
            variant=$variant; cycle=$cycle; phase=$item.phase; qpc_s=$item.t
            ws_bytes=$item.ws_bytes; private_ws_bytes=$item.private_ws_bytes; private_bytes=$item.private_bytes
            handles=$item.handles; user=$item.user; gdi=$item.gdi; threads=$null
            dwm=$item.dwm; wgc=$item.wgc; pool_nominal_bytes=$item.pool_nominal_bytes; animations=$item.animations
            draws=$item.draws; presents=$item.presents; commits=$item.commits
            dxgi_local_usage_bytes=$null; dxgi_local_budget_bytes=$null
            dxgi_nonlocal_usage_bytes=$null; dxgi_nonlocal_budget_bytes=$null
            trace_sha256=$hash
        }
        $records.Add($last)
    } elseif ($last -and $line -match '^threads phase=\S+ count=(\d+)') {
        $last.threads=$Matches[1]
    } elseif ($last -and $line -match '^gpu segment=([01]) usage_bytes=(\d+) budget_bytes=(\d+)') {
        $segment = if ($Matches[1] -eq '0') { 'local' } else { 'nonlocal' }
        $last["dxgi_${segment}_usage_bytes"]=$Matches[2]
        $last["dxgi_${segment}_budget_bytes"]=$Matches[3]
    }
}
if (!$variant -or !$cycle -or $records.Count -lt 2) { throw 'No B/C cycle samples.' }
$records | ForEach-Object { [pscustomobject]$_ } |
    Export-Csv -LiteralPath $Output -Delimiter "`t" -Encoding UTF8 -NoTypeInformation -NoClobber
