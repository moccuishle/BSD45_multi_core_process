#!/bin/bash
#
# build_cross.sh - build a non-i386 port with its cross toolchain.
#
#   Ubuntu:           bash tools/build_cross.sh mips
#   Windows (MSYS2):  powershell tools/build_cross.ps1 -Arch arm
#                     (or: bash tools/build_cross.sh arm)
#
# The script only selects the toolchain and calls build_kernel.sh; it does not
# add any port-specific compilation rules.  Cross ports cannot link yet (the
# i386 pmap/locore layer is still missing), so --no-link is the default; set
# CROSS_LINK=1 to attempt the link as well.
#
# Extra arguments are passed straight to build_kernel.sh, e.g.
#   bash tools/build_cross.sh arm --only ctx.o
#
set -u

ws="$(cd "$(dirname "$0")/.." && pwd)"
arch="${1:-}"
[ -n "$arch" ] || { echo "usage: $0 <arm|mips> [build_kernel.sh args...]" >&2; exit 2; }
shift

os="$(uname -s 2>/dev/null)"
case "$os" in MSYS*|MINGW*|CYGWIN*) host_os=windows ;; *) host_os=unix ;; esac

case "$arch" in
arm)
	if [ "$host_os" = windows ]; then
		export PATH="/usr/bin:/c/msys64/ucrt64/bin:/c/msys64/mingw32/bin:$PATH"
		hostcc=i686-w64-mingw32-gcc
	else
		hostcc="${HOSTCC:-gcc}"
	fi
	cc=arm-none-eabi-gcc
	ld=arm-none-eabi-ld
	objcopy=arm-none-eabi-objcopy
	objdump=arm-none-eabi-objdump
	;;
mips)
	# No mipsel-linux-gnu-gcc exists in Ubuntu 26.04; tools/mipsel-clang is a
	# thin clang driver that drops the two GCC-only flags build_kernel.sh uses.
	cc="$ws/tools/mipsel-clang"
	ld=mipsel-linux-gnu-ld
	objcopy=mipsel-linux-gnu-objcopy
	objdump=mipsel-linux-gnu-objdump
	hostcc="${HOSTCC:-gcc}"
	;;
*)
	echo "build_cross.sh: unsupported arch '$arch' (expected arm or mips)" >&2
	exit 2
	;;
esac

missing=
for t in "$cc" "$ld" "$objcopy" "$objdump" "$hostcc"; do
	command -v "$t" >/dev/null 2>&1 || missing="$missing $t"
done
if [ -n "$missing" ]; then
	echo "build_cross.sh: missing tool(s):$missing" >&2
	case "$arch" in
	mips) echo "  Ubuntu: sudo apt-get install -y binutils-mipsel-linux-gnu clang" >&2 ;;
	arm)  echo "  MSYS2:  pacman -S mingw-w64-ucrt-x86_64-arm-none-eabi-gcc" >&2 ;;
	esac
	exit 1
fi

if [ -z "${CROSS_LINK:-}" ]; then
	set -- --no-link "$@"
fi

log="${CROSS_LOG:-$ws/build/${arch}_build.log}"
mkdir -p "$ws/build"
echo "cross: $arch with $cc (host cc $hostcc)"
echo "cross: log $log"

(
	cd "$ws" || exit 1
	ARCH="$arch" HOSTCC="$hostcc" \
	CROSS_CC="$cc" CROSS_LD="$ld" \
	CROSS_OBJCOPY="$objcopy" CROSS_OBJDUMP="$objdump" \
	bash build_kernel.sh "$@"
) > "$log" 2>&1
rc=$?
tail -n 20 "$log"
exit $rc
