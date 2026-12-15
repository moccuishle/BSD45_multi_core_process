# build_make.ps1 - build the BSD45 make and install it into the overlay.
#
# make.c is compiled with the same i386 flags the rest of the userland uses and
# linked against the guest libc object set (build\shobj), then converted from the
# PE intermediate to a static ELF32 the kernel loader accepts.  The result lands
# in rootfs_overlay\bin\make, which both the ISO and the JLFS rootfs pick up.
param(
    [string]$Arch = "i386",
    [string]$OutDir
)
# Native tools write diagnostics to stderr; with ErrorActionPreference=Stop that
# would abort before we can report it, so the tool output is captured and shown.
$ErrorActionPreference = "Continue"
$ws = Split-Path $PSScriptRoot -Parent
if (!$OutDir) { $OutDir = Join-Path $ws "out\userland" }
New-Item -ItemType Directory -Force -Path $OutDir | Out-Null

$bin = "C:\msys64\mingw32\bin"
# gcc finds cc1/as through this directory; without it on PATH gcc exits 1 with
# no diagnostic at all.
$env:PATH = $bin + ";" + $env:PATH
$GCC = "$bin\gcc.exe"; $LD = "$bin\ld.exe"; $OC = "$bin\objcopy.exe"
foreach ($t in @($GCC, $LD, $OC)) { if (!(Test-Path $t)) { throw "missing $t" } }

$src   = Join-Path $ws "rootfs_overlay\usr\make\make.c"
$incu  = Join-Path $ws "build\incu"
$shobj = Join-Path $ws "build\shobj"
if (!(Test-Path $src))  { throw "missing $src" }
if (!(Test-Path $incu)) { throw "missing $incu (run build_sh.ps1 first)" }
if (!(Test-Path $shobj)) { throw "missing $shobj (run build_sh.ps1 first)" }

$cflags = @(
    "-m32", "-std=gnu89", "-O2", "-ffreestanding", "-fno-builtin",
    "-fno-pie", "-fno-pic", "-fno-stack-protector",
    "-fno-asynchronous-unwind-tables", "-fno-unwind-tables",
    "-fno-strict-aliasing", "-fcommon",
    "-march=i386", "-mno-sse", "-mno-sse2", "-mno-mmx",
    "-mpreferred-stack-boundary=2",
    "-nostdlib", "-nostdinc", "-I", $incu
)

$obj = Join-Path $OutDir "make.o"
$pe  = Join-Path $OutDir "make.pe"
$elf = Join-Path $OutDir "make.elf"
Write-Host "compiling make.c"
& $GCC @cflags -c -o $obj $src
if ($LASTEXITCODE) { throw "compile make.c failed" }

# The libc subset that the guest linker gets as part of the userland set.
$keep = '^(lc_|crt0\.o$|syscall\.o$|libc_sys\.o$|ctype_table\.o$|' +
        'histedit_stub\.o$|chkstk_ms\.o$|jmp\.o$|pthread_asm\.o$|pthread_lib\.o$)'
# Pass short relative paths: 119 absolute paths overflow an internal mingw ld
# buffer under Windows PowerShell (exit 0xC0000409) even though bash accepts it.
$libobjs = @(Get-ChildItem $shobj -Filter *.o | Where-Object { $_.Name -match $keep } |
             ForEach-Object { "build\shobj\" + $_.Name })
if (!$libobjs.Count) { throw "no libc objects in $shobj" }
Write-Host ("linking against {0} libc objects" -f $libobjs.Count)
Push-Location $ws
try {
    & $LD -m i386pe -Ttext 0x08048000 -e _start --subsystem console -o out\userland\make.pe out\userland\make.o @libobjs
} finally { Pop-Location }
if ($LASTEXITCODE) { throw "link make failed" }
& $OC -O elf32-i386 -R .idata -R .reloc $pe $elf
if ($LASTEXITCODE) { throw "objcopy make failed" }

$dst = Join-Path $ws "rootfs_overlay\bin\make"
Copy-Item $elf $dst -Force
Write-Host ("installed {0} ({1:N0} bytes)" -f $dst, (Get-Item $dst).Length)