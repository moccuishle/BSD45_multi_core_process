# build_bsdtools_posix.ps1 - build the POSIX text tools needed by gdb-4.7's
# Makefiles as static i386 guest ELF32 binaries for BSD45-ELF-x86.
#
# Tools (all from 4.4BSD-Lite2 / 4.3BSD-Reno, staged in rootfs_overlay/usr):
#   sed   - 4.3BSD-Reno classic sed (sed0.c/sed1.c, V7 regexp embedded)
#   grep  - 4.4BSD egrep.c + Spencer regexp.c (POSIX-style regex the Makefile wants)
#   awk   - 4.4BSD awk.research (AT&T one-true-awk, DFA regex embedded)
#   sort  - 4.3BSD-Reno sort.c
#   uniq  - 4.3BSD-Reno uniq.c
#
# Guest PATH is /bin:/sbin and the ISO's isofs.c uppercases bare names and
# appends .ELF, so these install as /usr/bin/<tool> and /bin/<TOOL>.ELF.
#
# Host rule (same as build_bsdtools_guest.ps1): COFF object -> PE (base
# 0x08048000) -> objcopy -O elf32-i386, static, linked against the ported libc
# subset in build/shobj.
#
# usage:
#   powershell -NoProfile -ExecutionPolicy Bypass -File build_bsdtools_posix.ps1
#   powershell ... -Tool sed|grep|awk|sort|uniq
param(
    [ValidateSet("all", "sed", "grep", "awk", "sort", "uniq")]
    [string]$Tool = "all"
)

$ErrorActionPreference = "Continue"
$ws = Split-Path -Parent $MyInvocation.MyCommand.Path
. (Join-Path $ws "tools-find.ps1")
$bin = Get-MingwBin; $ccb = Get-CcBinArg $bin
$GCC = "$bin\gcc.exe"; $LD = "$bin\ld.exe"; $OC = "$bin\objcopy.exe"
$gccinc = Get-GccInclude $bin

$bld   = Join-Path $ws "build"
$incu  = Join-Path $bld "incu"
$shobj = Join-Path $bld "shobj"
$obj   = Join-Path $bld "posixtools"
$binOut = Join-Path $ws "rootfs_overlay\usr\bin"
$outd   = Join-Path $ws "out\userland"
New-Item -ItemType Directory -Force -Path $obj, $binOut, $outd | Out-Null

function Write-Step([string]$s) { Write-Host "== $s" }

function Get-CFlags {
    return @(
        "-m32", "-std=gnu89", "-O2", "-ffreestanding", "-fno-builtin",
        "-fno-pie", "-fno-pic", "-fno-stack-protector",
        "-fno-asynchronous-unwind-tables", "-fno-unwind-tables",
        "-fno-strict-aliasing", "-fcommon", "-w",
        "-march=i386", "-mno-sse", "-mno-sse2", "-mno-mmx", "-mno-avx",
        "-mpreferred-stack-boundary=2",
        "-nostdinc", "-I", $incu, "-isystem", $gccinc, "-B", $ccb
    )
}

function Get-LibcObjects {
    $keep = '^(lc_|crt0\.o$|syscall\.o$|libc_sys\.o$|ctype_table\.o$|' +
            'histedit_stub\.o$|chkstk_ms\.o$|jmp\.o$|pthread_asm\.o$|pthread_lib\.o$)'
    return @(Get-ChildItem $shobj -Filter *.o | Where-Object { $_.Name -match $keep } |
             ForEach-Object { $_.FullName })
}

function Compile-Set([string]$dir, [string[]]$files, [string[]]$extra = @()) {
    $objs = @()
    foreach ($f in $files) {
        $src = Join-Path $dir $f
        if (!(Test-Path $src)) { throw "missing $src" }
        $o = Join-Path $obj (($dir -split '\\')[-1] + "_" + ($f -replace '\.[cy]$', '.o'))
        & $GCC @(Get-CFlags) @extra -I $dir -c -o $o $src 2>&1 | Select-Object -First 20
        if ($LASTEXITCODE -ne 0 -or !(Test-Path $o)) { throw "compile failed: $f" }
        $objs += $o
    }
    return $objs
}

$compatObj = Join-Path $obj "compat_creat.o"
if (!(Test-Path $compatObj)) {
    $cdir = Join-Path $ws "rootfs_overlay\usr\compat"
    & $GCC @(Get-CFlags) -I $cdir -c -o $compatObj (Join-Path $cdir "creat.c") 2>&1 | Select-Object -First 10
    if ($LASTEXITCODE -ne 0 -or !(Test-Path $compatObj)) { throw "compile failed: compat/creat.c" }
}

function Link-Tool([string]$name, [string[]]$objs) {
    Write-Step "linking $name"
    $libobjs = @(Get-LibcObjects) + @($compatObj)
    $all = @($libobjs) + @($objs)
    $pe  = Join-Path $obj "$name.pe"
    $elf = Join-Path $obj "$name.elf"
    $ldflags = @("-m", "i386pe", "-Ttext", "0x08048000", "-e", "_start", "--subsystem", "console")
    $rsp = Join-Path $obj "$name.rsp"
    ($all | ForEach-Object { $_ -replace '\\', '/' }) | Set-Content -Encoding ASCII $rsp
    & $LD @ldflags -o $pe "@$rsp" 2>&1 | Select-Object -First 25
    if ($LASTEXITCODE -ne 0 -or !(Test-Path $pe)) { throw "link $name failed" }
    & $OC -O elf32-i386 -R .idata -R .reloc $pe $elf 2>&1 | Out-Null
    if ($LASTEXITCODE -ne 0) { throw "objcopy $name failed" }
    Copy-Item $elf (Join-Path $binOut $name) -Force
    Copy-Item $elf (Join-Path $outd "$name.elf") -Force
    Write-Host ("installed {0} ({1:N0} bytes)" -f (Join-Path $binOut $name), (Get-Item (Join-Path $binOut $name)).Length)
}

if ($Tool -eq "all" -or $Tool -eq "sed") {
    Write-Step "compiling sed (4.3BSD-Reno)"
    $dir = Join-Path $ws "rootfs_overlay\usr\sed"
    Link-Tool "sed" (Compile-Set $dir @("sed0.c", "sed1.c"))
}

if ($Tool -eq "all" -or $Tool -eq "grep") {
    Write-Step "compiling grep (4.4BSD egrep + Spencer regexp)"
    $dir = Join-Path $ws "rootfs_overlay\usr\grep"
    $objs = Compile-Set $dir @("egrep.c", "regexp.c", "regerror.c", "regsub.c") @("-DNOKANJI", "-Dstrrchr=rindex", "-Dstrchr=index")
    Link-Tool "grep" $objs
}

if ($Tool -eq "all" -or $Tool -eq "awk") {
    Write-Step "compiling awk (4.4BSD awk.research)"
    $dir = Join-Path $ws "rootfs_overlay\usr\awk"
    $objs = Compile-Set $dir @("y.tab.c", "lex.yy.c", "b.c", "lib.c", "main.c", "parse.c", "proctab.c", "run.c", "tran.c", "math_stubs.c")
    Link-Tool "awk" $objs
}

if ($Tool -eq "all" -or $Tool -eq "sort") {
    Write-Step "compiling sort (4.3BSD-Reno)"
    $dir = Join-Path $ws "rootfs_overlay\usr\sort"
    Link-Tool "sort" (Compile-Set $dir @("sort.c"))
}

if ($Tool -eq "all" -or $Tool -eq "uniq") {
    Write-Step "compiling uniq (4.3BSD-Reno)"
    $dir = Join-Path $ws "rootfs_overlay\usr\uniq"
    Link-Tool "uniq" (Compile-Set $dir @("uniq.c"))
}

Write-Host "done"
