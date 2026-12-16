#!/usr/bin/env bash
# stage_guest_headers.sh - stage a usable /usr/include view into the ISO tree.
#
# Bash counterpart of tools/stage_guest_headers.ps1 (same layout rules).
# ISO9660 level 1 has 8.3 names, so headers whose basename is longer than 8
# characters or carries a second dot are skipped.
#
#   bash tools/stage_guest_headers.sh -Dest build/isodir/usr/include
#   bash tools/stage_guest_headers.sh -Dest DIR -Arch amd64
set -uo pipefail

tools="$(cd "$(dirname "$0")" && pwd)"
ws="$(dirname "$tools")"

Dest=""
Arch="i386"
while [ $# -gt 0 ]; do
	case "$1" in
		-Dest|--dest) Dest="${2:-}"; shift 2 || shift ;;
		-Arch|--arch) Arch="${2:-}"; shift 2 || shift ;;
		-h|--help) sed -n '2,10p' "$0" | sed 's/^# \{0,1\}//'; exit 0 ;;
		*) echo "stage_guest_headers.sh: unknown option $1" >&2; exit 2 ;;
	esac
done
[ -n "$Dest" ] || { echo "stage_guest_headers.sh: -Dest is required" >&2; exit 2; }

incs="$ws/libc/include"
[ -d "$incs" ] || { echo "missing $incs" >&2; exit 1; }

skip=()
copy_view() {   # copy_view <from> <to>
	local from="$1" to="$2" f n base
	mkdir -p "$to"
	for f in "$from"/*.h; do
		[ -f "$f" ] || continue
		n="${f##*/}"
		base="${n%.h}"
		# 8.3 rule: basename <= 8 chars and only one dot
		if [ "${#base}" -le 8 ] && [ "${n//[^.]/}" = "." ]; then
			cp -f "$f" "$to/$n"
		else
			skip+=("$n")
		fi
	done
}

mkdir -p "$Dest"
copy_view "$incs" "$Dest"
copy_view "$incs/sys" "$Dest/sys"
copy_view "$incs/net" "$Dest/net"
copy_view "$incs/arpa" "$Dest/arpa"
mach="$Arch"
copy_view "$incs/machine/$mach" "$Dest/machine"
if [ "$Arch" != "amd64" ]; then
	for f in ansi.h limits.h float.h; do
		[ -f "$incs/machine/hp300/$f" ] && cp -f "$incs/machine/hp300/$f" "$Dest/machine/$f"
	done
fi
for pair in "errno.h:sys/errno.h" "fcntl.h:sys/fcntl.h"; do
	top="${pair%%:*}"; real="${pair#*:}"
	if [ ! -e "$Dest/$top" ]; then
		printf '/* staged by tools/stage_guest_headers.sh: real definitions live in %s */\n#include <%s>\n' \
			"$real" "$real" > "$Dest/$top"
	fi
done
cp -f "$incs/sys/termios.h" "$Dest/termios.h" 2>/dev/null || true

echo "staged headers into $Dest (skipped ${#skip[@]} non-8.3 names)"
exit 0
