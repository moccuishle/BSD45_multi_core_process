#!/usr/bin/env bash
# build_make.sh - build the BSD45 make and install it into the overlay.
#
# Bash counterpart of tools/build_make.ps1 for the native Linux toolchain.
# make.c is compiled with the same i386 flags the rest of the userland uses
# (build_sh.sh's libc header view in build/incu and object set in build/shobj)
# and linked as a static ELF32 at 0x08048000.
#
#   bash tools/build_make.sh
#   BSD45_JOBS=8 bash tools/build_make.sh
set -uo pipefail

tools="$(cd "$(dirname "$0")" && pwd)"
ws="$(dirname "$tools")"
. "$ws/tools-find.sh"

OUTDIR="${1:-$ws/out/userland}"
mkdir -p "$OUTDIR"

src="$ws/rootfs_overlay/usr/make/make.c"
incu="$ws/build/incu"
shobj="$ws/build/shobj"
[ -f "$src" ]  || { echo "missing $src" >&2; exit 1; }
[ -d "$incu" ] || { echo "missing $incu (run bash build_sh.sh first)" >&2; exit 1; }
[ -d "$shobj" ] || { echo "missing $shobj (run bash build_sh.sh first)" >&2; exit 1; }

CC="${CC:-gcc}"
LD="${LD:-ld}"
OBJCOPY="${OBJCOPY:-objcopy}"

cflags=(-m32 -std=gnu89 -O2 -ffreestanding -fno-builtin
	-fno-pie -fno-pic -fno-stack-protector
	-fno-asynchronous-unwind-tables -fno-unwind-tables
	-fno-strict-aliasing -fcommon
	-march=i386 -mno-sse -mno-sse2 -mno-mmx
	-mpreferred-stack-boundary=2
	-nostdlib -nostdinc -I "$incu")

obj="$OUTDIR/make.o"
elf="$OUTDIR/make.elf"
echo "compiling make.c"
"$CC" "${cflags[@]}" -c -o "$obj" "$src" || { echo "compile make.c failed" >&2; exit 1; }

# Libc subset that the guest linker gets as part of the userland set
# (same filter as build_make.ps1).
keep='^(lc_|crt0\.o$|syscall\.o$|libc_sys\.o$|ctype_table\.o$|histedit_stub\.o$|chkstk_ms\.o$|jmp\.o$|pthread_asm\.o$|pthread_lib\.o$)'
libobjs=()
for f in "$shobj"/*.o; do
	[ -f "$f" ] || continue
	b="${f##*/}"
	if [[ "$b" =~ $keep ]]; then libobjs+=("$f"); fi
done
[ "${#libobjs[@]}" -gt 0 ] || { echo "no libc objects in $shobj" >&2; exit 1; }
echo "linking against ${#libobjs[@]} libc objects"

libgcc="$("$CC" -m32 -print-libgcc-file-name 2>/dev/null || true)"
[ -f "$libgcc" ] || libgcc=""

if [ "${TOOLCHAIN:-native}" = mingw ]; then
	pe="$OUTDIR/make.pe"
	"$LD" -m i386pe -Ttext 0x08048000 -e _start --subsystem console \
		-o "$pe" "$obj" "${libobjs[@]}" ${libgcc:+"$libgcc"} || {
		echo "link make failed" >&2; exit 1; }
	"$OBJCOPY" -O elf32-i386 -R .idata -R .reloc "$pe" "$elf" || {
		echo "objcopy make failed" >&2; exit 1; }
else
	"$LD" -m elf_i386 -Ttext 0x08048000 -e _start -o "$elf" \
		"$obj" "${libobjs[@]}" ${libgcc:+"$libgcc"} || {
		echo "link make failed" >&2; exit 1; }
fi

dst="$ws/rootfs_overlay/bin/make"
cp -f "$elf" "$dst"
echo "installed $dst ($(stat -c%s "$dst" 2>/dev/null || wc -c < "$dst") bytes)"
exit 0
