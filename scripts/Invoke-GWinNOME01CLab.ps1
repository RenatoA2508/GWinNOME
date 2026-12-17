# Run from the repository root in standard 64-bit Windows PowerShell.
[CmdletBinding()]
param(
    [switch]$Automated,
    [switch]$IncludeAutomated,
    [string]$Desde = 'Setup',
    [ValidatePattern('^[a-fA-F0-9]{32}$')][string]$SesionAnterior
)
function Get-LabPlan {
    function New-LabStep($id, $title, [string[]]$steps, $expected) {
        [pscustomobject]@{ Id=$id; Title=$title; Steps=$steps; Expected=$expected }
    }
    New-LabStep Setup 'Prepara los atajos' @(
        'Comprueba que Mostrar y Suspender estén activos en el panel.'
        'Si aparece un conflicto, elige otra tecla y pulsa Aplicar en esa fila.'
    ) 'Puedes identificar los dos atajos activos. Todavía no tienes que pulsarlos.'
    foreach ($context in 'panel','externo') {
        foreach ($n in 1..10) {
            $app = if ($context -eq 'panel') { 'el panel de GWinNOME' } else {
                @('el editor de texto','el navegador','la terminal')[($n-1)%3]
            }
            $action = if ($n -eq 1 -and $context -eq 'panel') {
                'Pulsa una vez el atajo de Mostrar, mantenlo un segundo y suéltalo.'
            } else { 'Pulsa una sola vez el atajo de Mostrar y suéltalo.' }
            New-LabStep "C07-$context-$n" "Abrir desde $app · $n de 10" @(
                "Con la lista cerrada, haz clic en $app para darle el foco."
                $action
                'Si la lista se ve sin foco, selecciónala con Alt+Tab. Ciérrala con Esc, sin repetir el atajo.'
                'Comprueba la escritura en un editor con texto ficticio.'
            ) 'La lista se abre una sola vez, Esc la cierra y puedes seguir escribiendo.'
        }
    }
    New-LabStep C08 'Convivencia con Windows' @(
        'Comprueba la tecla Windows, Inicio, Alt+Tab, Win+Tab y un atajo libre.'
        'Escribe, copia y pega texto ficticio en un editor.'
        'Pulsa Suspender en el panel, repite las comprobaciones y pulsa Reactivar.'
    ) 'Windows conserva sus funciones durante la prueba y tras suspender la integración.'
    foreach ($direction in 'arriba','abajo','izquierda','derecha') {
        $forward = $direction -in 'arriba','derecha'
        $normal = if ($forward) { 'avanza' } else { 'retrocede' }
        $reverse = if ($forward) { 'retrocede' } else { 'avanza' }
        $opposite = @{arriba='abajo';abajo='arriba';derecha='izquierda';izquierda='derecha'}[$direction]
        foreach ($n in 1..5) {
            $steps = @('Vuelve con Alt+Tab a GWinNOME | Selección y fíjate en el número marcado.')
            $gesture = "Desliza tres dedos hacia $direction"
            $name = @('Deslizamiento','Repetición','Cambio de dirección','Cancelación','Pérdida de foco')[$n-1]
            switch ($n) {
                3 {
                    $steps += "$gesture. Sin levantarlos, invierte el movimiento hacia $opposite."
                    $steps += 'Cruza el punto de partida y sigue hasta que veas 100 % o −100 % en el sentido contrario. Suelta los dedos.'
                    $expected = "La selección $reverse un lugar en la dirección final."
                }
                4 {
                    $steps += "$gesture solo un poco. Suelta antes de llegar a 100 % o −100 %."
                    $expected = 'El gesto se cancela y el elemento marcado sigue siendo el mismo.'
                }
                5 {
                    $steps += "$gesture. Mientras mueves los dedos, cambia de ventana con Alt+Tab antes de llegar a 100 % o −100 %."
                    $steps += 'Suelta los dedos fuera de la lista. Comprueba que el laboratorio sigue abierto.'
                    $expected = 'La lista conserva la selección. No se ejecuta ninguna acción tardía ni se cierra el laboratorio.'
                }
                default {
                    $steps += "$gesture una sola vez. Mira el porcentaje y suelta al llegar a 100 % o −100 %."
                    $expected = "La selección $normal un lugar al terminar el gesto."
                }
            }
            New-LabStep "C09-direct-$direction-$n" "$name hacia $direction · $n de 5" $steps $expected
        }
    }
    New-LabStep C09-background 'Gestos fuera de la lista' @(
        'Con otra aplicación al frente, prueba el gesto habitual de Windows.'
        'Desmarca Tres dedos en el panel y comprueba de nuevo el comportamiento nativo.'
    ) 'Windows gestiona el gesto y la selección del laboratorio no cambia.'
    foreach ($n in 1..5) {
        New-LabStep "C09-native-up-$n" "Atajo personalizado de Windows · $n de 5" @(
            'Con la lista cerrada, deja otra aplicación en primer plano.'
            'Desliza tres dedos hacia arriba una sola vez. No pulses el atajo de teclado.'
            'Comprueba si se abre la lista y ciérrala con Esc. Usa Alt+Tab si hace falta.'
        ) 'El gesto abre la lista una vez mediante el atajo asignado.'
    }
    foreach ($lang in 'ES','EN') {
        $language = if ($lang -eq 'ES') { 'español' } else { 'inglés' }
        New-LabStep "C10-$lang" "Navegación en $language" @(
            "Si hace falta, cambia el panel a $language. Recorre los controles con Tab y Mayús+Tab."
            'Abre la lista, navega con las flechas, confirma con Enter y sal con Esc.'
        ) 'Se distingue el foco y puedes usar todos los controles sin el panel táctil.'
        New-LabStep "C10-$lang-auto" "Lectura automática en $language" @(
            "Comprueba que el panel está en $language y activa Narrador si está disponible."
            'Vuelve al laboratorio y escucha antes de pulsar Tab.'
        ) 'Narrador identifica la ventana espontáneamente. Evalúa solo lo que escuchaste sin navegar.'
        New-LabStep "C10-$lang-navigation" "Lectura al navegar en $language" @(
            "En $language y con Narrador activo, recorre los controles, incluida la casilla Tres dedos."
            'Escucha las etiquetas y el estado de la selección. Devuelve Narrador a su estado anterior.'
        ) 'Puedes reconocer cada control y su estado al mover el foco.'
    }
    New-LabStep C11-manual 'Suspender la integración' @(
        'Vuelve al español si hace falta. Abre la lista y pulsa una vez el atajo de Suspender.'
        'Comprueba el panel y deja la integración suspendida.'
    ) 'La lista se oculta y ambos atajos quedan inactivos.'
    New-LabStep C11-lock 'Bloquear y desbloquear Windows' @(
        'Guarda tu trabajo. Comprueba que la integración sigue suspendida o pulsa Suspender si acabas de reanudar la sesión.'
        'Cuando estés listo, pulsa Win+L una vez y vuelve a iniciar sesión.'
        'Comprueba que la pausa continúa. Pulsa Reactivar, abre la lista con el atajo y ciérrala con Esc.'
    ) 'La pausa se respeta hasta que tú la quites y los atajos vuelven a funcionar.'
    New-LabStep C11-sleep 'Suspender y reanudar el equipo' @(
        'Guarda tu trabajo. Si estás listo, elige Inicio → Energía → Suspender una sola vez.'
        'Al volver, comprueba que puedes usar el panel y que no se ejecutaron comandos anteriores.'
    ) 'La entrada responde y ninguna acción pendiente se ejecuta al volver.'
    New-LabStep C11-native 'Comprobación final de Windows' @(
        'Prueba Inicio y Alt+Tab. Cierra la lista con Esc si sigue abierta.'
        'Deja abierto el panel para que el asistente compruebe el cierre normal.'
    ) 'El escritorio funciona con normalidad.'
}

$plan = @(Get-LabPlan)
$first = [array]::IndexOf($plan.Id,$Desde)
if ($first -lt 0) { throw "Prueba desconocida. Consulta PHASE_01C_MANUAL.md para elegir dónde empezar." }
if (($Automated -or $IncludeAutomated) -and ($first -gt 0 -or $SesionAnterior)) {
    throw 'Para continuar, omite los modos automáticos.'
}
if ($SesionAnterior -and (!$first -or !(Test-Path -LiteralPath "out/01c-lab/$SesionAnterior/manifest.json"))) {
    throw 'Para vincular la sesión anterior, comprueba el identificador e indica una prueba con -Desde.'
}
$ErrorActionPreference = 'Stop'
if ((New-Object Security.Principal.WindowsPrincipal([Security.Principal.WindowsIdentity]::GetCurrent())).IsInRole(
    [Security.Principal.WindowsBuiltInRole]::Administrator)) { throw 'Use una consola sin elevar.' }
$bin = (Resolve-Path 'out/01c/experiments/01c/Release').Path
$exe = (Resolve-Path "$bin/gwin-input-lab.exe").Path
$tests = (Resolve-Path "$bin/input_tests.exe").Path
$run = New-Item -ItemType Directory -Path ("out/01c-lab/" + [guid]::NewGuid().ToString('N'))
Write-Host "Evidencia local en $run"
$os = Get-CimInstance Win32_OperatingSystem
$cv = Get-ItemProperty 'HKLM:\SOFTWARE\Microsoft\Windows NT\CurrentVersion'
$cores = [Environment]::ProcessorCount
$manifest = [ordered]@{
    from = $Desde
    previousSession = $SesionAnterior
    head = (git rev-parse HEAD)
    dirty = [bool](git status --porcelain)
    date = (Get-Date -Format o)
    automated = [bool]$Automated
    includeAutomated = [bool]$IncludeAutomated
    session = if ($env:SESSIONNAME -eq 'Console') {'Console'} else {'Remote or unknown'}
    elevated = $false
    windows = "$($os.Caption) $($os.OSArchitecture) $($cv.DisplayVersion) $($os.Version).$($cv.UBR)"
    processor = (Get-CimInstance Win32_Processor).Name
    logical = $cores
    visibleKiB = $os.TotalVisibleMemorySize
    gpu = @(Get-CimInstance Win32_VideoController | Select-Object Name,DriverVersion)
    keyboards = @((Get-WinUserLanguageList).InputMethodTips)
    touchpad = @(Get-CimInstance Win32_PnPSignedDriver | Where-Object DeviceName -Match 'Touchpad|panel t.ctil' |
        Select-Object DeviceName,DriverVersion)
    hashes = @(Get-FileHash $exe,$tests | Select-Object @{n='binary';e={Split-Path $_.Path -Leaf}},Hash)
}
$manifest | ConvertTo-Json -Depth 5 | Set-Content "$run/manifest.json" -Encoding UTF8
$process = $null
$restore = $false
$trace = $null

function Write-LabMark($id,$status) {
    "$(Get-Date -Format o) $id $status" | Add-Content "$run/session.txt" -Encoding UTF8
}
function Read-LabRows {
    if ($script:trace -and (Test-Path $script:trace)) {
        Get-Content -LiteralPath $script:trace | ConvertFrom-Csv
    }
}
function Start-LabWindow($id, $arguments = '--es --trace') {
    $folder = New-Item -ItemType Directory "$run/$id"
    $script:trace = "$folder/commands.csv"
    Write-LabMark $id "START $arguments"
    $script:process = Start-Process -FilePath $exe -ArgumentList $arguments -WorkingDirectory $folder.FullName -PassThru
    if (!$script:process.WaitForInputIdle(10000)) { throw 'Sin respuesta del panel' }
    $start = Read-LabRows | Select-Object -First 1
    if ($start.event -ne 'start') { throw 'Falta el inicio instrumentado' }
    Write-LabMark $id "hotkeys=$($start.hotkeys) wts=$($start.wts) pad=$($start.pad)"
}
function Stop-LabWindow {
    Assert-LabRunning
    [void]$script:process.CloseMainWindow()
    if (!$script:process.WaitForExit(5000)) { throw 'Cierre el panel de GWinNOME, o use el Administrador de tareas.' }
    $end = Read-LabRows | Select-Object -Last 1
    if ($script:process.ExitCode -ne 0 -or $end.event -ne 'exit' -or $end.hotkeys -ne '0' -or
        $end.wts -ne '0' -or $end.subscriptions -ne '0') { throw 'Salida incompleta. Revisar commands.csv' }
    Write-LabMark 'EXIT' 'normal, remaining=0'
}
function Assert-LabKeys {
    $row = Read-LabRows | Select-Object -Last 1
    if ($row.hotkeys -ne '2' -or $row.wts -ne '1') { throw 'Se requieren dos altas reales y WTS en este control.' }
}
function Measure-LabPoint($point) {
    $private = 'NOT MEASURED'
    try {
        $counter = Get-CimInstance Win32_PerfRawData_PerfProc_Process -Filter "IDProcess=$($process.Id)"
        if ($null -ne $counter.WorkingSetPrivate) { $private = $counter.WorkingSetPrivate }
    } catch { Write-LabMark $point 'private WS unavailable' }
    $process.Refresh()
    $cpu = $process.TotalProcessorTime.TotalSeconds
    $time = [Diagnostics.Stopwatch]::GetTimestamp()
    $row = Read-LabRows | Select-Object -Last 1
    $sample = [pscustomobject]@{
        point=$point; ticks=$time; hz=[Diagnostics.Stopwatch]::Frequency; cpuSeconds=$cpu
        workingSet=$process.WorkingSet64; privateWS=$private; privateBytes=$process.PrivateMemorySize64
        handles=$process.HandleCount; threads=$process.Threads.Count; hotkeys=$row.hotkeys
        wts=$row.wts; subscriptions=$row.subscriptions; received=$row.received
        executed=$row.executed; rejected=$row.rejected; repeats=$row.repeats; errors=$row.errors
    }
    $sample | Export-Csv "$run/resources.csv" -NoTypeInformation -Append
    return $sample
}
function Invoke-LabAutomatic {
    Start-LabWindow 'C01' '--safe-mode --en --trace'
    $first = Read-LabRows | Select-Object -First 1
    if ($first.hotkeys -ne '0' -or $first.pad -ne '1') { throw 'Safe mode failed' }
    Stop-LabWindow
    Start-LabWindow 'C11-1'
    foreach ($n in 1,2) {
        Assert-LabKeys
        Write-LabMark "C11-$n" 'FORCED'
        $script:process.Kill()
        if (!$script:process.WaitForExit(5000)) { throw 'Timeout' }
        Start-LabWindow "C11-$($n+1)"
        Assert-LabKeys
        Write-LabMark "C11-$n" 'END re-registered=2'
    }
    Stop-LabWindow
    Start-LabWindow 'C12'
    Assert-LabKeys
    Write-LabMark C12 '30 s + 120 s. No interactuar con el laboratorio.'
    Write-Host 'Deja el laboratorio en reposo durante dos minutos y medio.'
    Start-Sleep -Seconds 30
    $a = Measure-LabPoint start
    Start-Sleep -Seconds 120
    $b = Measure-LabPoint end
    $elapsed = ($b.ticks - $a.ticks) / $a.hz
    $percent = 100 * ($b.cpuSeconds - $a.cpuSeconds) / $elapsed / $cores
    Write-LabMark C12 "seconds=$elapsed CPU=$percent%"
    Stop-LabWindow
    if ($b.received -ne '0' -or @(Read-LabRows).Count -ne 2) { throw 'Reposo interrumpido, conservar evidencia.' }
    Write-LabMark C12 'END'
}

function Assert-LabRunning {
    if ($script:process.HasExited) {
        Write-LabMark 'PROCESS' "unexpected exit code=$($script:process.ExitCode)"
        throw 'El laboratorio se cerró antes de terminar la prueba. Conserva esta sesión para revisarla.'
    }
}

function Read-LabChoice($prompt, [string[]]$choices) {
    do {
        $value = ([string](Read-Host $prompt)).Trim()
        Assert-LabRunning
        if ($value -eq 'x') { throw 'Interrumpido por el propietario' }
    } until ($value -in $choices)
    return $value
}

function Show-LabStep($step, $number, $total) {
    Write-Host ''
    Write-Host "[$number de $total]  $($step.Title)" -ForegroundColor Cyan
    Write-Host ''
    $line = 0
    foreach ($item in $step.Steps) {
        ++$line
        Write-Host "  $line. $item"
    }
    Write-Host ''
    Write-Host "Resultado esperado → $($step.Expected)" -ForegroundColor Yellow
}

function Read-LabObservation($step, $number, $total) {
    Assert-LabRunning
    $id = $step.Id
    $instruction = ($step.Steps + $step.Expected) -join ' '
    $before = @(Read-LabRows).Count
    Write-LabMark $id "START rows=$before $instruction"
    Show-LabStep $step $number $total
    $map = @{p='PASS'; f='FAIL'; o='NOT OBSERVED'; m='NOT MEASURED'; a='NOT APPLICABLE'}
    do {
        $answer = ([string](Read-Host '¿Qué ocurrió? [P] correcto · [F] fallo · [O] no lo vi · [M] sin medir · [A] no aplica · [X] parar')).Trim()
    } until ($answer -eq 'x' -or $map.ContainsKey($answer))
    if ($answer -eq 'x') {
        Assert-LabRunning
        throw 'Interrumpido por el propietario'
    }
    $rows = @(Read-LabRows)
    $new = @($rows | Select-Object -Skip $before)
    $opens = @($new | Where-Object { $_.source -eq 'Hotkey' -and $_.command -eq 'Toggle' -and $_.event -eq 'command' })
    $observed = $rows[-1]
    $extra = 'NOT MEASURED'
    if (($id -like 'C07-*' -or $id -like 'C09-native-up-*') -and $answer -in 'p','f','o') {
        $extra = [Math]::Max(0, $opens.Count - 1)
        if ($opens.Count -ne 1 -or $opens[0].visible -ne '1') {
            Write-LabMark $id 'REVIEW single opening not established'
        }
    }
    # Keep the human answer even when the process died while Read-Host waited.
    $outcome = $map[$answer]
    if ($script:process.HasExited) { $outcome = 'INCOMPLETE' }
    elseif ($answer -eq 'p' -and $extra -is [int] -and
        ($opens.Count -ne 1 -or $opens[0].visible -ne '1')) { $outcome = 'REVIEW' }
    elseif ($id -like 'C09-direct-*' -and $answer -eq 'p') {
        $gestures = @($new | Where-Object { $_.source -eq 'Gesture' -and $_.event -eq 'command' })
        $direction = $id.Split('-')[2]
        $command = @{arriba='Down';abajo='Up';izquierda='Left';derecha='Right'}[$direction]
        if ($id -like '*-3') { $command = @{Up='Down';Down='Up';Left='Right';Right='Left'}[$command] }
        $cancel = $id -match '-[45]$'
        $matchesGesture = if ($cancel) { $gestures.Count -eq 0 } else {
            $gestures.Count -eq 1 -and $gestures[0].command -eq $command
        }
        if (!$matchesGesture -or [int]$observed.events -le [int]$rows[$before-1].events -or
            ($id -like '*-5' -and 'deactivate' -notin $new.event)) {
            $outcome = 'REVIEW'
        }
    }
    $entry = [pscustomobject]@{
        observation=$outcome
        id=$id; expected=$instruction; human=$map[$answer]; firstRow=$before+1; lastRow=$rows.Count
        hotkeyToggles=$opens.Count; visible=($opens.visible -join '/'); focus=($opens.focused -join '/')
        extraToggles=$extra; finalVisible=$observed.visible; finalFocus=$observed.focused
        received=[int]$observed.received-[int]$rows[$before-1].received
        rejected=[int]$observed.rejected-[int]$rows[$before-1].rejected
        repeats=[int]$observed.repeats-[int]$rows[$before-1].repeats
        events=[int]$observed.events-[int]$rows[$before-1].events
        executed=[int]$observed.executed-[int]$rows[$before-1].executed
        errors=$observed.errors; active=$observed.hotkeys
        trace=($new.event -join '/'); commands=($new.command -join '/')
    }
    $entry | Export-Csv "$run/manual.csv" -Append -NoTypeInformation -Encoding UTF8
    Write-LabMark $id "END human=$($entry.human) observation=$outcome rows=$($rows.Count) toggles=$($opens.Count) events=$($entry.events)"
    Assert-LabRunning
    if ($answer -eq 'f') { throw 'Fallo. Recuperar y revisar antes de continuar.' }
}
function Invoke-LabManual {
    Start-LabWindow 'physical'
    Write-Host 'Lee cada paso aquí. Haz solo lo que se pide y vuelve con Alt+Tab para responder.'
    Write-Host 'Usa datos ficticios. Si algo interfiere con Windows, detente con X y cierra el laboratorio.'
    if ($Desde -ne 'Setup') {
        Write-Host 'En el panel, comprueba los atajos activos. Si hay un conflicto, elige otra tecla y pulsa Aplicar.'
    }
    $script:currentStep = $null
    $remaining = @($plan | Select-Object -Skip $first)
    $direct = $false
    $done = 0
    while ($remaining.Count) {
        $step = $remaining[0]
        $id = $step.Id
        Assert-LabRunning
        $script:currentStep = $id
        if ($id -like 'C09-direct-*' -and !$direct) {
            Write-Host ''
            Write-Host 'Preparación de los gestos de tres dedos' -ForegroundColor Cyan
            Write-Host '  1. Marca Tres dedos en el panel y pulsa Abrir selección.'
            Write-Host '  2. Comprueba que se ve la lista y vuelve aquí con Alt+Tab. Aún no hagas el gesto.'
            Write-Host '  3. Haz un solo gesto por intento. La lista es circular. Retroceder desde 1 lleva a 5 y avanzar desde 5 lleva a 1.'
            Write-Host 'Si se cierra la lista, usa Abrir selección para volver. Si no viste el resultado, responde O sin repetir.'
            $choice = Read-LabChoice 'Escribe SI para empezar, Enter si falta esta opción o X para parar' @('SI','')
            if ($choice -ne 'SI') {
                Write-LabMark 'C09-direct' "NOT MEASURED from $id"
                $remaining = @($remaining | Where-Object { $_.Id -notlike 'C09-direct-*' -and $_.Id -ne 'C09-background' })
                continue
            }
            $direct = $true
        }
        if ($id -eq 'C09-background' -and !$direct) {
            Write-Host 'Primero marca Tres dedos en el panel y abre la lista. Después cambia a otra aplicación.'
        }
        if ($id -like 'C09-native-up-*' -and !$script:restore) {
            Write-Host ''
            Write-Host 'Probar un atajo personalizado de Windows' -ForegroundColor Cyan
            Write-Host '  1. Desmarca Tres dedos. Abre Configuración → Bluetooth y dispositivos → Panel táctil → Gestos avanzados.'
            Write-Host '  2. Si quedó una reasignación anterior, restáurala primero. Si desconoces el valor original, detente.'
            Write-Host '  3. Busca tres dedos hacia arriba. Guarda en privado la acción y el atajo originales antes de cambiarlos.'
            $choice = Read-LabChoice 'Escribe SI si guardaste el original, AUSENTE si falta la opción, Enter para omitir o X para parar' @('SI','AUSENTE','')
            if ($choice -ne 'SI') {
                $reason = if ($choice -eq 'AUSENTE') { 'NOT APPLICABLE. No custom shortcut.' } else { 'NOT MEASURED' }
                Write-LabMark 'C09-native' "$reason from $id"
                $remaining = @($remaining | Where-Object Id -NotLike 'C09-native-up-*')
                continue
            }
            $script:restore = $true
            Write-LabMark 'C09-original' 'Owner reports original saved privately. RESTORE REQUIRED.'
            Write-Host 'Asigna manualmente el atajo activo de Mostrar. Al terminar tendrás que restaurar el valor original.'
        }
        Read-LabObservation $step ($done+1) ($done+$remaining.Count)
        if ($id -eq 'C09-native-up-5') {
            Write-Host 'Vuelve a Configuración y restablece la acción y el atajo originales. Abre de nuevo la página y comprueba el gesto.'
            if ((Read-Host 'Escribe RESTAURADO solo si verificaste la restauración') -ne 'RESTAURADO') {
                throw 'Restauración sin confirmar. No continúes hasta recuperarla.'
            }
            $script:restore = $false
            Write-LabMark 'C09-restore' 'Owner confirmed restoration'
        }
        ++$done
        $remaining = @($remaining | Select-Object -Skip 1)
    }
    Assert-LabRunning
    Stop-LabWindow
    $trials = @(Import-Csv "$run/manual.csv" | Where-Object id -Like 'C07-*')
    if (!$trials.Count) {
        Write-LabMark C12 'C07 not part of this continuation. Keep previous measurements separate.'
        return
    }
    $data = @(Read-LabRows)
    $samples = foreach ($trial in $trials) {
        for ($i=[int]$trial.firstRow; $i -le [int]$trial.lastRow; ++$i) {
            $r = $data[$i-1]
            if ($r.event -eq 'command' -and $r.source -eq 'Hotkey' -and $r.command -eq 'Toggle') {
                1000.0 * ([long]$r.t2 - [long]$r.t0) / [long]$r.hz
            }
        }
    }
    $sorted = @($samples | Sort-Object)
    $n = $sorted.Count
    if ($n) {
        Write-LabMark C12 "C07 n=$n ms p95=$($sorted[[math]::Ceiling(.95*$n)-1]) p99=$($sorted[[math]::Ceiling(.99*$n)-1]) max=$($sorted[-1])"
    } else { Write-LabMark C12 'latency NOT MEASURED' }
}
try {
    if ($Automated -or $IncludeAutomated) { Invoke-LabAutomatic }
    if (!$Automated) { Invoke-LabManual }
    Write-Host 'Sesión terminada. Conserva la carpeta para la revisión.' -ForegroundColor Green
    Write-LabMark SESSION 'END. Revisar discrepancias antes de calificar.'
} catch {
    Write-LabMark SESSION "INCOMPLETE $($_.Exception.Message)"
    if ($script:currentStep) {
        Write-Host "La sesión se detuvo en $script:currentStep. Conserva la carpeta y revisa el intento antes de continuar."
    }
    throw
} finally {
    if ($restore) { Write-Warning 'Restaura ahora el gesto original en Configuración, aunque el programa haya terminado.' }
    if ($process -and !$process.HasExited) { Stop-LabWindow }
    if (Test-Path "$run/manual.csv") {
        Import-Csv "$run/manual.csv" | Group-Object observation | Select-Object Name,Count |
            Export-Csv "$run/summary.csv" -NoTypeInformation
    }
    Write-Host "Resumen local $run/session.txt"
}
