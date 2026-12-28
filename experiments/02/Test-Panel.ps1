param([Parameter(Mandatory)][string]$Lab)
$ErrorActionPreference='Stop'
Add-Type -AssemblyName UIAutomationClient,UIAutomationTypes
if (!('GWinRenderPanelNative' -as [type])) { Add-Type @'
using System;
using System.Runtime.InteropServices;
public static class GWinRenderPanelNative {
    [DllImport("user32.dll")] public static extern IntPtr GetDlgItem(IntPtr parent, int id);
    [DllImport("user32.dll")] public static extern bool PostMessage(IntPtr window, uint message, UIntPtr key, IntPtr data);
}
'@
}
foreach ($case in 'en','es','escape') {
    $locale = if ($case -eq 'es') { 'es' } else { 'en' }
    $launch = @{ FilePath = $Lab; PassThru = $true }
    if ($locale -eq 'es') { $launch.ArgumentList = '--es' }
    $p = Start-Process @launch
    try {
        $null = $p.Handle
        $watch = [Diagnostics.Stopwatch]::StartNew()
        do {
            $p.Refresh()
            if ($p.HasExited) { throw 'Lab exited before UIA.' }
            $hwnd = $p.MainWindowHandle
            if ($hwnd -ne [IntPtr]::Zero) { break }
            Start-Sleep -Milliseconds 80
        } while ($watch.ElapsedMilliseconds -lt 4000)
        if ($hwnd -eq [IntPtr]::Zero) { throw 'Lab panel unavailable.' }
        $panel = [Windows.Automation.AutomationElement]::FromHandle($hwnd)
        $exitHwnd = [GWinRenderPanelNative]::GetDlgItem($hwnd, 121)
        if ($exitHwnd -eq [IntPtr]::Zero) { throw "Exit HWND missing. Panel: $($panel.Current.Name)" }
        $elements = @(101..121 | ForEach-Object {
            $child = [GWinRenderPanelNative]::GetDlgItem($hwnd, $_)
            if ($child -ne [IntPtr]::Zero) { [Windows.Automation.AutomationElement]::FromHandle($child) }
        } | Where-Object { $_.Current.ControlType -eq [Windows.Automation.ControlType]::Button })
        $test = if ($locale -eq 'es') { 'Salir (Esc)' } else { 'Exit (Esc)' }
        $exit = $null
        $keyboard = 0
        $named = 0
        foreach ($el in $elements) {
            if ($el.Current.IsKeyboardFocusable) { $keyboard++ }
            if ($el.Current.Name.Trim()) { $named++ }
            if ($el.Current.Name -eq $test) { $exit = $el }
        }
        Write-Output "locale=$locale button_count=$($elements.Count) named=$named keyboard_focusable=$keyboard exit_found=$($null -ne $exit)"
        if (!$exit -or $elements.Count -ne 17 -or $keyboard -ne 17 -or $named -ne 17) {
            throw 'Expected named and keyboard-focusable UIA actions for every button.'
        }
        if ($case -eq 'escape') {
            $escape = [UIntPtr]::new([uint32]27)
            if (![GWinRenderPanelNative]::PostMessage($hwnd, 0x0100, $escape, [IntPtr]1)) {
                throw 'Could not post Escape to the owned lab panel.'
            }
        } else {
            $exit.GetCurrentPattern([Windows.Automation.InvokePattern]::Pattern).Invoke()
        }
        if (!$p.WaitForExit(5000) -or $p.ExitCode -ne 0) { throw 'Cooperative exit did not complete cleanly.' }
        if ($case -eq 'escape') { Write-Output 'synthetic_local_escape=1' }
        else { Write-Output "locale=$locale uia_exit=1" }
    } finally {
        if (!$p.HasExited) { $p.Kill(); $null = $p.WaitForExit(5000) }
        $p.Dispose()
    }
}
