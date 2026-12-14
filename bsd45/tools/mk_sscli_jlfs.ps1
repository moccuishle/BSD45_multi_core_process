# mk_sscli_jlfs.ps1 - pack the SSCLI 2.0 source tree into a writable JLFS image
# so the QEMU guest can build it with its own gcc + /bin/make.
#
# Why a disk image and not the CD: the ISO is mastered with "mkisofs
# -iso-level 1", which lowercases every name, truncates to 8.3 and drops
# anything deeper than 6 levels.  SSCLI 2.0 has 8266 files, 52-character file
# names and 98-character relative paths, so the ISO mangles the tree beyond
# use.  The JLFS image keeps the real names and is read-write, which is the
# point: the guest has no other persistent storage (live CD root is read-only,
# /tmp is tmpfs).
#
#   powershell -NoProfile -File tools\mk_sscli_jlfs.ps1
#   powershell -NoProfile -File tools\mk_sscli_jlfs.ps1 -Size 1073741824
#
# Then boot with the image as primary master:
#
#   powershell -NoProfile -File tools\boot_disk.ps1 -Hda build\sscli.jlfs
#
# Geometry: the kernel keeps the cylinder-group bitmap in a heap block sized by
# the geometry (see JLFS_CGMAX in kernel/fs/jlfs/jlfs.c), so 512 MiB with ipg
# 16384 is fine.  16384 inodes covers SSCLI's 8266 files plus the ~540
# directories and still leaves room for build output.
param(
    [string]$Src = "",
    [string]$Out = "",
    [long]$Size = 536870912,
    [int]$Ipg = 16384,
    [string]$Dest = "/sscli",
    # Extra "guestpath=hostpath" entries, e.g. a build driver script.
    [string[]]$Extra = @()
)
$ErrorActionPreference = "Stop"
$ws = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
if (!$Src) { $Src = Join-Path $ws "third_party\shared-source-cli-2.0" }
if (!$Out) { $Out = Join-Path $ws "build\sscli.jlfs" }
if (!(Test-Path -LiteralPath $Src)) {
    throw "SSCLI source tree not found: $Src (expected the shared-source-cli-2.0 checkout)"
}
$packer = Join-Path $ws "tools\mk_ksrc_jlfs.ps1"
$argv = @(
    "-NoProfile", "-ExecutionPolicy", "Bypass", "-File", $packer,
    "-Src", $Src, "-Dest", $Dest, "-Out", $Out,
    "-Size", "$Size", "-Ipg", "$Ipg"
)
foreach ($e in $Extra) { $argv += @("-Extra", $e) }
& powershell @argv
exit $LASTEXITCODE