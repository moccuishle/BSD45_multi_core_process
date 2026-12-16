#!/usr/bin/env bash
# run_edg30_guest.sh - boot BSD45 with the EDG source disk and build it inside.
#
# Bash counterpart of tools/run_edg30_guest.ps1 (QEMU/boot_disk.sh route).
#
#   bash tools/run_edg30_guest.sh
#   bash tools/run_edg30_guest.sh -Hda build/edg30s.jlfs -Log build/edg30-02.log
set -uo pipefail

tools="$(cd "$(dirname "$0")" && pwd)"
ws="$(dirname "$tools")"

Hda="$ws/build/edg.jlfs"
Log="$ws/build/edg30-guest.log"
CpuCount=4
MemMB=128
Done="EDG30_LINK_DONE"
DoneTimeoutMs=1800000

while [ $# -gt 0 ]; do
	case "$1" in
		-Hda|--hda) Hda="${2:-}"; shift 2 || shift ;;
		-Log|--log) Log="${2:-}"; shift 2 || shift ;;
		-CpuCount|--cpus) CpuCount="${2:-}"; shift 2 || shift ;;
		-MemMB|--mem) MemMB="${2:-}"; shift 2 || shift ;;
		-Done|--done) Done="${2:-}"; shift 2 || shift ;;
		-DoneTimeoutMs|--done-timeout-ms) DoneTimeoutMs="${2:-}"; shift 2 || shift ;;
		-h|--help) sed -n '2,9p' "$0" | sed 's/^# \{0,1\}//'; exit 0 ;;
		*) echo "run_edg30_guest.sh: unknown option $1" >&2; exit 2 ;;
	esac
done

[ -f "$Hda" ] || { echo "disk image not found: $Hda" >&2; exit 1; }

# Kept deliberately short: the guest tty loses the tail of a long burst, so
# "sh b.sh" once arrived as "sh".  "echo OK" first proves the line discipline
# is alive before the real command goes in.
exec bash "$tools/boot_disk.sh" -Hda "$Hda" -Log "$Log" -CpuCount "$CpuCount" \
	-MemMB "$MemMB" -Done "$Done" -DoneTimeoutMs "$DoneTimeoutMs" -SmpOn \
	-Keys 'echo OK::800' 'cd /mnt/edg30::800' 'sh b::1200000' 'echo ALLDONE::2000'
