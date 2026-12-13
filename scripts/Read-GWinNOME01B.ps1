[CmdletBinding()]
param([Parameter(Mandatory)][string]$Run)
$ErrorActionPreference='Stop'
$Run=(Resolve-Path -LiteralPath $Run).Path
if (!(Test-Path -LiteralPath (Join-Path $Run 'complete.txt'))) { throw 'Incomplete trial' }
$meta=Get-Content (Join-Path $Run 'manifest.json') -Raw | ConvertFrom-Json
$ms=1000.0/$meta.hz
$latency=[Collections.Generic.List[object]]::new()
$usage=[Collections.Generic.List[object]]::new()
$reports=[Collections.Generic.List[object]]::new()

function Test-Rectangle($A,$B) {
    return ($null -ne $A -and $null -ne $B -and $A.left -ne '' -and
        $A.left -eq $B.left -and $A.top -eq $B.top -and $A.right -eq $B.right -and $A.bottom -eq $B.bottom)
}
function Add-WindowSamples($Rows,$Phase,$From,$To) {
    if (!$From -or !$To -or $To -le $From) { return }
    foreach ($group in ($Rows | Group-Object role)) {
        $values=@($group.Group | Where-Object { [long]$_.qpc -ge $From -and [long]$_.qpc -le $To -and !$_.error })
        $result=[ordered]@{run=$name; phase=$Phase; role=$group.Name; samples=$values.Count
            seconds=$null; coreMsPerSec=$null; cpu=$null; working=$null; resident=$null
            commit=$null; handles=$null; threads=$null; wakeups=$null}
        if ($values.Count -ge 2) {
            $elapsed=([long]$values[-1].qpc-[long]$values[0].qpc)/$meta.hz
            $result.seconds=$elapsed
            $result.coreMsPerSec=([long]$values[-1].cpu100ns-[long]$values[0].cpu100ns)/10000.0/$elapsed
            $result.cpu=$result.coreMsPerSec/(10*$meta.logical)
        }
        foreach ($field in 'working','resident','commit','handles','threads') {
            $data=@(foreach ($row in $values) { if ($row.$field -ne '') { [long]$row.$field } })
            if ($data.Count) { $result[$field]=($data | Measure-Object -Maximum).Maximum }
        }
        $usage.Add([pscustomobject]$result)
    }
}

foreach ($inputFile in Get-ChildItem -LiteralPath $Run -Filter '*.fixture.csv') {
    $name=$inputFile.Name.Replace('.fixture.csv','')
    $p=Join-Path $Run $name
    $fixture=@(Import-Csv -LiteralPath $inputFile.FullName)
    $normal=@($fixture | Where-Object action -eq normal)
    $burst=@($fixture | Where-Object action -eq burst)
    $ops=@($fixture | Where-Object action -NotIn 'ready','idleStart','activeStart','burstStart','burstEnd','minute')
    $resource=@(Import-Csv -LiteralPath "$p.resources.csv")
    $times=@{}
    foreach ($f in $fixture) { $times[$f.action]=[long]$f.request }
    Add-WindowSamples $resource 'full' ([long]$resource[0].qpc) ([long]$resource[-1].qpc)
    Add-WindowSamples $resource 'idle' $times.idleStart $times.activeStart
    Add-WindowSamples $resource 'normal' $times.activeStart $times.burstStart
    if ($burst.Count) {
        $prev=$resource | Where-Object { $_.role -eq 'system' -and [long]$_.qpc -lt $times.burstStart } | Select-Object -Last 1
        $next=$resource | Where-Object { $_.role -eq 'system' -and [long]$_.qpc -gt $times.burstEnd } | Select-Object -First 1
        if ($prev -and $next) { Add-WindowSamples $resource 'burstBracket' ([long]$prev.qpc) ([long]$next.qpc+($meta.hz/4)) }
    }
    $report=[ordered]@{ run=$name; operations=$ops.Count; confirmed=@($ops | Where-Object ok -eq 1).Count
        normal=$normal.Count; paired=$null; unmatched=$null; unpairedLocation=$null; events=$null; peak=$null
        merged=$null; lost=$null; overflow=$null; resync=$null; degradedReads=$null; lastUnknown=$null
        lastDenied=$null; lastAfter=$null; hooks=$null; wts=$null; auditChecks=$null; auditDiff=$null
        syntheticDiff=$null; syntheticUnknown=$null; burstDiff=$null; convergenceMs=$null
        duplicateTags=$null; crossedIds=$null; sampleErrors=@($resource | Where-Object error).Count }
    if ($name -match '-stock-') { $reports.Add([pscustomobject]$report); continue }
    $pub=@(Import-Csv -LiteralPath "$p.csv")
    $last=$pub[-1]
    $report.events=$last.received
    $report.lastUnknown=$last.unknown
    $report.lastDenied=$last.denied
    $report.lastAfter=$last.after
    $report.degradedReads=$last.failed
    foreach ($field in 'peak','merged','lost','overflow','resync','hooks','wts') { $report[$field]=$last.$field }
    $states=@{}
    $seen=@{}
    $report.duplicateTags=$report.crossedIds=0
    foreach ($s in Import-Csv -LiteralPath "$p.csv.states.csv") {
        $k=$s.version+'/'+$s.tag
        if ($states.ContainsKey($k)) { $report.duplicateTags++ }
        $states[$k]=$s
        if ($s.instance -eq '0') { continue }
        if ($seen.ContainsKey($s.instance) -and $seen[$s.instance] -ne $s.tag) { $report.crossedIds++ }
        $seen[$s.instance]=$s.tag
    }
    $audit=@()
    if (Test-Path -LiteralPath "$p.csv.audit.csv") {
        $audit=@(Import-Csv -LiteralPath "$p.csv.audit.csv" | Where-Object complete -eq 1)
        $report.auditChecks=$audit.Count
        $report.auditDiff=@($audit | Where-Object { [int]$_.missing+[int]$_.extra+[int]$_.different }).Count
        $report.syntheticDiff=@($audit | Where-Object syntheticDiff -ne 0).Count
        $report.syntheticUnknown=@($audit | Where-Object syntheticUnknown -ne 0).Count
    }
    if ($burst.Count) {
        $expected=@{}
        foreach ($f in $burst) { $expected[$f.tag]=$f }
        $finish=[long]$burst[-1].confirm
        $stable=$finish+$meta.hz/2
        $end=[long]($fixture | Where-Object action -eq destroy | Select-Object -First 1).request
        $prior=$pub | Where-Object { [long]$_.qpc -lt $times.burstStart } | Select-Object -Last 1
        $first=$null
        $level=$null
        foreach ($v in $pub) {
            if ([long]$v.qpc -lt $finish -or [long]$v.qpc -ge $end) { continue }
            $diff=0
            foreach ($tag in $expected.Keys) {
                if (!(Test-Rectangle $states[($v.version+'/'+$tag)] $expected[$tag])) { $diff++ }
            }
            if ([long]$v.qpc -le $stable) { $level=$diff }
            if ($diff -eq 0 -and !$first -and $v.degraded -eq '0' -and $prior -and [int]$v.overflow -gt [int]$prior.overflow) { $first=[long]$v.qpc }
            if ([long]$v.qpc -ge $stable -and $first) { break }
        }
        $report.burstDiff=$level
        $check=$audit | Where-Object { [long]$_.qpc -ge $stable -and [long]$_.qpc -lt $end } | Select-Object -First 1
        if ($first -and $check -and [int]$check.synthetic -eq $expected.Count -and
            $check.syntheticDiff -eq '0' -and $check.syntheticUnknown -eq '0') {
            $report.convergenceMs=($first-$finish)*$ms
        }
    }
    if ($normal.Count) {
        $events=@(Import-Csv -LiteralPath "$p.csv.events.csv" | Where-Object kind -eq 4)
        $cutoff=if ($times.burstStart) { $times.burstStart } else { $times.destroy }
        $paired=0
        $locations=0
        foreach ($e in $events) {
            if ([long]$e.t1 -ge [long]$normal[0].request -and [long]$e.t1 -lt $cutoff) { $locations+=[int]$e.count }
        }
        $next=@{}
        for ($i=$normal.Count-1; $i -ge 0; $i--) {
            $f=$normal[$i]
            $until=if ($next[$f.tag]) { $next[$f.tag] } else { $cutoff }
            $t0=[long]$f.request
            $next[$f.tag]=$t0
            if ($f.ok -ne '1') { continue }
            foreach ($e in $events) {
                $t1=[long]$e.t1
                if ($t1 -lt $t0 -or $t1 -ge $until -or $e.tag -ne $f.tag -or $e.valid -ne '1') { continue }
                if (!(Test-Rectangle $states[($e.version+'/'+$e.tag)] $f)) { continue }
                $t2=[long]$e.t2
                $t3=[long]$e.t3
                $latency.Add([pscustomobject]@{run=$name; delivery=($t1-$t0)*$ms; queue=($t2-$t1)*$ms
                    processing=($t3-$t2)*$ms; internal=($t3-$t1)*$ms; observable=($t3-$t0)*$ms
                    confirmation=([long]$f.confirm-$t0)*$ms})
                $paired++
                break
            }
        }
        $report.paired=$paired
        $report.unmatched=$normal.Count-$paired
        $report.unpairedLocation=$locations-$paired
    }
    $reports.Add([pscustomobject]$report)
}
# Export numeric fields invariantly even on an es-EC host.
function ConvertTo-WindowInvariant {
    process {
        foreach ($property in $_.PSObject.Properties) {
            if ($property.Value -is [double]) {
                $property.Value=$property.Value.ToString('G15',[Globalization.CultureInfo]::InvariantCulture)
            }
        }
        $_
    }
}
$reports | ConvertTo-WindowInvariant | Export-Csv (Join-Path $Run 'runs.csv') -NoTypeInformation
$usage | ConvertTo-WindowInvariant | Export-Csv (Join-Path $Run 'usage.csv') -NoTypeInformation
if ($latency.Count) {
    $summary=foreach ($g in $latency | Group-Object run) {
        foreach ($field in 'delivery','queue','processing','internal','observable','confirmation') {
            $x=@($g.Group.$field | Sort-Object)
            $n=$x.Count
            [pscustomobject]@{run=$g.Name; metric=$field; n=$n; p50=$x[[math]::Ceiling($n*.50)-1]
                p95=$x[[math]::Ceiling($n*.95)-1]; p99=$x[[math]::Ceiling($n*.99)-1]; max=$x[-1]}
        }
    }
    $summary | ConvertTo-WindowInvariant | Export-Csv (Join-Path $Run 'latency.csv') -NoTypeInformation
    $latency | ConvertTo-WindowInvariant | Export-Csv (Join-Path $Run 'pairs.csv') -NoTypeInformation
}
