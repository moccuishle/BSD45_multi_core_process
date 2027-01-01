<#
.SYNOPSIS
    make_rootfs_jlfs.ps1 - 生成 i386 的 JLFS **rootfs** 安装镜像。

.DESCRIPTION
    make_install_jlfs.ps1 打的是硬编码的 24 项探针清单（/sbin/init、/bin/sh、
    /hello + 21 个工具），装到虚拟盘后只是一个扁平的小文件系统。
    本脚本打真正的 rootfs，镜像根由两层合并而成：

      1. rootfs_overlay/            目录层级原样成为 / 下的层级
                                    （bin core etc home include sbin tmp usr ...）
      2. out/userland/*.elf         每个 libexec 程序 -> /bin/<名字>
                                    init -> /sbin/init
      3. build/bsd45.elf            -> /sbin/bsd45.elf（内核本体副本；
                                    启动仍从裸 LBA 读，这份是 rootfs 成员，
                                    对应 Windows 把系统内核放在系统目录里的做法）

    目的地冲突时 overlay 层优先（与 make_rootfs_jlfs.sh 一致）。

    布局约定（hdd/mkdiskjlfs.*）：镜像固定 64 MiB 放在 LBA 0，JLFS 必须
    小于内核 LBA 262144（128 MiB）。

    只支持 i386：每个 ELF 载荷都校验 e_machine == EM_386，amd64/mips 的
    userland 混不进来。

    环境变量覆盖：
      ARCH                  必须是 i386（缺省）
      BSD45_OVERLAY         覆盖层目录（缺省 <ws>/rootfs_overlay）
      BSD45_USERLAND        ELF 程序目录（缺省 <ws>/out/userland）
      BSD45_KERNEL          内核 ELF（缺省 <ws>/build/bsd45.elf）
      BSD45_ROOTFS_SIZE     镜像字节数（缺省 67108864）
      BSD45_ROOTFS_IPG      每个柱面组 inode 数（缺省 4096）

.EXAMPLE
    powershell -NoProfile -ExecutionPolicy Bypass -File make_rootfs_jlfs.ps1 [output.img]
#>

$ErrorActionPreference = "Continue"
$HERE = Split-Path -Parent $MyInvocation.MyCommand.Definition
$WS   = Split-Path -Parent $HERE

$ARCH     = if ($env:ARCH) { $env:ARCH } else { 'i386' }
$OVERLAY  = if ($env:BSD45_OVERLAY)  { $env:BSD45_OVERLAY }  else { Join-Path $WS 'rootfs_overlay' }
$USERLAND = if ($env:BSD45_USERLAND) { $env:BSD45_USERLAND } else { Join-Path $WS 'out\userland' }
$KERNEL   = if ($env:BSD45_KERNEL) { $env:BSD45_KERNEL } elseif (Test-Path (Join-Path $WS 'out\BSD45.ELF')) { Join-Path $WS 'out\BSD45.ELF' } else { Join-Path $WS 'build\bsd45.elf' }
$OUT      = if ($args.Count -gt 0) { [string]$args[0] } else { Join-Path $HERE 'BSD45.ROOTFS.JLFS' }
$SIZE     = if ($env:BSD45_ROOTFS_SIZE) { [long]$env:BSD45_ROOTFS_SIZE } else { 67108864 }
$IPG      = if ($env:BSD45_ROOTFS_IPG)  { [int]$env:BSD45_ROOTFS_IPG }  else { 4096 }

if ($ARCH -ne 'i386') {
    [Console]::Error.WriteLine("make_rootfs_jlfs: ARCH=$ARCH unsupported; the rootfs image is i386-only")
    exit 2
}
foreach ($d in @($OVERLAY, $USERLAND)) {
    if (!(Test-Path $d)) {
        [Console]::Error.WriteLine("make_rootfs_jlfs: missing dir $d")
        exit 2
    }
}

# ---- ELF check: 7f 45 4c 46 | class 32 | LSB | e_machine @18 = 03 00 ------
function Test-I386Elf([string]$path) {
    $fs = [IO.File]::OpenRead($path)
    try {
        $hdr = New-Object byte[] 20
        $n = $fs.Read($hdr, 0, 20)
    } finally { $fs.Close() }
    if ($n -lt 20) { return $false }
    if ($hdr[0] -ne 0x7F -or $hdr[1] -ne 0x45 -or $hdr[2] -ne 0x4C -or $hdr[3] -ne 0x46) { return $false }
    if ($hdr[4] -ne 1 -or $hdr[5] -ne 1) { return $false }
    return ($hdr[18] -eq 0x03 -and $hdr[19] -eq 0x00)
}

$base = New-Object System.Collections.ArrayList   # @{ dest, src }
$over = New-Object System.Collections.ArrayList
$overHas = @{}
$taken   = @{}

function Add-Base([string]$dest, [string]$src) {
    if (!(Test-Path $src)) {
        [Console]::Error.WriteLine("make_rootfs_jlfs: WARNING missing $src")
        return $true
    }
    if (!(Test-I386Elf $src)) {
        [Console]::Error.WriteLine("make_rootfs_jlfs: $src is not an i386 ELF, refusing to pack it")
        return $false
    }
    if ($taken.ContainsKey($dest)) {
        [Console]::Error.WriteLine("make_rootfs_jlfs: duplicate $dest ($($taken[$dest]) vs $src)")
        return $false
    }
    $taken[$dest] = $src
    [void]$base.Add(@{ dest = $dest; src = $src })
    return $true
}

# ---- layer 2: userland ----------------------------------------------------
if (!(Add-Base '/sbin/init' (Join-Path $USERLAND 'init.elf'))) { exit 2 }
# /sbin 里放内核本体：启动仍从裸 LBA 读，这份副本是 rootfs 的成员，
# 对应 Windows 把系统内核放在系统目录里的做法。
if (!(Add-Base '/sbin/bsd45.elf' $KERNEL)) { exit 2 }

Get-ChildItem -LiteralPath $USERLAND -Filter '*.elf' -File -Force | Sort-Object Name | ForEach-Object {
    $b = [IO.Path]::GetFileNameWithoutExtension($_.Name)
    if ($b -eq 'init') { return }
    # S551: yacc/flex 的正式位置是 overlay 里的 /usr/bin，别在 /bin 再放一份副本。
    # S552: pcc 的 ccom 同理，正式位置是 /usr/bin/ccom。
    if ($b -eq 'yacc' -or $b -eq 'flex' -or $b -eq 'ccom') { return }
    if (!(Add-Base ("/bin/" + $b) $_.FullName)) { exit 2 }
}
# /hello 保留：monitor 的 `run /hello` 路径还引用它
if (!(Add-Base '/hello' (Join-Path $USERLAND 'hello.elf'))) { exit 2 }

# ---- layer 1: overlay -> /（后打包，冲突时覆盖 layer 2）-----------------
function Get-RelPath([string]$root, [string]$full) {
    return ($full.Substring($root.Length).TrimStart('\', '/') -replace '\\', '/')
}
$ovRoot = (Resolve-Path $OVERLAY).Path.TrimEnd('\', '/')
Get-ChildItem -LiteralPath $ovRoot -Recurse -File -Force | Sort-Object FullName | ForEach-Object {
    $rel = Get-RelPath $ovRoot $_.FullName
    if ($rel -match '(^|/)\.git/') { return }
    # usr/edg30 是 EDG 3.0 的源码库（16 MB，214 个文件）：它是工具链的源，不是
    # 运行态内容，客机里从 JLFS 数据盘挂到 /mnt/edg30 使用。塞进 64 MiB 的 rootfs
    # 会直接把 payload 顶穿（实测 71 MB > 64 MB），所以这里整棵跳过。
    if ($rel -match '^usr/edg30/') { return }
    # shared-source-cli-2.0-master (SSCLI 2.0 sources, 175 MB) is repository material:/n    # it cannot fit the 64 MiB rootfs and is delivered on its own JLFS data disk.
    if ($rel -match '^usr/shared-source-cli-2\.0-master/') { return }
    # usr/C++ 3.0.3 是 cfront 3.0.3 的参考源码树（已出局，见 docs/sscli-port.md），
    # 同样只作仓库资料。它在 ISO 里还会被 -iso-level 1 压成 8.3 并丢掉深层目录，
    # 留着只会白占 1 MB 把 rootfs 顶过 kernel LBA 上限。
    if ($rel -match '^usr/C\+\+ 3\.0\.3/') { return }
    # README.TXT 只属于 ISO 运行态说明，不是 rootfs 内容。
    if ($rel -ieq 'README.TXT') { return }
    $dest = '/' + $rel
    [void]$over.Add(@{ dest = $dest; src = $_.FullName })
    $overHas[$dest] = $true
}

# 空目录在 JLFS 里没有独立的目录项（mkjlfs 只为文件创建父目录），
# 所以给没有任何子项的目录放一个 .keep 占位（overlay 自己也是这么用的）。
$emptyTmp = $null
Get-ChildItem -LiteralPath $ovRoot -Recurse -Directory -Force | Sort-Object FullName | ForEach-Object {
    $rel = Get-RelPath $ovRoot $_.FullName
    if ($rel -match '(^|/)\.git(^|/)') { return }
    if (@(Get-ChildItem -LiteralPath $_.FullName -Force).Count -gt 0) { return }
    if ($null -eq $emptyTmp) {
        $emptyTmp = [IO.Path]::GetTempFileName()
        [IO.File]::WriteAllBytes($emptyTmp, (New-Object byte[] 0))
    }
    $dest = '/' + $rel + '/.keep'
    [void]$over.Add(@{ dest = $dest; src = $emptyTmp })
    $overHas[$dest] = $true
}

# ---- merge: overlay 优先 --------------------------------------------------
$specs = New-Object System.Collections.ArrayList
foreach ($e in $over) { [void]$specs.Add($e) }
foreach ($e in $base) {
    if ($overHas.ContainsKey($e.dest)) { continue }
    [void]$specs.Add($e)
}

$payload = [long]0
foreach ($e in $specs) {
    $sz = (Get-Item -LiteralPath $e.src).Length
    $payload += [long]([math]::Ceiling($sz / 4096.0) * 4096)
}
$reserve = [long](4 * 1024 * 1024)
if (($payload + $reserve) -gt $SIZE) {
    [Console]::Error.WriteLine("make_rootfs_jlfs: payload $payload + reserve $reserve exceeds image $SIZE")
    exit 2
}

$specPath = [IO.Path]::GetTempFileName()
# S545: 内核不再另存裸副本；启动区间由 mkjlfs 报告，install 写进 MBR 清单。
$kbtPath = [IO.Path]::ChangeExtension($OUT, '.KBT')
$rc = 2
try {
    $lines = @()
    foreach ($e in $specs) { $lines += ($e.dest + '=' + $e.src) }
    [IO.File]::WriteAllText($specPath, (($lines -join "`n") + "`n"),
        (New-Object System.Text.UTF8Encoding($false)))
    & powershell -NoProfile -ExecutionPolicy Bypass -File (Join-Path $HERE 'mkjlfs.ps1') `
        -o $OUT -size $SIZE -ipg $IPG --spec-file $specPath `
        --boot-info-dest '/sbin/bsd45.elf' --boot-info-out $kbtPath
    $rc = $LASTEXITCODE
} finally {
    if (Test-Path $specPath) { Remove-Item -LiteralPath $specPath -Force -ErrorAction SilentlyContinue }
    if ($emptyTmp -and (Test-Path $emptyTmp)) { Remove-Item -LiteralPath $emptyTmp -Force -ErrorAction SilentlyContinue }
}

if ($rc -eq 0) {
    Write-Host ("rootfs: {0} ({1:N0} bytes, {2} entries, payload {3:N0} bytes)" -f `
        $OUT, (Get-Item $OUT).Length, $specs.Count, $payload)
    Write-Host ("  layer2 userland: {0} programs -> /bin, /sbin/init, /sbin/bsd45.elf, /hello" -f $base.Count)
    Write-Host ("  layer1 overlay : {0} -> /" -f $OVERLAY)
    if (Test-Path $kbtPath) {
        Write-Host ("  boot extent    : {0} ({1})" -f $kbtPath, (Get-Content $kbtPath -Raw).Trim())
    }
}
exit $rc
