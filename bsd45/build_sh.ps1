# build_sh.ps1 - build the 4.5BSD /bin/sh (and a libc smoke test) as a static
# i386 ELF for BSD45-ELF-x86.
#
#	COFF objects -> PE (image base 0x08048000) -> objcopy -O elf32-i386
#
# Sources: 4.5BSD-Lite2 usr/src/bin/sh plus a port of the libc subset it
# needs (libc_sys.c supplies the int 0x80 syscall layer).
param(
    # S551: "yacc"/"flex" build the 4.4BSD-Lite2 tools against this same libc
    # subset, so the guest gets real i386 ELF32 binaries in /usr/bin.
    # S552: "pcc" builds the modified pcc ccom.i386 backend the same way.
    # ???yacc/flex/pcc ????? libc ???? guest ????? ELF32?
    [ValidateSet("sh", "test", "yacc", "flex", "pcc")]
    [string]$Target = "sh",     # "sh", "test", "yacc", "flex" or "pcc"
    [switch]$KeepObjects,
    # S533/A4: i386 keeps the mingw COFF -> PE -> objcopy path; amd64 emits
    # ELF64 directly with the ucrt64 clang + ld.lld pair.
    # ???i386 ?? mingw COFF?PE?objcopy?amd64 ? ucrt64 ? clang+ld.lld
    # ???? ELF64?
    [ValidateSet("i386", "amd64")]
    [string]$Arch = "i386"
)

$ErrorActionPreference = "Continue"
$ws   = Split-Path -Parent $MyInvocation.MyCommand.Path
. (Join-Path $ws "tools-find.ps1")
$bin  = Get-MingwBin
$ccb  = Get-CcBinArg $bin
$GCC  = "$bin\gcc.exe"; $LD = "$bin\ld.exe"; $OC = "$bin\objcopy.exe"
$gccinc = Get-GccInclude $bin

# S533/A4: target compiler.  The host code generators below always stay on
# the mingw gcc (they produce Windows executables); only the userland C and
# assembly compiles switch to clang for amd64.
# ????????????? mingw gcc??? Windows ?????????
# ??? C/????? amd64 ??? clang?
$UCBIN = "C:\msys64\ucrt64\bin"
$CLANG = Join-Path $UCBIN "clang.exe"
$LLD   = Join-Path $UCBIN "ld.lld.exe"
$TCC   = $GCC
if ($Arch -eq "amd64") {
    if (!(Test-Path $CLANG)) { throw "clang not found: $CLANG" }
    if (!(Test-Path $LLD))   { throw "ld.lld not found: $LLD" }
    $TCC = $CLANG
}

# S554: libc ???????? ?? arch?????????????config.mk??
# include???????? machine/<??>??src?C ???lib/?net/?????
# include ? src ????????????? .h ? .c?
# ???????? userland/src????????? tools/hostgen?
$libc  = Join-Path $ws "libc"
$incs  = Join-Path $libc "include"
$shsrc = Join-Path $ws "libexec\bin\sh"
$lc    = Join-Path $libc "src\lib"
$bld   = Join-Path $ws "build"
if ($Arch -eq "amd64") { $bld = Join-Path $bld "amd64" }
$incu  = Join-Path $bld "incu"
$gen   = Join-Path $ws "build\shgen"
$obj   = Join-Path $bld "shobj"
$outd  = Join-Path $ws "out\userland"
if ($Arch -eq "amd64") { $outd = Join-Path $ws "out\userland-amd64" }
New-Item -ItemType Directory -Force -Path $bld, $incu, $gen, $obj, $outd | Out-Null

function Write-Step([string]$s) { Write-Host "== $s" }

# ---------------------------------------------------------------- headers
function Prepare-Headers {
    New-Item -ItemType Directory -Force -Path $incu | Out-Null
    Copy-Item (Join-Path $incs "stdarg.h") "$incu\stdarg.h" -Force
    Copy-Item (Join-Path $incs "ctype.h") "$incu\ctype.h" -Force
    Copy-Item (Join-Path $incs "histedit.h") "$incu\histedit.h" -Force
    Copy-Item (Join-Path $incs "pthread.h") "$incu\pthread.h" -Force
    Copy-Item (Join-Path $incs "uring.h") "$incu\uring.h" -Force
    Copy-Item (Join-Path $incs "syscall_arch.h") "$incu\syscall_arch.h" -Force
    # S551: 4.4BSD strtod.c includes "float.h".  Under -nostdinc the compiler's
    # own float.h has nothing to #include_next, so the machine view has to sit
    # on an -I path where the quoted include finds it first.
    # ???strtod.c ?? "float.h"?-nostdinc ??????? float.h ?
    # #include_next ?????????????? -I ??????????????
    $mach = "i386"
    if ($Arch -eq "amd64") { $mach = "amd64" }
    Copy-Item (Join-Path $incs "machine\$mach\float.h") "$incu\float.h" -Force
    # The staged view is what -nostdinc actually compiles against, so it has to
    # track the source tree.  A plain "errno.h already exists, we're done" test
    # left a stale unistd.h in place, and the next constant added to it failed
    # with "undeclared (first use in this function)" while the source looked
    # perfectly correct.  Compare the newest header mtime against a stamp.
    # ???staging ???? -nostdinc ???????????????????
    # ??"errno.h ??????"???????? unistd.h ??????????
    # ? undeclared????????????????????????? stamp?
    $stamp = Join-Path $incu ".stamp"
    $newest = Get-ChildItem $incs -Recurse -File -Filter *.h |
        Sort-Object LastWriteTimeUtc -Descending | Select-Object -First 1
    if ((Test-Path -LiteralPath $stamp) -and $newest) {
        $prev = [string](Get-Content -LiteralPath $stamp -Raw)
        if ($prev.Trim() -eq $newest.LastWriteTimeUtc.Ticks.ToString()) { return }
    }
    Write-Step "preparing libc header view"
    New-Item -ItemType Directory -Force -Path "$incu\sys", "$incu\machine", "$incu\net", "$incu\netinet", "$incu\arpa" | Out-Null
    Get-ChildItem $incs -File -Filter *.h | Copy-Item -Destination $incu -Force
    Get-ChildItem (Join-Path $incs "sys") -File -Filter *.h | ForEach-Object {
        $dst = Join-Path $incu $_.Name
        if (!(Test-Path $dst)) { Copy-Item $_.FullName $dst -Force }
    }
    Get-ChildItem (Join-Path $incs "sys") -File -Filter *.h | Copy-Item -Destination "$incu\sys" -Force
    # S533/A4: the machine view follows the target.  amd64 has its own LP64
    # headers; the 32-bit ports keep the i386 view with the hp300 overrides.
    # ????????????????amd64 ???? LP64 ??32 ?????
    # i386 ??? hp300 ???
    Get-ChildItem (Join-Path $incs "machine\$mach") -File -Filter *.h | Copy-Item -Destination "$incu\machine" -Force
    Get-ChildItem (Join-Path $incs "net") -File -Filter *.h | Copy-Item -Destination "$incu\net" -Force
    Get-ChildItem (Join-Path $incs "netinet") -File -Filter *.h | Copy-Item -Destination "$incu\netinet" -Force
    Get-ChildItem (Join-Path $incs "arpa") -File -Filter *.h | Copy-Item -Destination "$incu\arpa" -Force
    if ($Arch -ne "amd64") {
        Copy-Item (Join-Path $incs "machine\hp300\ansi.h") "$incu\machine\ansi.h" -Force
        Copy-Item (Join-Path $incs "machine\hp300\limits.h") "$incu\machine\limits.h" -Force
        Copy-Item (Join-Path $incs "machine\hp300\float.h") "$incu\machine\float.h" -Force
    }
    Copy-Item (Join-Path $incs "sys\termios.h") "$incu\termios.h" -Force
    if ($newest) {
        Set-Content -LiteralPath $stamp -Value $newest.LastWriteTimeUtc.Ticks -Encoding ascii
    }
}
Prepare-Headers

# ---------------------------------------------------------------- flags
if ($Arch -eq "amd64") {
    # S533/A4: 64-bit userland.  No -m32/-march=i386; clang targets ELF64
    # directly.  SSE2 is part of the amd64 baseline, so the -mno-sse family
    # does not apply; the kernel never executes user SSE state itself.
    # ???64 ??????? -m32/-march=i386?clang ???? ELF64?
    # SSE2 ? amd64 ?????? i386 ?????
    $common = @(
        "--target=x86_64-linux-gnu", "-m64", "-std=gnu89", "-O2",
        "-ffreestanding", "-fno-builtin",
        "-fno-pie", "-fno-pic", "-fno-stack-protector",
        "-fno-asynchronous-unwind-tables", "-fno-unwind-tables",
        "-fno-strict-aliasing", "-fcommon",
        "-nostdinc", "-I", $incu, "-I", $gen, "-I", $shsrc,
        "-DSHELL"
    )
} else {
    $common = @(
        "-m32", "-std=gnu89", "-O2", "-ffreestanding", "-fno-builtin",
        "-fno-pie", "-fno-pic", "-fno-stack-protector",
        "-fno-asynchronous-unwind-tables", "-fno-unwind-tables",
        "-fno-strict-aliasing", "-fcommon",
        "-march=i386", "-mno-sse", "-mno-sse2", "-mno-mmx", "-mno-avx",
        "-mpreferred-stack-boundary=2",
        "-nostdinc", "-I", $incu, "-I", $gen, "-I", $shsrc,
        "-isystem", $gccinc, "-DSHELL",
        "-B", $ccb
    )
}

$fail = 0
function Compile-C([string]$file, [string]$out, [string[]]$extra = @()) {
    if (!(Test-Path $file)) { Write-Host "  missing $file" ; $script:fail++; return $false }
    $log = & $TCC @common @extra -c -o $out $file 2>&1
    if ($LASTEXITCODE -ne 0) {
        Write-Host "FAIL $(Split-Path $file -Leaf)" -ForegroundColor Red
        $log | Select-Object -First 12 | ForEach-Object { Write-Host "   $_" }
        $script:fail++
        return $false
    }
    return $true
}
function Compile-Asm([string]$file, [string]$out) {
    if ($Arch -eq "amd64") {
        $log = & $TCC --target=x86_64-linux-gnu -x assembler-with-cpp `
            -nostdinc -I $incu -c -o $out $file 2>&1
    } else {
        $log = & $TCC -m32 -x assembler-with-cpp -nostdinc -I $incu `
            -B $ccb -c -o $out $file 2>&1
    }
    if ($LASTEXITCODE -ne 0) {
        Write-Host "FAIL $(Split-Path $file -Leaf)" -ForegroundColor Red
        $log | Select-Object -First 12 | ForEach-Object { Write-Host "   $_" }
        $script:fail++
        return $false
    }
    return $true
}

# ---------------------------------------------------------------- parallel C
# S438: one gcc process per source file, up to $env:BSD45_JOBS (default: the
# CPU count) at a time.  The userland is ~150 compiles; run one after another
# that is a five-minute build on any machine, however many cores it has.
# ?????????? gcc ??????? $env:BSD45_JOBS??? CPU ?????
# ???? ~150 ??????????????????????????
function Compile-CMany([object[]]$Items) {
    $specs = @()
    foreach ($it in $Items) {
        if (!(Test-Path $it.Src)) {
            Write-Host "  missing $($it.Src)"
            $script:fail++
            continue
        }
        $specs += [pscustomobject]@{
            Name = (Split-Path $it.Src -Leaf)
            Out  = $it.Out
            Args = ($common + @($it.Extra) + @("-c", "-o", $it.Out, $it.Src))
        }
    }
    if (!$specs.Count) { return @() }
    $bad = Invoke-CompileBatch -Exe $TCC -Specs $specs
    $script:fail += @($bad).Count
    return @($specs | Where-Object { -not $_.Bad } | ForEach-Object { $_.Out })
}

$objs = @()

# ---------------------------------------------------------------- startup
Write-Step "startup objects"
$libcArch = "x86"
if ($Arch -eq "amd64") { $libcArch = "amd64" }
$archCfg = Join-Path $ws "libc\arch\$libcArch\config.mk"
$asmSrcs = @()
if (Test-Path $archCfg) {
    $asmSrcs = Get-Content $archCfg |
        Where-Object { $_ -match '^\s*asm-y\s*\+=' } |
        ForEach-Object { ($_ -split '=', 2)[1].Trim() } |
        Where-Object { $_ -ne "chkstk_ms.s" }
}
foreach ($af in $asmSrcs) {
    $base = [IO.Path]::GetFileNameWithoutExtension($af)
    $oname = if ($base -eq "pthread") { "pthread_asm.o" } else { "$base.o" }
    if (Compile-Asm (Join-Path $ws "libc\arch\$libcArch\$af") "$obj\$oname") {
        $objs += "$obj\$oname"
    }
}

# ---------------------------------------------------------------- our libc glue
Write-Step "port glue"
$glueItems = @(
    @{ Src = (Join-Path $ws "libc\src\libc_sys.c");      Out = "$obj\libc_sys.o";      Extra = @() }
    @{ Src = (Join-Path $ws "libc\src\socket_sys.c");    Out = "$obj\lc_socket.o";     Extra = @() }
    @{ Src = (Join-Path $ws "libc\src\pthread.c");       Out = "$obj\pthread_lib.o";   Extra = @() }
    # S551: no dtoa.c shim any more - the real 4.4BSD strtod.c carries
    # __dtoa, and a second definition would collide at link time.
    # ?????? dtoa.c ??????? strtod.c ?? __dtoa?????????
    @{ Src = (Join-Path $ws "libc\src\histedit_stub.c"); Out = "$obj\histedit_stub.o"; Extra = @() }
)
$objs += Compile-CMany $glueItems

# ---------------------------------------------------------------- 4.5BSD libc
Write-Step "4.5BSD libc subset"
$libc_files = @(
    "string\strcat.c","string\strcmp.c","string\strcpy.c",
    "string\strcspn.c","string\strdup.c","string\strlen.c","string\strncat.c",
    "string\strncmp.c","string\strncpy.c","string\strpbrk.c",
    "string\strsep.c","string\strspn.c","string\strstr.c","string\strtok.c",
    "string\strcasecmp.c","string\strerror.c",
    "string\memchr.c","string\memcmp.c",
    "stdlib\atoi.c","stdlib\atol.c","stdlib\strtol.c",
    "stdlib\strtoul.c","stdlib\malloc.c","stdlib\strtod.c",
    "stdlib\calloc.c","stdlib\exit.c","stdlib\atexit.c","stdlib\getenv.c",
    "stdlib\qsort.c","stdlib\abs.c","stdlib\div.c","stdlib\ldiv.c","stdlib\rand.c",
    "stdlib\abort.c","stdlib\getopt.c","gen\setmode.c","gen\wait3.c","gen\waitpid.c","gen\exec.c",
    "stdio\findfp.c","stdio\flags.c","stdio\fclose.c","stdio\fopen.c",
    "stdio\fprintf.c","stdio\fgets.c","stdio\fputs.c","stdio\fread.c",
    "stdio\fwrite.c","stdio\fputc.c","stdio\putc.c","stdio\putchar.c",
    "stdio\printf.c","stdio\vfprintf.c","stdio\sprintf.c","stdio\snprintf.c",
    "stdio\vsnprintf.c","stdio\vsprintf.c","stdio\perror.c","stdio\fflush.c",
    "stdio\refill.c","stdio\rget.c","stdio\wbuf.c","stdio\wsetup.c",
    "stdio\makebuf.c","stdio\setvbuf.c","stdio\setbuf.c","stdio\fwalk.c","stdio\fpurge.c",
    "stdio\fseek.c","stdio\ftell.c","stdio\rewind.c","stdio\fdopen.c",
    "stdio\fileno.c","stdio\feof.c","stdio\ferror.c","stdio\clrerr.c",
    "stdio\ungetc.c","stdio\gets.c","stdio\puts.c","stdio\getc.c",
    "stdio\getchar.c","stdio\fgetc.c","stdio\flockfile.c",
    "gen\isatty.c","gen\opendir.c","gen\readdir.c","gen\closedir.c",
    "gen\telldir.c","gen\seekdir.c","gen\rewinddir.c",
    "gen\glob.c","gen\fnmatch.c",
    # S551: yacc needs __assert (4.4BSD assert.h expands to it) and mktemp.
    "gen\assert.c","stdio\mktemp.c",
    # S551: flex 2.5.2 needs freopen and sscanf (sscanf.c delegates to
    # __svfscanf in vfscanf.c).
    "stdio\freopen.c","stdio\sscanf.c","stdio\vfscanf.c",
    "stdio\stdio.c","stdio\fvwrite.c"
)
$libcItems = @()
foreach ($f in $libc_files) {
    $src = Join-Path $lc $f
    $o = "$obj\lc_" + ((Split-Path $f -Leaf) -replace '\.c$', '.o')
    $extra = @()
    if ($f -like "stdio\*") { $extra = @("-I", (Join-Path $lc "stdio")) }
    $libcItems += @{ Src = $src; Out = $o; Extra = $extra }
}

# Files that 4.5BSD compiles several times with different macros.
$multi = @(
    @{ f = "string\bcopy.c";   d = @();           o = "bcopy" },
    @{ f = "string\bcopy.c";   d = @("-DMEMCOPY"); o = "memcpy" },
    @{ f = "string\bcopy.c";   d = @("-DMEMMOVE"); o = "memmove" },
    @{ f = "string\memset.c";  d = @();           o = "memset" },
    @{ f = "string\memset.c";  d = @("-DBZERO");   o = "bzero" },
    @{ f = "string\index.c";   d = @();           o = "index" },
    @{ f = "string\index.c";   d = @("-DSTRCHR");  o = "strchr" },
    @{ f = "string\rindex.c";  d = @();           o = "rindex" },
    @{ f = "string\rindex.c";  d = @("-DSTRRCHR"); o = "strrchr" },
    @{ f = "string\swab.c";    d = @();           o = "swab" }
)
foreach ($m in $multi) {
    $src = Join-Path $lc $m.f
    if (!(Test-Path $src)) { continue }
    $libcItems += @{ Src = $src; Out = "$obj\lc_$($m.o).o"; Extra = $m.d }
}
$libcItems += @{ Src = (Join-Path $ws "libc\src\errlst.c");      Out = "$obj\lc_errlst.o";   Extra = @() }
$libcItems += @{ Src = (Join-Path $ws "libc\src\ctype_table.c"); Out = "$obj\ctype_table.o"; Extra = @() }
$objs += Compile-CMany $libcItems

# gcc -m32 helpers: there is no 32-bit libgcc in an x86_64 MSYS2 install,
# so __divdi3 and friends (plus __chkstk_ms) come from our own sources.
# They are linked through $libgcc below for both sh and the small tools.
# amd64 needs neither: 64-bit division is native and there is no COFF stack
# probe.
# ???amd64 ?????? helper?64 ???????????? COFF ????
if ($Arch -ne "amd64") {
    Compile-C (Join-Path $ws "libc\src\quad32.c") "$obj\lc_quad32.o" | Out-Null
    Compile-Asm (Join-Path $ws "libc\arch\x86\chkstk_ms.s") "$obj\chkstk_ms.o" | Out-Null
}

if ($fail) { Write-Host "$fail file(s) failed" -ForegroundColor Red; exit 1 }

# libc-only object set (used for /bin/echo too)
$libobjs = @($objs)

# ---------------------------------------------------------------- sh sources
if ($Target -eq "sh") {
    Write-Step "generating sh sources"
    Get-ChildItem $shsrc -File |
        Where-Object { -not ($_.Attributes -band [IO.FileAttributes]::ReparsePoint) } |
        ForEach-Object { Copy-Item $_.FullName (Join-Path $gen $_.Name) -Force -ErrorAction SilentlyContinue }
    Copy-Item (Join-Path $ws "libc\src\*") $gen -Force -ErrorAction SilentlyContinue

    $bash = Join-Path (Find-Msys2Root) "usr\bin\bash.exe"
    Push-Location $gen
    & $bash -c "sh mktokens" 2>&1 | Select-Object -First 5
    if (!(Test-Path "$gen\token.def")) { Write-Host "mktokens failed" -ForegroundColor Red; $fail++ }
    & $bash -c "sh mkbuiltins ." 2>&1 | Select-Object -First 5
    if (!(Test-Path "$gen\builtins.c")) { Write-Host "mkbuiltins failed" -ForegroundColor Red; $fail++ }

    Write-Step "generating nodes/syntax/init"
    $shim = Join-Path $ws "tools\hostgen\hostshim.h"
    $hflags = @("-std=gnu89", "-O1", "-B", $ccb,
        "-include", $shim, "-I", $shsrc)
    & $GCC @hflags -o "$gen\mknodes.exe" (Join-Path $ws "tools\hostgen\mknodes.c") 2>&1 |
        Where-Object { $_ -match 'error' } | Select-Object -First 5
    & $GCC @hflags -o "$gen\mksyntax.exe" (Join-Path $shsrc "mksyntax.c") 2>&1 |
        Where-Object { $_ -match 'error' } | Select-Object -First 5
    & $GCC @hflags -o "$gen\mkinit.exe" (Join-Path $shsrc "mkinit.c") (Join-Path $ws "tools\hostgen\hoststub.c") 2>&1 |
        Where-Object { $_ -match 'error' } | Select-Object -First 5
    if (!(Test-Path "$gen\mknodes.exe") -or !(Test-Path "$gen\mksyntax.exe") -or !(Test-Path "$gen\mkinit.exe")) {
        Write-Host "host tool build failed" -ForegroundColor Red
        $fail++
    } else {
    & "$gen\mknodes.exe" nodetypes nodes.c.pat 2>&1 | Select-Object -First 5
    & "$gen\mksyntax.exe" 2>&1 | Select-Object -First 5
    $srcs = (Get-ChildItem $shsrc -File -Filter *.c | Where-Object { $_.Name -notin @("mknodes.c","mksyntax.c","mkinit.c") } | ForEach-Object { $_.Name })
    & "$gen\mkinit.exe" "cc -c init.c" @srcs *>&1 | Out-Null   # exits 1: it cannot exec /bin/sh on the host
    }
    Pop-Location
    if (!(Test-Path "$gen\init.c")) { Write-Host "mkinit failed" -ForegroundColor Red; $fail++ }
    if (!(Test-Path "$gen\nodes.c")) { Write-Host "mknodes failed" -ForegroundColor Red; $fail++ }
    if (!(Test-Path "$gen\syntax.c")) { Write-Host "mksyntax failed" -ForegroundColor Red; $fail++ }

    Write-Step "yacc/lex"
    Push-Location $gen
    # S426: prefer the 4.4BSD-Lite2 tools (byacc + contrib flex 2.5.2) that
    # tools/build_bsdtools.ps1 produces in tools\hostbin.  byacc consumes
    # 4.5BSD's arith.y as written:
    #   - "= {" is byacc's action-sharing notation; bison only understands
    #     "{", which is why the fallback below has to rewrite the grammar;
    #   - yyerrok/yyclearin are plain global macros in byacc, while bison
    #     scopes them to yyparse, so the fallback has to drop those lines.
    # Using the period-correct tools therefore removes two edits from the
    # shell sources.
    $byacc  = Join-Path $ws "tools\hostbin\yacc.exe"
    $bdflex = Join-Path $ws "tools\hostbin\flex.exe"
    $gened  = $false
    Remove-Item y.tab.c, y.tab.h, arith.c, arith_lex.c -ErrorAction SilentlyContinue
    if ((Test-Path $byacc) -and (Test-Path $bdflex)) {
        & $byacc -d arith.y 2>&1 | Select-Object -First 8
        if (Test-Path y.tab.c) { Copy-Item y.tab.c arith.c -Force }
        # flex 2.5.2 only accepts the output name attached to -o.
        & $bdflex -oarith_lex.c arith_lex.l 2>&1 | Select-Object -First 8
        if ((Test-Path arith.c) -and (Test-Path arith_lex.c)) { $gened = $true }
    }
    if (-not $gened) {
        Write-Host "  BSD yacc/flex missing - falling back to bison/flex" -ForegroundColor Yellow
        # 4.5BSD's arith.y marks every action with "= {" (a local yacc dialect);
        # plain bison wants "{".  Old yacc also let yyerror() use yyerrok/yyclearin,
        # which bison scopes to yyparse, so drop those two statements.
        (Get-Content arith.y) -replace '= \{', '{' |
            Where-Object { $_ -notmatch '^\s*(yyerrok|yyclearin);' } |
            Set-Content arith_sane.y -Encoding ASCII
        & $bash -c "bison -y -d arith_sane.y" 2>&1 | Select-Object -First 8
        if (Test-Path y.tab.c) { Copy-Item y.tab.c arith.c -Force }
        & $bash -c "flex -o arith_lex.c arith_lex.l" 2>&1 | Select-Object -First 8
    }
    Pop-Location

    Write-Step "compiling sh"
    $sh_c = @(
        "alias.c","cd.c","error.c","eval.c","exec.c","expand.c","input.c",
        "jobs.c","mail.c","main.c","memalloc.c","miscbltin.c","mystring.c",
        "options.c","parser.c","redir.c","show.c","trap.c","output.c","var.c",
        "builtins.c","init.c","nodes.c","syntax.c","arith.c","arith_lex.c",
        "testbltin.c"
    )
    $shItems = @()
    foreach ($f in $sh_c) {
        $shItems += @{ Src = (Join-Path $gen $f); Out = "$obj\sh_" + ($f -replace '\.c$', '.o'); Extra = @() }
    }
    foreach ($f in @("bltin\echo.c")) {
        $shItems += @{ Src = (Join-Path $shsrc $f); Out = "$obj\sh_" + ($f -replace '.*\\', '' -replace '\.c$', '.o'); Extra = @() }
    }
    $printfdir = Join-Path $ws "libexec\usr.bin\printf"
    $printf = Join-Path $printfdir "printf.c"
    if (Test-Path $printf) {
        $shItems += @{ Src = $printf; Out = "$obj\sh_printf.o"; Extra = @("-I", $printfdir) }
    }
    $objs += Compile-CMany $shItems
} elseif ($Target -eq "yacc") {
    # 4.4BSD-Lite2 byacc.  skeleton.c is checked in, so no generator step.
    Write-Step "compiling byacc"
    $bsdtool = Join-Path $ws "rootfs_overlay\usr"
    $ysrc = Join-Path $bsdtool "yacc"
    $yacc_c = @("closure.c", "error.c", "lalr.c", "lr0.c", "main.c", "mkpar.c",
        "output.c", "reader.c", "skeleton.c", "symtab.c", "verbose.c", "warshall.c")
    $yaccItems = @()
    foreach ($f in $yacc_c) {
        $yaccItems += @{ Src = (Join-Path $ysrc $f); Out = "$obj\yacc_$($f -replace '\.c$', '.o')";
                         Extra = @("-I", $ysrc, "-w") }
    }
    $objs += Compile-CMany $yaccItems
} elseif ($Target -eq "flex") {
    # flex 2.5.2: the distribution ships the bootstrapped scanner (scan.c) and
    # the yacc-generated parser under MISC/ (parse.c/parse.h).  Compile them in
    # place - do not copy them into the top of the pristine source tree.
    # ?????? scan.c ? MISC/ ?? parse.c/parse.h ??????????????
    # ?????????????
    Write-Step "compiling flex 2.5.2"
    $bsdtool = Join-Path $ws "rootfs_overlay\usr"
    $fsrc = Join-Path $bsdtool "flex-2.5.2"
    $flex_c = @("ccl.c", "dfa.c", "ecs.c", "gen.c", "main.c", "misc.c", "nfa.c",
        "parse.c", "scan.c", "skel.c", "sym.c", "tblcmp.c", "yylex.c")
    $flexItems = @()
    foreach ($f in $flex_c) {
        $src = Join-Path $fsrc $f
        if ($f -eq "parse.c") { $src = Join-Path $fsrc "MISC\parse.c" }
        $flexItems += @{ Src = $src; Out = "$obj\flex_$($f -replace '\.c$', '.o')";
                         Extra = @("-I", $fsrc, "-I", (Join-Path $fsrc "MISC"), "-DHAVE_CONFIG_H", "-w") }
    }
    $objs += Compile-CMany $flexItems
} elseif ($Target -eq "pcc") {
    # S552: the Reno pcc tree now lives in rootfs_overlay/usr/pcc (the guest
    # source tree).  ccom.i386 is the rewritten i386 backend; the mip front end
    # is shared.  cgram.c/rodata.c/pcclocal.h are generated by yacc exactly as
    # hbuild.ps1 does for the host binary.
    # ???pcc ????? rootfs_overlay/usr/pcc?ccom.i386 ???? i386
    # ???mip ?????cgram.c/rodata.c/pcclocal.h ??????? yacc ???
    if ($Arch -ne "i386") { throw "pcc target is i386 only" }
    Write-Step "compiling pcc ccom.i386"
    $pccsrc = Join-Path $ws "rootfs_overlay\usr\pcc"
    $pgen   = Join-Path $ws "build\pcc\ccom.i386"
    if (!(Test-Path $pccsrc)) { throw "missing $pccsrc" }
    if (!(Test-Path (Join-Path $pgen "cgram.c")) -or
        !(Test-Path (Join-Path $pgen "rodata.c")) -or
        !(Test-Path (Join-Path $pgen "pcclocal.h"))) {
        & powershell -NoProfile -ExecutionPolicy Bypass -File `
            (Join-Path $ws "tools\pcc\hbuild.ps1") -Backend ccom.i386 -PrepareOnly
        if ($LASTEXITCODE -ne 0) { throw "hbuild -PrepareOnly failed" }
    }
    $pcc_c = @("allo.c", "code.c", "common.c", "local.c", "local2.c", "match.c",
        "optim.c", "order.c", "pftn.c", "reader.c", "rel.c", "scan.c",
        "stab.c", "table.c", "trees.c", "xdefs.c", "cgram.c", "rodata.c")
    $pccItems = @()
    foreach ($f in $pcc_c) {
        $src = Join-Path (Join-Path $pccsrc "ccom.i386") $f
        if (!(Test-Path $src)) { $src = Join-Path (Join-Path $pccsrc "mip") $f }
        if (!(Test-Path $src)) { $src = Join-Path $pgen $f }
        $extra = @("-w", "-DONEPASS", "-Dprivate=",
            "-I", $pgen, "-I", (Join-Path $pccsrc "ccom.i386"),
            "-I", (Join-Path $pccsrc "mip"), "-I", (Join-Path $pccsrc "include"))
        if ($f -eq "common.c") { $extra += "-DPASS1COMMON" }
        $o = "$obj\pcc_$($f -replace '\.c$', '.o')"
        $pccItems += @{ Src = $src; Out = $o; Extra = $extra }
    }
    $objs += Compile-CMany $pccItems
} else {
    Write-Step "compiling libc test program"
    $objs += Compile-CMany @(@{ Src = (Join-Path $ws "libexec\t_libc.c"); Out = "$obj\t_libc.o"; Extra = @() })
}

if ($fail) { Write-Host "$fail file(s) failed" -ForegroundColor Red; exit 1 }

# ---------------------------------------------------------------- link
Write-Step "linking"
$pe  = "$bld\sh.pe"
$elf = "$outd\sh.elf"
if ($Target -eq "test") { $elf = "$outd\test.elf"; $pe = "$bld\test.pe" }
if ($Target -eq "yacc") { $elf = "$outd\yacc.elf"; $pe = "$bld\yacc.pe" }
if ($Target -eq "flex") { $elf = "$outd\flex.elf"; $pe = "$bld\flex.pe" }
if ($Target -eq "pcc")  { $elf = "$outd\ccom.elf"; $pe = "$bld\ccom.pe" }
if ($Arch -eq "amd64") {
    # S533/A4: ld.lld links the ELF64 objects directly at the user base; no
    # PE intermediate and no objcopy.  The kernel loader wants a static
    # ET_EXEC whose entry is 0x08048000 + the offset of _start.
    # ???ld.lld ????????? ELF64??? PE ???? objcopy?
    $ldflags = @("-m", "elf_x86_64", "-Ttext=0x08048000", "-e", "_start")
    $rc = Invoke-LdRsp -Ld $LLD -LdFlags $ldflags -Out $elf -Objects $objs -RspPath "$bld\link_sh.rsp"
    if ($rc -ne 0) { Write-Host "link failed" -ForegroundColor Red; exit 1 }
} else {
    $libgcc = @()
    $quad = "$obj\lc_quad32.o"
    $chk  = "$obj\chkstk_ms.o"
    if (Test-Path $quad) { $libgcc += $quad }
    if (Test-Path $chk)  { $libgcc += $chk }
    $hostlibgcc = (& $GCC -print-libgcc-file-name).Trim()
    if (!$libgcc.Count -and $hostlibgcc -and (Test-Path $hostlibgcc)) { $libgcc = @($hostlibgcc) }
    $ldflags = @("-m", "i386pe", "-Ttext", "0x08048000", "-e", "_start", "--subsystem", "console")
    $rc = Invoke-LdRsp -Ld $LD -LdFlags $ldflags -Out $pe -Objects $objs -Tail $libgcc -RspPath "$bld\link_sh.rsp"
    if ($rc -ne 0) { Write-Host "link failed" -ForegroundColor Red; exit 1 }
    & $OC -O elf32-i386 -R .idata -R .reloc $pe $elf
    if ($LASTEXITCODE -ne 0) { Write-Host "objcopy failed" -ForegroundColor Red; exit 1 }
}
Write-Host ("built {0} ({1:N0} bytes)" -f $elf, (Get-Item $elf).Length)

if ($Target -eq "pcc") {
    # The guest copy lives next to the source tree in rootfs_overlay/usr/bin,
    # exactly like yacc/flex; the ISO and the JLFS rootfs pick it up from there.
    # ???guest ??????? rootfs_overlay/usr/bin?? yacc/flex ????
    # ISO ? JLFS rootfs ?????
    $dst = Join-Path $ws "rootfs_overlay\usr\bin\ccom"
    Copy-Item $elf $dst -Force
    Write-Host ("installed {0} ({1:N0} bytes)" -f $dst, (Get-Item $dst).Length)
}

if ($Target -eq "sh") {
    # /bin/echo, /bin/ls: small tools linked against the same libc.
    # S438: compile them all in one parallel batch first, then link - the link
    # step is a fraction of a second and does not parallelise well.
    # ?????????????????????????????????????
    $tools = @("echo", "ls", "cat", "mkdir", "rmdir", "kill", "sleep", "rm", "cp", "mv", "wc", "grep", "head", "tail", "df", "mount", "ps", "uname", "kdebug", "true", "false", "date", "vmstat", "mmaptest", "vmlife", "pglife", "subtest", "pthread", "schedtest", "pthpreempt", "pthmain", "aiotest", "rdstress", "uring", "spin", "cowtest", "crash", "badptr", "ipctest", "proctest", "fdbench", "cpubench", "mkfs.jlfs", "nettest", "nettest2", "nettest3", "netstress")
    $toolItems = @()
    foreach ($tool in $tools) {
        $toolItems += @{ Src = (Join-Path $ws "libexec\$tool.c"); Out = "$obj\$tool.o"; Extra = @() }
    }
    $toolObjs = Compile-CMany $toolItems
    foreach ($tool in $tools) {
        $tobj = "$obj\$tool.o"
        if (!(Test-Path $tobj)) { continue }
        $tobjs = @($libobjs) + @($tobj)
        if ($Arch -eq "amd64") {
            $rc = Invoke-LdRsp -Ld $LLD -LdFlags $ldflags -Out "$outd\$tool.elf" -Objects $tobjs -RspPath "$bld\link_$tool.rsp"
            if ($rc -eq 0) {
                Write-Host ("built {0} ({1:N0} bytes)" -f "$outd\$tool.elf", (Get-Item "$outd\$tool.elf").Length)
            }
        } else {
            $rc = Invoke-LdRsp -Ld $LD -LdFlags $ldflags -Out "$bld\$tool.pe" -Objects $tobjs -Tail $libgcc -RspPath "$bld\link_$tool.rsp"
            if ($rc -eq 0) {
                & $OC -O elf32-i386 -R .idata -R .reloc "$bld\$tool.pe" "$outd\$tool.elf"
                if ($LASTEXITCODE -eq 0) {
                    Write-Host ("built {0} ({1:N0} bytes)" -f "$outd\$tool.elf", (Get-Item "$outd\$tool.elf").Length)
                }
            }
        }
    }

    # /test: the program the kernel monitor's `test` command loads.  Its source
    # is libexec\t_libc.c, not a libexec\<tool>.c of the same name, so it used to
    # be produced only by `-Target test`; an ISO built with the documented order
    # (build_userland -> build_sh -Target sh -> kernel -> iso) then had no /test
    # at all and S5/S6/S10.1/S10.2 all failed at "no image for /test".  Build it
    # here as one more bundled tool so the standard order cannot skip it.
    # ???/test ??? monitor ? `test` ???????????
    # libexec\t_libc.c????? `-Target test` ???????????????
    # ISO ????? /test?S5/S6/S10.1/S10.2 ???? "no image for /test"?
    # ???????????????????????????
    $tstObj = "$obj\t_libc.o"
    (Compile-CMany @(@{ Src = (Join-Path $ws "libexec\t_libc.c"); Out = $tstObj; Extra = @() })) | Out-Null
    if (Test-Path $tstObj) {
        $tstObjs = @($libobjs) + @($tstObj)
        if ($Arch -eq "amd64") {
            $rc = Invoke-LdRsp -Ld $LLD -LdFlags $ldflags -Out "$outd\test.elf" -Objects $tstObjs -RspPath "$bld\link_test.rsp"
            if ($rc -eq 0) {
                Write-Host ("built {0} ({1:N0} bytes)" -f "$outd\test.elf", (Get-Item "$outd\test.elf").Length)
            }
        } else {
            $rc = Invoke-LdRsp -Ld $LD -LdFlags $ldflags -Out "$bld\test.pe" -Objects $tstObjs -Tail $libgcc -RspPath "$bld\link_test.rsp"
            if ($rc -eq 0) {
                & $OC -O elf32-i386 -R .idata -R .reloc "$bld\test.pe" "$outd\test.elf"
                if ($LASTEXITCODE -eq 0) {
                    Write-Host ("built {0} ({1:N0} bytes)" -f "$outd\test.elf", (Get-Item "$outd\test.elf").Length)
                }
            }
        }
    }
}



