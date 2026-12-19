# build_bsdtools_guest.ps1 - build the 4.4BSD-Lite2 assembler/linker/archiver
# toolchain for the BSD45 guest (i386 ELF32).
#
#	as	contrib/gas-1.38 (GNU as 1.38, i386), extended with .p2align /
#		.section so the pcc i386 back end's output assembles unchanged
#	ld	usr.bin/ld (GNU a.out linker), reads a.out objects and writes a
#		BSD45 ELF32 ET_EXEC instead of an a.out image
#	ar	usr.bin/ar
#	ranlib	usr.bin/ranlib
#	libc.a	the 4.4BSD lib/libc subset, archived for the guest linker
#
# Every host-side compile follows the house rule for the i386 guest:
#	COFF object -> PE (image base 0x08048000) -> objcopy -O elf32-i386
#
# usage:
#	powershell -ExecutionPolicy Bypass -File build_bsdtools_guest.ps1
#	powershell ... -Tool ar|ranlib|libc|as|ld
param(
    [ValidateSet("all", "libc", "ar", "ranlib", "as", "ld")]
    [string]$Tool = "all",
    [switch]$KeepObjects
)

$ErrorActionPreference = "Continue"
$ws = Split-Path -Parent $MyInvocation.MyCommand.Path
. (Join-Path $ws "tools-find.ps1")
$bin = Get-MingwBin
$ccb = Get-CcBinArg $bin
$GCC = "$bin\gcc.exe"; $LD = "$bin\ld.exe"; $OC = "$bin\objcopy.exe"
$AR  = "$bin\ar.exe"
$gccinc = Get-GccInclude $bin

$bld  = Join-Path $ws "build"
$incu = Join-Path $bld "incu"
$shobj = Join-Path $bld "shobj"
$obj  = Join-Path $bld "bsdtools"
$binOut  = Join-Path $ws "rootfs_overlay\usr\bin"
$libOut  = Join-Path $ws "rootfs_overlay\usr\lib"
$outd = Join-Path $ws "out\userland"
New-Item -ItemType Directory -Force -Path $obj, $binOut, $libOut, $outd | Out-Null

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

# ---------------------------------------------------------------- libc prereq
# The libc subset objects and the header view come from build_sh.ps1's shared
# prologue; a "test" run stops right after that and links a smoke program.
if (!(Test-Path (Join-Path $shobj "crt0.o")) -or
    !(Test-Path (Join-Path $incu "errno.h"))) {
    Write-Step "building the libc subset (build_sh.ps1 -Target test)"
    & powershell -NoProfile -ExecutionPolicy Bypass -File `
        (Join-Path $ws "build_sh.ps1") -Target test
    if ($LASTEXITCODE -ne 0) { throw "libc build failed" }
}

# The 4.4BSD libc has no fcntl.h of its own (it is sys/fcntl.h), and ar/ranlib
# include <fcntl.h> the modern way.
$fc = Join-Path $incu "fcntl.h"
if (!(Test-Path $fc)) { Set-Content -Path $fc -Encoding ASCII -Value "#include <sys/fcntl.h>" }

# strmode() is what `ar -tv` prints the permission bits with, setbuffer() is
# what gas 1.38 uses on its input file and err()/warn() are what ar/ranlib
# report through - all 4.4BSD libc routines that the sh/flex/yacc subset did
# not pull in.  libc_sys.c is re-checked because ftruncate() was added for ar.
$lcSrcExtra = @(
    @{ dir = "src";   src = "libc_sys.c";        out = "libc_sys.o" },
    @{ dir = "src\lib"; src = "string\strmode.c";  out = "lc_strmode.o"; inc = "" },
    @{ dir = "src\lib"; src = "stdio\setbuffer.c"; out = "lc_setbuffer.o"; inc = "stdio" },
    @{ dir = "src\lib"; src = "gen\err.c";         out = "lc_err.o";      inc = "" },
    @{ dir = "src\lib"; src = "gen\ctime.c";       out = "lc_tz.o";       inc = "" },
    @{ dir = "src\lib"; src = "string\strftime.c"; out = "lc_strftime.o"; inc = "" },
    @{ dir = "src\lib"; src = "string\bcmp.c";     out = "lc_bcmp.o";     inc = "" },
    # EDG 3.0's util/mk_errinfo.c links against bsearch(), and the front end
    # itself sorts its symbol tables: both were 4.4BSD libc routines that the
    # sh/flex/yacc subset never pulled in, so they showed up as the link error
    # "Undefined symbol _bsearch" when the guest first built mk_errinfo.
    @{ dir = "src\lib"; src = "stdlib\bsearch.c";  out = "lc_bsearch.o";  inc = "" },
    @{ dir = "src\lib"; src = "stdlib\qsort.c";    out = "lc_qsort.o";    inc = "" },
    # EDG 3.0's host_envir.c calls remove(), clock() and difftime(); all three
    # were 4.4BSD libc routines missing from the subset and showed up as
    # "Undefined symbol _remove/_clock/_difftime" when the 59 objects were
    # finally linked into cfe.
    @{ dir = "src\lib"; src = "stdio\remove.c";   out = "lc_remove.o";   inc = "stdio" },
    @{ dir = "src\lib"; src = "gen\clock.c";      out = "lc_clock.o";    inc = "" },
    @{ dir = "src\lib"; src = "gen\difftime.c";   out = "lc_difftime.o"; inc = "" },
    # wait()/waitpid() are needed by ptrace(2) clients (gdb, test_ptrace); the
    # sh/flex/yacc subset only pulled in wait3().
    @{ dir = "src\lib"; src = "gen\wait.c";      out = "lc_wait.o";     inc = "" },
    @{ dir = "src\lib"; src = "gen\waitpid.c";   out = "lc_waitpid.o";  inc = "" }
)
foreach ($e in $lcSrcExtra) {
    $o = Join-Path $shobj $e.out
    $src = Join-Path $ws ("libc\" + $e.dir + "\" + $e.src)
    if ((Test-Path $o) -and
        ((Get-Item $o).LastWriteTime -ge (Get-Item $src).LastWriteTime)) { continue }
    if (!(Test-Path $src)) { throw "missing $src" }
    Write-Step "compiling libc $($e.src)"
    $extra = @()
    if ($e.inc) { $extra = @("-I", (Join-Path $ws ("libc\src\lib\" + $e.inc))) }
    & $GCC @(Get-CFlags) @extra -c -o $o $src 2>&1 | Select-Object -First 20
    if (!(Test-Path $o)) { throw "$($e.src) failed" }
}

function Get-LibcObjects {
    $keep = '^(lc_|crt0\.o$|syscall\.o$|libc_sys\.o$|ctype_table\.o$|' +
            'histedit_stub\.o$|chkstk_ms\.o$|jmp\.o$|pthread_asm\.o$|pthread_lib\.o$)'
    return @(Get-ChildItem $shobj -Filter *.o | Where-Object { $_.Name -match $keep } |
             ForEach-Object { $_.FullName })
}

function Compile-Tool([string]$dir, [string[]]$files, [string[]]$extra = @()) {
    $specs = @()
    foreach ($f in $files) {
        $src = Join-Path $dir $f
        if (!(Test-Path $src)) { Write-Host "missing $src" -ForegroundColor Red; return @() }
        $o = Join-Path $obj (($dir -split '\\')[-1] + "_" + ($f -replace '\.c$', '.o'))
        $specs += [pscustomobject]@{
            Name = $f
            Out  = $o
            Args = ((Get-CFlags) + @("-I", $dir) + $extra + @("-c", "-o", $o, $src))
        }
    }
    $bad = Invoke-CompileBatch -Exe $GCC -Specs $specs
    if (@($bad).Count -gt 0) { throw ("compile failed: " + (($bad | ForEach-Object { $_.Name }) -join ' ')) }
    return @($specs | ForEach-Object { $_.Out })
}

function Link-Tool([string]$name, [string[]]$objs) {
    Write-Step "linking $name"
    $libobjs = Get-LibcObjects
    $all = @($libobjs) + @($objs)
    $pe  = Join-Path $obj "$name.pe"
    $elf = Join-Path $outd "$name.elf"
    $ldflags = @("-m", "i386pe", "-Ttext", "0x08048000", "-e", "_start", "--subsystem", "console")
    $rc = Invoke-LdRsp -Ld $LD -LdFlags $ldflags -Out $pe -Objects $all -RspPath (Join-Path $obj "$name.rsp")
    if ($rc -ne 0) { throw "link $name failed" }
    & $OC -O elf32-i386 -R .idata -R .reloc $pe $elf
    if ($LASTEXITCODE -ne 0) { throw "objcopy $name failed" }
    Copy-Item $elf (Join-Path $binOut $name) -Force
    Write-Host ("installed {0} ({1:N0} bytes)" -f (Join-Path $binOut $name), (Get-Item (Join-Path $binOut $name)).Length)
}

# ---------------------------------------------------------------- libc.a
# ld() reads i386 ELF32 objects, so the libc objects are converted from the
# COFF objects the shared build produces.  The archive deliberately carries
# no symbol index: 4.4BSD ld then falls back to its linear member search.
# crt0.o is installed on its own because gcc's startfile spec asks for it by
# name, and a placeholder libgcc.a satisfies the driver's default -lgcc.
if ($Tool -eq "all" -or $Tool -eq "libc") {
    Write-Step "creating libc.a"
    $elfobj = Join-Path $bld "elfobj"
    New-Item -ItemType Directory -Force -Path $elfobj | Out-Null
    $libcA = Join-Path $libOut "libc.a"
    if (Test-Path $libcA) { Remove-Item $libcA -Force }
    $elfobjs = @()
    $libobjs = Get-LibcObjects
    foreach ($o in $libobjs) {
        $dst = Join-Path $elfobj (Split-Path -Leaf $o)
        & $OC -O elf32-i386 $o $dst
        if ($LASTEXITCODE -ne 0) { throw "objcopy $o failed" }
        $elfobjs += (Split-Path -Leaf $dst)
    }
    # ucrt64 ar crashes (0xC0000409) when handed ~130 absolute paths on the
    # command line; run it inside elfobj with bare member names instead.
    Push-Location $elfobj
    try {
        & $AR rcS $libcA @elfobjs
        $arRc = $LASTEXITCODE
    } finally {
        Pop-Location
    }
    if ($arRc -ne 0) { throw "ar libc.a failed" }
    Write-Host ("installed {0} ({1:N0} bytes, {2} members)" -f $libcA,
        (Get-Item $libcA).Length, $elfobjs.Count)

    Copy-Item (Join-Path $elfobj "crt0.o") (Join-Path $libOut "crt0.o") -Force

    $dummyC = Join-Path $obj "libgcc_placeholder.c"
    $dummyCoff = Join-Path $elfobj "lgcc_ph.coff.o"
    $dummyO = Join-Path $elfobj "lgcc_ph.o"
    Set-Content -Path $dummyC -Encoding ASCII `
        -Value "int __bsd45_libgcc_placeholder;"
    & $GCC @(Get-CFlags) -c -o $dummyCoff $dummyC
    if ($LASTEXITCODE -ne 0) { throw "libgcc placeholder compile failed" }
    & $OC -O elf32-i386 $dummyCoff $dummyO
    if ($LASTEXITCODE -ne 0) { throw "libgcc placeholder objcopy failed" }
    $libgccA = Join-Path $libOut "libgcc.a"
    if (Test-Path $libgccA) { Remove-Item $libgccA -Force }
    & $AR rcS $libgccA $dummyO
    if ($LASTEXITCODE -ne 0) { throw "ar libgcc.a failed" }
}

# ---------------------------------------------------------------- ar
if ($Tool -eq "all" -or $Tool -eq "ar") {
    Write-Step "compiling ar"
    $dir = Join-Path $ws "rootfs_overlay\usr\ar"
    $objs = Compile-Tool $dir @("append.c", "ar.c", "archive.c", "contents.c",
        "delete.c", "extract.c", "misc.c", "move.c", "print.c", "replace.c")
    Link-Tool "ar" $objs
}

# ---------------------------------------------------------------- ranlib
if ($Tool -eq "all" -or $Tool -eq "ranlib") {
    Write-Step "compiling ranlib"
    $dir = Join-Path $ws "rootfs_overlay\usr\ranlib"
    $ardir = Join-Path $ws "rootfs_overlay\usr\ar"
    $objs = Compile-Tool $dir @("build.c", "misc.c", "ranlib.c", "touch.c") @("-I", $ardir)
    $objs += Compile-Tool $ardir @("archive.c")
    Link-Tool "ranlib" $objs
}

# ---------------------------------------------------------------- as
if ($Tool -eq "all" -or $Tool -eq "as") {
    Write-Step "compiling as (gas 1.38, i386)"
    $dir = Join-Path $ws "rootfs_overlay\usr\as"
    $cfg = Join-Path $dir "config"
    $asC = @("app.c", "append.c", "as.c", "atof-generic.c", "bignum-copy.c",
        "expr.c", "flonum-const.c", "flonum-copy.c", "flonum-mult.c",
        "frags.c", "hash.c", "hex-value.c", "input-file.c", "input-scrub.c",
        "messages.c", "obstack.c", "output-file.c", "read.c", "subsegs.c",
        "symbols.c", "version.c", "write.c", "xmalloc.c", "xrealloc.c")
    $extra = @("-I", $cfg, "-I", $dir, "-DSIGTY=void", "-Derror=as_fatal")
    $objs = Compile-Tool $dir $asC $extra
    $objs += Compile-Tool $cfg @("i386.c", "atof-ieee.c") @("-I", $dir, "-I", $cfg,
        "-DSIGTY=void", "-Derror=as_fatal", "-DNON_BROKEN_WORDS")
    Link-Tool "as" $objs
}

# ---------------------------------------------------------------- ld
if ($Tool -eq "all" -or $Tool -eq "ld") {
    Write-Step "compiling ld"
    $dir = Join-Path $ws "rootfs_overlay\usr\ld"
    $objs = Compile-Tool $dir @("ld.c", "cplus-dem.c")
    Link-Tool "ld" $objs
}

Write-Host "done"
