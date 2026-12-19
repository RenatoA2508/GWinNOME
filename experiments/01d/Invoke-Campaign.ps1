param([string]$Bin, [string]$Evidence)
$ErrorActionPreference='Stop'
$repo=(Resolve-Path (Join-Path $PSScriptRoot '../..')).Path
if(!$Bin){$Bin=Join-Path $repo 'out/windows-x64-release/experiments/01d/Release'}
if(!$Evidence){$Evidence=Join-Path $repo 'out/01d-campaign'}
$os=Get-ItemProperty 'HKLM:\SOFTWARE\Microsoft\Windows NT\CurrentVersion'
if(![Environment]::Is64BitProcess -or [int]$os.CurrentBuild -lt 22000){throw 'Se requiere Windows 11 x64'}
$observer=Join-Path $Bin 'gwin-explorer-observer.exe'
$lab=Join-Path $Bin 'gwin-explorer-lab.exe'
$manifest=[ordered]@{ revision=(git -C $repo rev-parse HEAD); changes=@(git -C $repo status --porcelain --untracked-files=normal | ForEach-Object { $_.Substring(0,2) }); edition=$os.EditionID; build="$($os.CurrentBuild).$($os.UBR)"; arch=$env:PROCESSOR_ARCHITECTURE; geometry=@(& $observer snapshot); binaries=[ordered]@{} }
if($LASTEXITCODE){throw 'Geometría no disponible'}
foreach($name in 'gwin-explorer-observer','gwin-explorer-lab','gwin-explorer-fixture'){
    $manifest.binaries[$name]=(Get-FileHash (Join-Path $Bin "$name.exe")).Hash
}
$manifest.binaries['assistant']=(Get-FileHash $PSCommandPath).Hash
if($manifest.changes.Count){throw 'Conserve el intento y ejecute desde la revisión medida limpia'}
$null=New-Item -ItemType Directory -Force $Evidence
$identity=Join-Path $Evidence 'environment.json'
$json=$manifest | ConvertTo-Json -Depth 5
if(Test-Path $identity){
    if((Get-Content $identity -Raw).Trim() -ne $json.Trim()){throw 'Cambió el entorno o revisión. Conserve esta carpeta y use -Evidence para otro intento.'}
}else{Set-Content $identity $json -Encoding utf8}
Write-Host "Rescate: ejecute desde Administrador de tareas: `"$lab`" --recover"
Write-Host 'Si vence el plazo, termine manualmente solo el laboratorio. Si persiste el hueco, conserve la evidencia y reinicie Explorer manualmente o cierre la sesión desechable.'
if((Read-Host 'Escriba DESECHABLE para confirmar esta cuenta estándar y comenzar') -cne 'DESECHABLE'){return}
if((Read-Host 'Abra Administrador de tareas y ejecute el recuperador indicado. Escriba SI si pudo abrirlo y no hay hueco ni pérdida de acceso') -cne 'SI'){return}
$p=Start-Process $lab -ArgumentList '--recover','--quiet' -PassThru -Wait
if($p.ExitCode -notin 0,2){throw 'Recuperación previa no operativa'}
& (Join-Path $PSScriptRoot Test-Panel.ps1) -Bin $Bin
foreach($case in 'cycles','fullscreen','crash-setpos','crash-stable','panel-hang','owner-hang','idle','restart'){
    $passed=Join-Path $Evidence "$case.pass"
    if(Test-Path $passed){continue}
    $stamp=[DateTime]::UtcNow.ToString('yyyyMMddTHHmmssffffZ')
    $log=Join-Path $Evidence "$case-$stamp.log"
    "START $stamp $case" | Out-File $log -Encoding utf8
    & $observer $case --disposable-confirmed | Tee-Object -FilePath "$log.trace"
    $rc=$LASTEXITCODE
    "END $([DateTime]::UtcNow.ToString('o')) exit=$rc" | Out-File $log -Append -Encoding utf8
    if($rc){throw "Campaña detenida en $case. Conserve el intento y compruebe el rescate."}
    (Get-FileHash "$log.trace").Hash | Set-Content $passed
}
Write-Host 'Campaña terminada. Conserve los registros locales para revisión y aceptación de Renato.'
