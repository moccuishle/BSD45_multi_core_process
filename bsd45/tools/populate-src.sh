#!/usr/bin/env bash
# populate-src.sh - copy the 4.5BSD sys tree files the build needs into the
# kernel/ layout WITHOUT overwriting anything the project ships.
#
# Bash counterpart of populate-src.ps1.  Idempotent and non-destructive:
# existing (project) files always win.
set -uo pipefail
ws="${1:-$(cd "$(dirname "$0")/.." && pwd)}"

src="$ws/src/BSD45/usr/src/sys"
k="$ws/kernel"
[ -d "$src" ] || { echo "4.5BSD sys tree missing: $src (run tools/ensure-src.sh / unpack the tarball)" >&2; exit 1; }

copied=0
kept=0
copy_missing() {
	local from="$1" to="$2" f dst
	[ -d "$from" ] || return 0
	mkdir -p "$to"
	for f in "$from"/* "$from"/.[!.]*; do
		[ -f "$f" ] || continue
		case "$(basename "$f")" in
			config.mk|tags|.keep) continue ;;
		esac
		[ -L "$f" ] && continue
		dst="$to/$(basename "$f")"
		if [ -e "$dst" ]; then kept=$((kept + 1)); continue; fi
		if cp -p "$f" "$dst" 2>/dev/null; then
			copied=$((copied + 1))
		else
			echo "  skip $(basename "$f")" >&2
		fi
	done
}

# ---- headers
copy_missing "$src/sys"          "$k/include/sys"
# Machine headers live in the per-architecture include dir.  include/machine now
# only holds the arch-neutral headers (ansi/float/limits); the build assembles
# <machine/*.h> from include/$ARCH plus kernel/arch/$ARCH/include/machine.
copy_missing "$src/i386/include" "$k/include/i386"
copy_missing "$src/vm"           "$k/vm"

# i386/include/{ansi,limits,float}.h are symlinks to ../../hp300/include in
# the tarball; take the real files from hp300/include (the PS script does the
# same workaround for broken Windows symlinks).
for h in ansi.h limits.h float.h; do
	dst="$k/include/machine/$h"
	hp="$src/hp300/include/$h"
	if { [ ! -f "$dst" ] || [ ! -s "$dst" ]; } && [ -f "$hp" ]; then
		cp -p "$hp" "$dst" 2>/dev/null && echo "  $h <- hp300/include (symlink workaround)"
	fi
done

# ---- libkern
copy_missing "$src/libkern" "$k/lib"
if [ -f "$k/lib/libkern.h" ]; then
	mkdir -p "$k/include/lib"
	cp -f "$k/lib/libkern.h" "$k/include/lib/libkern.h"
fi

# ---- i386 machine dependent
copy_missing "$src/i386/i386" "$k/arch/i386/i386"
copy_missing "$src/i386/isa"  "$k/arch/i386/isa"

# ---- kern + fs + net + dev
copy_missing "$src/kern" "$k/sys"
for d in ufs miscfs isofs nfs; do copy_missing "$src/$d" "$k/fs/$d"; done
copy_missing "$src/dev" "$k/driver/dev"
for d in net netinet netiso; do copy_missing "$src/$d" "$k/net/$d"; done

echo "populate-src: copied $copied file(s), kept $kept project file(s)"
