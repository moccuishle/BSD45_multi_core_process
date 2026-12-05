#!/usr/bin/env bash
# probe_block.sh - ask the QEMU monitor how the test disk was opened (ro flag)
# and capture QEMU's own stderr, to explain ATA WRITE -> ABRT (err=0x04).
#
# Bash counterpart of probe_block.ps1.  Uses bash's /dev/tcp instead of
# System.Net.Sockets.TcpClient, so no extra tooling is needed.  A single
# background reader drains the monitor socket into a file; each command prints
# only the bytes that arrived after it was sent.
set -uo pipefail
ws="$(cd "$(dirname "$0")/.." && pwd)"
iso="$ws/out/BSD45-ELF-x86.iso"
disk="$ws/build/testdisk.raw"
. "$ws/tools-find.sh"
qemu="$(find_qemu)" || { echo "qemu not found" >&2; exit 1; }

mkdir -p "$ws/build"
rm -f "$disk"
truncate -s 64M "$disk"

err_file="$ws/build/qemu-stderr.txt"
out_file="$ws/build/qemu-stdout.txt"
mon_port="${MON_PORT:-4477}"
drain="$ws/build/monitor-drain.txt"
: > "$drain"

args=(
	-drive "file=$iso,media=cdrom,if=ide,index=2"
	-drive "file=$disk,format=raw,if=ide,index=0,media=disk,cache=writeback"
	-boot d -m 64 -display none -no-reboot
	-serial null
	-monitor "tcp:127.0.0.1:$mon_port,server=on,nowait"
)
printf 'QEMU args: %s\n' "${args[*]}"
"$qemu" "${args[@]}" >"$out_file" 2>"$err_file" &
qpid=$!
trap 'kill "$qpid" 2>/dev/null || true; kill "${reader:-}" 2>/dev/null || true' EXIT
sleep 2

ok=0
for _ in $(seq 1 50); do
	if (exec 3<>"/dev/tcp/127.0.0.1/$mon_port") 2>/dev/null; then ok=1; break; fi
	sleep 0.1
done
[ "$ok" -eq 1 ] || { echo "cannot connect to monitor port $mon_port" >&2; exit 1; }
exec 3<>"/dev/tcp/127.0.0.1/$mon_port"

# One reader for the lifetime of the connection.  Offset tracking below makes
# sure the welcome banner does not get mixed into the command output.
( stdbuf -o0 cat <&3 >>"$drain" 2>/dev/null || cat <&3 >>"$drain" ) &
reader=$!
sleep 0.8

for cmd in "info block" "info blockstats"; do
	off="$(wc -c < "$drain")"
	printf '%s\r' "$cmd" >&3
	sleep 1.2
	printf '\n--- %s ---\n' "$cmd"
	tail -c "+$((off + 1))" "$drain"
done
exec 3<&-

kill "$reader" 2>/dev/null || true
wait "$reader" 2>/dev/null || true
kill "$qpid" 2>/dev/null || true
wait "$qpid" 2>/dev/null || true
trap - EXIT

printf '\n--- QEMU stderr ---\n'
[ -f "$err_file" ] && cat "$err_file" || echo "(none)"
