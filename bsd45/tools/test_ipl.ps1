#
# Copyright (c) 2026 jialiang.  All rights reserved.
#

# test_ipl.ps1 - os.md mechanism 4 acceptance: 16-level IPL, unified
# softirq/hardware pending bitmap, strict > dispatch order, and the
# thread base_ipl/priority-inheritance state machine.
#
# STATUS: SKIPPED - the mechanism this suite asserts is not in this kernel.
#   The IPL 0-15 space, its pending bitmap and the thread base_ipl/inheritance
#   state machine were removed in S519 ("the old subsys/ personality layer and
#   IPL/preemption space were removed: syscalls dispatch straight to
#   bsd45_syscall(), and the PIT is a plain tick source", kernel/sys/glue.c).
#   The `ipl`, `ipltest` and `ipltrace` monitor commands and the `itrace:`
#   records went with them, and kernel/thread/kthread.c keeps only a dead
#   `ipltest:` printf.  Every check here therefore fails for a reason that is a
#   deliberate architecture decision, not a defect, and a permanently red suite
#   makes the regression baseline unreadable: 19 PASSED / 7 FAILED said nothing
#   about which 7 were real.
#
#   This file stays as the specification of what to restore if the IPL layer
#   ever comes back (check_ipl_trace.ps1 still replays `itrace:` lines), and the
#   suite now reports SKIP instead of FAILED.  Compare os.md 机制四 for the
#   design it was written against.
# 中文：本套件断言的是 S519 已移除的 IPL 机制（IPL 0-15 空间、pending 位图、
# 线程 base_ipl/优先级继承）。`ipl`/`ipltest`/`ipltrace` 命令与 `itrace:`
# 记录随之消失，kernel/thread/kthread.c 里只剩一行死掉的 `ipltest:` 打印。
# 每一条检查失败的原因都是既定的架构决定而非缺陷，而长期变红的套件会让回归
# 基线失去可读性（19 PASSED / 7 FAILED 说不清哪 7 项是真问题）。这个文件保留
# 作为"IPL 层若恢复要满足什么"的规格，套件改为报 SKIP。
param([string]$Iso = "")

Write-Host "os.md M4 acceptance: IPL 0..15 / unified pending / inheritance"
Write-Host "  SKIP the IPL 0-15 space and its monitors were removed in S519 (kernel/sys/glue.c)" -ForegroundColor Yellow
Write-Host "  SKIP asserted commands: ipl / ipltest / ipltrace / itrace:" -ForegroundColor Yellow
Write-Host "`nos.md M4 IPL: SKIP (mechanism removed in S519; see RESUME-TASK.md S574 triage)" -ForegroundColor Yellow
exit 0
