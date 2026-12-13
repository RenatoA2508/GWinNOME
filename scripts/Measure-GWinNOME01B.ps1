[CmdletBinding()]
param(
    [ValidateSet('Matrix','Idle','Overflow','Cycles','Soak','Lifecycle','Smoke','Profile','Health','Brief')][string]$Trial='Smoke',
    [ValidateSet(1,5,10,20,50,100)][int[]]$Counts=@(1,5,10,20,50,100),
    [string]$ControlBin,
    [string]$Bin="$PSScriptRoot/../out/01b-r2-Release/bin",
    [string]$OutputRoot="$PSScriptRoot/../out/01b-r2-trials"
)
$ErrorActionPreference='Stop'
if (![Environment]::Is64BitProcess) { throw 'Use x64 PowerShell' }
if (!(Test-Path $Bin)) { throw 'Build the targets first' }
$observer=Join-Path $Bin 'gwin-window-observer.exe'
$fixture=Join-Path $Bin 'gwin-window-fixture.exe'
$run=Join-Path $OutputRoot ("{0}-{1}" -f $Trial,[guid]::NewGuid().ToString('N'))
$null=New-Item -ItemType Directory -Path $run
$run=(Resolve-Path $run).Path
Write-Host $run
if (!('GwinCounters01B' -as [type])) {
    Add-Type -TypeDefinition @'
using System;
using System.Runtime.InteropServices;
public static class GwinCounters01B {
    [StructLayout(LayoutKind.Sequential)]
    public struct Counters {
        public uint cb, faults;
        public ulong peak, working, peakPaged, paged, peakNonPaged, nonPaged;
        public ulong pagefile, peakPagefile, committed, resident, shared;
    }
    [DllImport("kernel32.dll",SetLastError=true)]
    static extern bool K32GetProcessMemoryInfo(IntPtr h,ref Counters counters,uint size);
    public static long Resident(IntPtr h) {
        var c = new Counters();
        c.cb=(uint)Marshal.SizeOf(c);
        c.resident=ulong.MaxValue;
        if (!K32GetProcessMemoryInfo(h,ref c,c.cb) || c.resident==ulong.MaxValue) return -1;
        return (long)c.resident;
    }
    [DllImport("kernel32.dll")]
    static extern bool GetSystemTimes(out long idle,out long kernel,out long user);
    [DllImport("kernel32.dll")]
    public static extern uint SetThreadExecutionState(uint flags);
    public static long MachineBusy() {
        long i,k,u;
        return GetSystemTimes(out i,out k,out u) ? k+u-i : -1;
    }
}
'@
}
$os=Get-ItemProperty 'HKLM:\SOFTWARE\Microsoft\Windows NT\CurrentVersion'
$clock=[Diagnostics.Stopwatch]
$collector=[Diagnostics.Process]::GetCurrentProcess()
Add-Type -AssemblyName System.Windows.Forms
$meta=[ordered]@{
    powerRequest=($Trial -in 'Matrix','Idle','Soak')
    power=[string][Windows.Forms.SystemInformation]::PowerStatus.PowerLineStatus
    battery=[Windows.Forms.SystemInformation]::PowerStatus.BatteryLifePercent
    compiler=$env:VCToolsVersion; sdk=$env:WindowsSDKVersion
    defaultCapacity=1024; defaultHealthB=5; timedRoles=@('timed','minimal','interactive','H1','H5','H10','H30')
    activity='uncontrolled desktop, see system CPU and untagged events'

    trial=$Trial; start=(Get-Date -Format o); revision=(git -C "$PSScriptRoot/.." rev-parse HEAD)
    build=$os.CurrentBuild; ubr=$os.UBR; edition=$os.EditionID; hz=$clock::Frequency
    logical=[Environment]::ProcessorCount; observer=(Get-FileHash $observer).Hash
    fixture=(Get-FileHash $fixture).Hash; collector=(Get-FileHash $PSCommandPath).Hash
    cpu=(Get-CimInstance Win32_Processor).Name
    display=@(Get-CimInstance Win32_VideoController | Select-Object Name,DriverVersion,CurrentHorizontalResolution,CurrentVerticalResolution,CurrentRefreshRate)
    memoryKiB=(Get-CimInstance Win32_OperatingSystem).FreePhysicalMemory
}
if ($ControlBin) {
    $controlObserver=Join-Path $ControlBin 'gwin-window-observer.exe'
    $controlFixture=Join-Path $ControlBin 'gwin-window-fixture.exe'
    $meta.control=[ordered]@{revision='5470d7d3ea7afe8a127585c973e2e6788d7e72bc'
        observer=(Get-FileHash $controlObserver).Hash; fixture=(Get-FileHash $controlFixture).Hash}
}
$meta | ConvertTo-Json -Depth 4 | Set-Content (Join-Path $run 'manifest.json') -Encoding UTF8

function Write-RoleSample($Process,$Role,$Writer) {
    if (!$Process -or $Process.HasExited) { return }
    $stamp=$clock::GetTimestamp()
    try {
        $Process.Refresh()
        $resident=[GwinCounters01B]::Resident($Process.Handle)
        if ($resident -lt 0) { $resident='' }
        $Writer.WriteLine((@($stamp,$Role,$Process.TotalProcessorTime.Ticks,$Process.WorkingSet64,
            $resident,$Process.PrivateMemorySize64,$Process.HandleCount,$Process.Threads.Count,'') -join ','))
    } catch {
        $Writer.WriteLine("$stamp,$Role,,,,,,,unavailable")
    }
}
function Invoke-WindowRun($N,$Role,$Index) {
    if ((Get-CimInstance Win32_OperatingSystem).FreePhysicalMemory -lt 2097152) { throw 'Memory pressure' }
    $prefix=Join-Path $run "$N-$Role-$Index"
    if ($Role -in 'r1A','r1B') {
        $observer=$controlObserver
        $fixture=$controlFixture
    }
    $fp=$op=$null
    $seconds=if ($N -ge 50) { 28 } else { 21 }
    $period=1000
    $work="--mode matrix --count $N"
    $extra=if ($Role -in 'B','r1B') { '--health 5' } else { '' }
    $ui='--measure'
    switch ($Trial) {
        'Profile' {
            if ($Role -ne 'A') { $extra+=' --profile' }
            if ($Role -eq 'minimal') { $extra+=' --summary' }
            if ($Role -eq 'interactive') { $ui=''; $extra+=' --audit' }
        }
        'Health' { $seconds=79; $work+=' --idle 62'; $extra="--profile --health $($Role.Substring(1))" }
        'Brief' { $seconds=35; $work='--mode brief'; $extra+=' --audit'; $period=250 }
        'Smoke' { $seconds=10; $work+=' --idle 1 --active 2 --settle 1'; $extra+=' --audit' }
        'Idle' { $seconds=437; $work+=' --idle 300 --settle 120' }
        'Lifecycle' { $seconds=12; $work='--mode lifecycle'; $extra+=' --audit' }
        'Overflow' { $seconds=8; $work+=' --idle 0 --settle 1 --active 0'; $extra+=' --capacity 1 --audit' }
        'Cycles' { $seconds=75; $work='--mode cycles'; $extra+=' --audit'; $period=250 }
        'Soak' { $seconds=7210; $work='--mode soak --seconds 7200 --count 20'; $period=5000 }
    }
    $writer=[IO.StreamWriter]::new("$prefix.resources.csv",$false)
    $writer.WriteLine('qpc,role,cpu100ns,working,resident,commit,handles,threads,error')
    Write-Host "$N $Role $Index"
    try {
        if ($Role -ne 'stock') {
            $op=Start-Process $observer -WindowStyle Hidden -PassThru -ArgumentList "$ui --seconds $seconds $extra --log ""$prefix.csv"""
        }
        Start-Sleep -Milliseconds 500
        if ($op -and $op.HasExited) { throw 'Observer startup failed' }
        $fp=Start-Process $fixture -WindowStyle Hidden -PassThru -ArgumentList "$work --log ""$prefix.fixture.csv"""
        $timer=$clock::StartNew()
        $due=0
        $memoryCheck=30000
        while (!$fp.HasExited) {
            if ($op -and $op.HasExited) { throw 'Observer stopped during fixture' }
            if ($timer.Elapsed.TotalSeconds -gt $seconds) { throw 'Fixture timeout' }
            if ($timer.ElapsedMilliseconds -ge $memoryCheck) {
                if ((Get-CimInstance Win32_OperatingSystem).FreePhysicalMemory -lt 2097152) { throw 'Memory pressure' }
                $memoryCheck+=30000
            }
            $machine=[GwinCounters01B]::MachineBusy()
            if ($machine -ge 0) { $writer.WriteLine("$($clock::GetTimestamp()),system,$machine,,,,,,") }
            Write-RoleSample $op observer $writer
            Write-RoleSample $fp fixture $writer
            Write-RoleSample $collector collector $writer
            $writer.Flush()
            $due+=$period
            $null=$fp.WaitForExit([int][Math]::Max([long]1,($due-$timer.ElapsedMilliseconds)))
        }
        if ($fp.ExitCode -ne 0) { throw "Fixture exit $($fp.ExitCode)" }
        if ($op) {
            if (!$op.WaitForExit([int][math]::Max([long]5000,($seconds*1000+5000-$timer.ElapsedMilliseconds))) -or $op.ExitCode -ne 0) { throw 'Observer exit failed' }
            $end=Import-Csv "$prefix.csv" | Select-Object -Last 1
            if ($end.reason -ne 'stop' -or $end.hooks -ne '0' -or $end.wts -ne '0') { throw 'Teardown debt' }
        }
    } finally {
        $writer.Dispose()
        foreach ($p in @($fp,$op)) {
            if (!$p) { continue }
            if (!$p.HasExited) { $p.Kill(); $null=$p.WaitForExit(5000) }
            $p.Dispose()
        }
    }
}
$sizes=$Counts
$repeat=1
$roles=@('B')
switch ($Trial) {
    'Matrix' { $repeat=5; $roles=@('stock','A','B') }
    'Idle' { $sizes=@(20); $repeat=5; $roles=@('stock','A','B') }
    'Lifecycle' { $sizes=@(8); $repeat=3; $roles=@('A','B') }
    'Overflow' { $sizes=@(20); $repeat=5; $roles=@('A','B') }
    'Cycles' { $sizes=@(1) }
    'Soak' { $sizes=@(20) }
    'Smoke' { $sizes=@(20) }
}
if ($Trial -eq 'Brief') { $sizes=@(1) }
if ($Trial -eq 'Profile') { $sizes=@(20); $repeat=2; $roles=@('A','timed') }
if ($Trial -eq 'Health') { $sizes=@(20); $roles=@('H10','H1','H30','H5') }
# The lab has a one-hour idle timeout. Scope the request to this collector
# thread and restore its prior flags even if a trial fails. No power plan edits.
$priorPower=0
try {
    if ($meta.powerRequest) {
        $priorPower=[GwinCounters01B]::SetThreadExecutionState(2147483651)
        if (!$priorPower) { throw 'Power request failed' }
    }
    foreach ($n in $sizes) {
        for ($i=1; $i -le $repeat; $i++) {
            if ($n -eq 20 -and $ControlBin -and $Trial -in 'Matrix','Idle') {
                $order=if ($i%2) { 'r1A','A','stock','r1B','B' } else { 'B','r1B','stock','A','r1A' }
                foreach ($role in $order) { Invoke-WindowRun $n $role $i }
                continue
            }
            for ($j=0; $j -lt $roles.Count; $j++) {
                Invoke-WindowRun $n $roles[(($i+$j-1)%$roles.Count)] $i
            }
        }
    }
    if ($Trial -eq 'Profile') {
        Invoke-WindowRun 20 minimal 1
        Invoke-WindowRun 20 interactive 1
    }
} finally {
    if ($priorPower -and ![GwinCounters01B]::SetThreadExecutionState($priorPower)) {
        throw 'Could not release collector power request'
    }
}
(Get-Date -Format o) | Set-Content (Join-Path $run 'complete.txt')
