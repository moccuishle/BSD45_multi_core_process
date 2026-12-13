#!/usr/bin/env bash
# test_ipl.sh - os.md mechanism 4: 16-level IPL, unified pending, order.
#
# STATUS: SKIPPED - the mechanism this suite asserts is not in this kernel.
# The IPL 0-15 space, its pending bitmap and the thread base_ipl/inheritance
# state machine were removed in S519 (kernel/sys/glue.c); the `ipl`, `ipltest`
# and `ipltrace` monitor commands and the `itrace:` records went with them.
# Every check the old script made failed for a deliberate architecture reason,
# and a permanently red suite makes the regression baseline unreadable.  Those
# checks stay documented here as the specification of what to restore if the
# IPL layer ever comes back (check_ipl_trace.sh still replays `itrace:` lines);
# the suite reports SKIP instead.
#
#   check "levels"        log "ipl: 16 levels" "clock: 100 Hz" "IRQ0 -> IPL 5"
#   check "vector map"    log "ipltest: vector map ok"
#   check "raise/restore" log "ipltest: raise/restore ok"
#   check "strict order"  log "ipltest: order 12>7>3 ok"
#   check "inheritance"   log "ipltest: thread ipl/inheritance ok"
#   check "verdict"       log "ipltest: PASS"
#   check "trace"         log "itrace:"
#
# 中文：本套件断言的是 S519 已移除的 IPL 机制；上面的检查项保留作规格，
# 套件改为报 SKIP。
set -uo pipefail
ws="$(cd "$(dirname "$0")/.." && pwd)"
iso="${1:-$ws/out/BSD45-ELF-x86.iso}"
[ -f "$iso" ] || { echo "ISO not found: $iso" >&2; exit 1; }

echo "os.md M4 acceptance: IPL 0..15 / unified pending / inheritance"
echo "  SKIP the IPL 0-15 space and its monitors were removed in S519 (kernel/sys/glue.c)"
echo "  SKIP asserted commands: ipl / ipltest / ipltrace / itrace:"
echo "os.md M4 IPL: SKIP (mechanism removed in S519; see RESUME-TASK.md S574 triage)"
exit 0
