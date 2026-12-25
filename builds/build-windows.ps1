param(
    [Parameter(Mandatory = $true)]
    [string]$QtDir,
    [string]$BuildDir = "build-windows-x64"
)

$ErrorActionPreference = "Stop"
$source = Split-Path -Parent $PSScriptRoot
$QtDir = (Resolve-Path $QtDir).Path
$build = $ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($BuildDir)
$qmake = Join-Path $QtDir "bin/qmake.exe"
$deploy = Join-Path $QtDir "bin/windeployqt.exe"
if ($env:VSCMD_ARG_TGT_ARCH -ne "x64") {
    throw "Run this script in an x64 Visual Studio Developer PowerShell."
}
foreach ($tool in @($qmake, $deploy, "cl.exe", "nmake.exe", "swig.exe")) {
    Get-Command $tool -ErrorAction Stop | Out-Null
}

function Invoke-Tool {
    param([string]$Tool, [string[]]$Arguments)
    & $Tool @Arguments
    if ($LASTEXITCODE -ne 0) {
        throw "$Tool failed with exit code $LASTEXITCODE"
    }
}

New-Item -ItemType Directory -Force -Path $build | Out-Null
Push-Location $build
try {
    Invoke-Tool $qmake @((Join-Path $source "QSanguosha.pro"), "-spec", "win32-msvc",
        "CONFIG+=release", "CONFIG-=debug_and_release", "CONFIG+=modern_windows")
    Invoke-Tool "nmake.exe" @("/NOLOGO")

    $exe = Join-Path $build "QSanguosha.exe"
    if (!(Test-Path $exe)) {
        throw "The build did not produce $exe"
    }
    $runtime = Join-Path $build "game"
    New-Item -ItemType Directory -Force -Path $runtime | Out-Null
    Copy-Item $exe, (Join-Path $build "sanguosha.qm") -Destination $runtime -Force
    foreach ($asset in @("ai-selector", "audio", "diy", "font", "image", "lang", "lua", "rule",
            "etc", "extensions", "resource", "skins", "style-sheet", "ui-script", "qt_zh_CN.qm", "fmodex64.dll")) {
        Copy-Item (Join-Path $source $asset) -Destination $runtime -Recurse -Force
    }
    Invoke-Tool $deploy @("--release", (Join-Path $runtime "QSanguosha.exe"))
    Write-Output (Join-Path $runtime "QSanguosha.exe")
} finally {
    Pop-Location
}
