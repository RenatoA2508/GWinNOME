# Run from a fresh x64 PowerShell. Changes apply only to this process.
[CmdletBinding()]
param()

$ErrorActionPreference = 'Stop'
if (-not [Environment]::Is64BitProcess) {
    throw 'Open a 64-bit PowerShell session.'
}
$locator = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
if (-not (Test-Path -LiteralPath $locator)) {
    throw 'Install Visual Studio 2022 Build Tools. See docs/WINDOWS_DEVELOPMENT.md.'
}
$instance = & $locator -latest -products '*' -version '[17.0,18.0)' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 Microsoft.VisualStudio.Component.VC.CMake.Project -property installationPath
if (-not $instance) {
    throw 'VS 2022 with MSVC v143 and the C++ CMake tools is required.'
}
if ($env:VSCMD_VER -and (([string]$env:VSINSTALLDIR).TrimEnd('\') -ne $instance -or
        $env:VSCMD_ARG_TGT_ARCH -ne 'x64' -or $env:VSCMD_ARG_HOST_ARCH -ne 'x64')) {
    throw 'A different developer shell is active. Start a fresh x64 PowerShell.'
}
if (-not $env:VSCMD_VER) {
    & (Join-Path $instance 'Common7\Tools\Launch-VsDevShell.ps1') -Arch amd64 -HostArch amd64 -SkipAutomaticLocation
}

$toolVersion = [version]$env:VCToolsVersion
if ($toolVersion -lt [version]'14.30' -or $toolVersion -ge [version]'14.50') {
    throw 'Select the VS 2022 v143 toolset in a fresh developer shell.'
}
$toolBin = Join-Path $env:VCToolsInstallDir 'bin\Hostx64\x64'
foreach ($tool in 'cl.exe', 'link.exe') {
    if ((Get-Command $tool -CommandType Application).Source -ne (Join-Path $toolBin $tool)) {
        throw "Expected the VS 2022 native x64 $tool. Check the developer shell and PATH."
    }
}
if (-not $env:WindowsSDKVersion -or [version]($env:WindowsSDKVersion.TrimEnd('\')) -lt [version]'10.0.26100.0') {
    throw 'Install the Windows 11 SDK 10.0.26100 or newer.'
}

# Select the CMake, CTest and Ninja shipped together with this instance.
$cmakeTools = Join-Path $instance 'Common7\IDE\CommonExtensions\Microsoft\CMake'
$toolDirs = @((Join-Path $cmakeTools 'CMake\bin'), (Join-Path $cmakeTools 'Ninja'))
foreach ($relative in 'CMake\bin\cmake.exe', 'CMake\bin\ctest.exe', 'Ninja\ninja.exe') {
    if (-not (Test-Path -LiteralPath (Join-Path $cmakeTools $relative))) {
        throw "Missing $relative in the VS CMake component."
    }
}
$env:Path = ($toolDirs + @($env:Path -split ';' | Where-Object { $_ -notin $toolDirs })) -join ';'
Write-Host "GWinNOME x64 | MSVC $env:VCToolsVersion | Windows SDK $env:WindowsSDKVersion"
