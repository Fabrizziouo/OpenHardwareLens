<#
.SYNOPSIS
    Configures, builds and tests OpenHardwareLens on Windows from any PowerShell.

.DESCRIPTION
    Locates Visual Studio 2022 (or its Build Tools) with vswhere, loads the x64
    developer environment (cl, Ninja, CMake and the bundled vcpkg), then runs the
    CMake configure, build and test presets.

.EXAMPLE
    .\scripts\build.ps1
    .\scripts\build.ps1 -Preset win-msvc-x64-release
    .\scripts\build.ps1 -SkipTests
#>
[CmdletBinding()]
param(
    [ValidateSet('win-msvc-x64-debug', 'win-msvc-x64-release')]
    [string]$Preset = 'win-msvc-x64-debug',
    [switch]$SkipTests
)

$ErrorActionPreference = 'Stop'

function Import-VsDevEnvironment {
    $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
    if (-not (Test-Path $vswhere)) {
        throw 'vswhere.exe not found. Install Visual Studio 2022 or its Build Tools with the C++ workload.'
    }
    $vsPath = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
    if (-not $vsPath) {
        throw 'No Visual Studio installation with the MSVC x64 toolset was found.'
    }
    $vcvars = Join-Path $vsPath 'VC\Auxiliary\Build\vcvars64.bat'
    if (-not (Test-Path $vcvars)) {
        throw "vcvars64.bat not found at $vcvars"
    }

    $lines = cmd /c "`"$vcvars`" >nul && set"
    if ($LASTEXITCODE -ne 0) {
        throw "vcvars64.bat failed with exit code $LASTEXITCODE"
    }
    foreach ($line in $lines) {
        $eq = $line.IndexOf('=')
        if ($eq -gt 0) {
            [Environment]::SetEnvironmentVariable($line.Substring(0, $eq), $line.Substring($eq + 1), 'Process')
        }
    }

    if (-not $env:VCPKG_ROOT) {
        $bundled = Join-Path $vsPath 'VC\vcpkg'
        if (Test-Path (Join-Path $bundled 'scripts\buildsystems\vcpkg.cmake')) {
            $env:VCPKG_ROOT = $bundled
        } else {
            throw 'VCPKG_ROOT is not set and no bundled vcpkg was found. See docs/building.md.'
        }
    }
}

function Invoke-Step {
    param([string]$Name, [string[]]$Arguments)
    Write-Host "==> $Name" -ForegroundColor Cyan
    & cmake @Arguments
    if ($LASTEXITCODE -ne 0) {
        throw "$Name failed with exit code $LASTEXITCODE"
    }
}

$repoRoot = Split-Path -Parent $PSScriptRoot
Push-Location $repoRoot
try {
    Import-VsDevEnvironment
    Write-Host "Using VCPKG_ROOT=$env:VCPKG_ROOT"

    Invoke-Step 'Configure' @('--preset', $Preset)
    Invoke-Step 'Build' @('--build', '--preset', $Preset)

    if (-not $SkipTests) {
        Write-Host '==> Test' -ForegroundColor Cyan
        & ctest --preset $Preset
        if ($LASTEXITCODE -ne 0) {
            throw "Tests failed with exit code $LASTEXITCODE"
        }
    }
} finally {
    Pop-Location
}
