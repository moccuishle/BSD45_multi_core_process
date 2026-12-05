#!/usr/bin/env bash
# test_diskboot.sh - boot an already-installed BSD45 raw disk (no CD-ROM) and
# dump the serial console.  Bash counterpart of test_diskboot.ps1.
#
#   tools/test_diskboot.sh [disk] [keys...]
#   keys default to "disk"; they are typed into the guest monitor.
set -uo pipefail
ws="$(cd "$(dirname "$0")/.." && pwd)"
disk="${1:-$ws/build/testdisk.raw}"
if [ "$#" -gt 0 ]; then shift; fi
keys=("$@")
[ "${#keys[@]}" -eq 0 ] && keys=(disk)

serial_port="${SERIAL_PORT:-5571}"
monitor_port="${MONITOR_PORT:-4472}"
boot_timeout="${BOOT_TIMEOUT_SEC:-25}"
wait_ms="${WAIT_MS:-4000}"

. "$ws/tools-find.sh"
qemu="$(find_qemu)" || { echo "qemu not found" >&2; exit 1; }
[ -f "$disk" ] || { echo "disk not found: $disk" >&2; exit 1; }

"$qemu" \
	-drive "file=$disk,format=raw,if=ide,index=0,media=disk,cache=writeback" \
	-m 64 -display none -no-reboot -boot c \
	-serial "tcp:127.0.0.1:$serial_port,server=on,wait=on" \
	-monitor "tcp:127.0.0.1:$monitor_port,server=on,nowait" &
qpid=$!
trap 'kill "$qpid" 2>/dev/null || true' EXIT
sleep 0.4

ok=0
for _ in $(seq 1 120); do
	if (exec 3<>"/dev/tcp/127.0.0.1/$serial_port") 2>/dev/null; then ok=1; break; fi
	sleep 0.25
done
[ "$ok" -eq 1 ] || { echo "cannot connect serial port $serial_port" >&2; exit 1; }
exec 3<>"/dev/tcp/127.0.0.1/$serial_port"

log="$(mktemp)"
( stdbuf -o0 cat <&3 >>"$log" 2>/dev/null || cat <&3 >>"$log" ) &
catpid=$!

# Wait for the monitor prompt before typing the keys.
deadline=$(( $(date +%s) + boot_timeout ))
while [ "$(date +%s)" -lt "$deadline" ]; do
	sleep 0.15
	grep -qF 'bsd45>' "$log" && break
done

for k in "${keys[@]}"; do
	printf '%s\r' "$k" >&3
	sleep 0.4
done
sleep $(( wait_ms / 1000 ))

kill "$catpid" 2>/dev/null || true
wait "$catpid" 2>/dev/null || true
exec 3<&-
kill "$qpid" 2>/dev/null || true
wait "$qpid" 2>/dev/null || true
trap - EXIT

cat "$log"
rm -f "$log"
