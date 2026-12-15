# boot_disk.ps1 - boot the BSD45 ISO, optionally with the writable JLFS data
# disk attached as primary master, then type a sequence of commands into the
# guest shell and dump the serial log.
#
# Why this exists: the live CD is the root and it is read-only (iso9660), and
# /tmp is tmpfs, so without a second disk the guest has nowhere to keep a
# source tree or build output.  The kernel probes the ATA master first and
# grafts a JLFS image on /mnt as the writable scratch area (see
# kernel/sys/glue.c and docs/guest-c-toolchain.md).
#
#   powershell -NoProfile -File tools\boot_disk.ps1 `
#       -Hda build\sscli.jlfs -Keys 'ls /mnt/sscli','cp /mnt/sscli/env.sh /mnt/x'
#
# Keys are "command::delay_ms"; the delay is the time to let that command run
# before the next one is typed (default 3000 ms).  The script starts from the
# firmware prompt: it waits for "bsd45>", starts "shell", waits for "#", then
# sends the keys in order.
param(
    [string]$Iso = "",
    [string]$Hda = "",
    [string[]]$Keys = @(),
    [int]$MemMB = 128,
    [int]$CpuCount = 4,
    [int]$BootTimeoutSec = 60,
    [string]$Log = "",
    [string]$Done = "",
    [int]$DoneTimeoutMs = 3600000,
    [int]$Tail = 60,
    [switch]$SmpOn
)
$ErrorActionPreference = "Stop"
$ws = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
if (!$Iso) { $Iso = Join-Path $ws "out\BSD45-ELF-x86.iso" }
if (!(Test-Path -LiteralPath $Iso)) { throw "ISO not found: $Iso" }
. (Join-Path $ws "tools-find.ps1")
$qemu = Get-Qemu
if (!$qemu) { throw "qemu-system-i386.exe not found" }

# A free port for the serial socket; QEMU cannot share one between runs.
$listener = [System.Net.Sockets.TcpListener]::new([System.Net.IPAddress]::Loopback, 0)
$listener.Start()
$port = ([System.Net.IPEndPoint]$listener.LocalEndpoint).Port
$listener.Stop()
if (!$Log) { $Log = Join-Path $ws ("build\boot-" + (Get-Date -Format "HHmmss") + ".log") }

$argList = @(
    "-cdrom", "`"$Iso`"", "-boot", "d", "-m", "$MemMB", "-smp", "$CpuCount",
    "-display", "none", "-no-reboot",
    "-serial", "tcp:127.0.0.1:$port,server=on,wait=on"
)
if ($Hda) {
    if (!(Test-Path -LiteralPath $Hda)) { throw "disk image not found: $Hda" }
    $hdaPath = (Resolve-Path -LiteralPath $Hda).Path
    # index 0 is primary master, which is the only drive the ATA driver probes;
    # index 2 (secondary master) is where -cdrom lands, so the two do not clash.
    $argList += @("-drive", "`"file=$hdaPath,format=raw,if=ide,index=0,media=disk,cache=writeback`"")
}

$proc = Start-Process -FilePath $qemu -ArgumentList $argList -PassThru -WindowStyle Hidden
$client = New-Object System.Net.Sockets.TcpClient
$deadline = (Get-Date).AddSeconds(10)
while ($true) {
    try { $client.Connect('127.0.0.1', $port); break }
    catch {
        if ((Get-Date) -gt $deadline) { throw "cannot connect to serial: $($_.Exception.Message)" }
        Start-Sleep -Milliseconds 250
    }
}
$stream = $client.GetStream()
$stream.ReadTimeout = 500
$sb = New-Object System.Text.StringBuilder
$buf = New-Object byte[] 8192

$script:LastFlush = Get-Date
function FlushLog {
    if (-not $Log) { return }
    try { Set-Content -LiteralPath $Log -Value $sb.ToString() -Encoding UTF8 } catch { }
    $script:LastFlush = Get-Date
}
function Pump([int]$ms) {
    $end = (Get-Date).AddMilliseconds($ms)
    while ((Get-Date) -lt $end) {
        try {
            if ($stream.DataAvailable) {
                $n = $stream.Read($buf, 0, $buf.Length)
                if ($n -gt 0) {
                    [void]$sb.Append([Text.Encoding]::ASCII.GetString($buf, 0, $n))
                    # Flush as we go so a long build can be watched from another
                    # process instead of only appearing when the VM exits.
                    if (((Get-Date) - $script:LastFlush).TotalSeconds -gt 2) { FlushLog }
                }
            } else { Start-Sleep -Milliseconds 40 }
        } catch { Start-Sleep -Milliseconds 40 }
    }
}
function WaitText([string]$t, [int]$ms) {
    $end = (Get-Date).AddMilliseconds($ms)
    while ((Get-Date) -lt $end) {
        Pump 120
        if ($sb.ToString().Contains($t)) { return $true }
    }
    return $false
}
function Send([string]$line) {
    # Pace one byte at a time.  Writing the whole line in one burst loses its
    # tail: the guest's serial driver services RX on a 100 Hz tick with a
    # 16-byte FIFO, so "cd /mnt/edg30" arrived as "cd /mn" and "sh b" as "sh".
    # 25 ms per byte is ~2.5 ticks, far below the FIFO depth, and costs well
    # under a second for the short commands we type.
    $bytes = [Text.Encoding]::ASCII.GetBytes($line + "`r")
    foreach ($b in $bytes) {
        $stream.Write([byte[]]@($b), 0, 1)
        $stream.Flush()
        Start-Sleep -Milliseconds 25
    }
}

$failure = ""
try {
    if (-not (WaitText "bsd45>" ($BootTimeoutSec * 1000))) { throw "boot timeout waiting for the firmware prompt" }
    Pump 500
    # The kernel boots single-CPU on purpose (smp_enabled defaults to 0, see
    # kernel/arch/i386/smp.c): QEMU with -smp N alone only gives the firmware
    # more CPUs, the APs stay parked until the monitor's `smpon` brings them
    # up.  `smpuser 1` then makes the APs schedule user processes too, which
    # is what lets make -j actually run recipes on the other cores.
    # 中文：内核默认单核启动（smp_enabled 默认 0）；-smp N 只是给固件更多核，
    # 必须在 monitor 提示符敲 `smpon` 把 AP 拉起来，再 `smpuser 1` 让 AP 也调度
    # 用户进程，make -j 才能用上别的核。
    if ($SmpOn) {
        Send "smpon"
        if (-not (WaitText "smpon:" 90000)) { throw "smpon did not answer" }
        Pump 500
        Send "smpuser 1"
        if (-not (WaitText "smpuser:" 10000)) { throw "smpuser did not answer" }
        Pump 300
    }
    Send "shell"
    if (-not (WaitText "# " 20000)) { throw "shell did not start" }
    Pump 300
    foreach ($k in $Keys) {
        $cmd = $k
        $delay = 3000
        $ix = $k.LastIndexOf("::")
        if ($ix -gt 0) {
            $cmd = $k.Substring(0, $ix)
            $delay = [int]$k.Substring($ix + 2)
        }
        Send $cmd
        Pump $delay
    }
    # -Done lets a long command (a whole build) end the run when it really ends
    # instead of burning the rest of a fixed delay.
    if ($Done) {
        if (-not (WaitText $Done $DoneTimeoutMs)) { throw "timeout waiting for `"$Done`"" }
        Pump 800
    }
    Pump 700
} catch {
    $failure = $_.Exception.Message
} finally {
    try { $stream.Close(); $client.Close() } catch { }
    if (-not $proc.HasExited) { $proc.Kill() }
    Start-Sleep -Milliseconds 300
}

$text = $sb.ToString()
Set-Content -Path $Log -Value $text -Encoding UTF8
if ($Tail -gt 0) {
    ($text -split "`r?`n" | Where-Object { $_ -ne "" } | Select-Object -Last $Tail) -join "`n"
}
Write-Output "LOG: $Log"
if ($failure) {
    Write-Output "FAILED: $failure"
    exit 1
}
exit 0