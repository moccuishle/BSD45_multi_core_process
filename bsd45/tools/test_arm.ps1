#
# Copyright (c) 2026 jialiang.  All rights reserved.
#

# test_arm.ps1 - boot the ARM port under QEMU virt and drive the monitor.
#
# The image is a little-endian ELF32 whose entry is the physical address
# (start_pa in boot/arm/kernel.ld), so the loader device is used instead of
# -kernel.  Serial is exposed on TCP so the same pump/write logic as the MIPS
# test works.
#
# Besides the monitor commands this checks the clock: the ARM port has no PIT,
# so "clock" must advance through the generic timer + GIC PPI 30.  Two samples
# two seconds apart prove the interrupt path, not just the counter variable.
#
#   powershell tools/test_arm.ps1
#   make test-arm
param(
    [string]$Elf = "",
    [int]$TimeoutSec = 60,
    [int]$MemMB = 128
)

$ErrorActionPreference = "Stop"
$ws = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
if (!$Elf) { $Elf = Join-Path $ws "build\bsd45-arm.elf" }
. (Join-Path $ws "tools-find.ps1")

function Get-QemuArm {
    $cands = @()
    if ($env:QEMU_ARM) { $cands += $env:QEMU_ARM }
    $msys = Find-Msys2Root
    if ($msys) {
        $cands += @(
            (Join-Path $msys "ucrt64\bin\qemu-system-arm.exe"),
            (Join-Path $msys "mingw64\bin\qemu-system-arm.exe")
        )
    }
    $cands += @(
        (Join-Path $env:ProgramFiles "qemu\qemu-system-arm.exe"),
        (Join-Path ${env:ProgramFiles(x86)} "qemu\qemu-system-arm.exe")
    )
    foreach ($c in $cands) {
        if ($c -and (Test-Path $c)) { return $c }
    }
    $cmd = Get-Command "qemu-system-arm.exe" -ErrorAction SilentlyContinue
    if ($cmd) { return $cmd.Source }
    return $null
}

$qemu = Get-QemuArm
if (!$qemu) { throw "qemu-system-arm.exe not found (set QEMU_ARM)" }
if (!(Test-Path $Elf)) { throw "$Elf not found: run 'make link-arm' first" }

function Get-FreeTcpPort {
    $l = [System.Net.Sockets.TcpListener]::new([System.Net.IPAddress]::Loopback, 0)
    $l.Start()
    $port = ([System.Net.IPEndPoint]$l.LocalEndpoint).Port
    $l.Stop()
    return $port
}
$SerialPort = Get-FreeTcpPort

$log = Join-Path $ws ("build\qemu-arm-" + $PID + ".log")
Remove-Item $log -Force -ErrorAction SilentlyContinue

$elfArg = ($Elf -replace "\\", "/")
$argList = @(
    "-M", "virt", "-cpu", "cortex-a15", "-m", "$MemMB",
    "-device", "loader,file=$elfArg,cpu-num=0",
    "-display", "none", "-no-reboot",
    "-serial", "tcp:127.0.0.1:$SerialPort,server=on,wait=on",
    "-monitor", "none"
)
Write-Host "arm: $qemu -M virt -cpu cortex-a15 -m $MemMB (loader)"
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

function Send([string]$text) {
    $bytes = [Text.Encoding]::ASCII.GetBytes($text + "`r")
    $ns.Write($bytes, 0, $bytes.Length)
    $ns.Flush()
    Pump 250
    Start-Sleep -Milliseconds 150
}

try {
    $end = (Get-Date).AddMilliseconds($TimeoutSec * 1000)
    $booted = $false
    while ((Get-Date) -lt $end) {
        Pump 200
        if ($sb.ToString().Contains('bsd45>')) { $booted = $true; break }
    }
    if (-not $booted) { throw "boot timeout: no monitor prompt" }
    Send "help"
    Send "mem"
    Send "map"
    Send "pte c0100000"
    Send "clock"
    Start-Sleep -Seconds 2
    Send "clock"
    Pump 800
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

Write-Host "arm: monitor boot + help/mem/map + clock advance"
Check "banner" "BSD/386 monitor"
Check "help"   "vstress"
Check "mem"    "Maxmem"
Check "pmap"   "pmap: ARM L1"
Check "pte"    "section pa="

$ticks = [regex]::Matches($text, 'clock: ticks (\d+)') | ForEach-Object { [int]$_.Groups[1].Value }
if ($ticks.Count -ge 2 -and $ticks[-1] -gt $ticks[-2] -and $ticks[-1] -gt 50) {
    Write-Host ("  ok   clock: {0} -> {1}" -f $ticks[-2], $ticks[-1]) -ForegroundColor Green
} else {
    Write-Host ("  FAIL clock: samples {0}" -f (($ticks | ForEach-Object { $_ }) -join ',')) -ForegroundColor Red
    $script:fails++
}
if ($text -match 'kernel (data abort|prefetch abort|undefined|svc)') {
    Write-Host "  FAIL arm exception" -ForegroundColor Red
    $fails++
}
if ($text -match 'kernel TRAP') {
    Write-Host "  FAIL kernel TRAP" -ForegroundColor Red
    $fails++
}

if ($fails) {
    Write-Host "`narm monitor: FAILED ($fails)  log: $log" -ForegroundColor Red
    exit 1
}
Write-Host "`narm monitor: PASSED  log: $log" -ForegroundColor Green
exit 0
