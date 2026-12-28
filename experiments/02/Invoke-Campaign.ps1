[CmdletBinding()]
param(
    [Parameter(Mandatory)][string]$Directory,
    [ValidateSet('Smoke','Matrix','Cycles','Idle','Soak','Memory','Hz60','Physical')][string]$Mode = 'Smoke',
    [ValidateSet('Release','Debug')][string]$Configuration = 'Release',
    [switch]$AllowOwnWgc,
    [string[]]$Case,
    [switch]$PlanOnly
)
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '../..')).Path
$exe = (Resolve-Path (Join-Path $root "out/windows-x64-release/experiments/02/$Configuration/gwin-render-lab.exe")).Path
$folder = (New-Item -ItemType Directory -Force -Path $Directory).FullName
if ($folder.Contains('"')) { throw 'Invalid output directory.' }

function Sha256([string]$Path) { (Get-FileHash -Algorithm SHA256 -LiteralPath $Path).Hash }
function Invoke-RepoGit([string[]]$GitArgs) {
    $output = & git -C $root @GitArgs
    if ($LASTEXITCODE -ne 0) { throw 'Git failed.' }
    $output
}
$manifest = [ordered]@{
    revision = Invoke-RepoGit @('rev-parse','HEAD')
    treeChanges = @(Invoke-RepoGit @('status','--porcelain=v1','--untracked-files=all'))
    trackedDiffGitHash = ((& git -C $root diff --binary HEAD | & git -C $root hash-object --stdin) -join '')
    binarySHA256 = Sha256 $exe
    scriptSHA256 = Sha256 $PSCommandPath
    mode = $Mode
    configuration = $Configuration
    ownWgc = [bool]$AllowOwnWgc
    ownerHelperSHA256 = Sha256 (Join-Path $PSScriptRoot 'Owner-Validation.ps1')
    timingSHA256 = if ($Mode -eq 'Hz60') { Sha256 (Join-Path (Split-Path -Parent $exe) 'gwin-dwm-timing.exe') }
}
$manifestPath = Join-Path $folder 'parameters.json'
$serialized = $manifest | ConvertTo-Json -Depth 5
if ($PlanOnly) {
    # Planning does not freeze a manifest or inspect live display settings.
} elseif (Test-Path -LiteralPath $manifestPath) {
    if ((Get-Content -Raw -LiteralPath $manifestPath).TrimEnd() -cne $serialized.TrimEnd()) {
        throw 'Parameters, revision, source status, or binary changed. Use a new evidence directory.'
    }
} else {
    $serialized | Set-Content -Encoding UTF8 -LiteralPath $manifestPath
    $os = Get-ItemProperty 'HKLM:\SOFTWARE\Microsoft\Windows NT\CurrentVersion'
    $cpu = Get-CimInstance Win32_Processor | Select-Object Name,NumberOfCores,NumberOfLogicalProcessors
    $gpu = Get-CimInstance Win32_VideoController | Select-Object Name,DriverVersion,DriverDate
    $tools = foreach ($name in @('cmake','ctest','wpr','wpa','gpuview','PresentMon')) {
        $command = Get-Command $name -ErrorAction SilentlyContinue
        if ($command) { @{ name = $name; version = "$($command.Version)" } }
    }
    $cache = Get-Content (Join-Path $root 'out/windows-x64-release/CMakeCache.txt') |
        Where-Object { $_ -match '^CMAKE_(GENERATOR|GENERATOR_PLATFORM|VS_WINDOWS_TARGET_PLATFORM_VERSION|CXX_STANDARD):' }
    $toolchainFile = Get-ChildItem (Join-Path $root 'out/windows-x64-release/CMakeFiles') -Filter CMakeCXXCompiler.cmake -Recurse |
        Select-Object -First 1
    $compiler = if ($toolchainFile) {
        Get-Content $toolchainFile.FullName | Where-Object { $_ -match '^set\(CMAKE_CXX_COMPILER_(ID|VERSION) ' }
    }
    [ordered]@{
        utc = [DateTimeOffset]::UtcNow.ToString('o')
        local = [DateTimeOffset]::Now.ToString('o')
        os = $os | Select-Object EditionID,DisplayVersion,CurrentBuildNumber,UBR
        model = (Get-CimInstance Win32_ComputerSystem).Model
        cpu = @($cpu)
        gpus = @($gpu)
        powerScheme = (& powercfg /getactivescheme) -join ''
        lastTools = @($tools)
        cmake = (& cmake --version | Select-Object -First 1)
        ctest = (& ctest --version | Select-Object -First 1)
        build = @($cache) + @($compiler)
    } | ConvertTo-Json -Depth 6 | Set-Content -Encoding UTF8 -LiteralPath (Join-Path $folder 'environment.json')
}

$plan = [ordered]@{}
switch ($Mode) {
    Smoke {
        $plan['G03-pixel'] = '--pixel'
        foreach ($variant in 'A','B','C','D') { $plan["G02-$variant"] = "--probe $variant" }
        foreach ($fault in 1..8) { $plan["G11-fault-$fault"] = "--probe B --fault $fault" }
        $plan['G11-close-init'] = '--probe B --fault 9'
        $plan['G08-mixed'] = '--probe B --dpi-travel'
        $plan['G07-reduced'] = '--probe B --reduced-motion'
        $plan['G05-lifecycle'] = '--probe C --lifecycle'
        if ($AllowOwnWgc) { $plan['G06-lifecycle'] = '--probe D --count 2 --wgc-own 1 --lifecycle' }
        $plan['G12-crash'] = '--probe C --crash'
        $plan['G12-hang'] = '--probe C --hang'
    }
    Matrix {
        foreach ($rep in 1..3) {
            $variants = if ($rep -eq 2) { @('C','B','A') } else { @('A','B','C') }
            foreach ($variant in $variants) {
                foreach ($n in 1,5,10,20) { $plan["G10-$variant-$n-r$rep"] = "--probe $variant --count $n" }
            }
            $plan["G10-fixtures-r$rep"] = '--probe C --count 5 --fixtures-only'
            if ($AllowOwnWgc) {
                foreach ($n in 1,2) { $plan["G06-D-$n-r$rep"] = "--probe D --count $n --wgc-own $n" }
            }
        }
    }
    Cycles {
        foreach ($variant in 'A','B','C','D') {
            if ($variant -eq 'D' -and !$AllowOwnWgc) { continue }
            $suffix = if ($variant -eq 'D') { ' --count 2 --wgc-own 2' } else { '' }
            $plan["G12-$variant-30"] = "--probe $variant --cycles 30$suffix"
        }
        foreach ($variant in 'B','C') { $plan["G12-$variant-100"] = "--probe $variant --cycles 100" }
    }
    Idle {
        foreach ($rep in 1..3) {
            $variants = if ($rep -eq 2) { @('C','B','A') } else { @('A','B','C') }
            $plan["G10-base-r$rep"] = '--baseline --idle-ms 300000'
            foreach ($variant in $variants) { $plan["G10-idle-$variant-r$rep"] = "--probe $variant --idle-ms 300000" }
            if ($AllowOwnWgc) { $plan["G10-idle-D-r$rep"] = '--probe D --count 2 --wgc-own 2 --idle-ms 300000' }
        }
    }
    Soak {
        $plan['G12-soak-C'] = '--probe C --count 20 --idle-ms 1800000'
    }
    Memory {
        foreach ($variant in 'B','C') { $plan["G12-memory-$variant"] = "--probe $variant --cycles 100 --memory-release" }
    }
    Hz60 {
        foreach ($rep in 1..3) {
            $plan["G10-windows-r$rep"] = 'windows-without-lab'
            $plan["G10-hidden-r$rep"] = '--baseline --idle-ms 300000 --require-60'
            $variants = if ($rep -eq 2) { 'D','C','B','A' } else { 'A','B','C','D' }
            foreach ($variant in $variants) {
                if ($variant -eq 'D' -and !$AllowOwnWgc) { continue }
                $suffix = if ($variant -eq 'D') { '--count 2 --wgc-own 2' } else { '--count 5' }
                $plan["G10-idle-$variant-r$rep"] = "--probe $variant $suffix --idle-ms 300000 --require-60"
            }
        }
    }
    Physical {
        $plan['G03-G04-G07-AB'] = 'AB'
        $plan['G05-C'] = 'C'
        $plan['G06-D'] = 'D'
        $plan['G08-G12-session'] = 'session'
    }
}
if ($Case) {
    foreach ($requested in $Case) {
        if (!$plan.Contains($requested)) { throw "Unknown case $requested." }
    }
}
if ($PlanOnly) {
    foreach ($name in $plan.Keys) {
        if (!$Case -or $name -in $Case) { "$name $($plan[$name])" }
    }
    return
}
. (Join-Path $PSScriptRoot 'Owner-Validation.ps1')
if ($Mode -eq 'Physical') { Invoke-PhysicalReview; return }
if ($Mode -eq 'Hz60') {
    $preflight = Read-DisplayTiming
    $preflightPath = Join-Path $folder ('display-' + [DateTime]::UtcNow.ToString('yyyyMMddTHHmmssfffffffZ') + '.json')
    $preflight | ConvertTo-Json -Depth 4 | Out-File -LiteralPath $preflightPath -Encoding utf8 -NoClobber
    if (!(Test-Display60 $preflight)) { throw 'Set the test primary display to 60 Hz manually and check DWM timing. Preflight retained.' }
    $displayProfile = Join-Path $folder 'primary-resolution.txt'
    if (!(Test-Path -LiteralPath $displayProfile)) {
        $preflight.primaryPixels | Out-File -LiteralPath $displayProfile -Encoding ascii -NoClobber
    }
    if ((Get-Content -Raw -LiteralPath $displayProfile).Trim() -cne $preflight.primaryPixels) {
        throw 'Primary resolution changed. Use the original resolution or start a separate campaign.'
    }
}

function Read-ExternalCounters {
    $session = (Get-Process -Id $PID).SessionId
    $observer = Get-Process -Id $PID
    $dwm = @(Get-Process dwm -ErrorAction SilentlyContinue | Where-Object SessionId -eq $session | ForEach-Object {
        @{ pid = $_.Id; cpuSeconds = $_.CPU; wsBytes = $_.WorkingSet64; privateBytes = $_.PrivateMemorySize64 }
    })
    @{
        utc = [DateTimeOffset]::UtcNow.ToString('o')
        observer = @{ cpuSeconds = $observer.CPU; wsBytes = $observer.WorkingSet64 }
        dwm = $dwm
    }
}
function Test-Trace([string]$Name, [string]$Arguments, [string]$Trace, [int]$Exit, [bool]$TimedOut) {
    if (!(Test-Path -LiteralPath $Trace)) { return $false }
    $content = Get-Content -Raw -LiteralPath $Trace
    if ($Name -eq 'G12-hang') { return $TimedOut -and $content -match 'intentional_block=1' }
    if ($Name -eq 'G12-crash') { return !$TimedOut -and $Exit -eq 73 -and $content -match 'phase=before_interrupt' }
    if ($Exit -ne 0 -or $TimedOut) { return $false }
    if ($Arguments -eq 'windows-without-lab') { return Test-WindowsBaseline $Trace }
    if ($Name -eq 'G03-pixel') { return $content -match 'synthetic_pixel_verified=1 tolerance=2' }
    if ($content -notmatch 'shutdown_verified=1') { return $false }
    if ($Arguments -match '--require-60' -and
        ($content -notmatch 'configured_start_hz=60\b' -or $content -notmatch 'configured_end_hz=60\b')) {
        return $false
    }
    if ($Name -eq 'G08-mixed') { return $content -match 'mixed_dpi_travel_verified=1' }
    if ($Name -eq 'G07-reduced') { return $content -match 'reduced_motion_verified=1' }
    if ($Name -eq 'G11-close-init') { return $content -match 'initialization_cancelled=1' }
    if ($Name -like 'G11-*') { return $content -match 'recovery_verified=1' }
    if ($Name -eq 'G05-lifecycle') {
        return $content -match 'initial_minimized_excluded=1' -and $content -match 'second_restore_attached=1'
    }
    if ($Name -eq 'G06-lifecycle') {
        return $content -match 'pool_resized_with_image=1' -and $content -match 'source_close_released=1' -and
            $content -match 'fixture_protection_applied=1' -and $content -match 'protected_fixture_denied=1'
    }
    if ($Arguments -match '--idle-ms') {
        $samples = [regex]::Matches($content, 'phase=(?:idle|baseline)_(?:start|end) t=([0-9.]+).*?presents=([0-9]+)')
        if ($samples.Count -ne 2) { return $false }
        $elapsed = [double]::Parse($samples[1].Groups[1].Value, [cultureinfo]::InvariantCulture) -
            [double]::Parse($samples[0].Groups[1].Value, [cultureinfo]::InvariantCulture)
        $requestedMs = [int]([regex]::Match($Arguments, '--idle-ms ([0-9]+)').Groups[1].Value)
        if ($elapsed -lt $requestedMs/1000) { return $false }
        if ($Arguments -notmatch '--wgc-own' -and $samples[0].Groups[2].Value -ne $samples[1].Groups[2].Value) {
            return $false
        }
        # This establishes elapsed time, static Present accounting and clean shutdown.
        return $true
    }
    $expected = 1
    if ($Arguments -match '--cycles ([0-9]+)') { $expected = [int]$Matches[1] }
    if ([regex]::Matches($content, 'hidden_verified=1').Count -ne $expected -or
        $content -match 'graphics_error=|thumbnail_release_error=|capture_release_error=') { return $false }
    if ($Arguments -match '--memory-release') {
        $tail = @(($content -split '\r?\n') | Where-Object { $_ -match '^sample phase=(hidden|rest_\d+)' } |
            Select-Object -Last 4)
        if ($tail.Count -ne 4) { return $false }
        $quiet = 'dwm=0 wgc=0 pool_nominal_bytes=0 animations=0 draws=(\d+) presents=(\d+) commits=(\d+)'
        $first = [regex]::Match($tail[0], $quiet)
        if (!$first.Success) { return $false }
        foreach ($i in 1..3) {
            $sample = [regex]::Match($tail[$i], '^sample phase=rest_(15|60|120) t=([0-9.]+) (.*)$')
            if (!$sample.Success -or [regex]::Match($tail[$i], $quiet).Value -cne $first.Value -or
                [int]$sample.Groups[1].Value -ne @(0,15,60,120)[$i]) { return $false }
            $start = [regex]::Match($tail[0], ' t=([0-9.]+)').Groups[1].Value
            $elapsed = [double]::Parse($sample.Groups[2].Value, [cultureinfo]::InvariantCulture) -
                [double]::Parse($start, [cultureinfo]::InvariantCulture)
            if ($elapsed -lt [int]$sample.Groups[1].Value) { return $false }
        }
    }
    return $true
}

$failed = 0
foreach ($name in $plan.Keys) {
    if ($Case -and $name -notin $Case) { continue }
    $marker = Join-Path $folder "$name.pass"
    if (Test-Path -LiteralPath $marker) {
        $prior = Get-Content -Raw -LiteralPath $marker | ConvertFrom-Json
        if ([IO.Path]::GetFileName($prior.trace) -cne $prior.trace) { throw "Invalid trace path in $name marker." }
        $priorTrace = Join-Path $folder $prior.trace
        if ($prior.case -cne $name -or $prior.arguments -cne $plan[$name] -or
            ($Mode -eq 'Hz60' -and (!(Test-Display60 $prior.displayBefore) -or !(Test-Display60 $prior.displayAfter) -or
                $prior.displayBefore.primaryPixels -cne $preflight.primaryPixels -or
                $prior.displayAfter.primaryPixels -cne $preflight.primaryPixels)) -or
            (Sha256 $priorTrace) -cne $prior.traceSHA256 -or
            !(Test-Trace $name $plan[$name] $priorTrace $prior.exit $prior.timedOut)) {
            throw "Integrity or result mismatch in $name."
        }
        Write-Output "$name verified from prior execution"
        continue
    }
    $attempt = "$name-" + [DateTime]::UtcNow.ToString('yyyyMMddTHHmmssfffffffZ')
    $trace = Join-Path $folder "$attempt.trace"
    $timeout = if ($name -eq 'G12-hang') { 6500 } elseif ($Mode -eq 'Soak') { 1980000 }
        elseif ($Mode -in 'Idle','Hz60') { 480000 } elseif ($Mode -eq 'Memory') { 270000 }
        elseif ($Mode -eq 'Cycles') { 150000 } else { 15000 }
    $before = Read-ExternalCounters
    $displayBefore = if ($Mode -eq 'Hz60') { Read-DisplayTiming }
    $timedOut = $false
    $exitCode = $null
    $attemptError = $null
    $dwmSamples = [System.Collections.Generic.List[object]]::new()
    if ($plan[$name] -eq 'windows-without-lab') {
        try { Invoke-WindowsBaseline $trace; $exitCode = 0 }
        catch { $attemptError = $_.Exception.Message }
    } else {
        $p = Start-Process -FilePath $exe -ArgumentList ($plan[$name] + ' --log "' + $trace + '"') -WindowStyle Hidden -PassThru
        try {
            # Acquire and retain the process handle while it is alive. Recovery targets only this child object.
            $null = $p.Handle
            $timer = [Diagnostics.Stopwatch]::StartNew()
            while (!$p.WaitForExit(250)) {
                if ($Mode -eq 'Hz60' -and $dwmSamples.Count -lt 2 -and
                    $timer.ElapsedMilliseconds -ge @(121000,419000)[$dwmSamples.Count]) {
                    $dwmSamples.Add(@{ childWallSeconds = $timer.Elapsed.TotalSeconds; perf = Read-PerfDwm })
                }
                if ($timer.ElapsedMilliseconds -lt $timeout) { continue }
                $timedOut = $true
                break
            }
            if ($p.HasExited) { $exitCode = $p.ExitCode }
        } finally {
            if (!$p.HasExited) {
                $p.Kill()
                if (!$p.WaitForExit(5000)) { throw "Experimental child did not terminate for $name." }
            }
            $p.Dispose()
        }
    }
    $displayAfter = if ($Mode -eq 'Hz60') { Read-DisplayTiming }
    $after = Read-ExternalCounters
    $passed = !$attemptError -and (Test-Trace $name $plan[$name] $trace $exitCode $timedOut) -and
        ($Mode -ne 'Hz60' -or ((Test-Display60 $displayBefore) -and (Test-Display60 $displayAfter) -and
            $displayBefore.primaryPixels -ceq $preflight.primaryPixels -and $displayAfter.primaryPixels -ceq $preflight.primaryPixels))
    $audit = [ordered]@{
        case = $name; arguments = $plan[$name]; exit = $exitCode; timedOut = $timedOut
        verification = if ($passed) { 'observed machine conditions' } else { 'failed machine conditions' }
        trace = [IO.Path]::GetFileName($trace)
        traceSHA256 = if (Test-Path -LiteralPath $trace) { Sha256 $trace }
        before = $before; after = $after
        displayBefore = $displayBefore; displayAfter = $displayAfter; error = $attemptError
        dwmSamples = @($dwmSamples.ToArray())
    }
    $audit | ConvertTo-Json -Depth 6 | Set-Content -Encoding UTF8 -LiteralPath (Join-Path $folder "$attempt.json")
    if ($passed) {
        $audit | ConvertTo-Json -Depth 6 | Set-Content -Encoding UTF8 -LiteralPath $marker
        Write-Output "$name verified"
    } else {
        ++$failed
        Write-Warning "$name failed machine conditions, exit=$exitCode timeout=$timedOut"
    }
}
if ($failed) { throw "$failed cases failed machine conditions. Original attempts retained." }
