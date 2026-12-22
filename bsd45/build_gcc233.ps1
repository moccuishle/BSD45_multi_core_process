# build_gcc233.ps1 - build GCC 2.3.3 for the BSD45 guest (i386 ELF32).
#
# The guest binaries are produced with the same house rule as the rest of
# the userland:  mingw gcc -> COFF -> PE image at 0x08048000 -> objcopy
# -O elf32-i386, linked against the bsd45 lib/crt0 objects in build\shobj.
#
# The compiler proper (cc1) targets i386 + BSD a.out conventions (leading
# underscores) through config/i386bsd.h, so its assembly is consumed by the
# guest's as (gas 1.38) and its objects by the guest's ld.
#
#   cc1    C compiler                      -> /usr/bin/cc1
#   cpp    preprocessor (built as cccp)    -> /usr/bin/cpp
#   gcc    driver                          -> /usr/bin/gcc
#
# The insn-*.c / insn-*.h files are generated on the Windows host by the
# gen* programs (they run on the build machine, not in the guest).
#
# usage:
#   powershell -ExecutionPolicy Bypass -File build_gcc233.ps1 [-Stage all|gens|cc1|cpp|gcc]
param(
    [ValidateSet("all", "gens", "cc1", "cpp", "gcc")]
    [string]$Stage = "all"
)

$ErrorActionPreference = "Continue"
$ws = Split-Path -Parent $MyInvocation.MyCommand.Path
. (Join-Path $ws "tools-find.ps1")
$bin = Get-MingwBin
$ccb = Get-CcBinArg $bin
$GCC = "$bin\gcc.exe"; $LD = "$bin\ld.exe"; $OC = "$bin\objcopy.exe"
$gccinc = Get-GccInclude $bin

$bld   = Join-Path $ws "build"
$incu  = Join-Path $bld "incu"
$shobj = Join-Path $bld "shobj"
$obj   = Join-Path $bld "gcc233"
$src   = Join-Path $ws "rootfs_overlay\usr\gcc-2.3.3"
$binOut = Join-Path $ws "rootfs_overlay\usr\bin"
New-Item -ItemType Directory -Force -Path $obj, $binOut | Out-Null

function Write-Step([string]$s) { Write-Host "== $s" }

function Get-GuestCFlags {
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

function Get-GuestIncludes {
    return @("-I", $src, "-I", (Join-Path $src "config"))
}

# ---------------------------------------------------------------- libc prereq
if (!(Test-Path (Join-Path $shobj "crt0.o")) -or
    !(Test-Path (Join-Path $incu "stdlib.h"))) {
    Write-Step "building the libc subset (build_sh.ps1 -Target test)"
    & powershell -NoProfile -ExecutionPolicy Bypass -File `
        (Join-Path $ws "build_sh.ps1") -Target test
    if ($LASTEXITCODE -ne 0) { throw "libc build failed" }
}

function Get-LibcObjects {
    $keep = '^(lc_|crt0\.o$|syscall\.o$|libc_sys\.o$|ctype_table\.o$|' +
            'histedit_stub\.o$|chkstk_ms\.o$|jmp\.o$|pthread_asm\.o$|pthread_lib\.o$)'
    return @(Get-ChildItem $shobj -Filter *.o | Where-Object { $_.Name -match $keep } |
             ForEach-Object { $_.FullName })
}

# libc routines the shell/assembler subset never pulled in but cc1 and the
# gcc driver need: system(3) (toplev), wait/waitpid (driver, system),
# getwd(3) (getpwd.c).
$libcExtra = @(
    @{ src = "lib\stdlib\system.c";   out = "lc_system.o" },
    @{ src = "lib\gen\wait.c";        out = "lc_wait.o" },
    @{ src = "lib\gen\waitpid.c";     out = "lc_waitpid.o" },
    @{ src = "lib\compat-43\getwd.c"; out = "lc_getwd.o" }
    @{ src = "lib/string/bcmp.c"; out = "lc_bcmp.o" }
)
foreach ($e in $libcExtra) {
    $o = Join-Path $shobj $e.out
    $s = Join-Path $ws ("libc\src\" + $e.src)
    if ((Test-Path $o) -and
        ((Get-Item $o).LastWriteTime -ge (Get-Item $s).LastWriteTime)) { continue }
    Write-Step "compiling libc $($e.src)"
    & $GCC @(Get-GuestCFlags) -c -o $o $s 2>&1 | Select-Object -First 20
    if (!(Test-Path $o)) { throw "$($e.src) failed" }
}

function Compile-Guest([string]$tag, [string]$file, [string[]]$more = @()) {
    $o = Join-Path $obj ("g_" + $tag + ".o")
    $cargs = @((Get-GuestCFlags) + (Get-GuestIncludes) + @($more) +
               @("-c", "-o", $o, (Join-Path $src $file)))
    return [pscustomobject]@{ Name = $tag; Out = $o; Args = $cargs }
}

function Compile-GuestBatch([string[]]$names, [string]$suffix, [string[]]$more = @()) {
    $specs = @()
    $outs = @()
    foreach ($n in $names) {
        $s = Compile-Guest ($n + $suffix) ($n + ".c") $more
        $outs += $s.Out
        $srcFile = Join-Path $src ($n + ".c")
        if ((Test-Path $s.Out) -and
            ((Get-Item $s.Out).LastWriteTime -ge (Get-Item $srcFile).LastWriteTime)) { continue }
        $specs += $s
    }
    if ($specs.Count -gt 0) {
        $bad = Invoke-CompileBatch -Exe $GCC -Specs $specs
        if (@($bad).Count -gt 0) {
            throw ("compile failed: " + (($bad | ForEach-Object { $_.Name }) -join ' '))
        }
    }
    return $outs
}

function Link-Guest([string]$name, [string[]]$objs) {
    Write-Step "linking $name"
    $all = @(Get-LibcObjects) + @($objs)
    $pe  = Join-Path $obj "$name.pe"
    $elf = Join-Path $obj "$name.elf"
    $ldflags = @("-m", "i386pe", "-Ttext", "0x08048000", "-e", "_start", "--subsystem", "console")
    $rc = Invoke-LdRsp -Ld $LD -LdFlags $ldflags -Out $pe -Objects $all -RspPath (Join-Path $obj "$name.rsp")
    if ($rc -ne 0) { throw "link $name failed" }
    & $OC -O elf32-i386 -R .idata -R .reloc $pe $elf
    if ($LASTEXITCODE -ne 0) { throw "objcopy $name failed" }
    Copy-Item $elf (Join-Path $binOut $name) -Force
    Write-Host ("installed {0} ({1:N0} bytes)" -f (Join-Path $binOut $name), (Get-Item (Join-Path $binOut $name)).Length)
}

# ---------------------------------------------------------------- host gens
# The gen* programs run on the Windows build machine, so they are plain
# mingw console programs (host libc, no guest objects).
$GenNames = @("genconfig", "genflags", "gencodes", "genattr", "genemit",
              "genrecog", "genextract", "genpeep", "genoutput", "genattrtab")

function Build-HostGens([string[]]$names) {
    if (!$names) { $names = $GenNames }
    Write-Step ("compiling generator programs: " + ($names -join ' '))
    $hc = @("-m32", "-std=gnu89", "-w", "-O1", "-fcommon",
            "-I", $src, "-I", (Join-Path $src "config"),
            "-I", (Join-Path $obj "hostinc"))
    $hostObjs = @{}
    foreach ($h in @("rtl", "print-rtl", "rtlanal", "obstack")) {
        $o = Join-Path $obj ("host_" + $h + ".o")
        if (!(Test-Path $o) -or
            ((Get-Item (Join-Path $src ($h + ".c"))).LastWriteTime -gt (Get-Item $o).LastWriteTime)) {
            & $GCC @hc -c -o $o (Join-Path $src ($h + ".c")) 2>&1 | Select-Object -First 20
            if (!(Test-Path $o)) { throw "host $h.c failed" }
        }
        $hostObjs[$h] = $o
    }
    $specs = @()
    foreach ($g in $names) {
        $o = Join-Path $obj ("host_" + $g + ".o")
        $specs += [pscustomobject]@{
            Name = $g
            Out  = $o
            Args = $hc + @("-c", "-o", $o, (Join-Path $src ($g + ".c")))
        }
    }
    $bad = Invoke-CompileBatch -Exe $GCC -Specs $specs
    if (@($bad).Count -gt 0) {
        throw ("gen compile failed: " + (($bad | ForEach-Object { $_.Name }) -join ' '))
    }
    foreach ($g in $names) {
        $exe = Join-Path $obj ($g + ".exe")
        $objs = @((Join-Path $obj ("host_" + $g + ".o")), $hostObjs["rtl"], $hostObjs["obstack"])
        if ($g -eq "genattrtab") {
            $objs += @($hostObjs["print-rtl"], $hostObjs["rtlanal"])
        }
        & $GCC -m32 -o $exe @objs 2>&1 | Select-Object -First 20
        if (!(Test-Path $exe)) { throw "link $g failed" }
    }
}

# Run a generator: gen md > out
function Invoke-Gen([string]$gen, [string]$out) {
    $exe = Join-Path $obj ($gen + ".exe")
    $tmpOut = Join-Path $obj ("tmp-" + $out)
    $tmpErr = Join-Path $obj ("tmp-" + $out + ".err")
    $p = Start-Process -FilePath $exe -ArgumentList "md" -WorkingDirectory $src `
        -NoNewWindow -Wait -PassThru -RedirectStandardOutput $tmpOut -RedirectStandardError $tmpErr
    if (!(Test-Path $tmpOut) -or (Get-Item $tmpOut).Length -eq 0) {
        Get-Content $tmpErr -ErrorAction SilentlyContinue | Select-Object -First 20 | Write-Host
        throw "$gen failed"
    }
    Move-Item $tmpOut (Join-Path $src $out) -Force
    Write-Host ("generated {0} ({1:N0} bytes)" -f $out, (Get-Item (Join-Path $src $out)).Length)
}

function Build-InsnFiles {
    Write-Step "generating insn-* files"
    # genconfig first: genextract and genattrtab include the insn-config.h
    # it emits, so those two are built only after this point.
    Invoke-Gen "genconfig"  "insn-config.h"
    Build-HostGens @("genextract", "genattrtab")
    Invoke-Gen "genflags"   "insn-flags.h"
    Invoke-Gen "gencodes"   "insn-codes.h"
    Invoke-Gen "genattr"    "insn-attr.h"
    Invoke-Gen "genemit"    "insn-emit.c"
    Invoke-Gen "genrecog"   "insn-recog.c"
    Invoke-Gen "genextract" "insn-extract.c"
    Invoke-Gen "genpeep"    "insn-peep.c"
    Invoke-Gen "genoutput"  "insn-output.c"
    Invoke-Gen "genattrtab" "insn-attrtab.c"
}

if ($Stage -eq "all" -or $Stage -eq "gens") {
    Build-HostGens @("genconfig", "genflags", "gencodes", "genattr", "genemit",
                     "genrecog", "genpeep", "genoutput")
    Build-InsnFiles
}

# Include search roots baked into cpp/gcc (the guest keeps its headers in
# /usr/include; there is no separate gcc-include directory).
$IncludeDefs = @('-DGCC_INCLUDE_DIR=\"/usr/include\"',
                 '-DGPLUSPLUS_INCLUDE_DIR=\"/usr/include\"',
                 '-DDEFAULT_TARGET_MACHINE=\"i386\"')

# ---------------------------------------------------------------- cc1
$CObjs = @("c-parse", "c-lang", "c-lex", "c-decl", "c-typeck", "c-convert",
            "c-aux-info", "c-common", "c-pragma")
$RootObjs = @("toplev", "version", "tree", "print-tree", "stor-layout", "fold-const",
          "function", "stmt", "expr", "calls", "expmed", "explow", "optabs",
          "varasm", "rtl", "print-rtl", "rtlanal", "emit-rtl",
          "dbxout", "sdbout", "dwarfout", "xcoffout",
          "integrate", "jump", "cse", "loop", "unroll", "flow", "stupid",
          "combine", "regclass", "local-alloc", "global", "reload", "reload1",
          "caller-save", "insn-peep", "reorg", "sched", "final", "recog",
          "reg-stack", "insn-recog", "insn-extract", "insn-output",
          "insn-emit", "insn-attrtab", "aux-output", "getpwd")

if ($Stage -eq "all" -or $Stage -eq "cc1") {
    Write-Step "compiling cc1"
    $cc1objs = @()
    $cc1objs += Compile-GuestBatch $CObjs ""
    $cc1objs += Compile-GuestBatch $RootObjs "" @("-DBROKEN_LDEXP")
    $cc1objs += Compile-GuestBatch @("obstack") ""
    Link-Guest "cc1" $cc1objs
}

# ---------------------------------------------------------------- cpp / gcc
if ($Stage -eq "all" -or $Stage -eq "cpp") {
    Write-Step "compiling cpp (cccp)"
    $cppobjs = Compile-GuestBatch @("cccp", "cexp", "version", "obstack") "" $IncludeDefs
    Link-Guest "cpp" $cppobjs
}

if ($Stage -eq "all" -or $Stage -eq "gcc") {
    Write-Step "compiling gcc (driver)"
    $drvobjs = Compile-GuestBatch @("gcc", "version", "obstack") "" $IncludeDefs
    Link-Guest "gcc" $drvobjs
}

Write-Host "done"





