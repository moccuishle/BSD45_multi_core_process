# run_edg30_guest.ps1 - boot BSD45 with the EDG source disk and build it inside.
#
# Split out of the shell one-liner because the keys contain spaces ("cd /mnt/edg30"),
# and cmd.exe mangles them.  A file keeps the argument array intact.
#
#   powershell -NoProfile -ExecutionPolicy Bypass -File tools\run_edg30_guest.ps1
#   powershell -NoProfile -ExecutionPolicy Bypass -File tools\run_edg30_guest.ps1 -Hda build\edg.jlfs -Log build\edg30-02.log

param(
    [string]$Hda = "",
    [string]$Log = "",
    [int]$CpuCount = 4,
    [int]$MemMB = 128,
    [string]$Done = "EDG30_LINK_DONE",
    [int]$DoneTimeoutMs = 1800000
)

$ErrorActionPreference = "Stop"
$ws = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
if (!$Hda) { $Hda = Join-Path $ws "build\edg.jlfs" }
if (!$Log) { $Log = Join-Path $ws "build\edg30-guest.log" }
if (!(Test-Path -LiteralPath $Hda)) { throw "disk image not found: $Hda" }

# Kept deliberately short: the guest tty loses the tail of a long burst, so
# "sh b.sh" once arrived as "sh".  "echo OK" first proves the line discipline is
# alive before the real command goes in.
$keys = @(
    "echo OK::800",
    "cd /mnt/edg30::800",
    "sh b::1200000",
    "echo ALLDONE::2000"
)

& (Join-Path $ws "tools\boot_disk.ps1") -Hda $Hda -Log $Log -Done $Done `
    -DoneTimeoutMs $DoneTimeoutMs -CpuCount $CpuCount -MemMB $MemMB -Keys $keys
exit $LASTEXITCODE