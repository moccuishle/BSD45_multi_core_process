# build_all_pcores.ps1 - run build_all.ps1 pinned to the P-cores only.
#
# Why: this box is an i5-13400F - six performance cores with SMT (12 logical
# CPUs, 0-11) plus four efficiency cores (logical 12-15).  The user wants the
# build to stay on the big cores and never spill onto the little ones, so the
# affinity mask is set inside this process before any work starts; every child
# (gcc, cc1, objcopy, ld) inherits it.
#
#   0x0FFF = logical CPUs 0-11 = all six P-cores, both threads each.
#
# Usage:
#   powershell -NoProfile -ExecutionPolicy Bypass -File tools\build_all_pcores.ps1
#   powershell -NoProfile -ExecutionPolicy Bypass -File tools\build_all_pcores.ps1 -Jobs 12

param(
    [int]$Jobs = 12
)

$ErrorActionPreference = "Stop"
$here = Split-Path -Parent $MyInvocation.MyCommand.Path
$ws   = Split-Path -Parent $here

$mask = [IntPtr]0x0FFF
$proc = [System.Diagnostics.Process]::GetCurrentProcess()
try {
    $proc.ProcessorAffinity = $mask
    $readback = [int]$proc.ProcessorAffinity
    Write-Host ("== affinity 0x{0:X} (P-cores 0-11, E-cores 12-15 excluded)" -f $readback)
} catch {
    Write-Host "affinity not settable here: $_ - continuing without pinning"
}

Write-Host "== jobs: $Jobs"
& (Join-Path $ws "build_all.ps1") -Jobs $Jobs
exit $LASTEXITCODE