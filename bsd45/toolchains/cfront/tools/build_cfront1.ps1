# build_cfront1.ps1 -- build cfront 1.0 with our pcc i386 backend.
#
#   1. compile every pre-translated C file (released cfront 1.0 "scratch"
#      sources) with tools/pcc ccom.i386, which is a one pass compiler
#   2. assemble with GAS
#   3. rename the three symbols that clash with msvcrt (malloc/free/exit)
#   4. link into cfront.exe, together with pe/win32.c (BSD style stdio,
#      sbrk and ctype for the compiler)
#
# usage:  powershell -ExecutionPolicy Bypass -File build_cfront1.ps1

$ErrorActionPreference = 'Stop'
$env:PATH = 'C:\msys64\mingw32\bin;C:\msys64\usr\bin;' + $env:PATH

$root   = Split-Path -Parent $MyInvocation.MyCommand.Path
$cc     = 'C:\Users\Administrator\Desktop\work\bsd45\build\pcc\ccom.i386\ccom.i386.exe'
$as     = 'C:\msys64\mingw32\bin\as.exe'
$objcopy= 'C:\msys64\mingw32\bin\objcopy.exe'
$gcc    = 'C:\msys64\mingw32\bin\gcc.exe'

$srcdir = Join-Path $root 'cfront\scratch'
$asm    = Join-Path $root 'obj1\s'
$obj    = Join-Path $root 'obj1\o'
$ren    = Join-Path $root 'obj1\r'

New-Item -ItemType Directory -Force -Path $asm, $obj, $ren | Out-Null

# ---- 1/2: compile + assemble -------------------------------------------
$files = @(Get-ChildItem (Join-Path $srcdir 'src\*.c')) +
         @(Get-ChildItem (Join-Path $srcdir 'lib\*.c'))

foreach ($f in $files) {
    $base = $f.BaseName                  # "alloc." for alloc..c
    $s    = Join-Path $asm ($base + 's')
    $o    = Join-Path $obj ($base + 'o')

    & $cc $f.FullName $s
    if ($LASTEXITCODE -ne 0) { throw "compile failed: $($f.Name)" }

    & $as --32 -o $o $s
    if ($LASTEXITCODE -ne 0) { throw "assemble failed: $($f.Name)" }
}

# ---- 3: rename symbols that collide with the CRT -----------------------
# cfront carries its own malloc/free (over sbrk) and its own exit().
# The C runtime calls malloc very early, so ours must keep the plain name.
$lib_exclude = @('exit.')	# its exit() is replaced by cf_exit in win32.c

$objs = @()
foreach ($f in $files) {
    if ($lib_exclude -contains $f.BaseName) { continue }
    $o = Join-Path $obj ($f.BaseName + 'o')
    $r = Join-Path $ren ($f.BaseName + 'o')
    & $objcopy --redefine-sym _malloc=_cf_malloc `
               --redefine-sym _free=_cf_free `
               --redefine-sym _exit=_cf_exit $o $r
    if ($LASTEXITCODE -ne 0) { throw "objcopy failed: $($f.Name)" }
    $objs += $r
}

# ---- 4: link ----------------------------------------------------------
& $gcc -m32 -std=gnu89 -w -c (Join-Path $root 'pe\win32.c') -o (Join-Path $root 'pe\win32.o')
if ($LASTEXITCODE -ne 0) { throw "win32.c compile failed" }

$args = @('-m32', '-o', (Join-Path $root 'cfront.exe')) + $objs
$args += (Join-Path $root 'pe\win32.o')

& $gcc @args
if ($LASTEXITCODE -ne 0) { throw "link failed" }

Write-Output ("built " + (Join-Path $root 'cfront.exe'))
