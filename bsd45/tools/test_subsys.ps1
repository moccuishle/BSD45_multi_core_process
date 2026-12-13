#
# Copyright (c) 2026 jialiang.  All rights reserved.
#

# test_subsys.ps1 - S20 acceptance: API personalities decoupled from kernel.
#
# User side:   /bin/subtest switches personality and calls each ABI.
#
# The kernel-side half used to be the `subsystest` / `subsys` monitor commands.
# Both are gone: the subsys/ personality layer was removed in S519 (see
# kernel/sys/glue.c: "the old subsys/ personality layer and IPL/preemption space
# were removed: syscalls dispatch straight to bsd45_syscall()").  Asserting those
# strings kept this suite red for months with no kernel defect behind it, so the
# three kernel-side checks are retired here and the user-side ABI calls - which
# still pass - are what this suite now guards.
# 中文：内核侧那半个套件原来是 monitor 的 `subsystest`/`subsys` 命令；S519 把
# subsys/ 人格层移除后（见 kernel/sys/glue.c），这两条命令不存在了。继续断言
# 那些字符串会让本套件长期变红而没有内核缺陷可查，所以这里退役三条内核侧检查，
# 保留仍然通过的 user 侧 ABI 调用。
param([string]$Iso = "")

$ErrorActionPreference = "Stop"
$ws = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
if (!$Iso) { $Iso = Join-Path $ws "out\BSD45-ELF-x86.iso" }

$script = Join-Path $ws "tools\run_qemu_test.ps1"
$fails = 0

function Check([string]$name, [string]$log, [string[]]$needles) {
    foreach ($n in $needles) {
        if ($log.Contains($n)) {
            Write-Host ("  ok   {0}: found {1}" -f $name, $n) -ForegroundColor Green
        } else {
            Write-Host ("  FAIL {0}: missing {1}" -f $name, $n) -ForegroundColor Red
            $script:fails++
        }
    }
}

Write-Host "S20 acceptance: API subsystems (unix/posix/linux/win32)"
$log = (& $script -Iso $Iso -Keys @(
    "shell",
    "/bin/subtest",
    "exit 0") -WaitFor "user exit" -TimeoutSec 90) -join "`n"

Write-Host "  retired kernel registry / kernel verdict / active default (subsystest, subsys: commands removed in S519)" -ForegroundColor Yellow
Check "unix ABI"        $log @("subtest: unix pid=1")
Check "posix ABI"       $log @("subtest: posix pid=1")
Check "linux ABI"       $log @("subtest: linux pid=1", "linux-write-ok")
Check "win32 ABI"       $log @("subtest: win32 pid=1")
Check "user verdict"    $log @("subtest: PASS")
Check "exit"            $log @("[user exit 0]")

if ($log -match 'TRAP') {
    Write-Host "  FAIL kernel trap" -ForegroundColor Red
    $fails++
}

if ($fails) {
    Write-Host "`nS20 subsystems: FAILED ($fails)" -ForegroundColor Red
    exit 1
}
Write-Host "`nS20 subsystems: PASSED" -ForegroundColor Green
exit 0
