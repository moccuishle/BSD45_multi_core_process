<#
.SYNOPSIS
    Cross-build a non-i386 BSD45 port from Windows PowerShell (MSYS2).

.DESCRIPTION
    Windows entry point for the same bash driver Ubuntu uses:

        powershell tools/build_cross.ps1 -Arch arm
        powershell tools/build_cross.ps1 -Arch arm -NoLink
        powershell tools/build_cross.ps1 -Arch arm -- --only ctx.o

    arm runs locally with arm-none-eabi-gcc from MSYS2.  mips is only
    buildable on Ubuntu (clang + binutils-mipsel-linux-gnu); this wrapper
    reports that instead of failing deep inside the compiler lookup.

.PARAMETER Arch
    arm or mips.

.PARAMETER NoLink
    Accepted for symmetry; build_cross.sh already defaults to --no-link.

.PARAMETER Bash
    Path to MSYS2 bash.  Defaults to C:\msys64\usr\bin\bash.exe.
#>
param(
    [Parameter(Position = 0)]
    [ValidateSet('arm', 'mips')]
    [string]$Arch = 'arm',

    [switch]$NoLink,

    [string]$Bash = 'C:\msys64\usr\bin\bash.exe'
)

$ErrorActionPreference = 'Stop'

if ($Arch -eq 'mips') {
    Write-Host 'mips: run this on Ubuntu instead: bash tools/build_cross.sh mips'
    exit 2
}

if (-not (Test-Path -LiteralPath $Bash)) {
    throw "MSYS2 bash not found: $Bash"
}

$ws = Split-Path -Parent $PSScriptRoot
$env:PATH = 'C:\msys64\usr\bin;C:\msys64\ucrt64\bin;C:\msys64\mingw32\bin;' + $env:PATH

$args = @("$ws/tools/build_cross.sh", $Arch)
if ($NoLink) {
    $args += '--no-link'
}

& $Bash @args
exit $LASTEXITCODE
