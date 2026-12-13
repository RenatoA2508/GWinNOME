[CmdletBinding()]
param([Parameter(Mandatory)][string]$Bin,[Parameter(Mandatory)][string]$OutputRoot)
$ErrorActionPreference='Stop'
$run=Join-Path $OutputRoot ([guid]::NewGuid().ToString('N'))
$null=New-Item -Type Directory -Path $run
$run=(Resolve-Path -LiteralPath $run).Path
Write-Host "Window tests $run"
$children=[Collections.Generic.List[Diagnostics.Process]]::new()
function Start-WindowTest($Kind,$Options,$Name) {
    $app=Join-Path $Bin "gwin-window-$Kind.exe"
    $child=Start-Process $app -WindowStyle Hidden -PassThru -ArgumentList "$Options --log ""$run\$Name.csv"""
    $children.Add($child)
    return $child
}
function Confirm-Exit($Process,$Code) {
    if (!$Process.WaitForExit(20000) -or $Process.ExitCode -ne $Code) { throw "Expected exit $Code" }
}
function Confirm-Teardown($Name) {
    $end=Import-Csv "$run\$Name.csv" | Select-Object -Last 1
    if ($end.reason -ne 'stop' -or $end.hooks -ne '0' -or $end.wts -ne '0') { throw 'Hook/WTS debt' }
}
try {
    $failed=Start-WindowTest observer '--measure --seconds 1 --fail-hook 5' 'fault'
    Confirm-Exit $failed 1
    Confirm-Teardown 'fault'
    $source=Start-WindowTest fixture '--mode static --count 5 --seconds 7' 'preexisting'
    Start-Sleep -Milliseconds 500
    $doomed=Start-WindowTest observer '--measure --seconds 12 --audit' 'killed'
    Start-Sleep -Milliseconds 1200
    if ($doomed.HasExited -or !(Import-Csv "$run\killed.csv.audit.csv" |
            Where-Object { $_.synthetic -eq '5' -and $_.syntheticDiff -eq '0' })) { throw 'No initial audit' }
    $doomed.Kill()
    if (!$doomed.WaitForExit(5000) -or $source.HasExited) { throw 'Kill isolation' }
    $next=Start-WindowTest observer '--measure --seconds 3 --audit --health 5' 'restart'
    Confirm-Exit $next 0
    Confirm-Teardown 'restart'
    $audit=Import-Csv "$run\restart.csv.audit.csv" | Select-Object -Last 1
    if ($source.HasExited -or $audit.complete -ne '1' -or $audit.synthetic -ne '5' -or
        $audit.syntheticDiff -ne '0' -or $audit.syntheticUnknown -ne '0') { throw 'Restart inventory' }
    Confirm-Exit $source 0

    $observer=Start-WindowTest observer '--measure --seconds 12 --audit' 'live'
    Start-Sleep -Milliseconds 500
    $fixture=Start-WindowTest fixture '--mode lifecycle' 'own'
    Confirm-Exit $fixture 0
    Confirm-Exit $observer 0
    Confirm-Teardown 'live'
    $audit=@(Import-Csv "$run\live.csv.audit.csv" | Where-Object complete -eq 1)
    $states=@(Import-Csv "$run\live.csv.states.csv")
    $ops=@(Import-Csv "$run\own.csv")
    if ($ops.Count -ne 24 -or @($ops | Where-Object ok -ne 1).Count) { throw 'Fixture readback' }
    $initial=$null
    foreach ($op in $ops[8..15]) {
        $time=[long]$op.confirm+([long]$op.hz/2)
        $v=$audit | Where-Object { [long]$_.qpc -ge $time } | Select-Object -First 1
        $rows=@($states | Where-Object version -eq $v.version)
        if ($v.synthetic -ne '8' -or $v.syntheticDiff -ne '0' -or $v.syntheticUnknown -ne '0' -or
            $rows.Count -ne 8 -or @($rows.tag | Sort-Object -Unique).Count -ne 8) { throw "Audit $($op.action)" }
        $entry=$rows | Where-Object tag -eq '1'
        if (!$initial) {
            $initial=$entry.instance
            foreach ($created in $ops[0..7]) {
                $row=$rows | Where-Object tag -eq $created.tag
                if ($row.visible -ne $created.visible -or $row.show -ne $created.show -or
                    $row.ownerTag -ne $created.ownerTag) { throw "Mixed fixture $($created.tag)" }
            }
            if (($rows | Where-Object tag -eq 8).reason -ne '5') { throw 'Tool reason' }
        }
        if ($initial -eq '0' -or $initial -ne $entry.instance) { throw "Identity changed on $($op.action)" }
        foreach ($field in 'visible','show','left','top','right','bottom') {
            if ($entry.$field -ne $op.$field) { throw "Mismatch $field on $($op.action)" }
        }
    }
    if ($audit[-1].synthetic -ne '0' -or $audit[-1].syntheticDiff -ne '0') { throw 'Residual source' }
} finally {
    foreach ($p in $children) {
        if (!$p.HasExited) { $p.Kill(); $null=$p.WaitForExit(5000) }
        $p.Dispose()
    }
}
