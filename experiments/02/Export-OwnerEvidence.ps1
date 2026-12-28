[CmdletBinding()]
param(
    [Parameter(Mandatory)][string]$Directory,
    [Parameter(Mandatory)][string]$Output
)
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.IO.Compression
$run = (Resolve-Path -LiteralPath $Directory).Path
$preflight = Join-Path $PSScriptRoot '../../docs/experiments/evidence/02/presentmon-2.6.1'

function Confirm-LinkedFile([string]$Folder, [string]$Name, [string]$Digest) {
    if (!$Name -or [IO.Path]::GetFileName($Name) -cne $Name -or $Digest -notmatch '^[A-Fa-f0-9]{64}$') {
        throw 'Invalid evidence link.'
    }
    $target = Get-Item -LiteralPath (Join-Path $Folder $Name)
    if ($target.PSIsContainer -or ($target.Attributes -band [IO.FileAttributes]::ReparsePoint) -or
        (Get-FileHash -LiteralPath $target.FullName -Algorithm SHA256).Hash -ine $Digest) {
        throw "Evidence hash mismatch for $Name."
    }
}

$ownerFiles = @(
    foreach ($section in 'auto','physical') {
        $folder = Join-Path $run $section
        if (!(Test-Path -LiteralPath $folder -PathType Container)) { continue }
        if ((Get-Item -LiteralPath $folder).Attributes -band [IO.FileAttributes]::ReparsePoint) {
            throw "Expected a regular campaign directory for $section."
        }
        foreach ($file in Get-ChildItem -LiteralPath $folder -File) {
            if ($file.Name -notmatch '^(?:parameters\.json|environment\.json|primary-resolution\.txt|display-\w+\.json|G\d\d[-\w]+\.(?:trace|pass|json|(?:human|automatic)\.json))$') { continue }
            if ($file.Name -like '*.pass' -or $file.Name -like '*.human.json') {
                $marker = Get-Content -Raw -LiteralPath $file.FullName | ConvertFrom-Json
                Confirm-LinkedFile $folder $marker.trace $marker.traceSHA256
                if ($file.Name -like '*.human.json') {
                    Confirm-LinkedFile $folder $marker.automaticCheck $marker.automaticSHA256
                }
            }
            @{ relative = "$section/$($file.Name)"; file = $file }
        }
    }
    foreach ($file in Get-ChildItem -LiteralPath $run -File) {
        if ($file.Name -in 'display-manual.txt','screen-notes.txt','auto.tsv','visible.csv','visible.tsv','visible-method.txt','phase02-fedora45.txt') {
            @{ relative = $file.Name; file = $file }
        }
    }
)
if (!$ownerFiles.Count) { throw 'No owner evidence in this campaign directory.' }
if ($ownerFiles | Where-Object { $_.file.Attributes -band [IO.FileAttributes]::ReparsePoint }) {
    throw 'Expected regular evidence files.'
}
$files = @($ownerFiles) + @(foreach ($file in Get-ChildItem -LiteralPath $preflight -File) {
    @{ relative = "presentmon-preflight/$($file.Name)"; file = $file }
})
$path = $ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($Output)
if (Test-Path -LiteralPath $path) { throw 'Evidence output already exists.' }
$temporary = "$path.$([Guid]::NewGuid().ToString('N')).partial"
$stream = [IO.File]::Open($temporary, [IO.FileMode]::CreateNew, [IO.FileAccess]::ReadWrite, [IO.FileShare]::None)
try {
    $zip = [IO.Compression.ZipArchive]::new($stream, [IO.Compression.ZipArchiveMode]::Create, $true)
    $sha = [Security.Cryptography.SHA256]::Create()
    try {
        $sums = foreach ($item in $files | Sort-Object { $_.relative }) {
            $inputFile = [IO.File]::OpenRead($item.file.FullName)
            try {
                $digest = [BitConverter]::ToString($sha.ComputeHash($inputFile)).Replace('-','')
                $inputFile.Position = 0
                $entry = $zip.CreateEntry($item.relative, [IO.Compression.CompressionLevel]::Optimal).Open()
                try { $inputFile.CopyTo($entry) } finally { $entry.Dispose() }
                "$digest  $($item.relative)"
            } finally { $inputFile.Dispose() }
        }
        $writer = [IO.StreamWriter]::new($zip.CreateEntry('SHA256SUMS').Open())
        try { $sums | ForEach-Object { $writer.WriteLine($_) } } finally { $writer.Dispose() }
    } finally {
        $sha.Dispose()
        $zip.Dispose()
    }
} finally { $stream.Dispose() }
[IO.File]::Move($temporary, $path)
Get-FileHash -LiteralPath $path -Algorithm SHA256
