[CmdletBinding()]
param([Parameter(Mandatory)][string]$Output)
$ErrorActionPreference = 'Stop'
if (!('GWinC04Hotkey' -as [type])) {
    Add-Type @'
using System;
using System.ComponentModel;
using System.Runtime.InteropServices;
public static class GWinC04Hotkey {
    [DllImport("user32.dll", SetLastError=true)]
    private static extern bool RegisterHotKey(IntPtr hwnd, int id, uint modifiers, uint key);
    [DllImport("user32.dll", SetLastError=true)]
    private static extern bool UnregisterHotKey(IntPtr hwnd, int id);
    public static int Probe(uint key) {
        const int id = 1;
        if (!RegisterHotKey(IntPtr.Zero, id, 0x4006, key)) return Marshal.GetLastWin32Error();
        if (!UnregisterHotKey(IntPtr.Zero, id)) throw new Win32Exception(Marshal.GetLastWin32Error());
        return 0;
    }
}
'@
}
$os = Get-ItemProperty 'HKLM:\SOFTWARE\Microsoft\Windows NT\CurrentVersion'
$identity = [Security.Principal.WindowsIdentity]::GetCurrent()
$principal = [Security.Principal.WindowsPrincipal]::new($identity)
$attempts = foreach ($rep in 1..3) {
    foreach ($functionKey in 5..11) {
        [ordered]@{ rep = $rep; chord = "Ctrl+Shift+F$functionKey"; win32 = [GWinC04Hotkey]::Probe(0x6f + $functionKey) }
    }
}
[ordered]@{
    utc = [DateTimeOffset]::UtcNow.ToString('o')
    edition = $os.EditionID
    build = "$($os.CurrentBuildNumber).$($os.UBR)"
    model = (Get-CimInstance Win32_ComputerSystem).Model
    session = (Get-Process -Id $PID).SessionId
    sessionKind = $env:SESSIONNAME
    elevated = $principal.IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)
    modifiers = '0x4006 (MOD_CONTROL | MOD_SHIFT | MOD_NOREPEAT)'
    attempts = @($attempts)
} | ConvertTo-Json -Depth 5 | Out-File -LiteralPath $Output -Encoding utf8 -NoClobber
