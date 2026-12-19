param([Parameter(Mandatory)][string]$Bin)
$ErrorActionPreference='Stop'
Add-Type -AssemblyName UIAutomationClient
Add-Type -AssemblyName UIAutomationTypes
$lab=Join-Path $Bin 'gwin-explorer-lab.exe'
foreach($lang in 'es','en'){
    $p=Start-Process $lab -ArgumentList "--$lang","--safe-mode" -PassThru
    try {
        $timer=[Diagnostics.Stopwatch]::StartNew()
        do {
            Start-Sleep -Milliseconds 80
            $p.Refresh()
            if($p.HasExited){throw 'Safe panel exited early'}
        } until($p.MainWindowHandle -ne 0 -or $timer.ElapsedMilliseconds -gt 5000)
        $root=[Windows.Automation.AutomationElement]::FromHandle($p.MainWindowHandle)
        $cond=[Windows.Automation.PropertyCondition]::new(
            [Windows.Automation.AutomationElement]::ClassNameProperty,'Button')
        $buttons=$root.FindAll([Windows.Automation.TreeScope]::Children,$cond)
        $expected=if($lang -eq 'es'){@('Reservar','Liberar','Salir','Demostración')}else{@('Reserve','Release','Exit','Demo')}
        foreach($name in $expected){
            $match=@($buttons | Where-Object {$_.Current.Name.Replace('&','') -eq $name})
            if($match.Count -ne 1){throw "Unexpected UIA button in $lang"}
            if($name -eq $expected[0] -and $match[0].Current.IsEnabled){throw 'Safe mode enabled Reserve'}
            if($match[0].Current.ControlType -ne [Windows.Automation.ControlType]::Button -or
                $match[0].Current.IsKeyboardFocusable -ne ($name -ne $expected[0])){throw 'UIA role or focus mismatch'}
            if(!$match[0].GetCurrentPattern([Windows.Automation.InvokePattern]::Pattern)){throw 'Missing Invoke'}
            Write-Output "$lang $name role=$($match[0].Current.ControlType.ProgrammaticName) focusable=$($match[0].Current.IsKeyboardFocusable)"
        }
        Write-Output "$lang four accessible names and safe denial PASS"
    } finally {
        if(!$p.HasExited){$null=$p.CloseMainWindow();if(!$p.WaitForExit(6000)){throw 'Safe panel did not exit'}}
        $p.Dispose()
    }
}
