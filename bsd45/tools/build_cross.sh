#!/bin/bash
#
# build_cross.sh - build a non-i386 port with its cross toolchain.
#
#   Ubuntu:           bash tools/build_cross.sh arm|amd64|mips
#   Windows (MSYS2):  powershell tools/build_cross.ps1 -Arch arm
#                     powershell tools/build_cross.ps1 -Arch amd64
#                     powershell tools/build_cross.ps1 -Arch mips
#                     (or: bash tools/build_cross.sh <arch>)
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
	# Windows: the same driver runs under MSYS2 with ucrt64 clang.  Only
	# objects are built (--no-link), so no MIPS binutils are required there.
	if [ "$host_os" = windows ]; then
		export PATH="/usr/bin:/c/msys64/ucrt64/bin:/c/msys64/mingw32/bin:$PATH"
	fi
	cc="$ws/tools/mipsel-clang"
	# clang never names a target libgcc; skip that argument in build_kernel.sh.
	export CROSS_NO_LIBGCC=1
	if command -v ld.lld >/dev/null 2>&1; then
		# LLD has the MIPS target but no MIPS binutils exist on Windows.
		ld="$ws/tools/mips-ld"
		objcopy=objcopy
		objdump=objdump
	else
		ld=mipsel-linux-gnu-ld
		objcopy=mipsel-linux-gnu-objcopy
		objdump=mipsel-linux-gnu-objdump
	fi
	hostcc="${HOSTCC:-gcc}"
	;;
amd64)
	# No x86_64-linux-gnu-gcc on the Windows host; tools/amd64-clang is the
	# same clang driver trick used for MIPS, targeting elf64-x86-64.
	if [ "$host_os" = windows ]; then
		export PATH="/usr/bin:/c/msys64/ucrt64/bin:/c/msys64/mingw32/bin:$PATH"
	fi
	cc="$ws/tools/amd64-clang"
	# clang cannot name a target libgcc (it returns the host archive).
	export CROSS_NO_LIBGCC=1
	if command -v ld.lld >/dev/null 2>&1; then
		# S526: lld links elf64-x86-64 and is the only option on this host;
		# tools/amd64-ld adds the _name/name aliases the underscore split
		# between assembly and C leaves behind.
		ld="$ws/tools/amd64-ld"
		objcopy=objcopy
		objdump=objdump
	else
		ld=x86_64-linux-gnu-ld
		objcopy=x86_64-linux-gnu-objcopy
		objdump=x86_64-linux-gnu-objdump
	fi
	hostcc="${HOSTCC:-gcc}"
	;;
*)
	echo "build_cross.sh: unsupported arch '$arch' (expected arm, amd64 or mips)" >&2
	exit 2
	;;
esac

# Only the compiler is needed for the default object-only build.  ld/objcopy/
# objdump are consulted by build_kernel.sh's link phase alone, so requiring
# them for --no-link wrongly failed the Windows mips build, where ucrt64 has
# clang but no MIPS binutils.
# 默认只编目标文件，用不到 ld/objcopy/objdump；只有 CROSS_LINK=1 才检查它们。
need="$cc"
if [ -n "${CROSS_LINK:-}" ]; then
	need="$need $ld $objcopy $objdump"
fi
missing=
for t in $need; do
	command -v "$t" >/dev/null 2>&1 || missing="$missing $t"
done
if [ -n "$missing" ]; then
	echo "build_cross.sh: missing tool(s):$missing" >&2
	case "$arch" in
	mips) echo "  Ubuntu: sudo apt-get install -y clang binutils-mipsel-linux-gnu" >&2
	      echo "  MSYS2:  pacman -S mingw-w64-ucrt-x86_64-clang" >&2 ;;
	arm)  echo "  MSYS2:  pacman -S mingw-w64-ucrt-x86_64-arm-none-eabi-gcc" >&2
	      echo "  Ubuntu: sudo apt-get install -y gcc-arm-none-eabi" >&2 ;;
	amd64) echo "  MSYS2:  pacman -S mingw-w64-ucrt-x86_64-clang" >&2
	       echo "  Ubuntu: sudo apt-get install -y gcc-x86-64-linux-gnu" >&2 ;;
	esac
	exit 1
fi

if [ -z "${CROSS_LINK:-}" ]; then
	set -- --no-link "$@"
	export CROSS_NO_LINK=1
fi

log="${CROSS_LOG:-$ws/build/${arch}_build.log}"
mkdir -p "$ws/build"
# One object tree per port: switching arches must not reuse foreign objects.
export BSD45_OBJDIR="${BSD45_OBJDIR:-$ws/build/obj-$arch}"
echo "cross: $arch with $cc (host cc $hostcc)"
echo "cross: log $log"
echo "cross: objects $BSD45_OBJDIR"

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
