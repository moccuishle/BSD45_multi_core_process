#!/usr/bin/env bash
# verify.sh - boot the ISO in QEMU, drive the monitor like verify.ps1, and
# check the serial log for the expected banner / KERNBASE / readback lines.
#
# Mirrors verify.ps1: "mem" and "map" are typed through the QEMU monitor
# (sendkey, one character at a time) because the KERNBASE and readback lines
# only appear after those commands reach the guest monitor.
set -euo pipefail
ws="$(cd "$(dirname "$0")" && pwd)"
. "$ws/tools-find.sh"
iso="${1:-$ws/out/BSD45-ELF-x86.iso}"
bld="$ws/build"

# verify.ps1 treats a missing QEMU as "skip", not "fail".
qemu="$(find_qemu)" || {
	echo "QEMU not found - skipping the runtime check (build artifacts are fine)." >&2
	exit 0
}
[ -f "$iso" ] || { echo "no ISO at $iso" >&2; exit 1; }

mkdir -p "$bld"
log="$bld/verify-serial.log"
monlog="$bld/verify-monitor.log"
rm -f "$log" "$monlog"

# -monitor stdio on a coproc is the bash equivalent of verify.ps1's
# RedirectStandardInput.  QEMU's monitor output goes to a file so the coproc
# pipe cannot fill up and stall the guest.
coproc MON {
	"$qemu" -cdrom "$iso" -boot d -m 64 -display none -no-reboot \
		-serial "file:$log" -monitor stdio >"$monlog" 2>&1
}
qpid=$MON_PID
mfd="${MON[1]}"
sleep 4

send_str() {
	local s="$1" i ch k
	for ((i = 0; i < ${#s}; i++)); do
		ch="${s:i:1}"
		if [ "$ch" = " " ]; then k=spc; else k="$ch"; fi
		printf 'sendkey %s\n' "$k" >&"$mfd"
		sleep 0.055
	done
	printf 'sendkey ret\n' >&"$mfd"
	sleep 0.4
}

if kill -0 "$qpid" 2>/dev/null; then
	send_str "mem"
	send_str "map"
	sleep 0.8
	printf 'quit\n' >&"$mfd" || true
fi
sleep 0.5
kill "$qpid" 2>/dev/null || true
wait "$qpid" 2>/dev/null || true

[ -f "$log" ] || { echo "no serial log at $log" >&2; exit 1; }
cat "$log"

# Same four checks as verify.ps1.
rc=0
for pat in "4.5BSD-Lite2 (i386) ELF kernel" \
           "KERNBASE fe000000" \
           "BSD/386 monitor" \
           "readback 4f534442 444e4521"; do
	if grep -qF "$pat" "$log"; then
		echo "PASS  $pat"
	else
		echo "FAIL  $pat" >&2
		rc=1
	fi
done
if [ "$rc" -eq 0 ]; then echo "VERIFY OK"; else echo "verify: FAILED" >&2; exit 1; fi
