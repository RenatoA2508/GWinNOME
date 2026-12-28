param([Parameter(Mandatory)][string]$Lab)
$ErrorActionPreference='Stop'
Add-Type -AssemblyName UIAutomationClient,UIAutomationTypes
Add-Type @'
using System;
using System.Runtime.InteropServices;
public static class LabWindows {
    [DllImport("user32.dll")] public static extern IntPtr GetDlgItem(IntPtr parent, int id);
}
'@
foreach ($locale in 'en','es') {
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
        $exitHwnd = [LabWindows]::GetDlgItem($hwnd, 121)
        if ($exitHwnd -eq [IntPtr]::Zero) { throw "Exit HWND missing. Panel: $($panel.Current.Name)" }
        $elements = @(101..121 | ForEach-Object {
            $child = [LabWindows]::GetDlgItem($hwnd, $_)
            if ($child -ne [IntPtr]::Zero) { [Windows.Automation.AutomationElement]::FromHandle($child) }
        } | Where-Object { $_.Current.ControlType -eq [Windows.Automation.ControlType]::Button })
        $test = if ($locale -eq 'es') { 'Salir (Esc)' } else { 'Exit (Esc)' }
        $exit = $null
        $keyboard = 0
        foreach ($el in $elements) {
            if ($el.Current.IsKeyboardFocusable) { $keyboard++ }
            if ($el.Current.Name -eq $test) { $exit = $el }
        }
        Write-Output "locale=$locale button_count=$($elements.Count) keyboard_focusable=$keyboard exit_found=$($null -ne $exit)"
        if (!$exit -or $keyboard -lt 1) { throw 'UIA button or keyboard capability missing.' }
        $exit.GetCurrentPattern([Windows.Automation.InvokePattern]::Pattern).Invoke()
        if (!$p.WaitForExit(5000) -or $p.ExitCode -ne 0) { throw 'UIA exit did not close cleanly.' }
        Write-Output "locale=$locale uia_exit=1"
    } finally {
        if (!$p.HasExited) { $p.Kill(); $null = $p.WaitForExit(5000) }
        $p.Dispose()
    }
}
