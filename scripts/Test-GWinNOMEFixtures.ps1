[CmdletBinding()]
param([Parameter(Mandatory)][string]$Bin, [Parameter(Mandatory)][string]$OutputRoot)
. "$PSScriptRoot/Experiment-01A.ps1"
Add-Type @'
using System;
using System.Runtime.InteropServices;
using System.Text;
public static class FixtureReadback {
    [DllImport("user32.dll", SetLastError=true)] public static extern bool GetWindowDisplayAffinity(IntPtr w, out uint affinity);
    [DllImport("user32.dll", EntryPoint="GetWindowLongPtrW")] public static extern IntPtr GetStyle(IntPtr w, int index);
    [DllImport("user32.dll", CharSet=CharSet.Unicode)] public static extern IntPtr FindWindowEx(IntPtr parent, IntPtr after, string cls, IntPtr title);
    [DllImport("user32.dll", CharSet=CharSet.Unicode)] public static extern IntPtr SendMessage(IntPtr hwnd, uint msg, IntPtr wp, string text);
    [DllImport("user32.dll", EntryPoint="SendMessageW")] public static extern IntPtr Command(IntPtr hwnd, uint msg, IntPtr wp, IntPtr lp);
    [DllImport("user32.dll", CharSet=CharSet.Unicode, EntryPoint="SendMessageW")] public static extern IntPtr Read(IntPtr hwnd, uint msg, IntPtr wp, StringBuilder text);
}
'@
foreach ($mode in 'protected','tool','static') {
    $run = New-TrialDirectory $OutputRoot
    $sources = @()
    $viewer = $null
    $single = $null
    try {
        $sources = @(Start-TrialSources $Bin 1 $run $mode)
        $hw = $sources[0].MainWindowHandle
        [uint32]$affinity=0
        if (![FixtureReadback]::GetWindowDisplayAffinity($hw,[ref]$affinity)) { throw 'External readback failed' }
        $style = [FixtureReadback]::GetStyle($hw,-20).ToInt64()
        if ((($style -band 0x80) -ne 0) -ne ($mode -eq 'tool') -or ($style -band 0x40000)) { throw 'Unexpected styles' }
        $wanted = if ($mode -eq 'protected') { 0x11 } else { 0 }
        if ($affinity -ne $wanted) { throw "Unexpected affinity $affinity" }
        $file = Join-Path $run 'internal.csv'
        $viewer = Start-TrialGrid $Bin $sources $file
        $state = Wait-TrialState $viewer $file ([int]($mode -eq 'static')) 1
        if ([int]$state.Protected -ne [int]($mode -eq 'protected') -or
            [int]$state.Registered -ne [int]($mode -eq 'static')) { throw 'Unexpected DWM registration' }
        $single = Start-TrialProcess (Join-Path $Bin 'gwin-preview.exe') @()
        if (!$single.WaitForInputIdle(5000)) { throw 'List viewer initialization timeout' }
        $timer = [Diagnostics.Stopwatch]::StartNew()
        do {
            $single.Refresh()
            if ($single.HasExited) { throw 'List viewer exited during startup' }
            $hostWindow = $single.MainWindowHandle
            if ($hostWindow -ne [IntPtr]::Zero) { break }
            Start-Sleep -Milliseconds 25
        } while ($timer.ElapsedMilliseconds -lt 5000)
        if ($hostWindow -eq [IntPtr]::Zero) { throw 'Missing viewer window' }
        $list = [FixtureReadback]::FindWindowEx($hostWindow,0,'LISTBOX',0)
        if ($list -eq [IntPtr]::Zero) { throw 'Missing viewer list' }
        $row = [FixtureReadback]::SendMessage($list,0x1a2,[IntPtr](-1),$sources[0].MainWindowTitle)
        if (($row.ToInt64() -ge 0) -ne ($mode -ne 'tool')) { throw "Incorrect list eligibility for $mode" }
        if ($mode -ne 'tool') {
            $null = [FixtureReadback]::Command($list,0x186,$row,0)
            $null = [FixtureReadback]::Command($hostWindow,0x111,[IntPtr](0x10000+100),$list)
            $status = [FixtureReadback]::FindWindowEx($hostWindow,0,'STATIC',0)
            $text = [Text.StringBuilder]::new(1024)
            $null = [FixtureReadback]::Read($status,0x0d,[IntPtr]1024,$text)
            if ($text.ToString() -notmatch "Outstanding $([int]($mode -eq 'static'))\b") { throw 'Single-viewer relationship mismatch' }
        }
        Write-Host "$mode affinity=$affinity exstyle=$style registered=$($state.Registered)"
    } finally {
        Stop-TrialProcesses $single
        Stop-TrialProcesses $viewer
        Stop-TrialProcesses $sources
    }
}
$trialJob.Dispose()
