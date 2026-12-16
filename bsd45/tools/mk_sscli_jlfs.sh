#!/usr/bin/env bash
# mk_sscli_jlfs.sh - pack the SSCLI 2.0 source tree into a writable JLFS image
#                    so the guest can build it with its own gcc + /bin/make.
#
# Bash counterpart of tools/mk_sscli_jlfs.ps1.
#
# Why a disk image and not the CD: the ISO is mastered with "mkisofs
# -iso-level 1" (8.3 names, depth 6), while SSCLI 2.0 has 8266 files, 52-char
# names and 98-char relative paths.  JLFS keeps real names and is read-write.
#
#	bash tools/mk_sscli_jlfs.sh
#	bash tools/mk_sscli_jlfs.sh -Size 1073741824
#	bash tools/mk_sscli_jlfs.sh -Extra "/sscli/pal-c89=$PWD/build/pal-c89"
#	bash tools/mk_sscli_jlfs.sh -ExtraTree "/sscli/hdr=$PWD/build/sscli-hdr"
#
# Geometry: 512 MiB with ipg 16384 covers the SSCLI tree plus build output.
set -uo pipefail

tools="$(cd "$(dirname "$0")" && pwd)"
ws="$(dirname "$tools")"

Src="$ws/third_party/shared-source-cli-2.0"
Out="$ws/build/sscli.jlfs"
Size=536870912
Ipg=16384
Dest="/sscli"
Extras=()
Trees=()

while [ $# -gt 0 ]; do
	case "$1" in
		-Src|--src)   Src="${2:-}"; shift 2 || shift ;;
		-Out|--out)   Out="${2:-}"; shift 2 || shift ;;
		-Size|--size) Size="${2:-}"; shift 2 || shift ;;
		-Ipg|--ipg)   Ipg="${2:-}"; shift 2 || shift ;;
		-Dest|--dest) Dest="${2:-}"; shift 2 || shift ;;
		-Extra|--extra)
			[ $# -ge 2 ] || { echo "mk_sscli_jlfs.sh: -Extra needs guestpath=hostpath" >&2; exit 2; }
			Extras+=("$2"); shift 2 ;;
		-ExtraTree|--extra-tree)
			[ $# -ge 2 ] || { echo "mk_sscli_jlfs.sh: -ExtraTree needs guestdir=hostdir" >&2; exit 2; }
			Trees+=("$2"); shift 2 ;;
		-h|--help)
			sed -n '2,18p' "$0" | sed 's/^# \{0,1\}//'; exit 0 ;;
		*) echo "mk_sscli_jlfs.sh: unknown option $1" >&2; exit 2 ;;
	esac
done

[ -d "$Src" ] || {
	echo "SSCLI source tree not found: $Src (expected the shared-source-cli-2.0 checkout)" >&2
	exit 1
}

extraFile=""
treeFile=""
cleanup() { rm -f "$extraFile" "$treeFile"; }
trap cleanup EXIT

if [ "${#Extras[@]}" -gt 0 ]; then
	extraFile="$(mktemp "${TMPDIR:-/tmp}/sscli-extra-XXXXXX.txt")" || exit 2
	printf '%s\n' "${Extras[@]}" > "$extraFile"
fi
if [ "${#Trees[@]}" -gt 0 ]; then
	treeFile="$(mktemp "${TMPDIR:-/tmp}/sscli-tree-XXXXXX.txt")" || exit 2
	printf '%s\n' "${Trees[@]}" > "$treeFile"
fi

args=(-Src "$Src" -Dest "$Dest" -Out "$Out" -Size "$Size" -Ipg "$Ipg")
[ -n "$extraFile" ] && args+=(-ExtraFile "$extraFile")
[ -n "$treeFile" ] && args+=(-TreeFile "$treeFile")
exec bash "$tools/mk_ksrc_jlfs.sh" "${args[@]}"
