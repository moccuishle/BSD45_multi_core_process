# build_iso.ps1 - build the El Torito boot image and the BSD45-ELF-x86 ISO
param(
    [string]$Kernel = "",
    [string]$OutIso = "",
    # 0 = arch default: i386 70000 (after the 64 MiB JLFS image plus the
    # staged /usr source + compiler tree, which together push the ISO payload
    # past the old 65536 mark: "ISO already larger than kernel LBA"), amd64
    # 8192 (the ISO carries no JLFS/userland yet).
    # 中文：i386 的原默认 65536 扇区已经装不下现在的 ISO 负载（64 MiB JLFS +
    # 铺进 /usr 的源码与编译器树），打包会直接抛 "ISO already larger than
    # kernel LBA"，所以默认值上调到 70000；实际扇区号会写进 BSD45.KBT，
    # stage1/stage2 按它找内核，改这里不用同步改引导代码。
    [int]$KernelLba = 0,
    # S532: amd64 is bootable from Windows too.  Its stage2 is ELF64 and is
    # assembled/ linked with the MSYS2 clang + lld instead of mingw ld.
    [ValidateSet("i386", "amd64")]
    [string]$Arch = "i386"
)

$ErrorActionPreference = "Continue"
if ($KernelLba -eq 0) {
    if ($Arch -eq "amd64") { $KernelLba = 8192 } else { $KernelLba = 70000 }
}
$ws  = Split-Path -Parent $MyInvocation.MyCommand.Path
$bld = Join-Path $ws "build"
$boot= Join-Path $ws "boot"
$out = Join-Path $ws "out"
. (Join-Path $ws "tools-find.ps1")
$bin = Get-MingwBin
$ccb  = Get-CcBinArg $bin
$GCC = "$bin\gcc.exe"; $LD = "$bin\ld.exe"; $OC = "$bin\objcopy.exe"
# 64-bit helpers for the amd64 stage 2 (mingw32 binutils here is elf32-only).
$UCBIN = "C:\msys64\ucrt64\bin"
$CLANG = Join-Path $UCBIN "clang.exe"
$LLD   = Join-Path $UCBIN "ld.lld.exe"
$OC64  = Join-Path $UCBIN "objcopy.exe"
$MKISO = Get-Mkisofs
$isodir = Join-Path $bld "isodir"
if (!$Kernel) {
    if ($Arch -eq "amd64") { $Kernel = Join-Path $bld "bsd45-amd64.elf" }
    else {
        $stripped = Join-Path $ws "out\BSD45.ELF"
        if (Test-Path $stripped) { $Kernel = $stripped }
        else { $Kernel = Join-Path $bld "bsd45.elf" }
    }
}
if (!$OutIso) {
    if ($Arch -eq "amd64") { $OutIso = Join-Path $out "BSD45-ELF-amd64.iso" }
    else { $OutIso = Join-Path $out "BSD45-ELF-x86.iso" }
}
New-Item -ItemType Directory -Force -Path $out | Out-Null
# Move the stale staging tree aside instead of deleting it.  This is
# equivalent for a fresh build and also works in sandboxes that restrict
# bulk Remove-Item.
if (Test-Path $isodir) {
    $stale = "$isodir.stale.$([int][double]::Parse((Get-Date -UFormat %s)))"
    try { Move-Item $isodir $stale -Force -ErrorAction Stop }
    catch { Remove-Item $isodir -Recurse -Force -ErrorAction SilentlyContinue }
}
New-Item -ItemType Directory -Force -Path $isodir | Out-Null

function Build-Stage([string]$src, [string]$text, [string]$name, [string]$entry = "_start") {
    $o = "$bld\$name.o"
    $pe = "$bld\$name.pe"
    $raw = "$bld\$name.bin"
    # If the assembler/linker are unavailable (e.g. an environment that
    # blocks the compiler's child processes) reuse the already linked PE as
    # long as it is newer than the source - it only takes objcopy to produce
    # the flat binary.
    $reuse = (Test-Path $pe) -and ((Get-Item $pe).LastWriteTime -gt (Get-Item $src).LastWriteTime)
    if (-not $reuse) {
        & $GCC -B $ccb -m32 -c -x assembler-with-cpp -o $o $src
        if ($LASTEXITCODE) { throw "assemble $name failed" }
        & $LD -m i386pe -Ttext $text -e $entry --subsystem console -o $pe $o 2>$null
        if ($LASTEXITCODE) { throw "link $name failed" }
    } else {
        Write-Host "reusing $pe (source unchanged)"
    }
    & $OC -O binary --only-section=.text $pe $raw
    if ($LASTEXITCODE) { throw "objcopy $name failed" }
    return $raw
}

# amd64 stage 2 is ELF64 (.code64); the mingw32 binutils above cannot emit it.
function Build-Stage64([string]$src, [string]$text, [string]$name, [string]$entry) {
    $o = "$bld\$name.o"
    $elf = "$bld\$name.elf"
    $raw = "$bld\$name.bin"
    & $CLANG --target=x86_64-linux-gnu -c -x assembler-with-cpp -o $o $src
    if ($LASTEXITCODE) { throw "assemble $name failed" }
    # ld.lld on this host defaults to the COFF flavor; -m selects ELF64 and
    # --image-base keeps its PE default (0x200000) from rejecting 0x90000.
    & $LLD -m elf_x86_64 --image-base=0x0 "-Ttext=$text" -e $entry -o $elf $o
    if ($LASTEXITCODE) { throw "link $name failed" }
    & $OC64 -O binary --only-section=.text $elf $raw
    if ($LASTEXITCODE) { throw "objcopy $name failed" }
    return $raw
}

$s1 = Build-Stage "$boot\$Arch\stage1.s" "0x7C00" "stage1-$Arch"
if ($Arch -eq "amd64") {
    $s2 = Build-Stage64 "$boot\amd64\stage2.s" "0x90000" "stage2-amd64" "_start64"
} else {
    $s2 = Build-Stage "$boot\i386\stage2.s" "0x90000" "stage2-i386" "_start32"
}

$b1 = [IO.File]::ReadAllBytes($s1)
$b2 = [IO.File]::ReadAllBytes($s2)
if ($b1.Length -ne 512) { throw "stage1 must be 512 bytes, got $($b1.Length)" }
Write-Host ("stage1 {0} bytes, stage2 {1} bytes" -f $b1.Length, $b2.Length)

# boot image = stage1 || stage2, padded to 8 virtual sectors (4 KiB)
$img = New-Object byte[] 4096
[Array]::Copy($b1, 0, $img, 0, 512)
[Array]::Copy($b2, 0, $img, 512, $b2.Length)

# patch the manifest: "BDMF" lba bytes stage2size
$magic = [byte[]](0x42, 0x44, 0x4D, 0x46)
$off = -1
for ($i = 0; $i -le 512 - 16; $i++) {
    if ($img[$i] -eq 0x42 -and $img[$i+1] -eq 0x44 -and $img[$i+2] -eq 0x4D -and $img[$i+3] -eq 0x46) { $off = $i; break }
}
if ($off -lt 0) { throw "manifest magic not found" }
[BitConverter]::GetBytes([uint32]$KernelLba).CopyTo($img, $off + 4)
[BitConverter]::GetBytes([uint32](Get-Item $Kernel).Length).CopyTo($img, $off + 8)
[BitConverter]::GetBytes([uint32]$b2.Length).CopyTo($img, $off + 12)
[IO.File]::WriteAllBytes("$bld\boot.img", $img)

Copy-Item $Kernel "$isodir\BSD45.ELF" -Force

# S4: the userland programs live on the ISO9660 volume, not in the kernel.
# S533/A4: amd64 takes the ELF64 build tree instead of the i386 one.
# 中文：amd64 从 out\userland-amd64 取 ELF64 用户态。
New-Item -ItemType Directory -Force -Path "$isodir\bin", "$isodir\sbin" | Out-Null
$ud = Join-Path $ws "out\userland"
if ($Arch -eq "amd64") { $ud = Join-Path $ws "out\userland-amd64" }
$sh = Join-Path $ud "sh.elf"
$init = Join-Path $ud "init.elf"
$hello = Join-Path $ud "hello.elf"
$test = Join-Path $ud "test.elf"
if (Test-Path $sh)    { Copy-Item $sh    "$isodir\bin\SH.ELF"   -Force }
if (Test-Path $init)  { Copy-Item $init  "$isodir\sbin\INIT.ELF" -Force }
if (Test-Path $hello) { Copy-Item $hello "$isodir\HELLO.ELF"    -Force }
if (Test-Path $test)  { Copy-Item $test  "$isodir\TEST.ELF"     -Force }
# Missing /test is not cosmetic: the kernel monitor's `test` command loads it,
# and S5 (fork/vfork/wait4), S6 (tty), S10.1 and S10.2 (signals) all read its
# output.  A userland tree that has sh.elf but no test.elf means the build order
# skipped it (build_sh.ps1 -Target sh builds it since S574), so fail loudly here
# instead of shipping an ISO whose acceptance suites die on "no image for /test".
# 中文：缺 /test 不是小事——monitor 的 `test` 命令要加载它，S5/S6/S10.1/S10.2
# 都读它的输出。userland 目录有 sh.elf 却没有 test.elf，说明构建顺序漏了它
# （S574 起 `-Target sh` 会一并产出），这里必须报错，不能默默出一个让四个
# 套件都停在 "no image for /test" 的 ISO。
if ($Arch -eq "i386" -and (Test-Path $sh) -and !(Test-Path $test)) {
    throw ("missing {0}: build_sh.ps1 -Target sh now builds it; rerun that step before build_iso.ps1" -f $test)
}
# S533/A4: real ELF64 /test comes from out\userland-amd64.  The A3 hello64
# smoke image is only a fallback when that tree has not been built yet.
# 中文：/test 取自 out\userland-amd64；该目录未构建时才退回 A3 的 hello64 冒烟镜像。
if ($Arch -eq "amd64" -and !(Test-Path $test)) {
    $t64o = "$bld\hello64.o"
    $t64 = "$bld\hello64.elf"
    & $CLANG --target=x86_64-linux-gnu -c -x assembler-with-cpp -o $t64o (Join-Path $ws "libexec\hello64.s")
    if ($LASTEXITCODE) { throw "assemble hello64 failed" }
    & $LLD -m elf_x86_64 "-Ttext=0x08048000" -e _start -o $t64 $t64o
    if ($LASTEXITCODE) { throw "link hello64 failed" }
    Copy-Item $t64 "$isodir\TEST.ELF" -Force
}
$ls = Join-Path $ud "ls.elf"
if (Test-Path $ls)    { Copy-Item $ls    "$isodir\bin\LS.ELF"     -Force }
$mkdir = Join-Path $ud "mkdir.elf"
if (Test-Path $mkdir) { Copy-Item $mkdir "$isodir\bin\MKDIR.ELF" -Force }
$rmdirb = Join-Path $ud "rmdir.elf"
if (Test-Path $rmdirb) { Copy-Item $rmdirb "$isodir\bin\RMDIR.ELF" -Force }
$cat = Join-Path $ud "cat.elf"
if (Test-Path $cat)   { Copy-Item $cat   "$isodir\bin\CAT.ELF"    -Force }
$echo = Join-Path $ud "echo.elf"
if (Test-Path $echo)  { Copy-Item $echo  "$isodir\bin\ECHO.ELF"  -Force }
$kill = Join-Path $ud "kill.elf"
if (Test-Path $kill)  { Copy-Item $kill  "$isodir\bin\KILL.ELF"  -Force }
$sleep = Join-Path $ud "sleep.elf"
if (Test-Path $sleep) { Copy-Item $sleep "$isodir\bin\SLEEP.ELF" -Force }
$rmb = Join-Path $ud "rm.elf"
if (Test-Path $rmb)   { Copy-Item $rmb   "$isodir\bin\RM.ELF"    -Force }
$cpb = Join-Path $ud "cp.elf"
if (Test-Path $cpb)   { Copy-Item $cpb   "$isodir\bin\CP.ELF"    -Force }
$mvb = Join-Path $ud "mv.elf"
if (Test-Path $mvb)   { Copy-Item $mvb   "$isodir\bin\MV.ELF"    -Force }
$wcb = Join-Path $ud "wc.elf"
if (Test-Path $wcb)   { Copy-Item $wcb   "$isodir\bin\WC.ELF"    -Force }
$grepb = Join-Path $ud "grep.elf"
if (Test-Path $grepb) { Copy-Item $grepb "$isodir\bin\GREP.ELF"  -Force }
# S577: POSIX text tools subset ported from 4.4BSD-Lite2 / 4.3BSD-Reno for
# gdb-4.7's Makefiles (sed/awk/regex-grep/sort/uniq).  Built by
# build_bsdtools_posix.ps1; bare names resolve via isofs upper+".ELF".
$sedb = Join-Path $ud "sed.elf"
if (Test-Path $sedb)  { Copy-Item $sedb  "$isodir\bin\SED.ELF"   -Force }
$awkb = Join-Path $ud "awk.elf"
if (Test-Path $awkb)  { Copy-Item $awkb  "$isodir\bin\AWK.ELF"   -Force }
$sortb = Join-Path $ud "sort.elf"
if (Test-Path $sortb) { Copy-Item $sortb "$isodir\bin\SORT.ELF"  -Force }
$uniqb = Join-Path $ud "uniq.elf"
if (Test-Path $uniqb) { Copy-Item $uniqb "$isodir\bin\UNIQ.ELF"  -Force }
$headb = Join-Path $ud "head.elf"
if (Test-Path $headb) { Copy-Item $headb "$isodir\bin\HEAD.ELF"  -Force }
$tailb = Join-Path $ud "tail.elf"
if (Test-Path $tailb) { Copy-Item $tailb "$isodir\bin\TAIL.ELF"  -Force }
$dfb = Join-Path $ud "df.elf"
if (Test-Path $dfb) { Copy-Item $dfb "$isodir\bin\DF.ELF"  -Force }
$mntb = Join-Path $ud "mount.elf"
if (Test-Path $mntb) { Copy-Item $mntb "$isodir\bin\MOUNT.ELF" -Force }
$psb = Join-Path $ud "ps.elf"
if (Test-Path $psb) { Copy-Item $psb "$isodir\bin\PS.ELF" -Force }
$unb = Join-Path $ud "uname.elf"
if (Test-Path $unb) { Copy-Item $unb "$isodir\bin\UNAME.ELF" -Force }
# S575: runtime switch for kernel KDEBUG prints.
$kdb = Join-Path $ud "kdebug.elf"
if (Test-Path $kdb) { Copy-Item $kdb "$isodir\bin\KDEBUG.ELF" -Force }
$trb = Join-Path $ud "true.elf"
if (Test-Path $trb) { Copy-Item $trb "$isodir\bin\TRUE.ELF" -Force }
$flb = Join-Path $ud "false.elf"
if (Test-Path $flb) { Copy-Item $flb "$isodir\bin\FALSE.ELF" -Force }
$dtb = Join-Path $ud "date.elf"
if (Test-Path $dtb) { Copy-Item $dtb "$isodir\bin\DATE.ELF" -Force }
# S551: 4.4BSD-Lite2 yacc and flex, built against the ported libc subset.
# 中文：用移植后的 libc 子集编出的 4.4BSD-Lite2 yacc / flex。
$ycb = Join-Path $ud "yacc.elf"
if (Test-Path $ycb) { Copy-Item $ycb "$isodir\bin\YACC.ELF" -Force }
$fxb = Join-Path $ud "flex.elf"
if (Test-Path $fxb) { Copy-Item $fxb "$isodir\bin\FLEX.ELF" -Force }
# S552: pcc ccom.i386, the modified i386 backend, built against the libc subset.
# 中文：改造后的 pcc i386 后端 ccom，同样用移植后的 libc 子集编成 ELF32。
$ccb2 = Join-Path $ud "ccom.elf"
if (Test-Path $ccb2) { Copy-Item $ccb2 "$isodir\bin\CCOM.ELF" -Force }
$vsb = Join-Path $ud "vmstat.elf"
if (Test-Path $vsb) { Copy-Item $vsb "$isodir\bin\VMSTAT.ELF" -Force }
# S566: guest-side mkfs for JLFS (/dev/wd0c).  ISO9660 level 1 allows a
# three-character extension, so the live ISO carries /bin/mkfs.jlf; the JLFS
# rootfs (make_rootfs_jlfs.ps1, fed from out\userland) keeps the full name
# /bin/mkfs.jlfs on an installed disk.
# 中文：客机内建 JLFS 的 mkfs.jlfs（写 /dev/wd0c）。ISO9660 level 1 的扩展名
# 只有三个字符，所以运行盘里这个名字是 /bin/mkfs.jlf；装到硬盘的 JLFS
# rootfs（由 out\userland 打包）保留完整名 /bin/mkfs.jlfs。
$mkfsb = Join-Path $ud "mkfs.jlfs.elf"
if (Test-Path $mkfsb) { Copy-Item $mkfsb "$isodir\bin\MKFS.JLF" -Force }
$sub = Join-Path $ud "subtest.elf"
if (Test-Path $sub) { Copy-Item $sub "$isodir\bin\SUBTEST.ELF" -Force }
$netb = Join-Path $ud "nettest.elf"
if (Test-Path $netb) { Copy-Item $netb "$isodir\bin\NETTEST.ELF" -Force }
$netb = Join-Path $ud "netstress.elf"
if (Test-Path $netb) { Copy-Item $netb "$isodir\bin\NETSTR.ELF" -Force }
$netb2 = Join-Path $ud "nettest2.elf"
if (Test-Path $netb2) { Copy-Item $netb2 "$isodir\bin\NETST2.ELF" -Force }
$netb3 = Join-Path $ud "nettest3.elf"
if (Test-Path $netb3) { Copy-Item $netb3 "$isodir\bin\NETST3.ELF" -Force }
$mmb = Join-Path $ud "mmaptest.elf"
if (Test-Path $mmb) { Copy-Item $mmb "$isodir\bin\MMAPTEST.ELF" -Force }
$vlb = Join-Path $ud "vmlife.elf"
if (Test-Path $vlb) { Copy-Item $vlb "$isodir\bin\VMLIFE.ELF" -Force }
$pgb = Join-Path $ud "pglife.elf"
if (Test-Path $pgb) { Copy-Item $pgb "$isodir\bin\PGLIFE.ELF" -Force }
$ppb = Join-Path $ud "pthpreempt.elf"
if (Test-Path $ppb) { Copy-Item $ppb "$isodir\bin\PTHPRE.ELF" -Force }
$stb = Join-Path $ud "schedtest.elf"
if (Test-Path $stb) { Copy-Item $stb "$isodir\bin\SCHEDTEST.ELF" -Force }
$ptb = Join-Path $ud "pthread.elf"
if (Test-Path $ptb) { Copy-Item $ptb "$isodir\bin\PTHREAD.ELF" -Force }
# S425: main-thread-exits-first regression
$pmb = Join-Path $ud "pthmain.elf"
if (Test-Path $pmb) { Copy-Item $pmb "$isodir\bin\PTHMAIN.ELF" -Force }
$atb = Join-Path $ud "aiotest.elf"
if (Test-Path $atb) { Copy-Item $atb "$isodir\bin\AIOTEST.ELF" -Force }
$urb = Join-Path $ud "uring.elf"
if (Test-Path $urb) { Copy-Item $urb "$isodir\bin\uring.ELF" -Force }
foreach ($pair in @(
    @("spin", "SPIN"), @("cowtest", "COWTEST"), @("crash", "CRASH"),
    @("badptr", "BADPTR"), @("ipctest", "IPCTEST"),
    @("proctest", "PROCTEST"),
    @("rdstress", "RDSTRESS"), @("fdbench", "FDBENCH"),
    @("cpubench", "CPUBENCH"))) {
    $srcf = Join-Path $ws ("out\userland\{0}.elf" -f $pair[0])
    if (Test-Path $srcf) { Copy-Item $srcf ("$isodir\bin\{0}.ELF" -f $pair[1]) -Force }
}
# S544: build the i386 JLFS *rootfs* image that the in-guest `install`
# command writes to the virtual disk.  Its content is the rootfs_overlay
# hierarchy (bin core etc home include sbin tmp usr ...), /bin filled with
# every libexec program and /sbin carrying init plus the kernel itself.
# The old make_install_jlfs.ps1 packed a hard-coded 24-entry probe list.
# 中文：安装镜像改成真正的 rootfs：目录层级取自 rootfs_overlay，/bin 是全部
# 用户态程序，/sbin 放 init 与内核本体。旧脚本只打 24 项探针清单。
if ($Arch -eq "i386") {
    $jlfsImg = Join-Path $ws "hdd\BSD45.ROOTFS.JLFS"
    & powershell -NoProfile -ExecutionPolicy Bypass -File (Join-Path $ws "hdd\make_rootfs_jlfs.ps1") $jlfsImg
    if ($LASTEXITCODE -ne 0) { throw "make_rootfs_jlfs.ps1 failed" }
    if (Test-Path $jlfsImg) {
        Copy-Item $jlfsImg "$isodir\BSD45.JLFS" -Force
        Write-Host ("BSD45.JLFS (rootfs): {0:N0} bytes" -f (Get-Item $jlfsImg).Length)
        # S545: 内核启动区间（/sbin/bsd45.elf 的连续数据块），install 写进 MBR。
        $kbt = [IO.Path]::ChangeExtension($jlfsImg, '.KBT')
        if (!(Test-Path $kbt)) { throw "missing $kbt (kernel boot extent)" }
        Copy-Item $kbt "$isodir\BSD45.KBT" -Force
        Write-Host ("BSD45.KBT: {0}" -f (Get-Content $kbt -Raw).Trim())
    }
}

Copy-Item "$bld\boot.img" "$isodir\boot.img" -Force
# rootfs_overlay/ is copied on top of the ISO root: /etc/profile,
# /README.TXT and the empty bin/sbin/tmp skeleton.
$ovl = Join-Path $ws "rootfs_overlay"
if (Test-Path $ovl) {
    Get-ChildItem $ovl -Force | ForEach-Object {
        # .keep placeholders only keep empty dirs in git; never copy them into
        # the ISO.  Skipping here avoids a bulk-delete later (works in sandboxes
        # that restrict Remove-Item).
        if ($_.Name -eq ".keep") { return }
        if ($_.PSIsContainer) {
            # S574: merge the directory's contents instead of copying the
            # directory itself.  /bin and /sbin already exist by now (they were
            # filled with SH.ELF & friends above), and Copy-Item of a directory
            # whose destination exists creates a nested copy - that is how
            # rootfs_overlay/bin/make ended up at /bin/bin/make and never became
            # runnable in the guest.
            # 中文：这里要把目录内容合并进去，不能复制目录本身。/bin、/sbin 此时
            # 已经存在，Copy-Item 会把目录复制成嵌套的 /bin/bin，make 就是这样
            # 掉进 /bin/bin 里、客机里找不到的。
            $dst = Join-Path $isodir $_.Name
            if (!(Test-Path $dst)) { New-Item -ItemType Directory -Force -Path $dst | Out-Null }
            # usr/edg30 (EDG 3.0 sources, 16 MB) and usr/C++ 3.0.3 (cfront reference
            # tree) are repository material, not runtime content: the guest reads
            # EDG from the JLFS data disk at /mnt/edg30.  Letting them into the ISO
            # pushed it past the kernel LBA limit (135,571,456 > 134,217,728).
            # 中文：usr/edg30 只是仓库资料，客机从数据盘读它，
            # 不进 ISO —— 否则 ISO 会顶穿 kernel LBA 上限。
            $skipSub = @()
            if ($_.Name -eq "usr") { $skipSub = @("edg30", "shared-source-cli-2.0-master", "gdb-4.7.LBL", "src") }
            Get-ChildItem $_.FullName -Force | ForEach-Object {
                if ($_.Name -eq ".keep") { return }
                if ($skipSub -contains $_.Name) { return }
                Copy-Item $_.FullName $dst -Recurse -Force
            }
            # nested .keep placeholders: rename in place (empty files, harmless
            # but keep them out of the ISO name space) without deleting.
            Get-ChildItem $dst -Recurse -Filter ".keep" -Force -ErrorAction SilentlyContinue |
                ForEach-Object { Rename-Item $_.FullName ".keep.skip" -Force -ErrorAction SilentlyContinue }
        } else {
            Copy-Item $_.FullName "$isodir\$($_.Name)" -Force
        }
    }
}
# S574: the guest needs headers to compile anything non-trivial (make, the
# SSCLI port).  The libc header tree is staged straight into the ISO root so
# the repository keeps a single copy of the 4.4BSD sources.
# 中文：客机要编真程序就得有头文件，这里把 libc 的头文件树直接铺进 ISO 根目录。
$ginc = Join-Path $isodir "usr\include"
& powershell -NoProfile -ExecutionPolicy Bypass -File (Join-Path $ws "tools\stage_guest_headers.ps1") -Dest $ginc -Arch $Arch
if ($LASTEXITCODE -ne 0) { throw "stage_guest_headers.ps1 failed" }

# xorriso -o overwrites an existing ISO, so no pre-delete is needed.

$mkArgs = @()
$mkDir = $isodir
$mkOut = $OutIso
if ([IO.Path]::GetFileNameWithoutExtension($MKISO) -eq "xorriso") {
    $mkArgs += @("-as", "mkisofs")
    # MSYS2's /usr/bin/xorriso is a POSIX program: it understands "/c/..."
    # but not "C:\..." (it prepends the cwd and then fails to stat the source).
    # Native mkisofs.exe (VMware) is the other way round, so only convert when
    # we actually picked up the MSYS2 build.
    if ($MKISO -match '[\\/]usr[\\/]bin[\\/]') {
        $mkDir = $isodir -replace '\\', '/'
        $mkOut = $OutIso -replace '\\', '/'
        if ($mkDir -match '^([A-Za-z]):(.*)$') { $mkDir = '/' + $Matches[1].ToLower() + $Matches[2] }
        if ($mkOut -match '^([A-Za-z]):(.*)$') { $mkOut = '/' + $Matches[1].ToLower() + $Matches[2] }
    }
}
& $MKISO @mkArgs -quiet -iso-level 1 -V ("BSD45_ELF_" + $Arch.ToUpper()) -b boot.img -c boot.cat `
    -no-emul-boot -boot-load-size 8 -o $mkOut $mkDir
if ($LASTEXITCODE) { throw "mkisofs failed" }

# pad the ISO to the kernel LBA and append the ELF kernel there
$isoBytes = [IO.File]::ReadAllBytes($OutIso)
$target = [long]$KernelLba * 2048
if ($isoBytes.Length -gt $target) { throw "ISO already larger than kernel LBA ($($isoBytes.Length) > $target)" }
$kbytes = [IO.File]::ReadAllBytes($Kernel)
$fs = $null
try {
    $fs = [IO.File]::Open($OutIso, [IO.FileMode]::Append)
} catch {
    # VMware keeps the ISO open while a VM (or a powered-off tab) has it
    # mounted, so the kernel can never be appended.  Without this check the
    # build "succeeds" and the guest stops at "S2: bad ELF magic".
    # VMware 在虚拟机（或已关机的标签页）仍挂着 ISO 时会占住文件，内核根本
    # 追加不进去；没有这个检查的话构建看似成功，guest 停在 bad ELF magic。
    throw 'cannot append the kernel to the ISO: it is still open in VMware - close the BSD45 tab and rebuild'
}
$pad = New-Object byte[] ($target - $isoBytes.Length)
$fs.Write($pad, 0, $pad.Length)
$fs.Write($kbytes, 0, $kbytes.Length)
# CD sectors are 2048 bytes; stage1 reads whole sectors, so pad the last one.
$pad2 = (2048 - ($kbytes.Length % 2048)) % 2048
if ($pad2 -gt 0) {
    $fs.Write((New-Object byte[] $pad2), 0, $pad2)
}
$fs.Close()

# The kernel must really be in the image: stage 1 reads it from this LBA.
$final = (Get-Item $OutIso).Length
if ($final -lt ($target + $kbytes.Length)) {
    throw ('kernel injection failed: ' + $final + ' < ' + ($target + $kbytes.Length))
}

Write-Host ("ISO: {0} ({1:N0} bytes), kernel at LBA {2}" -f $OutIso, $final, $KernelLba)










