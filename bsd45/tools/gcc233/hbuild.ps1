<#
  bsd45/tools/gcc233/hbuild.ps1

  Host-side (mingw32) build harness for the 4.4BSD-Lite2 gcc-2.3.3 sources.

  源码树就是 rootfs_overlay\usr\gcc-2.3.3（guest rootfs 里的那一份，唯一
  真相）；本脚本把它同步到 build\gcc233 后原地构建（gcc 的 configure 是
  in-tree 的），产物 cc1.exe / cpp.exe 是**宿主 Windows PE**，只装进
  build\gcc233\dist，绝不放进 rootfs_overlay\usr\bin——那里必须是可以打进
  ISO 在 guest 里执行的 i386 ELF32。

  与原始 4.4BSD-Lite2 源码相比需要的宿主编译器适配（源码里已经带上）：
    - tree.c   build/build_nt/build_parse_node 多读一次 va_arg(code)（ANSI
               化残留），会把 tree 指针当 tree code，make_node 直接崩。
    - combine.c / genattrtab.c  K&R 空参数表前置声明与 ANSI 变参定义冲突。
    - win32compat.c  index/rindex/bcmp/bcopy/bzero/getwd/sbrk/environ/
               errno/sys_nerr/sys_errlist（mingw CRT 没有这些 BSD/POSIX 名字）。
    - -Istubinc  补 4.4BSD 的 machine/ansi.h、sys/resource.h。
    - -DNO_STAB_H  用 gcc 自带的 gstab.h 代替宿主 <stab.h>。
    - -DHAVE_VPRINTF  现代宿主有 vprintf，跳过 va_dcl 分支。

  说明：gcc 的驱动本身（gcc.c -> gcc.exe）依赖 fork/exec/wait 这一套
  POSIX 进程模型，mingw 的 CRT 没有，本脚本不构建它；编译链路按
  cpp.exe -> cc1.exe -> 汇编器 使用（与 4.x 的两段式一致）。

  Usage:  powershell -NoProfile -ExecutionPolicy Bypass -File hbuild.ps1
#>

$ErrorActionPreference = 'Stop'

$bsd45 = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)   # bsd45
$src   = Join-Path $bsd45 'rootfs_overlay\usr\gcc-2.3.3'
$bld   = Join-Path $bsd45 'build\gcc233'
$dst   = Join-Path $bsd45 'build\gcc233\dist'
$stage = Join-Path $PSScriptRoot 'stubinc'

if (-not (Test-Path (Join-Path $src 'toplev.c'))) { throw "no gcc-2.3.3 sources: $src" }
New-Item -ItemType Directory -Force -Path $bld | Out-Null
New-Item -ItemType Directory -Force -Path $dst | Out-Null

$env:PATH = "C:\msys64\mingw32\bin;C:\msys64\usr\bin;" + $env:PATH

# --------------------------------------------------------------- sync source
# 只同步源码（.c/.h/.y/.def/...）；构建产物（*.o *.exe Makefile config.h）
# 留在 build 目录里，重复运行是增量的。
# 源码树里本来就没有 .o/.exe，整棵覆盖即可。
# 但要跳过 configure 生成的那几个文件：4.4BSD-Lite2 的源码树自带 BSD make 用的
# Makefile（.if 语法）和 m68k-hp-bsd 的 config.h/config.status，覆盖回去会
# 把 configure 的产物顶掉，下一轮 make 直接 "missing separator"。
$generated = @('Makefile', 'makefile', 'config.h', 'hconfig.h', 'config.status',
               'tconfig.h', 'tm.h', 'md', 'aux-output.c', '.bsd45-configured')
foreach ($item in Get-ChildItem -LiteralPath $src -Force) {
    if ($generated -contains $item.Name) { continue }
    Copy-Item -LiteralPath $item.FullName -Destination $bld -Recurse -Force
}
if (-not (Test-Path (Join-Path $bld 'toplev.c'))) { throw "source copy failed: $bld" }

Copy-Item (Join-Path $stage '*') $bld -Recurse -Force
Write-Host ("gcc-2.3.3: sources synced from {0}" -f $src)

# ---------------------------------------------------------------- configure
$marker = Join-Path $bld '.bsd45-configured'
if (-not (Test-Path $marker)) {
    Push-Location $bld
    try {
        Write-Host 'configure --target=i386-bsd --host=i386-pc-bsd --build=i386-pc-bsd'
        & sh ./configure --target=i386-bsd --host=i386-pc-bsd --build=i386-pc-bsd `
            --prefix=/tmp/gcc233
        if ($LASTEXITCODE -ne 0) { throw "configure failed ($LASTEXITCODE)" }
        Set-Content -Path $marker -Value 'i386-bsd host build, see tools/gcc233/hbuild.ps1'
    } finally { Pop-Location }
}

# --------------------------------------------------------------- build rules
$cflags = '-g -O0 -w -std=gnu89 -Istubinc -DHAVE_VPRINTF -DNO_STAB_H'
$ldlibs = 'obstack.o win32compat.o'

Push-Location $bld
try {
    & gcc -c -O0 -w -std=gnu89 (Join-Path $PSScriptRoot 'win32compat.c') -o win32compat.o
    if ($LASTEXITCODE -ne 0) { throw 'win32compat.o failed' }

    Write-Host 'make cc1'
    & make CC=gcc "CFLAGS=$cflags" "LIBS=$ldlibs" cc1
    if ($LASTEXITCODE -ne 0) { throw "make cc1 failed ($LASTEXITCODE)" }

    Write-Host 'make cpp'
    & make CC=gcc "CFLAGS=$cflags" "LIBS=$ldlibs" cpp
    if ($LASTEXITCODE -ne 0) { throw "make cpp failed ($LASTEXITCODE)" }

    # ------------------------------------------------------------ smoke test
    $t = Join-Path $PSScriptRoot 'tests\test1.c'
    & .\cpp.exe $t -o test1.i
    if ($LASTEXITCODE -ne 0) { throw "cpp test1.c failed ($LASTEXITCODE)" }
    & .\cc1.exe test1.i -o test1.s
    if ($LASTEXITCODE -ne 0) { throw "cc1 test1.i failed ($LASTEXITCODE)" }
    if (-not (Select-String -Path test1.s -Pattern '^_main:' -Quiet)) {
        throw 'cc1 produced no _main in test1.s'
    }
    Write-Host ("smoke test: test1.s {0} lines" -f (Get-Content test1.s | Measure-Object -Line).Lines)
} finally { Pop-Location }

# ----------------------------------------------------------------- install
foreach ($exe in @('cc1.exe', 'cpp.exe')) {
    Copy-Item (Join-Path $bld $exe) (Join-Path $dst $exe) -Force
    Write-Host ("installed {0} -> {1}" -f $exe, (Join-Path $dst $exe))
}
Write-Host 'gcc-2.3.3 host build OK (cc1 + cpp)'
