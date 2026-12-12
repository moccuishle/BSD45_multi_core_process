#!/usr/bin/env bash
# mk_ksrc_jlfs.sh - build a JLFS image that carries the kernel source tree.
#
# Why not the ISO: build_iso.sh masters with "mkisofs -iso-level 1", which
# truncates names to 8.3 and drops anything deeper than 6 levels.  The kernel
# tree has 1128 files, 143 of them with a base name longer than 8 characters,
# and "/usr/src/sys" + 5 levels exceeds the depth limit - the guest would see
# mangled or missing sources.  A JLFS on the writable ATA disk keeps the real
# names, so the sources live there and the guest sees them under /mnt.
#
#	bash tools/mk_ksrc_jlfs.sh
#	bash tools/mk_ksrc_jlfs.sh -Out build/ksrc.jlfs -Size 67108864 -Ipg 2048
#	bash tools/mk_ksrc_jlfs.sh \
#	    -Extra /usr/src/build_kernel_guest.sh=build_kernel_guest.sh
#
# Geometry limits: the kernel JLFS driver keeps the cylinder-group bitmap in a
# fixed 17920-byte buffer (f_cg), so cgsize = ipg/8 + size/4096/8 must stay
# below that.  64 MiB with ipg 2048 gives 8512 bytes - plenty of room left for
# the build output (sources are about 7 MiB).
#
# Bash counterpart of tools/mk_ksrc_jlfs.ps1; both feed hdd/mkjlfs.{sh,ps1},
# which paints the native CG bitmap so the guest mounts the image read-write
# without the "rebuilding allocation bitmap" pass.
set -uo pipefail

tools="$(cd "$(dirname "$0")" && pwd)"
ws="$(dirname "$tools")"

Out="$ws/build/ksrc.jlfs"
Size=67108864
Ipg=2048
Src="$ws/kernel"
Dest="/usr/src/sys"
Extras=()

usage() {
	sed -n '2,24p' "$0" | sed 's/^# \{0,1\}//'
}

while [ $# -gt 0 ]; do
	case "$1" in
		-o|-Out|--out)   Out="${2:-}"; shift 2 || shift ;;
		-Size|--size)    Size="${2:-}"; shift 2 || shift ;;
		-Ipg|--ipg)      Ipg="${2:-}"; shift 2 || shift ;;
		-Src|--src)      Src="${2:-}"; shift 2 || shift ;;
		-Dest|--dest)    Dest="${2:-}"; shift 2 || shift ;;
		-Extra|--extra)
			if [ $# -lt 2 ]; then
				echo "mk_ksrc_jlfs.sh: $1 needs /guest/path=host/path" >&2
				exit 2
			fi
			Extras+=("$2"); shift 2 ;;
		-h|--help) usage; exit 0 ;;
		*) echo "mk_ksrc_jlfs.sh: unknown option $1" >&2; exit 2 ;;
	esac
done

[ -n "$Out" ] || { echo "mk_ksrc_jlfs.sh: empty -Out" >&2; exit 2; }
[ -d "$Src" ] || { echo "kernel source tree not found: $Src" >&2; exit 1; }
[ -f "$tools/../hdd/mkjlfs.sh" ] || {
	echo "mk_ksrc_jlfs.sh: hdd/mkjlfs.sh not found" >&2; exit 1; }

srcroot="$(cd "$Src" && pwd)"
dest="${Dest#/}"

fsize() { stat -c%s "$1" 2>/dev/null || wc -c < "$1"; }

# One "dest=src" line per file.  kernel/ maps onto the image's /usr/src/sys,
# so kernel/sys/kern_exec.c becomes /usr/src/sys/sys/kern_exec.c.
spec="$(mktemp "${TMPDIR:-/tmp}/ksrc-spec-XXXXXX.txt")" || exit 2
trap 'rm -f "$spec"' EXIT
: > "$spec"

lines=0
bytes=0
add_line() {   # add_line <guestpath> <hostfile>
	local gd="$1" hs="$2" leaf
	leaf="${gd##*/}"
	# vfs_namei() keeps one component in a 48-byte buffer, and the guest path
	# buffer is 256 bytes; refuse rather than silently lose a file.
	if [ "${#leaf}" -ge 48 ]; then
		echo "component too long for the guest: $gd" >&2; exit 1
	fi
	if [ "${#gd}" -ge 128 ]; then
		echo "path too long for the guest: $gd" >&2; exit 1
	fi
	printf '%s=%s\n' "$gd" "$hs" >> "$spec"
	lines=$((lines + 1))
	bytes=$((bytes + $(fsize "$hs")))
}

while IFS= read -r full; do
	case "$full" in
		*/legacy/*|*/.git/*) continue ;;
	esac
	add_line "/$dest/${full#"$srcroot"/}" "$full"
done < <(find "$srcroot" -type f | LC_ALL=C sort)

[ "$lines" -gt 0 ] || { echo "no source files under $srcroot" >&2; exit 1; }

# Extra files (guest build script etc.) ride along in the same image.
for e in ${Extras[@]+"${Extras[@]}"}; do
	case "$e" in
		/?*=*) ;;
		*) echo "bad -Extra entry (want /guest/path=host/path): $e" >&2; exit 1 ;;
	esac
	gd="${e%%=*}"
	hs="${e#*=}"
	[ -f "$hs" ] || { echo "extra file not found: $hs" >&2; exit 1; }
	add_line "$gd" "$hs"
done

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
