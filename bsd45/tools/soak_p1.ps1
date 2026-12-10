# soak_p1.ps1 - Windows (PowerShell) port of tools/soak_p1.sh.
#
# The Ubuntu path builds with make/bash; this machine builds with
# gcc -> PE -> COFF -> objcopy -> ELF (build_kernel.ps1 / build_sh.ps1 /
# build_iso.ps1), so the soak has to be driven from PowerShell too.  The
# guest side is identical: one QEMU, mixed load, prompt-synchronised
# commands, and S543's checkpoint probes so the run is queried while it is
# still running instead of only at the end.
#
#   powershell -NoProfile -ExecutionPolicy Bypass -File tools\soak_p1.ps1 `
#       -Loops 100 -Smp 8 -Mem 3072
param(
    [int]$Loops = 100,
    [int]$Smp = 8,
    [int]$Mem = 3072,
    [string]$Iso = "",
    # S543: 0.5 .. 8.5 minutes in 30 s steps, one active query per point.
    [string]$ProbeAt = "30,60,90,120,150,180,210,240,270,300,330,360,390,420,450,480,510"
)

$ErrorActionPreference = "Continue"
$ws = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
Set-Location $ws
if (!$Iso) { $Iso = Join-Path $ws "out\BSD45-ELF-x86.iso" }
if (!(Test-Path $Iso)) { throw "ISO not found: $Iso (run build_kernel.ps1, build_sh.ps1, build_iso.ps1)" }

$dir = Join-Path $env:TEMP "bsd45-soak"
New-Item -ItemType Directory -Force -Path $dir | Out-Null
$cmdfile = Join-Path $dir "soak_p1.cmds"
$log     = Join-Path $dir "soak_p1.log"
$vlog    = Join-Path $dir "soak_p1.verbose"
$gaplog  = Join-Path $dir "soak_p1.gaps"
$chklog  = Join-Path $dir "soak_p1.checks"
Remove-Item $cmdfile, $log, $vlog, $gaplog, $chklog -ErrorAction SilentlyContinue

$cmds = New-Object System.Collections.Generic.List[string]
$cmds.Add("smpon")
$cmds.Add("smpuser 1")
$cmds.Add("shell")
for ($i = 1; $i -le $Loops; $i++) {
    $cmds.Add("/bin/pthread")
    $cmds.Add("/bin/aiotest")
    $cmds.Add("ls /bin")
    $cmds.Add("ps")
    $cmds.Add("date")
    if ($i % 10 -eq 0)  { $cmds.Add("/bin/rdstress") }
    if ($i % 25 -eq 0)  { $cmds.Add("/bin/pthpre"); $cmds.Add("/bin/pthmain") }
}
# +5: the shell dies and never prompts again, so do not burn --max-wait here.
$cmds.Add("exit 0+5")
[IO.File]::WriteAllLines($cmdfile, $cmds)

$py = "C:\msys64\ucrt64\bin\python.exe"
if (!(Test-Path $py)) {
    $c = Get-Command python.exe -ErrorAction SilentlyContinue
    if ($c -and $c.Source -notmatch 'WindowsApps') { $py = $c.Source }
}
if (!(Test-Path $py)) { throw "no Python found (install msys2 ucrt64 python)" }
$env:PATH = "C:\msys64\ucrt64\bin;C:\msys64\usr\bin;" + $env:PATH

Write-Host ("soak: {0} loops, smp={1}, mem={2}MB, {3} commands" -f $Loops, $Smp, $Mem, $cmds.Count)
Write-Host "soak: log=$log"
Write-Host "soak: checks=$chklog"

$t0 = Get-Date
& $py "tools\qdrive.py" --iso $Iso --mem $Mem --smp $Smp `
    --boot-wait 300 --timeout ($Loops * 25 + 1200) `
    --sync --max-wait 90 --tail-wait 20 --verbose --abort-after 3 `
    --probe-at $ProbeAt --probe-log $chklog `
    --gaplog $gaplog --cmdfile $cmdfile --log $log `
    2> $vlog | Out-Null
$rc = $LASTEXITCODE
$elapsed = ((Get-Date) - $t0).TotalSeconds

function Count-In([string]$file, [string]$pat) {
    if (!(Test-Path $file)) { return 0 }
    return (Select-String -Path $file -Pattern $pat -SimpleMatch |
        Measure-Object).Count
}

Write-Host ""
Write-Host "=== soak result ==="
Write-Host ("qdrive rc       : {0}" -f $rc)
Write-Host ("elapsed         : {0:N0}s" -f $elapsed)
Write-Host ("user exit 0     : {0}" -f (Count-In $log 'user exit 0'))
Write-Host ("TRAP            : {0}" -f (Count-In $log 'TRAP'))
Write-Host ("user fault      : {0}" -f (Count-In $log 'user fault'))
Write-Host ("triple fault    : {0}" -f (Count-In $log 'triple fault'))
Write-Host ("STACK OVERFLOW  : {0}" -f (Count-In $log 'STACK OVERFLOW'))
Write-Host ("no prompt       : {0}" -f (Count-In $vlog 'no prompt after'))
Write-Host ("pthread PASS    : {0}" -f (Count-In $log 'pthreadtest: PASS'))
Write-Host ("aiotest PASS    : {0}" -f (Count-In $log 'aiotest: PASS'))
if (Test-Path $gaplog) {
    Write-Host ("serial gaps     : {0}" -f (Count-In $gaplog '=== gap'))
}
if (Test-Path $chklog) {
    Write-Host "--- checkpoints"
    Get-Content $chklog | Where-Object { $_ -like 'CHECK*' }
}
exit $rc
