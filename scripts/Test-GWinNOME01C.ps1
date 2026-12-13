# Windows x64, from the repository root. No automatic retries.
[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
if ((New-Object Security.Principal.WindowsPrincipal([Security.Principal.WindowsIdentity]::GetCurrent())).IsInRole(
    [Security.Principal.WindowsBuiltInRole]::Administrator)) { throw 'Use a standard shell.' }
& "$PSScriptRoot/Enter-GWinNOMEDev.ps1"
$b = 'out/01c'
$run = New-Item -ItemType Directory -Path ("out/01c-tests/" + [guid]::NewGuid().ToString('N'))
Write-Host $run.FullName
git rev-parse HEAD | Set-Content "$run/head.txt"
git status --short | Set-Content "$run/tree.txt"
Get-Date -Format o | Set-Content "$run/date.txt"
cmake --preset windows-x64-release -B $b | Tee-Object "$run/configure.txt"
if ($LASTEXITCODE) { throw 'Configure failed' }
foreach ($c in 'Release','Debug') {
    cmake --build $b --config $c --target gwin-input-lab input_tests --parallel | Tee-Object "$run/build-$c.txt"
    if ($LASTEXITCODE) { throw "Build failed $c" }
    $bin = "$b/experiments/01c/$c"
    Get-FileHash "$bin/input_tests.exe","$bin/gwin-input-lab.exe" | Export-Csv "$run/hashes-$c.csv" -NoTypeInformation
    ctest --test-dir $b -C $c -R '^input\.' -V --no-tests=error | Tee-Object "$run/test-$c.txt"
    if ($LASTEXITCODE) { throw "CTest failed $c" }
}
