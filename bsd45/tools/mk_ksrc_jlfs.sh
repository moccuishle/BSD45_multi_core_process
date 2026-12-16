#!/usr/bin/env bash
# mk_ksrc_jlfs.sh - build a JLFS image that carries the kernel source tree
#                   (or any set of source trees) for the BSD45 guest.
#
# Bash counterpart of tools/mk_ksrc_jlfs.ps1; both feed hdd/mkjlfs.{sh,ps1}.
#
# Why not the ISO: build_iso.sh masters with "mkisofs -iso-level 1", which
# truncates names to 8.3 and drops anything deeper than 6 levels.  A JLFS on
# the writable ATA disk keeps the real names, so sources live there and the
# guest sees them under /mnt.
#
#	bash tools/mk_ksrc_jlfs.sh
#	bash tools/mk_ksrc_jlfs.sh -Out build/ksrc.jlfs -Size 67108864 -Ipg 2048
#	bash tools/mk_ksrc_jlfs.sh -Extra /usr/src/build_kernel_guest.sh=build_kernel_guest.sh
#	bash tools/mk_ksrc_jlfs.sh -TreeFile build/tree-sscli.txt \
#	    -ExtraFile build/extra-sscli.txt -Size 536870912 -Ipg 16384
#
# Multi-tree images (-TreeFile): one "guestdir=hostdir" per line, e.g.
#   sscli=.../shared-source-cli-2.0-master
#   sscli/pal-c89=.../build/pal-c89
#   sscli/hdr=.../build/sscli-hdr
# Extra files (-Extra / -ExtraFile): one "guestpath=hostpath" per line.
#
# Geometry limits: the kernel JLFS driver keeps the cylinder-group bitmap in a
# fixed 17920-byte buffer (f_cg); 64 MiB with ipg 2048 is 8512 bytes, and the
# SSCLI image uses 512 MiB with ipg 16384.
set -uo pipefail

tools="$(cd "$(dirname "$0")" && pwd)"
ws="$(dirname "$tools")"

Out="$ws/build/ksrc.jlfs"
Size=67108864
Ipg=2048
Src="$ws/kernel"
Dest="/usr/src/sys"
ExtraFile=""
TreeFile=""
Extras=()

usage() {
	sed -n '2,25p' "$0" | sed 's/^# \{0,1\}//'
}

while [ $# -gt 0 ]; do
	case "$1" in
		-o|-Out|--out)           Out="${2:-}"; shift 2 || shift ;;
		-Size|--size)            Size="${2:-}"; shift 2 || shift ;;
		-Ipg|--ipg)              Ipg="${2:-}"; shift 2 || shift ;;
		-Src|--src)              Src="${2:-}"; shift 2 || shift ;;
		-Dest|--dest)            Dest="${2:-}"; shift 2 || shift ;;
		-Extra|--extra)
			if [ $# -lt 2 ]; then
				echo "mk_ksrc_jlfs.sh: $1 needs /guest/path=host/path" >&2
				exit 2
			fi
			Extras+=("$2"); shift 2 ;;
		-ExtraFile|--extra-file) ExtraFile="${2:-}"; shift 2 || shift ;;
		-TreeFile|--tree-file)   TreeFile="${2:-}"; shift 2 || shift ;;
		-h|--help) usage; exit 0 ;;
		*) echo "mk_ksrc_jlfs.sh: unknown option $1" >&2; exit 2 ;;
	esac
done

[ -n "$Out" ] || { echo "mk_ksrc_jlfs.sh: empty -Out" >&2; exit 2; }
[ -d "$Src" ] || { echo "kernel source tree not found: $Src" >&2; exit 1; }
[ -f "$tools/../hdd/mkjlfs.sh" ] || {
	echo "mk_ksrc_jlfs.sh: hdd/mkjlfs.sh not found" >&2; exit 1; }
if [ -n "$ExtraFile" ] && [ ! -f "$ExtraFile" ]; then
	echo "extra list not found: $ExtraFile" >&2; exit 1; fi
if [ -n "$TreeFile" ] && [ ! -f "$TreeFile" ]; then
	echo "tree list not found: $TreeFile" >&2; exit 1; fi

srcroot="$(cd "$Src" && pwd)"
dest="${Dest#/}"
dest="${dest%/}"

fsize() { stat -c%s "$1" 2>/dev/null || wc -c < "$1"; }

# One "dest=src" line per file.  kernel/ maps onto the image's /usr/src/sys,
# so kernel/sys/kern_exec.c becomes /usr/src/sys/sys/kern_exec.c.
spec="$(mktemp "${TMPDIR:-/tmp}/ksrc-spec-XXXXXX.txt")" || exit 2
trap 'rm -f "$spec"' EXIT
: > "$spec"

lines=0
bytes=0

# add_spec <guestpath> <hostfile> [check-limits=1]
add_spec() {
	local gd="$1" hs="$2" check="${3:-1}" leaf
	leaf="${gd##*/}"
	if [ "$check" = 1 ]; then
		# vfs_namei() keeps one component in a VFS_NAMELEN (96) byte
		# buffer and vfs_lookup_parent() splits the directory part into
		# 128 bytes.  Overlong entries are skipped with a notice instead
		# of failing the whole image (same policy as mk_ksrc_jlfs.ps1).
		if [ "${#leaf}" -ge 95 ] || [ "${#gd}" -ge 120 ]; then
			return 1
		fi
	fi
	printf '%s=%s\n' "$gd" "$hs" >> "$spec"
	lines=$((lines + 1))
	bytes=$((bytes + $(fsize "$hs")))
	return 0
}

# add_tree <guestdir> <hostdir>
add_tree() {
	local gd="$1" host="$2" root full rel dp n=0 skipped=0
	[ -d "$host" ] || { echo "tree not found: $host" >&2; exit 1; }
	root="$(cd "$host" && pwd)"
	gd="${gd#/}"; gd="${gd%/}"
	while IFS= read -r full; do
		case "$full" in
			*/legacy/*|*/.git/*) continue ;;
		esac
		rel="${full#"$root"/}"
		if [ -n "$gd" ]; then dp="/$gd/$rel"; else dp="/$rel"; fi
		if ! add_spec "$dp" "$full"; then
			echo "  skip (name/path too long): $rel"
			skipped=$((skipped + 1))
			continue
		fi
		n=$((n + 1))
	done < <(find "$root" -type f -print | LC_ALL=C sort)
	[ "$n" -gt 0 ] || { echo "no files under $host" >&2; exit 1; }
	echo "  tree /$gd: $n files (skipped $skipped overlong)"
}

add_tree "$Dest" "$Src"

if [ -n "$TreeFile" ]; then
	while IFS= read -r t || [ -n "$t" ]; do
		t="${t%$'\r'}"
		t="${t#"${t%%[![:space:]]*}"}"
		t="${t%"${t##*[![:space:]]}"}"
		[ -z "$t" ] && continue
		case "$t" in \#*) continue ;; esac
		case "$t" in
			?*=*) ;;
			*) echo "bad tree entry (want guestdir=hostdir): $t" >&2; exit 1 ;;
		esac
		add_tree "${t%%=*}" "${t#*=}"
	done < "$TreeFile"
fi

[ "$lines" -gt 0 ] || { echo "no source files under $srcroot" >&2; exit 1; }

add_extra() {   # add_extra <entry> [check-limits=1]
	local e="$1" check="${2:-1}" gd hs leaf
	case "$e" in
		/?*=*) ;;
		*) echo "bad -Extra entry (want /guest/path=host/path): $e" >&2; return 1 ;;
	esac
	gd="${e%%=*}"
	hs="${e#*=}"
	[ -f "$hs" ] || { echo "extra file not found: $hs" >&2; return 1; }
	leaf="${gd##*/}"
	if [ "$check" = 1 ] && { [ "${#leaf}" -ge 95 ] || [ "${#gd}" -ge 120 ]; }; then
		echo "component/path too long for the guest: $gd" >&2
		return 1
	fi
	hs="$(cd "$(dirname "$hs")" && pwd)/$(basename "$hs")"
	add_spec "$gd" "$hs" 0
}

for e in ${Extras[@]+"${Extras[@]}"}; do
	add_extra "$e" || exit 1
done
if [ -n "$ExtraFile" ]; then
	while IFS= read -r e || [ -n "$e" ]; do
		e="${e%$'\r'}"
		e="${e#"${e%%[![:space:]]*}"}"
		e="${e%"${e##*[![:space:]]}"}"
		[ -z "$e" ] && continue
		case "$e" in \#*) continue ;; esac
		add_extra "$e" || exit 1
	done < "$ExtraFile"
fi

mkdir -p "$(dirname "$Out")"
echo "packing $lines files ($bytes bytes) from $srcroot into $Out"
if ! bash "$tools/../hdd/mkjlfs.sh" -o "$Out" -size "$Size" -ipg "$Ipg" \
     --spec-file "$spec"; then
	echo "mk_ksrc_jlfs.sh: mkjlfs.sh failed" >&2
	exit 1
fi

echo "image $Out ($(fsize "$Out") bytes), sources $bytes bytes," \
     "free for build output $((Size - bytes)) bytes"
echo "in the guest: ls /mnt/$dest; the disk root is /mnt"
exit 0
