[CmdletBinding()]
param(
    [Parameter(Mandatory)][string]$Executable,
    [Parameter(Mandatory)][string]$EvidenceDirectory
)

$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName UIAutomationClient, UIAutomationTypes
Add-Type -AssemblyName Accessibility
Add-Type -ReferencedAssemblies Accessibility -TypeDefinition @'
using System;
using System.Runtime.InteropServices;
using Accessibility;
public static class WorkspaceAccessibility {
    [DllImport("oleacc.dll")]
    private static extern int AccessibleObjectFromWindow(IntPtr window, uint objectId, ref Guid iid,
        [MarshalAs(UnmanagedType.Interface)] out IAccessible accessible);
    public static void Invoke(IntPtr window) {
        var iid = typeof(IAccessible).GUID;
        IAccessible accessible;
        Marshal.ThrowExceptionForHR(AccessibleObjectFromWindow(window, unchecked((uint)-4), ref iid,
            out accessible));
        accessible.accDoDefaultAction(0);
    }
}
'@
$exe = (Resolve-Path -LiteralPath $Executable).Path
$folder = (New-Item -ItemType Directory -Force -Path $EvidenceDirectory).FullName
$scope = [System.Windows.Automation.TreeScope]::Descendants
$nameProperty = [System.Windows.Automation.AutomationElement]::NameProperty
$invoke = [System.Windows.Automation.InvokePattern]::Pattern
$reportPrefix = [Guid]::NewGuid().ToString('N')
$started = [Collections.Generic.List[Diagnostics.Process]]::new()

function Wait-Until([scriptblock]$Probe) {
    $deadline = [DateTime]::UtcNow.AddSeconds(8)
    do {
        $value = & $Probe
        if ($value) { return $value }
        Start-Sleep -Milliseconds 100
    } while ([DateTime]::UtcNow -lt $deadline)
    throw "Timed out: $Probe"
}

function Find-Control($Window, [string]$Name) {
    $condition = [System.Windows.Automation.PropertyCondition]::new($nameProperty, $Name)
    try { Wait-Until { $Window.FindFirst($scope, $condition) } }
    catch { throw "Control not found: '$Name'. $_" }
}

function Invoke-Control($Window, [string]$Name) {
    $control = Find-Control $Window $Name
    $pattern = $null
    if ($control.TryGetCurrentPattern($invoke, [ref]$pattern)) { $pattern.Invoke(); return }
    if ($control.Current.ProcessId -ne $Window.Current.ProcessId -or !$control.Current.NativeWindowHandle) {
        throw "Invalid test control '$Name'."
    }
    [WorkspaceAccessibility]::Invoke([IntPtr]$control.Current.NativeWindowHandle)
}

function Start-Owned([string[]]$Arguments) {
    $process = Start-Process -FilePath $exe -ArgumentList $Arguments -WindowStyle Normal -PassThru
    $started.Add($process)
    $process
}

function Find-Window([Diagnostics.Process]$Process) {
    $null = Wait-Until { $Process.Refresh(); $Process.MainWindowHandle -ne [IntPtr]::Zero }
    [System.Windows.Automation.AutomationElement]::FromHandle($Process.MainWindowHandle)
}

function Report-Contains([string]$Path, [string]$Pattern) {
    $null = Wait-Until {
        (Test-Path -LiteralPath $Path) -and ((Get-Content -LiteralPath $Path -Raw) -match $Pattern)
    }
}

try {
    $fixture = Start-Owned @('--fixture')
    $null = Find-Window $fixture
    foreach ($fallback in @($false, $true)) {
        $path = Join-Path $folder "$reportPrefix-fallback-$fallback.txt"
        $arguments = @('--en', '--report', ('"' + $path + '"'))
        if ($fallback) { $arguments += '--fallback' }
        $app = Start-Owned $arguments
        $window = Find-Window $app
        Report-Contains $path '(?m)^publication .*provider=0 .*current=[1-9][0-9]* .*fixtures=[1-9]'
        Invoke-Control $window 'Dynamic demo'
        Report-Contains $path ('(?m)^demo .*d2d=' + [int](!$fallback))
        Invoke-Control $window 'Add card'
        $null = Find-Control $window 'Space 1* · 1'
        Invoke-Control $window 'Space 2 · 0'
        Invoke-Control $window 'Add card'
        $null = Find-Control $window 'Space 3 · 0'
        Invoke-Control $window 'Remove card'
        $null = Find-Control $window 'Space 2* · 0'
        Invoke-Control $window 'Space 3 · 0'
        $null = Find-Control $window 'Space 2* · 0'
        Invoke-Control $window 'Reset demo'
        $null = Find-Control $window 'Space 2 · 0'
        Invoke-Control $window 'Español'
        $null = Find-Control $window 'Reiniciar demo'
        Invoke-Control $window 'Observación nativa'
        if ($fallback) { Invoke-Control $window 'Salir' }
        elseif (!$app.CloseMainWindow()) { throw 'Conventional close failed.' }
        if (!$app.WaitForExit(5000) -or $app.ExitCode -ne 0) { throw 'Explorer did not exit cleanly.' }
        Report-Contains $path '(?m)^exit '
        "PASS UIA names and UIA/MSAA actions, Win32 fallback=$fallback, native publication, demo creation/pruning/reset, ES/EN, clean exit"
    }
    if (!$fixture.CloseMainWindow() -or !$fixture.WaitForExit(5000)) { throw 'Fixture close failed.' }
    $forced = Start-Owned @('--en')
    $null = Find-Window $forced
    Stop-Process -InputObject $forced
    if (!$forced.WaitForExit(5000)) { throw 'Forced termination failed.' }
    'PASS independent termination of test-owned Explorer'
}
finally {
    foreach ($process in $started) {
        if (!$process.HasExited) { Stop-Process -InputObject $process -ErrorAction SilentlyContinue }
        $process.Dispose()
    }
}
