# build_pe.ps1 - build a Windows (PE) cfront from the pre-translated C that
# lives in bsd45/rootfs_overlay/usr/cfront/<stage>/c.
#
# The ELF (bsd45) builds of the same sources are done by bsd45/build_cfront.ps1;
# both use the same pcc i386 back end (build/pcc/ccom.i386/ccom.i386.exe), so a
# PE binary built here behaves like the guest binary and is handy for trying a
# new release without booting QEMU.
#
#   ccom.i386.exe  ->  .s  ->  as --32  ->  .o  ->  objcopy (symbol renames)
#   + pe/win32.c (v7 stdio, sbrk, _ctype for the compiler)
#   -> cfront.exe
#
# usage:
#   powershell -File build_pe.ps1                  # all stages
#   powershell -File build_pe.ps1 -Stage 1.2.1     # one stage
param(
    [string]$Stage = ""
)
$ErrorActionPreference = 'Stop'
$env:PATH = 'C:\msys64\mingw32\bin;C:\msys64\usr\bin;' + $env:PATH

$here = Split-Path -Parent $MyInvocation.MyCommand.Path
$ws   = Split-Path -Parent (Split-Path -Parent $here)          # ...\bsd45
$work = Join-Path $here 'build'
New-Item -ItemType Directory -Force -Path $work | Out-Null

$ccom = Join-Path $ws 'build\pcc\ccom.i386\ccom.i386.exe'
if (!(Test-Path $ccom)) { throw "missing $ccom - build it first: bsd45\tools\pcc\hbuild.ps1 -Backend ccom.i386" }
$as      = 'C:\msys64\mingw32\bin\as.exe'
$objcopy = 'C:\msys64\mingw32\bin\objcopy.exe'
$gcc     = 'C:\msys64\mingw32\bin\gcc.exe'

# per stage: output name, files to leave out, rename cfront's own malloc/free
$stages = @(
    @{ Name = '1.0';   Exe = 'cfront.exe';   Skip = 'exit..c';
       AllocRename = $true },
    @{ Name = '1.2.1'; Exe = 'cfront12.exe'; Skip = 'exit..c,_new..c,_delete..c';
       AllocRename = $false },
    @{ Name = '2.0';   Exe = 'cfront20.exe'; Skip = 'exit..c,_new..c,_delete..c';
       AllocRename = $false; PtrFirst = $true }
)
if ($Stage) { $stages = @($stages | Where-Object { $_.Name -eq $Stage }) }
if (!$stages.Count) { throw "unknown stage: $Stage" }

foreach ($s in $stages) {
    $sdir = Join-Path $here ($s.Name + '\c')
    if (!(Test-Path $sdir)) { throw "missing sources: $sdir" }
    $skip = $s.Skip -split ','
    $o    = Join-Path $work $s.Name
    $asm  = Join-Path $o 's'
    $obj  = Join-Path $o 'o'
    $ren  = Join-Path $o 'r'
    New-Item -ItemType Directory -Force -Path $asm, $obj, $ren | Out-Null

    $objs = @()
    foreach ($f in Get-ChildItem (Join-Path $sdir '*.c')) {
        if ($skip -contains $f.Name) { continue }
        $b = $f.BaseName
        $sp = Join-Path $asm ($b + 's')
        $op = Join-Path $obj ($b + 'o')
        $rp = Join-Path $ren ($b + 'o')
        & $ccom $f.FullName $sp
        if ($LASTEXITCODE -ne 0) { throw "ccom failed: $($f.Name)" }
        & $as --32 -o $op $sp
        if ($LASTEXITCODE -ne 0) { throw "as failed: $($f.Name)" }
        $rn = @('--redefine-sym', '_exit=_cf_exit')
        if ($s.AllocRename) {
            $rn = @('--redefine-sym', '_malloc=_cf_malloc',
                    '--redefine-sym', '_free=_cf_free') + $rn
        }
        & $objcopy @rn $op $rp
        if ($LASTEXITCODE -ne 0) { throw "objcopy failed: $($f.Name)" }
        $objs += $rp
    }

    # v7 stdio shim; its empty _ctype is renamed so pe/ctype.c can provide the
    # real table (the compiler uses isalpha()/isdigit() while lexing)
    $w = Join-Path $o 'win32.o'
    $wdef = @()
    if ($s.PtrFirst) { $wdef = @('-DIOBUF_PTR_FIRST') }
    & $gcc -m32 -std=gnu89 -w -D_ctype=cf_win32_ctype_unused @wdef -c (Join-Path $here 'pe\win32.c') -o $w
    if ($LASTEXITCODE -ne 0) { throw "win32.c failed" }
    $c = Join-Path $o 'ctype.o'
    & $gcc -m32 -std=gnu89 -w -c (Join-Path $here 'pe\ctype.c') -o $c
    if ($LASTEXITCODE -ne 0) { throw "ctype.c failed" }

    $exe = Join-Path $here ($s.Name + '\bin\' + $s.Exe)
    New-Item -ItemType Directory -Force -Path (Split-Path $exe) | Out-Null
    & $gcc -m32 -o $exe @objs $w $c
    if ($LASTEXITCODE -ne 0) { throw "link failed: $($s.Name)" }
    Write-Output ("built {0} ({1:N0} bytes)" -f $exe, (Get-Item $exe).Length)
}
