#!/usr/bin/env bash
# tools-find.sh - locate the toolchain the Bash build uses.
#
#	Sourced by every build_*.sh:   . "$ws/tools-find.sh"
#
# There are two ways to produce the same artifacts, and both are supported:
#
#   native   gcc -m32 emits ELF32 directly; linked with boot/i386/kernel.ld.
#            This is the path LINUX-BUILD.md documents; it needs gcc-multilib.
#
#   mingw    gcc -m32 emits COFF; ld -m i386pe produces a PE image which
#            objcopy rewrites as elf32-i386.  This is exactly what the *.ps1
#            scripts do, so the same command lines work on Windows/MSYS2 and
#            on Linux with gcc-mingw-w64-i686 installed.
#
# Selection:
#   BSD45_TOOLCHAIN=native|mingw   force one
#   BSD45_MINGW_PREFIX=i686-w64-mingw32-   tool prefix (MINGW_PREFIX is used
#                                          by MSYS2 itself, hence the name)
#   default: native when `gcc -m32` really emits ELF32 for i386, else mingw
#
# Defines:
#   TOOLCHAIN  native|mingw
#   CC LD OBJCOPY OBJDUMP   target toolchain (command names, no paths)
#   HOSTCC                  compiler for generator programs (genassym, mknodes)
#   HOSTEXE                 "" or ".exe" - suffix host binaries get here
#   LEADUS[]                -fleading-underscore on ELF, empty on PE (the PE
#                           assembler already expects the "_" prefix)
#   CROSSBIN[]              -B <dir> pinning gcc to its own as/ld (Windows
#                           only: keeps a stale SysWOW64 zlib1.dll away from
#                           the 32-bit assembler)
set -u

have() { command -v "$1" >/dev/null 2>&1; }

case "$(uname -s 2>/dev/null)" in
	MSYS*|MINGW*|CYGWIN*) BSD45_OS=windows ;;
	*)                    BSD45_OS=unix ;;
esac
if [ "$BSD45_OS" = windows ]; then HOSTEXE=".exe"; else HOSTEXE=""; fi

HOSTCC="${HOSTCC:-$(command -v cc 2>/dev/null || command -v gcc 2>/dev/null || true)}"

# Does the local gcc/ld pair produce real ELF32 for i386?  On Windows/MSYS2 the
# answer is no: -m32 gives PE-i386 and ld has no elf_i386 emulation.
probe_native() {
	local tmp rc=1
	have gcc && have ld && have objdump || return 1
	tmp="$(mktemp -d "${TMPDIR:-/tmp}/bsd45probe.XXXXXX" 2>/dev/null)" || return 1
	printf 'int main(void){return 0;}\n' > "$tmp/t.c"
	if gcc -m32 -fno-pie -c -o "$tmp/t.o" "$tmp/t.c" 2>/dev/null &&
	   objdump -f "$tmp/t.o" 2>/dev/null | grep -qi 'elf32-i386' &&
	   gcc -m32 -fno-pie -no-pie -o "$tmp/t" "$tmp/t.o" 2>/dev/null; then
		rc=0
	fi
	rm -rf "$tmp"
	return $rc
}

setup_native() {
	TOOLCHAIN=native
	CC="${CC:-gcc}"
	LD="${LD:-ld}"
	OBJCOPY="${OBJCOPY:-objcopy}"
	OBJDUMP="${OBJDUMP:-objdump}"
	LEADUS=(-fleading-underscore)
	CROSSBIN=()
}

# Resolve one tool of the cross toolchain.  A Linux cross install ships the
# prefixed names (i686-w64-mingw32-ld); MSYS2's mingw32 package ships the
# unprefixed ones (ld.exe) next to i686-w64-mingw32-gcc.exe, so on Windows the
# bare name is the right answer - elsewhere it would be the host linker.
mingw_tool() {
	local pref="$1" bare="$2"
	if have "${p}${pref}"; then echo "${p}${pref}"; return 0; fi
	if [ "$BSD45_OS" = windows ] && have "$bare"; then echo "$bare"; return 0; fi
	return 1
}

setup_mingw() {
	local p="${BSD45_MINGW_PREFIX:-i686-w64-mingw32-}" missing=""
	if ! have "${p}gcc"; then
		if [ -n "${MINGW_BIN:-}" ] && [ -x "$MINGW_BIN/${p}gcc${HOSTEXE}" ]; then
			PATH="$MINGW_BIN:$PATH"
			export PATH
		else
			cat >&2 <<-EOF
			No i686-w64-mingw32 toolchain found (looked for ${p}gcc).
			Install one:
			  Ubuntu/Debian: sudo apt install gcc-mingw-w64-i686 binutils-mingw-w64-i686
			  MSYS2:         pacman -S mingw-w64-i686-gcc
			or set MINGW_BIN to the directory holding ${p}gcc.
			EOF
			exit 1
		fi
	fi
	TOOLCHAIN=mingw
	CC="${p}gcc"
	LD="$(mingw_tool ld ld)"         || missing="$missing ld"
	OBJCOPY="$(mingw_tool objcopy objcopy)" || missing="$missing objcopy"
	OBJDUMP="$(mingw_tool objdump objdump)" || missing="$missing objdump"
	if [ -n "$missing" ]; then
		echo "the mingw toolchain has no:$missing (install binutils-mingw-w64-i686)" >&2
		exit 1
	fi
	LEADUS=()
	CROSSBIN=()
	# The 32-bit assembler on 64-bit Windows picks up a SysWOW64 zlib1.dll and
	# dies quietly; -B at the toolchain's own bin/ avoids it.  build_kernel.ps1
	# passes the same thing (Get-CcBinArg).
	if [ "$BSD45_OS" = windows ]; then
		local dir
		dir="$(dirname "$(command -v "${p}gcc")")"
		dir="$(cd "$dir" && pwd)"
		CROSSBIN=(-B "$dir/")
	fi
}

case "${BSD45_TOOLCHAIN:-auto}" in
	native) setup_native ;;
	mingw)  setup_mingw ;;
	auto)
		if probe_native; then setup_native; else setup_mingw; fi
		;;
	*) echo "BSD45_TOOLCHAIN must be native, mingw or auto" >&2; exit 2 ;;
esac

# ---------------------------------------------------------------- multi-arch
# BSD45 has seven additional ports under kernel/arch/ (amd64, arm, mips, riscv,
# sparc, tahoe, vax).  When ARCH selects one, override the target toolchain with
# the matching GNU cross toolchain.  i386 keeps the legacy native|mingw
# selection above.  tahoe/vax have no mainstream cross toolchain and are
# refused here, once, instead of failing later inside a linker.
# The build scripts set ARCH before sourcing this file (see build_kernel.sh).
ARCH="${ARCH:-i386}"
case "$ARCH" in
	amd64)
		TOOLCHAIN=amd64
		CC="${CROSS_CC:-x86_64-linux-gnu-gcc}"
		LD="${CROSS_LD:-x86_64-linux-gnu-ld}"
		OBJCOPY="${CROSS_OBJCOPY:-x86_64-linux-gnu-objcopy}"
		OBJDUMP="${CROSS_OBJDUMP:-x86_64-linux-gnu-objdump}"
		LEADUS=(-fleading-underscore)
		CROSSBIN=()
		TARGET32=(-m64)
		;;
	arm)
		TOOLCHAIN=arm
		CC="${CROSS_CC:-arm-linux-gnueabi-gcc}"
		LD="${CROSS_LD:-arm-linux-gnueabi-ld}"
		OBJCOPY="${CROSS_OBJCOPY:-arm-linux-gnueabi-objcopy}"
		OBJDUMP="${CROSS_OBJDUMP:-arm-linux-gnueabi-objdump}"
		LEADUS=(-fleading-underscore)
		CROSSBIN=()
		# ARM gcc has no -m32: ILP32 is the only mode it has.
		TARGET32=()
		;;
	mips)
		# S483: little-endian.  boot/mips/stage2.s compares the ELF magic as
		# 0x464C457F, which is the little-endian reading of "\177ELF"; the old
		# mips-linux-gnu (big-endian) choice contradicted its own stage2.
		TOOLCHAIN=mips
		CC="${CROSS_CC:-mipsel-linux-gnu-gcc}"
		LD="${CROSS_LD:-mipsel-linux-gnu-ld}"
		OBJCOPY="${CROSS_OBJCOPY:-mipsel-linux-gnu-objcopy}"
		OBJDUMP="${CROSS_OBJDUMP:-mipsel-linux-gnu-objdump}"
		LEADUS=(-fleading-underscore)
		CROSSBIN=()
		# MIPS gcc is ILP32 by default; -m32 is an x86-only spelling.
		TARGET32=()
		;;
	riscv)
		TOOLCHAIN=riscv
		CC="${CROSS_CC:-riscv64-linux-gnu-gcc}"
		LD="${CROSS_LD:-riscv64-linux-gnu-ld}"
		OBJCOPY="${CROSS_OBJCOPY:-riscv64-linux-gnu-objcopy}"
		OBJDUMP="${CROSS_OBJDUMP:-riscv64-linux-gnu-objdump}"
		LEADUS=(-fleading-underscore)
		CROSSBIN=()
		# RV32 ILP32: the kernel port is 32-bit like i386.
		TARGET32=(-march=rv32i -mabi=ilp32 -m32)
		;;
	sparc)
		TOOLCHAIN=sparc
		CC="${CROSS_CC:-sparc-linux-gnu-gcc}"
		LD="${CROSS_LD:-sparc-linux-gnu-ld}"
		OBJCOPY="${CROSS_OBJCOPY:-sparc-linux-gnu-objcopy}"
		OBJDUMP="${CROSS_OBJDUMP:-sparc-linux-gnu-objdump}"
		LEADUS=(-fleading-underscore)
		CROSSBIN=()
		TARGET32=(-m32)
		;;
	tahoe|vax)
		# S483: no mainstream cross toolchain exists for these two; the boot
		# chain and the port are written in a common instruction subset that
		# only the target's own assembler understands (boot/<arch>/README.md).
		echo "ARCH=$ARCH has no mainstream GNU cross toolchain: assemble it with the" >&2
		echo "target's own tools.  Nothing else in the BSD45 tree needs $ARCH." >&2
		exit 2
		;;
	*)
		# -m32 for the legacy target on both paths.
		TARGET32=(-m32)
		;;
esac

find_gcc_include() {
	"$CC" -print-file-name=include 2>/dev/null | head -1
}

find_python() {
	local c
	if [ -n "${PYTHON:-}" ] && [ -x "$PYTHON" ]; then echo "$PYTHON"; return 0; fi
	for c in python3 python; do
		if have "$c" && [ "$("$c" -c 'print(1)' 2>/dev/null)" = "1" ]; then
			command -v "$c"; return 0
		fi
	done
	return 1
}

find_mkisofs() {
	local c
	if [ -n "${MKISOFS:-}" ] && [ -x "$MKISOFS" ]; then echo "$MKISOFS"; return 0; fi
	for c in mkisofs genisoimage xorriso; do
		if have "$c"; then command -v "$c"; return 0; fi
	done
	echo "mkisofs/genisoimage/xorriso not found; install genisoimage or xorriso" >&2
	return 1
}

find_qemu() {
	local c
	if [ -n "${QEMU:-}" ] && [ -x "$QEMU" ]; then echo "$QEMU"; return 0; fi
	for c in qemu-system-i386 qemu-system-i386.exe; do
		if have "$c"; then command -v "$c"; return 0; fi
	done
	return 1
}

require_tools() {
	local t
	for t in "$@"; do
		have "$t" || { echo "missing tool: $t" >&2; exit 1; }
	done
}

# One line at the top of every log, so an artifact can always be traced back to
# the toolchain that produced it.
toolchain_banner() { echo "toolchain: $TOOLCHAIN ($CC -> $LD)"; }

require_tools "$CC"
# Loader/objcopy/objdump are used by the link phase only.  A cross object-only
# build (CROSS_NO_LINK=1) has no target binutils on Windows, so do not require
# them there; --no-link never reaches the code that runs them.
if [ -z "${CROSS_NO_LINK:-}" ]; then
	require_tools "$LD" "$OBJCOPY" "$OBJDUMP"
fi
[ -n "$HOSTCC" ] || { echo "no host C compiler found (set HOSTCC)" >&2; exit 1; }
