# build_cfront.ps1 - build cfront 1.0 with the pcc i386 back end and link it
# as a BSD45 guest ELF32 (the way build_sh.ps1 builds /bin/sh, yacc, flex and
# the pcc back end itself).
#
#	ccom.i386.exe  ->  .s  ->  as --32  ->  .o  ->  objcopy rename
#	+ libexec/cfront_rt.c (v7 stdio/_iob/_ctype for the compiler)
#	+ the libc subset objects
#	-> PE (image base 0x08048000) -> objcopy -O elf32-i386
#
# The cfront sources are the released, already translated C ("scratch"
# sources) of cfront 1.0 - the same files the PDP-11/VAX build used.
#
# usage:  powershell -ExecutionPolicy Bypass -File build_cfront.ps1
param(
    [string]$CfrontSrc = "C:\Users\Administrator\Desktop\cfront\extract\cfront\scratch",
    [string]$OutName = "cfront",
    [switch]$NoLib,          # src/ only (a release whose lib/ overlaps src/)
    [switch]$NoAllocRename,  # src/ uses the libc malloc/free instead of its own
    [string]$Exclude = "",   # comma separated extra files to leave out
    [switch]$KeepObjects
)

$ErrorActionPreference = "Continue"
$ws = Split-Path -Parent $MyInvocation.MyCommand.Path
. (Join-Path $ws "tools-find.ps1")
$bin = Get-MingwBin
$ccb = Get-CcBinArg $bin
$GCC = "$bin\gcc.exe"; $LD = "$bin\ld.exe"; $OC = "$bin\objcopy.exe"
$AS  = "$bin\as.exe"
$gccinc = Get-GccInclude $bin

$bld   = Join-Path $ws "build"
$incu  = Join-Path $bld "incu"
$shobj = Join-Path $bld "shobj"
$obj   = Join-Path $bld ("cfront_" + $OutName)
$asm   = Join-Path $obj "s"
$ccom  = Join-Path $bld "pcc\ccom.i386\ccom.i386.exe"
$outd  = Join-Path $ws "out\userland"
New-Item -ItemType Directory -Force -Path $obj, $asm, $outd | Out-Null

function Write-Step([string]$s) { Write-Host "== $s" }

if (!(Test-Path $CfrontSrc)) { throw "missing cfront sources: $CfrontSrc" }

# ---------------------------------------------------------------- pcc
if (!(Test-Path $ccom)) {
    Write-Step "building the pcc i386 back end"
    & powershell -NoProfile -ExecutionPolicy Bypass -File `
        (Join-Path $ws "tools\pcc\hbuild.ps1") -Backend ccom.i386
    if (!(Test-Path $ccom)) { throw "cannot build $ccom" }
}

# ---------------------------------------------------------------- libc objects
# build_sh.ps1 compiles the libc subset (startup assembly + the 4.4BSD C
# sources) into build\shobj before it branches on -Target, so one "test" run
# gives us everything cfront needs to link against.
if (!(Test-Path (Join-Path $shobj "lc_strcmp.o")) -or
    !(Test-Path (Join-Path $shobj "crt0.o"))) {
    Write-Step "building the libc subset (build_sh.ps1 -Target test)"
    & powershell -NoProfile -ExecutionPolicy Bypass -File `
        (Join-Path $ws "build_sh.ps1") -Target test
    if ($LASTEXITCODE -ne 0) { throw "libc build failed" }
}

# ---------------------------------------------------------------- cfront objects
# The released sources: src/ (the compiler) and lib/ (the C++ runtime pieces
# cfront links into every program; only _new/_delete/... are of interest here).
$srcFiles = @(Get-ChildItem (Join-Path $CfrontSrc "src\*.c"))
$libFiles = @()
if (!$NoLib) { $libFiles = @(Get-ChildItem (Join-Path $CfrontSrc "lib\*.c")) }
$files = $srcFiles + $libFiles
if (!$files.Count) { throw "no cfront sources under $CfrontSrc" }

# lib/exit..c defines exit() on top of _cleanup()/dtors()/_exit(); in the guest
# exit() must be the libc one (crt0 calls it), and cfront's exit is reached
# through cf_exit() in cfront_rt.c instead.
$pat = 'exit\.\.c'
if ($Exclude) { $pat = $pat + '|' + ($Exclude -replace '[,\s]+', '|') }
$excludeRe = '^(' + $pat + ')$'

Write-Step "compiling cfront ($($files.Count) files) with pcc"
Write-Host ("== excluded: " + $excludeRe)
$specs = @()
foreach ($f in $files) {
    $base = $f.BaseName                       # "alloc." for alloc..c
    $s = Join-Path $asm ($base + "s")
    $o = Join-Path $obj ($base + "o")
    $specs += [pscustomobject]@{
        Name = $f.Name
        Args = @("--32", "-o", $o, $s)
        Out = $o
    }
}

# ccom is a one pass compiler (no shelling out), so run it directly; gas gets
# the usual batch treatment.
$fail = 0
foreach ($f in $files) {
    $s = Join-Path $asm ($f.BaseName + "s")
    & $ccom $f.FullName $s
    if ($LASTEXITCODE -ne 0 -or !(Test-Path $s)) {
        Write-Host "FAIL $($f.Name) (ccom)" -ForegroundColor Red
        $fail++
    }
}
$asSpecs = @($specs)
$bad = Invoke-CompileBatch -Exe $AS -Specs $asSpecs
$fail += @($bad).Count
if ($fail) { Write-Host "$fail file(s) failed" -ForegroundColor Red; exit 1 }

# cfront carries its own malloc/free (over sbrk) and its own exit(); the guest
# libc provides those too, so keep the compiler's copies under separate names.
Write-Step "renaming malloc/free/exit in the cfront objects"
$renArgs = @("--redefine-sym", "_exit=_cf_exit")
if (!$NoAllocRename) {
    $renArgs = @("--redefine-sym", "_malloc=_cf_malloc",
                 "--redefine-sym", "_free=_cf_free") + $renArgs
}
$objs = @()
foreach ($f in $files) {
    if ($f.Name -match $excludeRe) { Write-Host ("== skip " + $f.Name); continue }
    $o = Join-Path $obj ($f.BaseName + "o")
    $r = Join-Path $obj ($f.BaseName + "ro")
    & $OC @renArgs $o $r
    if (!(Test-Path $r)) { Write-Host "objcopy failed: $($f.Name)" -ForegroundColor Red; exit 1 }
    $objs += $r
}
Write-Host ("== objs: " + (($objs | ForEach-Object { Split-Path $_ -Leaf }) -join ' '))

# ---------------------------------------------------------------- runtime glue
Write-Step "compiling cfront_rt.c"
$common = @(
    "-m32", "-std=gnu89", "-O2", "-ffreestanding", "-fno-builtin",
    "-fno-pie", "-fno-pic", "-fno-stack-protector",
    "-fno-asynchronous-unwind-tables", "-fno-unwind-tables",
    "-fno-strict-aliasing", "-fcommon",
    "-march=i386", "-mno-sse", "-mno-sse2", "-mno-mmx", "-mno-avx",
    "-mpreferred-stack-boundary=2",
    "-nostdinc", "-I", $incu, "-isystem", $gccinc, "-B", $ccb
)
$rtobj = Join-Path $obj "cfront_rt.o"
$log = & $GCC @common -c -o $rtobj (Join-Path $ws "libexec\cfront_rt.c") 2>&1
if ($LASTEXITCODE -ne 0 -or !(Test-Path $rtobj)) {
    Write-Host "FAIL cfront_rt.c" -ForegroundColor Red
    $log | Select-Object -First 30 | ForEach-Object { Write-Host "   $_" }
    exit 1
}

# ---------------------------------------------------------------- link
Write-Step "linking"
$libobjs = @(
    (Join-Path $shobj "crt0.o"),
    (Join-Path $shobj "syscall.o"),
    (Join-Path $shobj "libc_sys.o"),
    (Join-Path $shobj "lc_strcmp.o"),
    (Join-Path $shobj "lc_strcpy.o"),
    (Join-Path $shobj "lc_strlen.o"),
    (Join-Path $shobj "lc_memset.o"),
    (Join-Path $shobj "lc_bcopy.o"),
    (Join-Path $shobj "lc_malloc.o"),
    (Join-Path $shobj "lc_qsort.o"),
    (Join-Path $shobj "lc_exit.o"),
    (Join-Path $shobj "lc_atexit.o"),
    (Join-Path $shobj "lc_quad32.o"),
    (Join-Path $shobj "chkstk_ms.o")
)
$all = @($libobjs) + @($objs) + @($rtobj)
$pe  = Join-Path $obj ($OutName + ".pe")
$elf = Join-Path $outd ($OutName + ".elf")
$ldflags = @("-m", "i386pe", "-Ttext", "0x08048000", "-e", "_start", "--subsystem", "console")
$rc = Invoke-LdRsp -Ld $LD -LdFlags $ldflags -Out $pe -Objects $all -RspPath (Join-Path $obj "link.rsp")
if ($rc -ne 0) { Write-Host "link failed" -ForegroundColor Red; exit 1 }
& $OC -O elf32-i386 -R .idata -R .reloc $pe $elf
if ($LASTEXITCODE -ne 0) { Write-Host "objcopy failed" -ForegroundColor Red; exit 1 }
Write-Host ("built {0} ({1:N0} bytes)" -f $elf, (Get-Item $elf).Length)

# The guest copy lives with ccom/yacc/flex in rootfs_overlay/usr/bin.
$dst = Join-Path $ws ("rootfs_overlay\usr\bin\" + $OutName)
Copy-Item $elf $dst -Force
Write-Host ("installed {0} ({1:N0} bytes)" -f $dst, (Get-Item $dst).Length)
