<#
  bsd45/rootfs_overlay/usr/pcc/tests/run.ps1

  Build and run the ccom.i386 regression tests.  The functions under
  test are compiled by the pcc i386 backend, assembled with GAS and
  then linked with a driver that the host compiler produces, so the
  test actually executes the generated code.

  Usage: powershell -File run.ps1 [-Backend ccom.i386]
#>
param(
    [string]$Backend = 'ccom.i386'
)

$ErrorActionPreference = 'Stop'
$here  = $PSScriptRoot                                   # .../usr/pcc/tests
$pccd  = Split-Path -Parent $here                        # .../usr/pcc
$bsd45 = Split-Path -Parent (Split-Path -Parent (Split-Path -Parent $pccd))
$work  = Join-Path $bsd45 ("build\pcc\tests")
$ccom  = Join-Path $bsd45 ("build\pcc\$Backend\$Backend.exe")

$env:PATH = "C:\msys64\mingw32\bin;C:\msys64\usr\bin;" + $env:PATH

if (-not (Test-Path $ccom)) { throw "no compiler: $ccom (run hbuild.ps1 first)" }
New-Item -ItemType Directory -Force -Path $work | Out-Null

foreach ($t in @('test', 'test2')) {
    & $ccom (Join-Path $here "$t.c") (Join-Path $work "$t.s")
    if ($LASTEXITCODE -ne 0) { throw "ccom failed on $t.c" }
    & as --32 -o (Join-Path $work "$t.o") (Join-Path $work "$t.s")
    if ($LASTEXITCODE -ne 0) { throw "assembler rejected $t.s" }
}

& gcc -m32 -w -o (Join-Path $work 'runtest.exe') `
    (Join-Path $here 'driver.c') (Join-Path $work 'test.o')
if ($LASTEXITCODE -ne 0) { throw "link failed" }

& (Join-Path $work 'runtest.exe')
Write-Output ("exit=" + $LASTEXITCODE)
