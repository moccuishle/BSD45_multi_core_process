# vm_boot.ps1 - boot BSD45 under VMware Workstation (no GUI) through the virtual
# serial port (named pipe), type a key sequence, wait for a Done string, and
# dump the serial log.  Counterpart of tools\boot_disk.ps1 for VMware.
param(
    [string]$Vmx = "C:\Users\Administrator\Desktop\work\bsd45\build\vmware\bsd45\bsd45.vmx",
    [string]$Pipe = "bsd45_vm_serial",
    [string[]]$Keys = @(),
    [int]$BootTimeoutSec = 40,
    [string]$Log = "",
    [string]$Done = "",
    [int]$DoneTimeoutMs = 600000,
    [int]$Tail = 40,
    [switch]$KeepRunning
)
$ErrorActionPreference = "Stop"
$traceFile = Join-Path $env:TEMP "vm_boot_trace.txt"
function Trace([string]$m) { Add-Content -LiteralPath $traceFile -Value ("{0:HH:mm:ss.fff} {1}" -f (Get-Date), $m) }
Set-Content -LiteralPath $traceFile -Value "start"
$vmrun = "C:\Program Files (x86)\VMware\VMware Workstation\vmrun.exe"
if (!$Log) { $Log = Join-Path (Split-Path -Parent $Vmx) "serial-last.log" }
$Log = [System.IO.Path]::GetFullPath($Log)

Trace "stop hard"
& $vmrun -T ws stop $Vmx hard 2>$null | Out-Null
Start-Sleep -Milliseconds 1500
# make sure the old vmx process is really gone (it holds the console/pipe)
$sw0 = [System.Diagnostics.Stopwatch]::StartNew()
while ($sw0.ElapsedMilliseconds -lt 8000) {
    $alive = Get-CimInstance Win32_Process -Filter "Name='vmware-vmx.exe'" | Where-Object { $_.CommandLine -like "*bsd45*" }
    if (-not $alive) { break }
    Start-Sleep -Milliseconds 300
}
Get-CimInstance Win32_Process -Filter "Name='vmware-vmx.exe'" | Where-Object { $_.CommandLine -like "*$Vmx*" } | ForEach-Object { Stop-Process -Id $_.ProcessId -Force -ErrorAction SilentlyContinue }
Start-Sleep -Milliseconds 500
Trace "start vm"
Start-Process -FilePath $vmrun -ArgumentList @('-T', 'ws', 'start', $Vmx, 'nogui') -WindowStyle Hidden | Out-Null

$client = New-Object System.IO.Pipes.NamedPipeClientStream(".", $Pipe, [System.IO.Pipes.PipeDirection]::InOut)
$deadline = (Get-Date).AddSeconds(40)
while ($true) {
    try { Trace "connect try"; $client.Connect(300); Trace "connected"; break }
    catch { if ((Get-Date) -gt $deadline) { throw "cannot connect to serial pipe" } }
}
$stream = $client
$sb = New-Object System.Text.StringBuilder
$buf = New-Object byte[] 8192
$script:LastFlush = Get-Date
function FlushLog {
    try { Set-Content -LiteralPath $Log -Value $sb.ToString() -Encoding UTF8 } catch { }
    $script:LastFlush = Get-Date
}
$script:PendingRead = $null
function Pump([int]$ms) {
    $sw = [System.Diagnostics.Stopwatch]::StartNew()
    while ($sw.ElapsedMilliseconds -lt $ms) {
        if ($null -eq $script:PendingRead) {
            $script:PendingRead = $stream.BeginRead($buf, 0, $buf.Length, $null, $null)
        }
        if ($script:PendingRead.IsCompleted) {
            $ar = $script:PendingRead
            $script:PendingRead = $null
            $n = $stream.EndRead($ar)
            if ($n -le 0) { break }
            [void]$sb.Append([Text.Encoding]::ASCII.GetString($buf, 0, $n))
            if (((Get-Date) - $script:LastFlush).TotalSeconds -gt 2) { FlushLog }
        } else {
            Start-Sleep -Milliseconds 15
        }
    }
}
function WaitText([string]$t, [int]$ms) {
    $end = (Get-Date).AddMilliseconds($ms)
    $n0 = 0
    while ((Get-Date) -lt $end) {
        if ($n0 -lt 3) { Trace "wt '$t' pump begin"; $n0++ }
        Pump 150
        if ($n0 -le 3) { Trace "wt '$t' pump end chars=$($sb.Length)"; $n0++ }
        if ($sb.ToString().Contains($t)) { return $true }
    }
    return $false
}
function Send([string]$line) {
    $bytes = [Text.Encoding]::ASCII.GetBytes($line + "`r")
    foreach ($b in $bytes) { $stream.WriteByte($b); $stream.Flush(); Start-Sleep -Milliseconds 25 }
}
$failure = ""
try {
    $ok = WaitText "bsd45>" ($BootTimeoutSec * 1000)
    Trace "boot prompt ok=$ok chars=$($sb.Length)"
    if (-not $ok) { throw "boot timeout waiting for monitor prompt" }
    Pump 300
    Trace "send shell"
    Send "shell"
    $ok = WaitText "# " 15000
    Trace "shell prompt ok=$ok"
    if (-not $ok) { throw "shell did not start" }
    Pump 200
    foreach ($k in $Keys) {
        $cmd = $k; $delay = 3000
        $ix = $k.LastIndexOf("::")
        if ($ix -gt 0) { $cmd = $k.Substring(0, $ix); $delay = [int]$k.Substring($ix + 2) }
        Trace "send key: $cmd"
        Send $cmd
        Pump $delay
    }
    if ($Done) {
        $ok = WaitText $Done $DoneTimeoutMs
        Trace "done ok=$ok"
        if (-not $ok) { throw "timeout waiting for $Done" }
        Pump 300
    }
    Pump 300
} catch { $failure = $_.Exception.Message; Trace "EXC $failure" } finally {
    try { $stream.Dispose() } catch { }
    Set-Content -Path $Log -Value $sb.ToString() -Encoding UTF8
    Trace "log written $($sb.Length) chars"
    if (-not $KeepRunning) { & $vmrun -T ws stop $Vmx hard 2>$null | Out-Null; Trace "stopped vm" }
}
Write-Output "LOG: $Log ($($sb.Length) chars)"
if ($failure) { Write-Output "FAILED: $failure"; exit 1 }
exit 0