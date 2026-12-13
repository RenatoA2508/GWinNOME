[CmdletBinding()]
param(
    [string]$Bin="$PSScriptRoot/../out/01b-final-Release/bin",
    [string]$OutputRoot="$PSScriptRoot/../out/01b-trials"
)
$ErrorActionPreference='Stop'
$root=Join-Path $OutputRoot ('Apps-'+[guid]::NewGuid().ToString('N'))
$null=New-Item -ItemType Directory -Path $root
$root=(Resolve-Path -LiteralPath $root).Path
Write-Host $root
$exe=Join-Path $Bin 'gwin-window-observer.exe'
$summary=foreach ($app in 'explorer','notepad','SystemSettings','WindowsTerminal','msedge','chrome','firefox','Taskmgr') {
    $target=Get-Process -Name $app -ErrorAction SilentlyContinue |
        Where-Object { $_.MainWindowHandle -ne [IntPtr]::Zero } | Select-Object -First 1
    if (!$target) {
        [pscustomobject]@{app=$app; checks=$null; equal=$null; unknown=$null; different=$null; absent=$null}
        continue
    }
    # Use only ephemeral values in memory. A closed or replaced source is inconclusive.
    $handle=$target.MainWindowHandle.ToInt64()
    $log=Join-Path $root "$app.csv"
    $child=Start-Process $exe -WindowStyle Hidden -PassThru -Wait -ArgumentList (
        "--measure --seconds 3 --summary --probe $($target.Id) $handle --log ""$log""")
    if ($child.ExitCode -ne 0) { throw 'Probe failed' }
    $child.Dispose()
    $checks=@(Import-Csv "$log.audit.csv" | Where-Object complete -eq 1)
    [pscustomobject]@{app=$app; checks=$checks.Count; equal=@($checks | Where-Object probe -eq 2).Count
        unknown=@($checks | Where-Object probe -eq 1).Count; different=@($checks | Where-Object probe -eq 3).Count
        absent=@($checks | Where-Object probe -eq 0).Count}
}
$summary | Export-Csv -NoTypeInformation (Join-Path $root 'apps.csv')
$summary
