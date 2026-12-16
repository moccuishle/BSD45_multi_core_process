#!/usr/bin/env bash
# build_all.sh - userland -> /bin/sh -> /test -> kernel -> ISO (or port blob).
#
# Mirrors build_all.ps1.  Compile-time knobs come from the environment (the
# PowerShell equivalents are -Unicode / -Define):
#   KERNEL_UNICODE=1      build kernel strings as UTF-16   (PS: -Unicode)
#   KERNEL_DEFINE=A,B     comma-separated -D macros        (PS: -Define A,B)
#   BSD45_TOOLCHAIN=native|mingw                           (no PS equivalent)
#   ARCH=i386|amd64|arm|mips|riscv|sparc|tahoe|vax         (PS: -Arch)
#
#	bash build_all.sh                 # everything
#	bash build_all.sh --no-sh         # keep the tiny libexec/sh.c stub
#	bash build_all.sh -D S10_AUTOTEST -u
#	bash build_all.sh --arch amd64    # x86-64 kernel + ISO
#	bash build_all.sh --arch riscv    # kernel + flat firmware blob
#
# S483: ARCH now reaches every step.  The userland (libc, /bin/sh, the /bin
# tools, /test) is i386 ELF32 only, so a non-x86 ARCH skips that half and
# builds just the kernel and its boot image.
set -euo pipefail
ws="$(cd "$(dirname "$0")" && pwd)"

ARCH="${ARCH:-i386}"
build_sh=1
while [ $# -gt 0 ]; do
	case "$1" in
		-D|--define)
			if [ $# -lt 2 ]; then echo "build_all.sh: $1 needs a value" >&2; exit 2; fi
			KERNEL_DEFINE="$2"; export KERNEL_DEFINE; shift 2 ;;
		-u|--unicode) KERNEL_UNICODE=1; export KERNEL_UNICODE; shift ;;
		--arch|-a)
			if [ $# -lt 2 ]; then echo "build_all.sh: $1 needs an architecture" >&2; exit 2; fi
			ARCH="$2"; shift 2 ;;
		--no-sh) build_sh=0; shift ;;
		*) echo "build_all.sh: unknown option $1" >&2; shift ;;
	esac
done
export ARCH

case "$ARCH" in
	i386|amd64) userland=1 ;;
	arm|mips|riscv|sparc|tahoe|vax) userland=0 ;;
	*) echo "build_all.sh: unknown ARCH '$ARCH'" >&2; exit 2 ;;
esac

if [ "$userland" -eq 1 ]; then
	bash "$ws/build_userland.sh"

	if [ "$build_sh" -eq 1 ]; then
		# S3: the real 4.5BSD /bin/sh (overwrites out/userland/sh.elf), plus the
		# small tools (/bin/echo, /bin/ls, ...) linked against the same libc.
		bash "$ws/build_sh.sh"
		bash "$ws/tools/build_make.sh"
		[ -f "$ws/out/userland/sh.elf" ] || { echo "sh build failed" >&2; exit 1; }
		# /test: the process/tty/tmpfs/proc self test the monitor runs.
		bash "$ws/build_sh.sh" -t test
	fi
else
	echo "== $ARCH: skipping userland (libc, /bin/sh, /bin tools are i386 ELF32)"
fi

bash "$ws/build_kernel.sh"
if [ "$userland" -eq 1 ]; then
	bash "$ws/build_iso.sh"
else
	# The six flat-blob ports: stage1 || stage2 || kernel, manifest patched.
	bash "$ws/tools/build_blob.sh" "$ARCH" "$ws/build/bsd45.elf" \
		"$ws/out/BSD45-ELF-$ARCH.img"
fi

echo
echo "Artifacts:"
ls -l "$ws/out" | sed 's/^/  /'
