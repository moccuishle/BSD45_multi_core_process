#
# Copyright (c) 2026 jialiang.  All rights reserved.
#

# test_mips.ps1 - boot the MIPS port under QEMU Malta and drive the monitor.
#
# The MIPS image is a little-endian ELF, so the machine is qemu-system-mipsel.
# -kernel does not jump on this QEMU build, the loader device does.  COM1 is
# exposed on TCP so the same pump/write logic as run_qemu_test.ps1 works
# without stdio redirection.
#
#   powershell tools/test_mips.ps1
#   make test-mips
param(
    [string]$Elf = "",
    [string[]]$Keys = @("help", "mem"),
    [int]$TimeoutSec = 60,
    [int]$SettleMs = 300,
    [int]$MemMB = 128
)

$ErrorActionPreference = "Stop"
if ($Keys.Count -eq 1 -and $Keys[0].Contains('|')) { $Keys = $Keys[0].Split('|') }
$ws = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
if (!$Elf) { $Elf = Join-Path $ws "build\bsd45-mips.elf" }
. (Join-Path $ws "tools-find.ps1")

function Get-QemuMipsel {
    $cands = @()
    if ($env:QEMU_MIPSEL) { $cands += $env:QEMU_MIPSEL }
    $msys = Find-Msys2Root
    if ($msys) {
        $cands += @(
            (Join-Path $msys "ucrt64\bin\qemu-system-mipsel.exe"),
            (Join-Path $msys "mingw64\bin\qemu-system-mipsel.exe")
        )
    }
    $cands += @(
        (Join-Path $env:ProgramFiles "qemu\qemu-system-mipsel.exe"),
        (Join-Path ${env:ProgramFiles(x86)} "qemu\qemu-system-mipsel.exe")
    )
    foreach ($c in $cands) {
        if ($c -and (Test-Path $c)) { return $c }
    }
    $cmd = Get-Command "qemu-system-mipsel.exe" -ErrorAction SilentlyContinue
    if ($cmd) { return $cmd.Source }
    return $null
}

$qemu = Get-QemuMipsel
if (!$qemu) { throw "qemu-system-mipsel.exe not found (set QEMU_MIPSEL)" }
if (!(Test-Path $Elf)) { throw "$Elf not found: run 'make arch=mips' first" }

function Get-FreeTcpPort {
    $l = [System.Net.Sockets.TcpListener]::new([System.Net.IPAddress]::Loopback, 0)
    $l.Start()
    $port = ([System.Net.IPEndPoint]$l.LocalEndpoint).Port
    $l.Stop()
    return $port
}
$SerialPort = Get-FreeTcpPort

$log = Join-Path $ws ("build\qemu-mips-" + $PID + ".log")
Remove-Item $log -Force -ErrorAction SilentlyContinue

$elfArg = ($Elf -replace "\\", "/")
$argList = @(
    "-M", "malta", "-cpu", "24Kc", "-m", "$MemMB",
    "-device", "loader,file=$elfArg,cpu-num=0",
    "-display", "none", "-no-reboot",
    "-serial", "tcp:127.0.0.1:$SerialPort,server=on,wait=on",
    "-monitor", "none"
)
Write-Host "mips: $qemu -M malta -cpu 24Kc -m $MemMB (loader)"
$p = Start-Process -FilePath $qemu -ArgumentList $argList -PassThru -WindowStyle Hidden
Start-Sleep -Milliseconds 400

$client = New-Object System.Net.Sockets.TcpClient
$deadline = (Get-Date).AddSeconds(10)
while ($true) {
    try { $client.Connect('127.0.0.1', $SerialPort); break }
    catch {
        if ((Get-Date) -gt $deadline) { throw "cannot connect to serial port: $($_.Exception.Message)" }
        Start-Sleep -Milliseconds 250
    }
}
$ns = $client.GetStream()
$ns.ReadTimeout = 500
$sb = New-Object System.Text.StringBuilder
$buf = New-Object byte[] 4096

function Pump([int]$ms) {
    $end = (Get-Date).AddMilliseconds($ms)
    while ((Get-Date) -lt $end) {
        try {
            if ($ns.DataAvailable) {
                $n = $ns.Read($buf, 0, $buf.Length)
                if ($n -gt 0) { [void]$sb.Append([Text.Encoding]::ASCII.GetString($buf, 0, $n)) }
            } else {
                Start-Sleep -Milliseconds 60
            }
        } catch { Start-Sleep -Milliseconds 60 }
    }
}

function Wait-Text([string]$text, [int]$ms) {
    $end = (Get-Date).AddMilliseconds($ms)
    while ((Get-Date) -lt $end) {
        Pump 150
        if ($sb.ToString().Contains($text)) { return $true }
    }
    return $false
}

try {
    if (-not (Wait-Text "bsd45>" ($TimeoutSec * 1000))) { throw "boot timeout: no monitor prompt" }
    Start-Sleep -Milliseconds $SettleMs
    foreach ($k in $Keys) {
        try {
            $bytes = [Text.Encoding]::ASCII.GetBytes($k + "`r")
            $ns.Write($bytes, 0, $bytes.Length)
            $ns.Flush()
        } catch {
            Write-Host "serial closed while sending: $k"
            break
        }
        Pump 120
        Start-Sleep -Milliseconds 400
    }
    Pump 1500
}
finally {
    try { $ns.Close(); $client.Close() } catch { }
    if (-not $p.HasExited) { $p.Kill() }
    Start-Sleep -Milliseconds 300
}

$text = $sb.ToString()
Set-Content -Path $log -Value $text -Encoding UTF8
Write-Output $text

$fails = 0
function Check([string]$name, [string]$needle) {
    if ($text.Contains($needle)) {
        Write-Host ("  ok   {0}: {1}" -f $name, $needle) -ForegroundColor Green
    } else {
        Write-Host ("  FAIL {0}: missing {1}" -f $name, $needle) -ForegroundColor Red
        $script:fails++
    }
}

Write-Host "mips: monitor boot + help/mem"
Check "banner"  "BSD/386 monitor"
Check "help"    "vstress"
Check "mem"     "Maxmem"
Check "physmem" "physmem"
Check "avail"   "avail"
if ($text -match 'EXC epc=') {
    Write-Host "  FAIL mips trap: EXC epc=" -ForegroundColor Red
    $fails++
}
if ($text -match 'kernel TRAP') {
    Write-Host "  FAIL kernel TRAP" -ForegroundColor Red
    $fails++
}

if ($fails) {
    Write-Host "`nmips monitor: FAILED ($fails)  log: $log" -ForegroundColor Red
    exit 1
}
Write-Host "`nmips monitor: PASSED  log: $log" -ForegroundColor Green
exit 0
