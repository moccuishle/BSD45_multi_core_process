#!/usr/bin/env bash
# build_all_pcores.sh - run build_all.sh with a bounded job count.
#
# Bash counterpart of tools/build_all_pcores.ps1.  The PowerShell script pins
# an Intel P-core affinity mask; on the Linux/AMD build hosts all cores are
# equivalent, so this wrapper only forwards -Jobs as BSD45_JOBS and optionally
# pins with taskset when an explicit mask is given.
#
#   bash tools/build_all_pcores.sh
#   bash tools/build_all_pcores.sh -Jobs 8
#   bash tools/build_all_pcores.sh -Mask 0xFF
set -uo pipefail

tools="$(cd "$(dirname "$0")" && pwd)"
ws="$(dirname "$tools")"

Jobs="$(nproc 2>/dev/null || echo 8)"
Mask=""
while [ $# -gt 0 ]; do
	case "$1" in
		-Jobs|--jobs) Jobs="${2:-}"; shift 2 || shift ;;
		-Mask|--mask) Mask="${2:-}"; shift 2 || shift ;;
		*) break ;;
	esac
done

export BSD45_JOBS="$Jobs"
echo "== jobs: $Jobs"
if [ -n "$Mask" ] && command -v taskset >/dev/null 2>&1; then
	echo "== affinity $Mask"
	exec taskset "$Mask" bash "$ws/build_all.sh" "$@"
fi
exec bash "$ws/build_all.sh" "$@"
