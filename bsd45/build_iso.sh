#!/usr/bin/env bash
# build_iso.sh - build the x86 El Torito boot image and the BSD45-ELF ISO, or
#                hand the six non-x86 ports to tools/build_blob.sh.
#
#	bash build_iso.sh [kernel.elf] [out.iso] [kernel_lba]
#	ARCH=amd64 bash build_iso.sh          # 64-bit stage2, elf_x86_64 link
#
# The x86 ISO is an ISO9660 volume with a 4 KiB no-emulation boot image
# (stage1 || stage2), and the kernel ELF appended verbatim at CD sector 65536
# (128 MiB) - stage 2 reads it from there, so the kernel is not part of the
# filesystem tree.  Note: ISO LBAs are 2048-byte CD sectors here, while the
# disk install uses 512-byte LBAs (see install.c D_KERNEL_LBA).
# arm/mips/riscv/sparc/tahoe/vax have no BIOS and no El Torito: their image is
# one flat blob (stage1 || stage2 || kernel) assembled by tools/build_blob.sh.
set -uo pipefail
ws="$(cd "$(dirname "$0")" && pwd)"
. "$ws/tools-find.sh"

ARCH="${ARCH:-i386}"
kernel="${1:-$ws/build/bsd45.elf}"
out_iso="${2:-$ws/out/BSD45-ELF-x86.iso}"
# Keep in sync with build_iso.ps1 default (65536 CD sectors = 128 MiB).
kernel_lba="${3:-65536}"

case "$ARCH" in
	arm|mips|riscv|sparc|tahoe|vax)
		# Flat firmware blob, not an ISO; the third x86 argument (LBA) means
		# nothing here, so the blob builder takes [arch] [kernel] [out.img].
		exec bash "$ws/tools/build_blob.sh" "$ARCH" "$kernel" \
			"$ws/out/BSD45-ELF-$ARCH.img"
		;;
	amd64)
		out_iso="$ws/out/BSD45-ELF-amd64.iso"
		iso_label=BSD45_ELF_AMD64
		;;
	i386)
		iso_label=BSD45_ELF_X86
		;;
	*)
		echo "unknown ARCH '$ARCH' (i386, amd64, arm, mips, riscv, sparc, tahoe, vax)" >&2
		exit 2
		;;
esac

bld="$ws/build"
boot="$ws/boot"
out="$ws/out"
isodir="$bld/isodir"
toolchain_banner

mkiso="$(find_mkisofs)"
mkdir -p "$out"
rm -rf "$isodir"; mkdir -p "$isodir"

fsize() { stat -c%s "$1" 2>/dev/null || wc -c < "$1"; }

# build_stage <src> <text> <name> <entry> [mode]
# mode=32 (default) assembles 16/32-bit code, mode=64 assembles 64-bit code and
# links it with elf_x86_64 - amd64's stage1 is still 16-bit, only stage2 is 64.
# Runs inside $(...) so it must `return`, never `exit`.
build_stage() {
	local src="$1" text="$2" name="$3" entry="$4" mode="${5:-32}"
	local tflags=("${CROSSBIN[@]}") emu=elf_i386
	if [ "$mode" = 64 ]; then
		tflags=(-m64); emu=elf_x86_64
	else
		tflags=("${TARGET32[@]}" "${CROSSBIN[@]}")
		[ "$ARCH" = i386 ] || tflags=(-m32)
	fi
	"$CC" "${tflags[@]}" -c -x assembler-with-cpp \
		-o "$bld/$name.o" "$src" || return 1
	if [ "$TOOLCHAIN" = mingw ]; then
		"$LD" -m i386pe -Ttext "$text" -e "$entry" --subsystem console \
			--disable-reloc-section -o "$bld/$name.img" "$bld/$name.o" 2>/dev/null || return 1
	else
		"$LD" -m "$emu" -Ttext "$text" -e "$entry" -o "$bld/$name.img" \
			"$bld/$name.o" || return 1
	fi
	"$OBJCOPY" -O binary --only-section=.text "$bld/$name.img" "$bld/$name.bin" || return 1
	echo "$bld/$name.bin"
}

# amd64 keeps the i386 chain shapes (512-byte boot sector, stage2 at +512) but
# its stage2 is 64-bit and its entry symbol is _start64.
if [ "$ARCH" = amd64 ]; then
	s2_entry=_start64; s2_mode=64
else
	s2_entry=_start32; s2_mode=32
fi

s1="$(build_stage "$boot/$ARCH/stage1.s" 0x7C00  stage1 _start 32)" || { echo "stage1 build failed" >&2; exit 1; }
s2="$(build_stage "$boot/$ARCH/stage2.s" 0x90000 "stage2" "$s2_entry" "$s2_mode")" || { echo "stage2 build failed" >&2; exit 1; }
n1=$(fsize "$s1"); n2=$(fsize "$s2")
[ "$n1" -eq 512 ] || { echo "stage1 must be 512 bytes, got $n1" >&2; exit 1; }
echo "stage1 $n1 bytes, stage2 $n2 bytes"

# boot image = stage1 || stage2, padded to 4 KiB
img="$bld/boot.img"
dd if=/dev/zero of="$img" bs=4096 count=1 status=none
dd if="$s1" of="$img" bs=1 seek=0 conv=notrunc status=none
dd if="$s2" of="$img" bs=1 seek=512 conv=notrunc status=none

# patch the manifest: "BDMF" lba bytes stage2size
off=$(LC_ALL=C grep -abo -m1 'BDMF' "$img" 2>/dev/null | cut -d: -f1 || true)
[ -n "$off" ] || { echo "manifest magic not found" >&2; exit 1; }
# Little-endian dword writer.  The escapes are built as *text* first so no NUL
# byte ever has to survive a command substitution (8192 begins with 0x00).
put32() {  # put32 <value> <offset>
	local v=$(( $1 & 0xffffffff ))
	printf "\\x$(printf %02x $((v & 0xff)))\\x$(printf %02x $(((v >> 8) & 0xff)))\\x$(printf %02x $(((v >> 16) & 0xff)))\\x$(printf %02x $(((v >> 24) & 0xff)))" |
		dd of="$img" bs=1 seek="$2" conv=notrunc status=none
}
put32 "$kernel_lba" $((off + 4))
put32 "$(fsize "$kernel")" $((off + 8))
put32 "$n2" $((off + 12))

cp -f "$kernel" "$isodir/BSD45.ELF"
mkdir -p "$isodir/bin" "$isodir/sbin"
# Keep in sync with build_iso.ps1 and with the tool list in build_sh.sh.
for pair in "sh:bin/SH.ELF" "init:sbin/INIT.ELF" "hello:HELLO.ELF" "test:TEST.ELF" \
            "ls:bin/LS.ELF" "mkdir:bin/MKDIR.ELF" "rmdir:bin/RMDIR.ELF" "cat:bin/CAT.ELF" "echo:bin/ECHO.ELF" \
            "kill:bin/KILL.ELF" "sleep:bin/SLEEP.ELF" "rm:bin/RM.ELF" "cp:bin/CP.ELF" \
            "mv:bin/MV.ELF" "wc:bin/WC.ELF" "grep:bin/GREP.ELF" "head:bin/HEAD.ELF" \
            "tail:bin/TAIL.ELF" "df:bin/DF.ELF" "mount:bin/MOUNT.ELF" "ps:bin/PS.ELF" \
            "uname:bin/UNAME.ELF" "kdebug:bin/KDEBUG.ELF" "true:bin/TRUE.ELF" "false:bin/FALSE.ELF" \
            "date:bin/DATE.ELF" "vmstat:bin/VMSTAT.ELF" \
            "mmaptest:bin/MMAPTEST.ELF" "subtest:bin/SUBTEST.ELF" \
            "pthread:bin/PTHREAD.ELF" "schedtest:bin/SCHEDTEST.ELF" "pthpreempt:bin/PTHPRE.ELF" \
            "pthmain:bin/PTHMAIN.ELF" \
            "spin:bin/SPIN.ELF" "cowtest:bin/COWTEST.ELF" \
            "crash:bin/CRASH.ELF" "badptr:bin/BADPTR.ELF" \
            "ipctest:bin/IPCTEST.ELF" \
            "proctest:bin/PROCTEST.ELF" \
            "aiotest:bin/AIOTEST.ELF" "rdstress:bin/RDSTRESS.ELF" "uring:bin/uring.ELF" \
            "fdbench:bin/FDBENCH.ELF" "cpubench:bin/CPUBENCH.ELF" \
            "mkfs.jlfs:bin/MKFS.JLF" \
            "yacc:bin/YACC.ELF" "flex:bin/FLEX.ELF" "ccom:bin/CCOM.ELF"; do
	name="${pair%%:*}"; dst="${pair#*:}"
	[ -f "$ws/out/userland/$name.elf" ] && cp -f "$ws/out/userland/$name.elf" "$isodir/$dst"
done

# S544: build the i386 JLFS *rootfs* image that the in-guest `install`
# command writes to the virtual disk.  Its content is the rootfs_overlay
# hierarchy (bin core etc home include sbin tmp usr ...), /bin filled with
# every libexec program and /sbin carrying init plus the kernel itself.
# The old make_install_jlfs.sh packed a hard-coded 24-entry probe list.
if bash "$ws/hdd/make_rootfs_jlfs.sh" "$ws/hdd/BSD45.ROOTFS.JLFS"; then
	jlfs_img="$ws/hdd/BSD45.ROOTFS.JLFS"
	if [ -f "$jlfs_img" ]; then
		cp -f "$jlfs_img" "$isodir/BSD45.JLFS"
		echo "BSD45.JLFS (rootfs): $(fsize "$jlfs_img") bytes"
		# S545: 内核启动区间（/sbin/bsd45.elf 的连续数据块），install 写进 MBR。
		kbt="${jlfs_img%.*}.KBT"
		if [ ! -f "$kbt" ]; then
			echo "ERROR: missing $kbt (kernel boot extent)" >&2
			exit 1
		fi
		cp -f "$kbt" "$isodir/BSD45.KBT"
		echo "BSD45.KBT: $(cat "$kbt")"
	fi
else
	echo "ERROR: make_rootfs_jlfs.sh failed, BSD45.JLFS not shipped" >&2
	exit 1
fi

cp -f "$img" "$isodir/boot.img"

# rootfs_overlay/ is copied on top of the ISO root (/etc/profile, /README.TXT).
# Sync with build_iso.ps1: usr/edg30 (16 MB) and usr/shared-source-cli-2.0-master
# (175 MB) live on the JLFS data disk, not in the ISO.
if [ -d "$ws/rootfs_overlay" ]; then
	for item in "$ws/rootfs_overlay"/*; do
		[ -e "$item" ] || continue
		base="$(basename "$item")"
		[ "$base" = ".keep" ] && continue
		if [ -d "$item" ]; then
			mkdir -p "$isodir/$base"
			for sub in "$item"/*; do
				[ -e "$sub" ] || continue
				sb="$(basename "$sub")"
				[ "$sb" = ".keep" ] && continue
				if [ "$base" = "usr" ]; then
					case "$sb" in edg30|shared-source-cli-2.0-master) continue ;; esac
				fi
				cp -a "$sub" "$isodir/$base/"
			done
		else
			cp -a "$item" "$isodir/"
		fi
	done
fi
# S574: stage the libc header tree into /usr/include (mirrors build_iso.ps1).
bash "$ws/tools/stage_guest_headers.sh" -Dest "$isodir/usr/include" -Arch "$ARCH"
find "$isodir" -name .keep -delete 2>/dev/null

rm -f "$out_iso"
case "$(basename "$mkiso")" in
	xorriso) "$mkiso" -as mkisofs -quiet -iso-level 1 -V "$iso_label" \
	             -b boot.img -c boot.cat -no-emul-boot -boot-load-size 8 \
	             -o "$out_iso" "$isodir" ;;
	*)       "$mkiso" -quiet -iso-level 1 -V "$iso_label" \
	             -b boot.img -c boot.cat -no-emul-boot -boot-load-size 8 \
	             -o "$out_iso" "$isodir" ;;
esac || { echo "mkisofs failed" >&2; exit 1; }

# pad to the kernel LBA, append the ELF kernel, pad to a CD sector
iso_size=$(fsize "$out_iso")
target=$((kernel_lba * 2048))
[ "$iso_size" -le "$target" ] || { echo "ISO already larger than kernel LBA" >&2; exit 1; }
# Pad in 4 KiB blocks (bs=1 over ~8 MB would take millions of writes).
pad_bytes=$((target - iso_size))
pad_blocks=$((pad_bytes / 4096))
pad_rest=$((pad_bytes % 4096))
[ "$pad_blocks" -gt 0 ] && dd if=/dev/zero bs=4096 count="$pad_blocks" status=none >> "$out_iso"
[ "$pad_rest" -gt 0 ] && dd if=/dev/zero bs=1 count="$pad_rest" status=none >> "$out_iso"
cat "$kernel" >> "$out_iso"
kbytes=$(fsize "$kernel")
pad2=$(( (2048 - (kbytes % 2048)) % 2048 ))
[ "$pad2" -gt 0 ] && dd if=/dev/zero bs="$pad2" count=1 status=none >> "$out_iso"

final=$(fsize "$out_iso")
[ "$final" -ge $((target + kbytes)) ] ||
	{ echo "kernel injection failed: $final < $((target + kbytes))" >&2; exit 1; }

echo "ISO: $out_iso ($final bytes), $ARCH kernel at LBA $kernel_lba"
