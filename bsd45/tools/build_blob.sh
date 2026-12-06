#!/usr/bin/env bash
# build_blob.sh - assemble the flat firmware blob for the non-x86 BSD45 ports.
#
#	bash tools/build_blob.sh <arch> [kernel.elf] [out.img]
#
# The six non-x86 ports have no BIOS.  Firmware (U-Boot, OpenSBI, OpenBoot,
# a PROM) drops ONE flat blob in RAM and jumps to its first byte, so the image
# is stage1 || stage2 || kernel instead of an El Torito ISO:
#
#	+0x0000              stage1   (padded to STAGE2_OFF)
#	+STAGE2_OFF          stage2   (padded to 0x1000)
#	+STAGE2_OFF+0x1000   kernel ELF
#
# stage1 carries a "BDMF" manifest with three 4-byte fields, patched here:
#
#	+4   stage2 offset      (= STAGE2_OFF)
#	+8   kernel offset      (= STAGE2_OFF + 0x1000)
#	+12  kernel bytes
#
# The field order is the same as the x86 manifest (boot/i386/stage1.s); only
# the meaning of field 1 differs (kernel LBA vs stage2 offset).  Per-port
# constants come from boot/<arch>/README.md - keep the two in sync.
#
# Not verified: this script has never been run against a real cross toolchain
# in this tree.  It encodes the documented layout only; treat a successful run
# as "the bytes are in the right places", not as "the port boots".
set -uo pipefail
ws="$(cd "$(dirname "$0")/.." && pwd)"

ARCH="${1:-${ARCH:-}}"
kernel="${2:-$ws/build/bsd45.elf}"
if [ -z "$ARCH" ]; then
	echo "usage: $0 <arch> [kernel.elf] [out.img]" >&2
	echo "       ports: arm mips riscv sparc tahoe vax" >&2
	exit 2
fi

# ---------------------------------------------------------------- port table
# STAGE1_TEXT / STAGE2_TEXT are the link addresses in boot/<arch>/README.md.
# STAGE2_OFF is where stage2 sits inside the blob: 0x8000 when stage1 is
# padded to 32 KiB (arm/mips/riscv), 0x5000 when it is padded to 20 KiB
# (sparc/tahoe/vax).  ENDIAN is the byte order of the manifest fields.
case "$ARCH" in
	arm)   STAGE1_TEXT=0x40008000 STAGE2_TEXT=0x40090000 STAGE2_OFF=$((0x8000)) ENDIAN=le ;;
	mips)  STAGE1_TEXT=0x80010000 STAGE2_TEXT=0x80080000 STAGE2_OFF=$((0x8000)) ENDIAN=be ;;
	riscv) STAGE1_TEXT=0x80200000 STAGE2_TEXT=0x80300000 STAGE2_OFF=$((0x8000)) ENDIAN=le ;;
	# sparc/tahoe/vax: stage1 is padded to 20 KiB, so stage2 starts at +0x5000
	# and the kernel at +0x6000 (boot/<arch>/README.md).
	sparc) STAGE1_TEXT=0x4000     STAGE2_TEXT=0x9000     STAGE2_OFF=$((0x5000)) ENDIAN=be ;;
	tahoe) STAGE1_TEXT=0x4000     STAGE2_TEXT=0x9000     STAGE2_OFF=$((0x5000)) ENDIAN=le ;;
	vax)   STAGE1_TEXT=0x4000     STAGE2_TEXT=0x9000     STAGE2_OFF=$((0x5000)) ENDIAN=le ;;
	i386|amd64)
		echo "$ARCH is an x86 port: its boot image is built by build_iso.sh" >&2
		exit 2 ;;
	*)
		echo "unknown port '$ARCH' (ports: arm mips riscv sparc tahoe vax)" >&2
		exit 2 ;;
esac

# tahoe/vax have no mainstream cross toolchain (boot/README.md).  Refuse here
# instead of failing somewhere inside the compiler with an unrelated message.
case "$ARCH" in
	tahoe|vax)
		echo "no cross toolchain is known for $ARCH; its boot chain is written in" >&2
		echo "a common instruction subset and must be assembled by the target's own" >&2
		echo "assembler (see boot/$ARCH/README.md)" >&2
		exit 2 ;;
esac

ARCH="$ARCH"
export ARCH
. "$ws/tools-find.sh"
toolchain_banner

out_img="${3:-$ws/out/BSD45-ELF-$ARCH.img}"
bld="$ws/build"
mkdir -p "$ws/out"

fsize() { stat -c%s "$1" 2>/dev/null || wc -c < "$1"; }

# build_stage <src> <text> <name> -> prints the flat binary path.
# Runs inside $(...) so it must `return`, never `exit`.
build_stage() {
	local src="$1" text="$2" name="$3"
	[ -f "$src" ] || { echo "missing $src" >&2; return 1; }
	"$CC" "${TARGET32[@]}" "${CROSSBIN[@]}" -c -x assembler-with-cpp \
		-o "$bld/$name.o" "$src" || return 1
	"$LD" -Ttext "$text" -e _start -o "$bld/$name.elf" "$bld/$name.o" || return 1
	"$OBJCOPY" -O binary --only-section=.text "$bld/$name.elf" "$bld/$name.bin" || return 1
	echo "$bld/$name.bin"
}

s1="$(build_stage "$ws/boot/$ARCH/stage1.s" "$STAGE1_TEXT" "blob_${ARCH}_stage1")" ||
	{ echo "stage1 build failed for $ARCH" >&2; exit 1; }
s2="$(build_stage "$ws/boot/$ARCH/stage2.s" "$STAGE2_TEXT" "blob_${ARCH}_stage2")" ||
	{ echo "stage2 build failed for $ARCH" >&2; exit 1; }

[ -f "$kernel" ] || { echo "kernel ELF not found: $kernel" >&2; exit 1; }

n1=$(fsize "$s1"); n2=$(fsize "$s2"); nk=$(fsize "$kernel")
[ "$n1" -le "$STAGE2_OFF" ] ||
	{ echo "stage1 is $n1 bytes, does not fit $STAGE2_OFF" >&2; exit 1; }
[ "$n2" -le 4096 ] ||
	{ echo "stage2 is $n2 bytes, does not fit 4096" >&2; exit 1; }
echo "$ARCH: stage1 $n1, stage2 $n2, kernel $nk bytes"

# ---------------------------------------------------------------- assemble
rm -f "$out_img"
dd if=/dev/zero of="$out_img" bs="$STAGE2_OFF" count=1 status=none
dd if="$s1" of="$out_img" bs=1 seek=0 conv=notrunc status=none
# stage2 sits at exactly STAGE2_OFF, zero padded to one page
dd if=/dev/zero of="$bld/blob_pad" bs=4096 count=1 status=none
dd if="$s2" of="$bld/blob_pad" bs=1 seek=0 conv=notrunc status=none
cat "$bld/blob_pad" >> "$out_img"
cat "$kernel" >> "$out_img"

# ---------------------------------------------------------------- manifest
off=$(LC_ALL=C grep -abo -m1 'BDMF' "$out_img" 2>/dev/null | cut -d: -f1 || true)
[ -n "$off" ] || { echo "manifest magic BDMF not found in stage1 output" >&2; exit 1; }

# put32 <value> <offset> - one 4-byte field in the port's byte order.  The
# escapes are built as *text* first (same reason as build_iso.sh: 0x8000 has a
# zero byte that would not survive a command substitution).
put32() {
	local v=$(( $1 & 0xffffffff ))
	local b0 b1 b2 b3
	b0=$(printf %02x $((v & 0xff)))
	b1=$(printf %02x $(((v >> 8) & 0xff)))
	b2=$(printf %02x $(((v >> 16) & 0xff)))
	b3=$(printf %02x $(((v >> 24) & 0xff)))
	if [ "$ENDIAN" = "be" ]; then
		printf "\\x$b3\\x$b2\\x$b1\\x$b0"
	else
		printf "\\x$b0\\x$b1\\x$b2\\x$b3"
	fi | dd of="$out_img" bs=1 seek="$2" conv=notrunc status=none
}

koff=$((STAGE2_OFF + 0x1000))
put32 "$STAGE2_OFF" $((off + 4))
put32 "$koff"       $((off + 8))
put32 "$nk"         $((off + 12))

# The kernel must really be where the manifest says it is.
total=$(fsize "$out_img")
[ "$total" -ge $((koff + nk)) ] ||
	{ echo "blob shorter than kernel offset: $total < $((koff + nk))" >&2; exit 1; }

echo "blob: $out_img ($total bytes)"
echo "  manifest @$(printf 0x%x "$off"): stage2 +$(printf 0x%x "$STAGE2_OFF"), kernel +$(printf 0x%x "$koff"), $nk bytes, $ENDIAN"
echo "  load stage1 from $STAGE1_TEXT (firmware hands over at its first byte)"
