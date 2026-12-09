# build_userland.ps1 - build static ELF user programs for BSD45-ELF-<arch>
#
# i386: the mingw toolchain cannot emit ELF directly, so: COFF object ->
# PE (image base 0x08048000) -> objcopy -O elf32-i386.  The kernel's
# execve only accepts static ET_EXEC ELF32 with no interpreter.
#
# amd64 (S533/A4): ucrt64 clang emits ELF64 objects and ld.lld links them
# directly at 0x08048000; no PE intermediate.
# 中文：amd64 用 ucrt64 clang 直接产出 ELF64 并由 ld.lld 链接，无需 PE 中间物。
param(
    [string]$OutDir = "",
    [ValidateSet("i386", "amd64")]
    [string]$Arch = "i386"
)

$ErrorActionPreference = "Continue"
$ws = Split-Path -Parent $MyInvocation.MyCommand.Path
. (Join-Path $ws "tools-find.ps1")
$bin = Get-MingwBin
$ccb  = Get-CcBinArg $bin
$GCC = "$bin\gcc.exe"; $LD = "$bin\ld.exe"; $OC = "$bin\objcopy.exe"
$UCBIN = "C:\msys64\ucrt64\bin"
$CLANG = Join-Path $UCBIN "clang.exe"
$LLD   = Join-Path $UCBIN "ld.lld.exe"
if (!$OutDir) {
    $OutDir = Join-Path $ws "out\userland"
    if ($Arch -eq "amd64") { $OutDir = Join-Path $ws "out\userland-amd64" }
}
New-Item -ItemType Directory -Force -Path $OutDir | Out-Null

if ($Arch -eq "amd64") {
    if (!(Test-Path $CLANG)) { throw "clang not found: $CLANG" }
    if (!(Test-Path $LLD))   { throw "ld.lld not found: $LLD" }
    $cflags = @(
        "--target=x86_64-linux-gnu", "-m64", "-O2",
        "-ffreestanding", "-fno-pie", "-fno-pic",
        "-fno-stack-protector", "-fno-asynchronous-unwind-tables",
        "-fno-unwind-tables", "-nostdlib", "-nostdinc"
    )
} else {
    $cflags = @(
        "-m32", "-O2", "-ffreestanding", "-fno-pie", "-fno-pic",
        "-fno-stack-protector", "-fno-asynchronous-unwind-tables",
        "-fno-unwind-tables", "-nostdlib", "-nostdinc",
        "-march=i386", "-mno-sse", "-mno-sse2", "-mno-mmx", "-mno-avx",
        "-mpreferred-stack-boundary=2",
        "-B", $ccb
    )
}

function Build-UserElf([string]$src, [string]$name) {
    $obj = Join-Path $OutDir "$name.o"
    $pe  = Join-Path $OutDir "$name.pe"
    $elf = Join-Path $OutDir "$name.elf"
    & $GCC @cflags -c -o $obj $src
    if ($LASTEXITCODE) { throw "compile $src failed" }
    & $LD -m i386pe -Ttext 0x08048000 -e _start --subsystem console -o $pe $obj 2>$null
    if ($LASTEXITCODE) { throw "link $name failed" }
    & $OC -O elf32-i386 -R .idata -R .reloc $pe $elf
    if ($LASTEXITCODE) { throw "objcopy $name failed" }
    Write-Host "  $name.elf"
    return $elf
}

function Build-UserElf64([string]$src, [string]$name) {
    $obj = Join-Path $OutDir "$name.o"
    $elf = Join-Path $OutDir "$name.elf"
    & $CLANG @cflags -c -o $obj $src
    if ($LASTEXITCODE) { throw "compile $src failed" }
    & $LLD -m elf_x86_64 "-Ttext=0x08048000" -e _start -o $elf $obj
    if ($LASTEXITCODE) { throw "link $name failed" }
    Write-Host "  $name.elf"
    return $elf
}

if ($Arch -eq "amd64") {
    Write-Host "building userland ELF64"
    Build-UserElf64 (Join-Path $ws "libexec\hello.c") "hello" | Out-Null
    Build-UserElf64 (Join-Path $ws "libexec\init.c")  "init"  | Out-Null
    Build-UserElf64 (Join-Path $ws "libexec\sh.c")    "sh"    | Out-Null
} else {
    Write-Host "building userland ELF32"
    Build-UserElf (Join-Path $ws "libexec\hello.c") "hello" | Out-Null
    Build-UserElf (Join-Path $ws "libexec\init.c")  "init"  | Out-Null
    Build-UserElf (Join-Path $ws "libexec\sh.c")    "sh"    | Out-Null
}
Write-Host "done -> $OutDir"
