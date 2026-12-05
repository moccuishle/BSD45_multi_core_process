#!/usr/bin/env bash
# test_hdd_install.sh - end-to-end QEMU test of the ISO -> virtual disk install.
# Bash counterpart of test_hdd_install.ps1:
#   1. blank 64 MiB raw ATA disk
#   2. boot the ISO with the disk attached, run `install` in the monitor
#   3. reboot with NO cdrom, boot from the disk, check FFS root + shell prompt
set -uo pipefail
ws="$(cd "$(dirname "$0")/.." && pwd)"
iso="${1:-$ws/out/BSD45-ELF-x86.iso}"
disk="${2:-$ws/build/testdisk.raw}"
disk_mb="${DISK_MB:-64}"
serial_port="${SERIAL_PORT:-5561}"
monitor_port="${MONITOR_PORT:-4461}"
boot_timeout="${BOOT_TIMEOUT_SEC:-40}"
install_timeout="${INSTALL_TIMEOUT_SEC:-90}"

. "$ws/tools-find.sh"
qemu="$(find_qemu)" || { echo "qemu not found" >&2; exit 1; }
[ -f "$iso" ] || { echo "ISO not found: $iso" >&2; exit 1; }

mkdir -p "$(dirname "$disk")"
rm -f "$disk"
truncate -s "${disk_mb}M" "$disk"
echo "created disk $disk ($disk_mb MiB)"

run_phase() {
	# first arg is the NAME of an array holding QEMU arguments (bash nameref)
	local -n qargs="$1"
	local wait_text="$2" wait_ms="$3"
	shift 3
	local keys=("$@")

	"$qemu" "${qargs[@]}" &
	local qpid=$!
	sleep 0.6

	local ok=0
	for _ in $(seq 1 120); do
		if (exec 4<>"/dev/tcp/127.0.0.1/$serial_port") 2>/dev/null; then ok=1; break; fi
		sleep 0.25
	done
	[ "$ok" -eq 1 ] || { echo "cannot connect serial port $serial_port" >&2; kill "$qpid" 2>/dev/null; return 1; }
	exec 4<>"/dev/tcp/127.0.0.1/$serial_port"

	local log
	log="$(mktemp)"
	( stdbuf -o0 cat <&4 >>"$log" 2>/dev/null || cat <&4 >>"$log" ) &
	local catpid=$!

	local deadline=$(( $(date +%s) + boot_timeout ))
	while [ "$(date +%s)" -lt "$deadline" ]; do
		sleep 0.15
		grep -qF 'bsd45>' "$log" && break
	done

	local k
	for k in "${keys[@]}"; do
		printf '%s\r' "$k" >&4
		sleep 0.4
	done

	if [ -n "$wait_text" ]; then
		deadline=$(( $(date +%s) + wait_ms / 1000 ))
		while [ "$(date +%s)" -lt "$deadline" ]; do
			sleep 0.15
			grep -qF "$wait_text" "$log" && break
		done
	else
		sleep 2.5
	fi
	sleep 0.3

	kill "$catpid" 2>/dev/null || true
	wait "$catpid" 2>/dev/null || true
	exec 4<&-
	kill "$qpid" 2>/dev/null || true
	wait "$qpid" 2>/dev/null || true
	cat "$log"
	cp "$log" "$PHASE_LOG"
	rm -f "$log"
}

phase1_log="$ws/build/qemu-install.log"
phase2_log="$ws/build/qemu-diskboot.log"

# QEMU rejects `index=` combined with `bus=`; use canonical if=ide,index=N.
# index 0 = primary master (disk), index 2 = secondary master (CD-ROM).
echo
echo "=== PHASE 1: boot ISO + install ==="
phase1_args=(
	-drive "file=$iso,media=cdrom,if=ide,index=2"
	-drive "file=$disk,format=raw,if=ide,index=0,media=disk,cache=writeback"
	-boot d -m 64 -display none -no-reboot
	-serial "tcp:127.0.0.1:$serial_port,server=on,wait=on"
	-monitor "tcp:127.0.0.1:$monitor_port,server=on,nowait"
)
PHASE_LOG="$phase1_log" run_phase phase1_args \
	"install: SUCCESS" "$((install_timeout * 1000))" \
	disk install

if ! grep -qF "install: SUCCESS" "$phase1_log"; then
	echo
	echo "*** INSTALL FAILED ***" >&2
	exit 1
fi
echo
echo "*** INSTALL OK ***"

echo
echo "=== PHASE 2: boot from virtual disk (no CD) ==="
phase2_args=(
	-drive "file=$disk,format=raw,if=ide,index=0,media=disk,cache=writeback"
	-m 64 -display none -no-reboot -boot c
	-serial "tcp:127.0.0.1:$serial_port,server=on,wait=on"
	-monitor "tcp:127.0.0.1:$monitor_port,server=on,nowait"
)
PHASE_LOG="$phase2_log" run_phase phase2_args \
	"vstat" 8000 \
	disk help

if { grep -qF "FFS mounted" "$phase2_log" || grep -qF "JLFS mounted" "$phase2_log"; } &&
   grep -qF "root: FFS on ATA disk" "$phase2_log"; then
	echo
	echo "*** DISK BOOT OK (FFS/JLFS root mounted) ***"
	exit 0
fi
echo
echo "*** DISK BOOT FAILED ***" >&2
exit 1
