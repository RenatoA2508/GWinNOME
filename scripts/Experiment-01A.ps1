# Shared by the Phase 01A launchers. Pass live Process objects throughout their lifetime.
$ErrorActionPreference = 'Stop'
if (!('TrialJob' -as [type])) {
    Add-Type @'
using System;
using System.ComponentModel;
using System.Runtime.InteropServices;
using Microsoft.Win32.SafeHandles;
public static class TrialJob {
    [StructLayout(LayoutKind.Sequential)] struct Limits {
        public long processTime, jobTime;
        public uint flags;
        public UIntPtr minWS, maxWS;
        public uint active;
        public UIntPtr affinity;
        public uint priority, scheduling;
    }
    [StructLayout(LayoutKind.Sequential)] struct Extended {
        public Limits limits;
        public ulong reads, writes, others, readBytes, writeBytes, otherBytes;
        public UIntPtr processMemory, jobMemory, peakProcess, peakJob;
    }
    [DllImport("kernel32.dll", SetLastError=true)] static extern SafeFileHandle CreateJobObject(IntPtr attrs, string name);
    [DllImport("kernel32.dll", SetLastError=true)] static extern bool SetInformationJobObject(SafeFileHandle job, int type, ref Extended info, int size);
    [DllImport("kernel32.dll", SetLastError=true)] static extern bool AssignProcessToJobObject(SafeFileHandle job, IntPtr process);
    public static SafeFileHandle Create() {
        var h = CreateJobObject(IntPtr.Zero, null);
        if (h.IsInvalid) throw new Win32Exception();
        var ext = new Extended();
        ext.limits.flags = 0x2000; // JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE
        if (!SetInformationJobObject(h,9,ref ext,Marshal.SizeOf(ext))) {
            var e = new Win32Exception(); h.Dispose(); throw e;
        }
        return h;
    }
    public static void Add(SafeFileHandle job, IntPtr process) {
        if (!AssignProcessToJobObject(job,process)) throw new Win32Exception();
    }
}
'@
}
$trialJob = [TrialJob]::Create()

function Start-TrialProcess([string]$Exe, $Arguments) {
    $launch = @{FilePath=$Exe; PassThru=$true}
    if ($Arguments.Count) { $launch.ArgumentList=$Arguments }
    $p = Start-Process @launch
    $assigned = $false
    try {
        [TrialJob]::Add($trialJob,$p.Handle)
        $assigned = $true
        return $p
    } finally {
        if (!$assigned) { Stop-TrialProcesses $p }
    }
}

function New-TrialDirectory([string]$Root) {
    $path = Join-Path $Root ([Guid]::NewGuid().ToString('N'))
    (New-Item -ItemType Directory -Path $path -Force).FullName
}

function Start-TrialSources([string]$Bin, [int]$Count, [string]$Directory, [string]$Mode,
    [int]$Left=20, [int]$Top=20, [int]$Width=480, [int]$Height=300, [int]$StepX=48, [int]$StepY=48) {
    $owned = [Collections.Generic.List[Diagnostics.Process]]::new()
    $completedLaunch = $false
    try {
        for ($i=1; $i -le $Count; $i++) {
            $x = $Left + (($i-1) % 5)*$StepX
            $y = $Top + [int][math]::Floor(($i-1)/5)*$StepY
            $arguments = @('--id', "$i", '--rect', "$x", "$y", "$Width", "$Height")
            if ($Mode -ne 'live') { $arguments += "--$Mode" }
            $p = Start-TrialProcess (Join-Path $Bin 'gwin-counter.exe') $arguments
            $owned.Add($p)
            if (!$p.WaitForInputIdle(5000)) { throw "Fixture $i initialization timed out" }
            $timer = [Diagnostics.Stopwatch]::StartNew()
            do {
                $p.Refresh()
                if ($p.HasExited) { throw "Fixture $i exited with $($p.ExitCode)" }
                if ($p.MainWindowTitle -like 'Synthetic *') { break }
                Start-Sleep -Milliseconds 25
            } while ($timer.ElapsedMilliseconds -lt 5000)
            if ($p.MainWindowTitle -notlike 'Synthetic *') { throw "Fixture $i has no ready window" }
            [pscustomobject]@{Index=$i; ProcessId=$p.Id; Birth=$p.StartTime.ToFileTimeUtc(); Mode=$Mode;
                Left=$x; Top=$y; Width=$Width; Height=$Height} |
                Export-Csv (Join-Path $Directory 'sources.csv') -Append -NoTypeInformation
        }
        $completedLaunch = $true
        return $owned.ToArray()
    } finally {
        # PowerShell also executes finally when Ctrl+C interrupts this function.
        if (!$completedLaunch) { Stop-TrialProcesses $owned }
    }
}

function Start-TrialGrid([string]$Bin, $Sources, [string]$Log, [switch]$HiddenGrid, [int]$Cycles, [switch]$ObserveMinimized) {
    $arguments = @('--log', ('"{0}"' -f $Log))
    if ($HiddenGrid) { $arguments += '--hidden' }
    if ($ObserveMinimized) { $arguments += '--observe-minimized' }
    if ($Cycles) { $arguments += @('--cycles', "$Cycles") }
    foreach ($p in $Sources) {
        if ($p.HasExited) { throw 'Source exited before grid startup' }
        $arguments += "$($p.Id):$($p.StartTime.ToFileTimeUtc())"
    }
    Start-TrialProcess (Join-Path $Bin 'gwin-grid.exe') $arguments
}

function Stop-TrialProcesses($Processes) {
    foreach ($p in @($Processes)) {
        if ($null -eq $p) { continue }
        try {
            if (!$p.HasExited) {
                $null = $p.CloseMainWindow()
                if (!$p.WaitForExit(1500)) { $p.Kill(); $p.WaitForExit() }
            }
        } finally { $p.Dispose() }
    }
}

function Get-TrialState([string]$Log) {
    if (Test-Path -LiteralPath $Log) {
        # Read a flushed record while the viewer owns the file.
        $lines = @(Get-Content -LiteralPath $Log)
        if ($lines.Count -gt 1) { @($lines[0],$lines[-1]) | ConvertFrom-Csv }
    }
}

function Wait-TrialState($GridProcess, [string]$Log, [int]$Submitted, [int]$Active) {
    $timer = [Diagnostics.Stopwatch]::StartNew()
    do {
        if ($GridProcess.HasExited) { throw "Grid exited with $($GridProcess.ExitCode)" }
        $row = Get-TrialState $Log
        if ($row -and [int]$row.Submitted -eq $Submitted -and [int]$row.Active -eq $Active -and
            [int]$row.Outstanding -eq $Submitted -and $row.Event -ne 'exit') { return $row }
        Start-Sleep -Milliseconds 50
    } while ($timer.ElapsedMilliseconds -lt 5000)
    throw "Expected $Submitted submissions and $Active active sources. Latest row: $($row | ConvertTo-Json -Compress)"
}
