# mk_ksrc_jlfs.ps1 - build a JLFS image that carries the kernel source tree.
#
# Why not the ISO: build_iso.ps1 masters with "mkisofs -iso-level 1", which
# truncates names to 8.3 and drops anything deeper than 6 levels.  The kernel
# tree has 1128 files, 143 of them with a base name longer than 8 characters,
# and "/usr/src/sys" + 5 levels exceeds the depth limit - the guest would see
# mangled or missing sources.  The JLFS on the writable ATA disk keeps the real
# names, so the sources live there and the guest sees them under /mnt.
#
#   powershell -NoProfile -File tools\mk_ksrc_jlfs.ps1
#   powershell -NoProfile -File tools\mk_ksrc_jlfs.ps1 -Out build\ksrc.jlfs -Size 67108864 -Ipg 2048
#
# Geometry limits: the kernel JLFS driver keeps the cylinder-group bitmap in a
# fixed 17920-byte buffer (f_cg), so cgsize = ipg/8 + size/4096/8 must stay
# below that.  64 MiB with ipg 2048 gives 8512 bytes - plenty of room left for
# the build output (sources are about 7 MiB).
param(
    [string]$Out = "",
    [long]$Size = 67108864,
    [int]$Ipg = 2048,
    [string]$Src = "",
    [string]$Dest = "/usr/src/sys",
    # Extra files for the image, one "guestpath=hostpath" per entry, e.g.
    #   -Extra "/usr/src/build_kernel_guest.sh=build_kernel_guest.sh"
    # The guest-side build script is not part of kernel/, so it needs a way in.
    [string[]]$Extra = @(),
    # Same entries, one per line, for callers that reach this script through
    # "powershell -File": -File binds each parameter once, so a string[] cannot
    # be passed that way (comma-joined text arrives as one literal string).
    [string]$ExtraFile = "",
    # Extra whole trees, one "guestdir=hostdir" per line.  Same -File caveat as
    # -ExtraFile: a list file instead of a string[].
    [string]$TreeFile = ""
)

$ErrorActionPreference = "Stop"
$ws = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
if (!$Out) { $Out = Join-Path $ws "build\ksrc.jlfs" }
if (!$Src) { $Src = Join-Path $ws "kernel" }
$MKJLFS = Join-Path $ws "hdd\mkjlfs.ps1"

if (!(Test-Path $Src)) { throw "kernel source tree not found: $Src" }
if (!(Test-Path $MKJLFS)) { throw "mkjlfs.ps1 not found: $MKJLFS" }

$SrcRoot = (Resolve-Path $Src).Path.TrimEnd('\', '/')
if ($Dest.StartsWith('/')) { $Dest = $Dest.Substring(1) }

$spec = Join-Path ([IO.Path]::GetTempPath()) ("ksrc-spec-" + $PID + ".txt")
$lines = New-Object System.Collections.ArrayList
$bytes = [long]0

# One "dest=src" line per file.  kernel/ maps onto the image's /usr/src/sys,
# so kernel/sys/kern_exec.c becomes /usr/src/sys/sys/kern_exec.c.
#
# A single image often needs more than one tree (the SSCLI sources at /sscli
# plus the C89-converted copy at /sscli/pal-c89), so the walk is a function and
# -TreeFile adds further "guestdir=hostdir" lines to the same spec.
function Add-Tree {
    param([string]$GuestDir, [string]$HostDir)
    if (!(Test-Path -LiteralPath $HostDir)) { throw "tree not found: $HostDir" }
    $root = (Resolve-Path -LiteralPath $HostDir).Path.TrimEnd('\', '/')
    $gd = $GuestDir
    if ($gd.StartsWith('/')) { $gd = $gd.Substring(1) }
    $gd = $gd.TrimEnd('/')
    $count = 0
    Get-ChildItem -LiteralPath $root -Recurse -File -Force | Sort-Object FullName | ForEach-Object {
        $full = $_.FullName
        if ($full -match '\\legacy\\') { return }
        if ($full -match '\\\.git\\') { return }
        $rel = $full.Substring($root.Length).TrimStart('\', '/') -replace '\\', '/'
        $leaf = Split-Path $full -Leaf
        # vfs_namei() keeps one component in a VFS_NAMELEN (96) byte buffer, and
        # vfs_lookup_parent() splits the directory part into 128 bytes.  SSCLI 2.0
        # has 52-character file names and 98-character relative paths, both inside
        # those limits, so the same packer carries either tree.
        # 中文：vfs_namei() 每段名字放在 VFS_NAMELEN（96）字节缓冲里，vfs_lookup_parent()
        # 的目录部分放在 128 字节里。SSCLI 2.0 有 52 字符文件名与 98 字符相对路径，都在限内。
        # A handful of SSCLI tests/palsuite files exceed the guest VFS path
        # limit; skip them (they are not needed to build the runtime) instead
        # of failing the whole image.
        if ($leaf.Length -ge 95) { Write-Host ("  skip (name too long): " + $rel); return }
        if (($gd.Length + 1 + $rel.Length) -ge 120) { Write-Host ("  skip (path too long): " + $rel); return }
        $destPath = if ($gd) { '/' + $gd + '/' + $rel } else { '/' + $rel }
        [void]$lines.Add($destPath + '=' + $full)
        $script:bytes += $_.Length
        $count++
    }
    if ($count -eq 0) { throw "no files under $HostDir" }
    Write-Host ("  tree /{0}: {1} files" -f $gd, $count)
}

Add-Tree -GuestDir $Dest -HostDir $SrcRoot

if ($TreeFile) {
    if (!(Test-Path -LiteralPath $TreeFile)) { throw "tree list not found: $TreeFile" }
    foreach ($line in [IO.File]::ReadAllLines($TreeFile)) {
        $t = $line.Trim()
        if ($t -eq '' -or $t.StartsWith('#')) { continue }
        $ix = $t.IndexOf('=')
        if ($ix -lt 1) { throw "bad tree entry (want guestdir=hostdir): $t" }
        Add-Tree -GuestDir $t.Substring(0, $ix) -HostDir $t.Substring($ix + 1)
    }
}
if ($lines.Count -eq 0) { throw "no source files under $SrcRoot" }

# Extra files (guest build script etc.) ride along in the same image.
$extraEntries = @($Extra)
if ($ExtraFile) {
    if (!(Test-Path -LiteralPath $ExtraFile)) { throw "extra list not found: $ExtraFile" }
    $extraEntries += @([IO.File]::ReadAllLines($ExtraFile) |
        ForEach-Object { $_.Trim() } | Where-Object { $_ -ne '' -and -not $_.StartsWith('#') })
}
foreach ($e in $extraEntries) {
    if ($e -notmatch '^(/[^=]*)=(.+)$') { throw "bad -Extra entry (want /guest/path=host\path): $e" }
    $gd = $Matches[1]; $hs = $Matches[2]
    if (!(Test-Path -LiteralPath $hs)) { throw "extra file not found: $hs" }
    # A directory entry (e.g. /sscli/env/bin=...\env\bin from extra-sscli-fresh.txt)
    # is packed as a whole tree; a plain file stays a single entry.
    if ((Get-Item -LiteralPath $hs).PSIsContainer) {
        $gdt = $gd
        if ($gdt.StartsWith('/')) { $gdt = $gdt.Substring(1) }
        Add-Tree -GuestDir $gdt.TrimEnd('/') -HostDir $hs
        continue
    }
    $leaf = Split-Path $gd -Leaf
    if ($leaf.Length -ge 95) { throw "component too long for the guest: $gd" }
    if ($gd.Length -ge 120) { throw "path too long for the guest: $gd" }
    [void]$lines.Add($gd + '=' + (Resolve-Path -LiteralPath $hs).Path)
    $bytes += (Get-Item -LiteralPath $hs).Length
}

# mkjlfs.ps1 paints the native CG bitmap, so the guest mounts this read-write
# without the "rebuilding allocation bitmap" pass.
$rc = 2
try {
    [IO.File]::WriteAllText($spec, (($lines -join "`n") + "`n"),
        (New-Object System.Text.UTF8Encoding($false)))
    Write-Host ("packing {0} files ({1:N0} bytes) from {2} into {3}" -f `
        $lines.Count, $bytes, $SrcRoot, $Out)
    & powershell -NoProfile -ExecutionPolicy Bypass -File $MKJLFS `
        -o $Out -size $Size -ipg $Ipg --spec-file $spec
    $rc = $LASTEXITCODE
} finally {
    if (Test-Path $spec) { Remove-Item -LiteralPath $spec -Force -ErrorAction SilentlyContinue }
}
if ($rc -ne 0) { throw "mkjlfs.ps1 failed ($rc)" }

$free = $Size - $bytes
Write-Host ("image {0} ({1:N0} bytes), sources {2:N0} bytes, free for build output {3:N0} bytes" -f `
    $Out, (Get-Item -LiteralPath $Out).Length, $bytes, $free)
Write-Host ("in the guest: ls /mnt/{0}; the disk root is /mnt" -f $Dest)
exit 0
