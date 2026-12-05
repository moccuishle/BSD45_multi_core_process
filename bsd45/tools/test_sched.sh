#!/usr/bin/env bash
# test_sched.sh - verify the 20-level priority scheduler.
# Bash counterpart of test_sched.ps1.
set -uo pipefail
ws="$(cd "$(dirname "$0")/.." && pwd)"
iso="${1:-$ws/out/BSD45-ELF-x86.iso}"
fails=0

check() {
	local name="$1" log="$2" n
	shift 2
	for n in "$@"; do
		if printf '%s' "$log" | grep -qF -- "$n"; then
			echo "  ok   $name: found $n"
		else
			echo "  FAIL $name: missing $n" >&2
			fails=$((fails + 1))
		fi
	done
}

echo "Priority scheduler acceptance: 20-level + inheritance"
log="$("$ws/tools/run_qemu_test.sh" -Iso "$iso" \
	-Keys "schedtest|kthread" \
	-WaitFor "20-level prio + inheritance + preempt-gate PASS" -TimeoutSec 60)"

check "levels" "$log" "schedtest: 20-level prio + inheritance + preempt-gate PASS"

if printf '%s' "$log" | grep -q 'TRAP'; then
	echo "  FAIL kernel trap" >&2
	fails=$((fails + 1))
fi

if [ "$fails" -ne 0 ]; then
	echo
	echo "S priority: FAILED ($fails)" >&2
	exit 1
fi
echo
echo "S priority: PASSED"
exit 0
