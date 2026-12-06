#!/usr/bin/env bash
# build_kernel.sh - build the 4.5BSD-Lite2 i386 kernel as ELF32.
#
#	bash build_kernel.sh                 # full build
#	bash build_kernel.sh --no-link       # objects only
#	bash build_kernel.sh --only usermode.o
#
# Environment (the PowerShell switches, as variables):
#   ARCH=i386  KERNEL_UNICODE=1  KERNEL_DEFINE=A,B  BSD45_TOOLCHAIN=native|mingw
#
# Mirrors build_kernel.ps1.  On the mingw path the image is linked as a PE at
# KERNBASE and rewritten with objcopy; on the native path gcc emits ELF32 and
# boot/i386/kernel.ld places it at the same addresses.  Either way stage2 finds
# the same PT_LOAD segments.
set -uo pipefail
ws="$(cd "$(dirname "$0")" && pwd)"

# ARCH must be set before sourcing tools-find.sh: it selects the cross toolchain.
ARCH="${ARCH:-i386}"
. "$ws/tools-find.sh"

src="$ws/kernel"
bld="$ws/build"
obj="$bld/obj"
inc="$bld/inc"
gen="$bld/gen"
mkdir -p "$bld" "$obj" "$gen" "$inc/sys" "$inc/vm" "$inc/machine" "$inc/$ARCH" "$inc/lib" "$inc/libkern"
toolchain_banner

no_link=0
only=""
while [ $# -gt 0 ]; do
	case "$1" in
		--no-link|-n) no_link=1; shift ;;
		--only|-o)    only="${2:-}"; shift 2 ;;
		*) echo "usage: $0 [--no-link] [--only obj.o]" >&2; exit 2 ;;
	esac
done

step() { echo "== $1"; }
fail=0

# ---------------------------------------------------------------- headers
step "headers"
cp -f "$src/include/sys/"*.h      "$inc/sys/"      2>/dev/null
cp -f "$src/vm/"*.h               "$inc/vm/"       2>/dev/null

# <machine/*.h> is assembled here rather than checked in as a second copy of
# the x86 headers.  Three layers, later wins:
#   1. kernel/include/$ARCH/              per-architecture base
#   2. kernel/include/machine/            architecture-neutral (ansi/float/limits)
#   3. kernel/arch/$ARCH/include/machine/ optional per-port overrides
mach_base="$src/include/$ARCH"
if [ ! -d "$mach_base" ]; then
	echo "  note: kernel/include/$ARCH absent, using include/i386 for <machine/*.h>" >&2
	mach_base="$src/include/i386"
fi
cp -f "$mach_base/"*.h                          "$inc/machine/" 2>/dev/null
cp -f "$src/include/machine/"*.h                "$inc/machine/" 2>/dev/null
cp -f "$src/arch/$ARCH/include/machine/"*.h     "$inc/machine/" 2>/dev/null
mkdir -p "$inc/$ARCH"
cp -f "$inc/machine/"*.h                        "$inc/$ARCH/"   2>/dev/null

cp -f "$src/lib/libkern.h"        "$inc/lib/libkern.h" 2>/dev/null
# 4.5BSD's <sys/systm.h> still includes <libkern/libkern.h>; keep a copy at
# that old path, exactly like build_kernel.ps1.
cp -f "$src/lib/libkern.h"        "$inc/libkern/libkern.h" 2>/dev/null

# S484: register_t is a machine word.  The i386 header (also used as the
# fallback base for the new ports) says int; amd64 needs long.
if ! grep -q 'typedef int register_t;' "$inc/machine/types.h" 2>/dev/null; then
	if [ "$ARCH" = amd64 ]; then
		printf '\ntypedef long register_t;\ntypedef unsigned long u_register_t;\n' >> "$inc/machine/types.h"
	else
		printf '\ntypedef int register_t;\ntypedef unsigned int u_register_t;\n' >> "$inc/machine/types.h"
	fi
fi

cat > "$inc/string.h" <<'EOF'
#ifndef _STRING_H_
#define _STRING_H_
#include <sys/types.h>
unsigned int	strlen(const char *);
int		strcmp(const char *, const char *);
int		strncmp(const char *, const char *, unsigned int);
int		bcmp(const void *, const void *, unsigned int);
void		bcopy(const void *, void *, unsigned int);
void		bzero(void *, unsigned int);
void *		memcpy(void *, const void *, unsigned int);
void *		memmove(void *, const void *, unsigned int);
void *		memset(void *, int, unsigned int);
#endif
EOF

# S484: byte order is a property of the port, not of the tree.  sparc is the
# only big-endian port; every other one (i386, amd64, arm, mipsle, riscv, tahoe,
# vax) is little-endian.  This used to be hard-coded to little-endian.
case "$ARCH" in
	sparc) BYTE_ORDER_MACRO=_BIG_ENDIAN ;;
	*)     BYTE_ORDER_MACRO=_LITTLE_ENDIAN ;;
esac
cat > "$inc/machine/endian.h" <<EOF
#ifndef _MACHINE_ENDIAN_H_
#define _MACHINE_ENDIAN_H_
#define _LITTLE_ENDIAN 1234
#define _BIG_ENDIAN 4321
#define _PDP_ENDIAN 3412
#define _BYTE_ORDER $BYTE_ORDER_MACRO
#define LITTLE_ENDIAN _LITTLE_ENDIAN
#define BIG_ENDIAN _BIG_ENDIAN
#define PDP_ENDIAN _PDP_ENDIAN
#define BYTE_ORDER _BYTE_ORDER
#endif
EOF

cat > "$inc/machine/stdarg.h" <<'EOF'
#ifndef _MACHINE_STDARG_H_
#define _MACHINE_STDARG_H_
#include <stdarg.h>
#endif
EOF

printf '#define NISA 0\n' > "$gen/isa.h"
printf '#define NCOM 0\n' > "$gen/com.h"
printf '#define NPX 0\n'  > "$gen/npx.h"
printf '#define NWD 0\n'  > "$gen/wd.h"
printf '#define NFD 0\n'  > "$gen/fd.h"

# ---------------------------------------------------------------- assym.s
# genassym must see the *target* i386 layout, so it is compiled with the target
# compiler at -m32, but it runs on the host: with the mingw toolchain on
# Windows that is a 32-bit PE, with native gcc it is a 32-bit ELF.
step "genassym"
genassym_src="$src/arch/i386/i386/genassym.c"
[ -f "$src/arch/$ARCH/genassym.c" ] && genassym_src="$src/arch/$ARCH/genassym.c"
# S484: genassym is a *host* program that prints target struct offsets, so it
# has to be compiled for the target word size.  i386 keeps -m32 (also used as
# the stand-in for the 32-bit ports, whose ILP32 layout matches); amd64 needs
# -m64 or every offset it prints is wrong for the port.
case "$ARCH" in
amd64) genassym_flags=(-m64) ;;
*)     genassym_flags=(-m32) ;;
esac
if [ "$ARCH" != i386 ] && [ "$ARCH" != amd64 ]; then
	echo "  note: $ARCH has no runnable host binary; genassym offsets are the host" >&2
	echo "        ILP32 layout, not measured on the target (see §7.16.4)" >&2
fi
"$HOSTCC" "${genassym_flags[@]}" -O1 -std=gnu89 -fno-strict-aliasing -mno-ms-bitfields \
	-I "$inc" -DKERNEL -o "$bld/genassym$HOSTEXE" "$genassym_src" || {
	echo "genassym build failed" >&2; exit 1; }
"$bld/genassym$HOSTEXE" > "$bld/assym.s" || { echo "genassym run failed" >&2; exit 1; }
if [ ! -s "$bld/assym.s" ]; then echo "genassym produced no output" >&2; exit 1; fi
echo "  assym.s: $(stat -c%s "$bld/assym.s" 2>/dev/null || wc -c < "$bld/assym.s") bytes"

cat > "$bld/vector.s" <<'EOF'
/*
 * vector.s - device interrupt stubs.
 * Normally generated by config(8); this kernel attaches no ISA drivers,
 * so the table is empty.  8259 stubs come from i386/isa/icu.s.
 */
EOF

# ---------------------------------------------------------------- blobs
# The two on-disk boot stages and the AP trampoline are linked at fixed
# addresses and embedded as flat byte arrays: `install` writes stage1_hdd and
# stage2 to the ATA disk, and smp.c copies ap_tramp_bin below 1 MB for the APs.
# All three are position-dependent, so -Ttext + objcopy -O binary.
step "boot stages + AP trampoline"
build_raw_stage() {   # build_raw_stage <src> <text> <name> <entry>
	local s="$1" text="$2" name="$3" entry="$4"
	local o="$bld/$name.embed.o" img="$bld/$name.embed.img" raw="$bld/$name.embed.bin"
	# S483: the four non-x86 ports do not share the i386 linker emulation; let
	# their cross ld pick its own default instead of forcing elf_i386.
	local emu=()
	[ "$ARCH" = i386 ] && emu=(-m elf_i386)
	# The raw stages are assembled before arch_cflags() is defined, so the
	# per-port ISA flags have to be repeated here (arm/mips only).
	local af=()
	case "$ARCH" in
	arm)  af=(-marm -march=armv7-a) ;;
	mips) af=(-march=mips32 -mabi=32 -EL) ;;
	esac

	"$CC" "${CROSSBIN[@]}" "${TARGET32[@]}" ${af[@]+"${af[@]}"} -c -x assembler-with-cpp -o "$o" "$s" || return 1
	if [ "$TOOLCHAIN" = mingw ]; then
		"$LD" -m i386pe -Ttext "$text" -e "$entry" --subsystem console \
			--disable-reloc-section -o "$img" "$o" 2>/dev/null || return 1
	else
		"$LD" ${emu[@]+"${emu[@]}"} -Ttext "$text" -e "$entry" -o "$img" "$o" 2>/dev/null || return 1
	fi
	"$OBJCOPY" -O binary --only-section=.text "$img" "$raw" || return 1
	echo "$raw"
}

fsize() { stat -c%s "$1" 2>/dev/null || wc -c < "$1"; }

# S483: stage1_hdd/stage2 are x86 disk stages (`install` writes them to the ATA
# disk).  The six flat-blob ports have no on-disk stage to embed - their boot
# chain is part of the firmware blob (tools/build_blob.sh) - so only the AP
# trampoline is embedded there.
case "$ARCH" in
i386|amd64)
	s1h="$(build_raw_stage "$ws/boot/i386/stage1_hdd.s" 0x7C00 stage1_hdd _start)" || {
		echo "stage1_hdd build failed" >&2; exit 1; }
	s2e="$(build_raw_stage "$ws/boot/i386/stage2.s" 0x90000 stage2 _start32)" || {
		echo "stage2 (embed) build failed" >&2; exit 1; }
	;;
*)
	s1h=""; s2e=""
	echo "  $ARCH: no on-disk stage to embed (boot chain lives in the firmware blob)"
	;;
esac

apt="$(build_raw_stage "$src/arch/$ARCH/ap_tramp.s" 0x7000 ap_tramp _ap_tramp_start)" || {
	echo "ap_tramp build failed" >&2; exit 1; }

if [ -n "$s1h" ]; then
	n1h=$(fsize "$s1h")
	if [ "$n1h" -ne 512 ]; then
		echo "stage1_hdd must be 512 bytes, got $n1h" >&2; exit 1
	fi
	# S412: smp.c patches the data block at offset 0x300 and the entry pointer
	# at 0x312, so the blob must reach 0x316.  (The PE link pads .text a little
	# further; the ELF link stops exactly at _ap_tramp_end, which is 0x316.)
	# The patch offsets are i386/amd64 trampoline layout, not a generic rule.
	if [ "$(fsize "$apt")" -lt $((0x316)) ]; then
		echo "ap_tramp too small: $(fsize "$apt") bytes" >&2; exit 1
	fi
	echo "  embedded: stage1_hdd $n1h, stage2 $(fsize "$s2e"), ap_tramp $(fsize "$apt") bytes"
else
	echo "  embedded: ap_tramp $(fsize "$apt") bytes"
fi

append_bytes() {   # append_bytes <cname> <file>
	local cname="$1" p="$2" n=0
	echo "const unsigned char ${cname}[] = {"
	if [ -f "$p" ]; then
		od -An -v -tx1 "$p" | awk '{ for (i=1;i<=NF;i++) printf "0x%s,", $i; printf "\n" }'
		n=$(fsize "$p")
	fi
	echo "};"
	echo "const unsigned int ${cname}_len = $n;"
}

{
	echo "/* generated by build_kernel.sh */"
	for name in hello init; do
		append_bytes "${name}_elf" "$ws/out/userland/$name.elf"
	done
	append_bytes "stage1_hdd_bin" "$s1h"
	append_bytes "stage2_bin" "$s2e"
	append_bytes "ap_tramp_bin" "$apt"
} > "$bld/embed.c"

# ---------------------------------------------------------------- flags
# S484: the x86 code-generation flags used to be unconditional, so every
# non-x86 port was handed -march=i386/-mpreferred-stack-boundary=2 and could
# never compile even though the code itself is machine independent.  They now
# live in ARCH_CFLAGS.  The i386 entry is the exact previous flag set, in the
# previous order, so the i386 object code does not change.
arch_cflags() {
	case "$ARCH" in
	i386)
		echo "-march=i386 -mno-sse -mno-sse2 -mno-mmx -mno-avx -mno-ms-bitfields -mpreferred-stack-boundary=2"
		;;
	amd64)
		# freestanding 64-bit kernel: no red zone (interrupts use the same
		# stack), kernel code model (the image is linked in the top 2 GiB).
		echo "-m64 -mcmodel=kernel -mno-red-zone -mno-sse -mno-sse2 -mno-mmx -mno-avx"
		;;
	arm)
		echo "-marm -march=armv7-a -mfloat-abi=soft -mno-unaligned-access"
		;;
	mips)
		echo "-march=mips32 -mabi=32 -EL -mno-abicalls -G0"
		;;
	riscv)
		# -march/-mabi already come from TARGET32 (rv32i / ilp32).
		echo ""
		;;
	sparc)
		echo "-mcpu=v8 -fno-strict-aliasing"
		;;
	tahoe|vax)
		# Unreachable in practice: tools-find.sh refuses these two where the
		# toolchain is chosen.  Listed so tools/check_ports.sh can see that
		# every port is accounted for.
		echo ""
		;;
	esac
}

cflags=("${TARGET32[@]}" "${CROSSBIN[@]}" "${LEADUS[@]}"
	-std=gnu89 -O2 -ffreestanding
	-fno-pie -fno-pic -fcommon -fno-builtin
	-fno-stack-protector -fno-asynchronous-unwind-tables
	-fno-unwind-tables -fno-tree-loop-distribute-patterns
	# unquoted on purpose: one word per flag, and an empty entry (riscv,
	# where TARGET32 already carries -march/-mabi) adds nothing at all.
	$(arch_cflags)
	-ffunction-sections -fdata-sections
	-nostdinc -I "$inc" -I "$gen" -I "$src"
	-I "$src/arch" -I "$src/fs" -I "$src/driver" -I "$src/net"
	-isystem "$(find_gcc_include)" -DKERNEL "-DARCH_$ARCH")
if [ "${KERNEL_UNICODE:-0}" = "1" ]; then
	cflags+=(-DKERNEL_UNICODE=1)
fi
# Equivalent of build_kernel.ps1 -Define: comma-separated compile-time macros,
# e.g. KERNEL_DEFINE=S10_AUTOTEST or KERNEL_DEFINE=S10_AUTOTEST,VM_INSTALL_AUTOTEST
if [ -n "${KERNEL_DEFINE:-}" ]; then
	IFS=',' read -ra _defs <<< "$KERNEL_DEFINE"
	for d in "${_defs[@]}"; do
		[ -n "$d" ] && cflags+=("-D$d")
	done
fi

# S438: the compiles run in parallel - one compiler process per file, at most
# $JOBS at a time (BSD45_JOBS overrides; default = nproc).  Compiling 50 files
# one after another is what made a kernel build take minutes on any machine,
# no matter how many cores it had.
# 中文：编译改为并行——每个文件一个编译器进程，同时最多 $JOBS 个（BSD45_JOBS
# 可覆盖，默认 nproc）。50 个文件顺序编译，就是内核构建在任何机器上都要几分钟
# 的原因，核多也没用。
JOBS="${BSD45_JOBS:-$(nproc 2>/dev/null || echo 2)}"
[ "$JOBS" -ge 1 ] 2>/dev/null || JOBS=2
FAILED="$bld/.failed"
: > "$FAILED"

compile_c() {
	local file="$1" out="$2" log
	if [ ! -f "$file" ]; then echo "FAIL $file (missing)"; echo "$out" >> "$FAILED"; return 1; fi
	log="$("$CC" "${cflags[@]}" -c -o "$out" "$file" 2>&1)"
	if [ $? -ne 0 ]; then
		echo "FAIL $file"; echo "$log" | head -40 | sed 's/^/   /'; echo "$out" >> "$FAILED"; return 1
	fi
	return 0
}

assemble() {
	local file="$1" out="$2" log
	if [ ! -f "$file" ]; then echo "FAIL $file (missing)"; echo "$out" >> "$FAILED"; return 1; fi
	log="$("$CC" "${TARGET32[@]}" "${CROSSBIN[@]}" $(arch_cflags) -c -x assembler-with-cpp -nostdinc \
		-I "$bld" -I "$inc" -I "$gen" -I "$src" -I "$src/arch" -I "$src/fs" \
		-I "$src/driver" -I "$src/net" -I "$inc/sys" -DKERNEL -DLOCORE \
		-o "$out" "$file" 2>&1)"
	if [ $? -ne 0 ]; then
		echo "FAIL $file"; echo "$log" | head -40 | sed 's/^/   /'; echo "$out" >> "$FAILED"; return 1
	fi
	return 0
}

# ---------------------------------------------------------------- compile
step "compiling"
objects=()
# kind:path - the same set build_kernel.ps1 compiles, in the same order.
# ap_tramp.s is NOT in this list: it is a raw blob linked at 0x7000 and
# embedded through embed.c above (S412).
# i386 keeps its historic isa/ and i386/ subdirectories.  The four BSD45
# ports keep the same file set at the top level of arch/<ARCH>/.
if [ "$ARCH" = i386 ]; then
	arch_locore="$src/arch/i386/isa/locore.s"
	arch_pmap="$src/arch/i386/isa/pmap.c"
	arch_machdep="$src/arch/i386/isa/machdep.c"
	arch_cons="$src/arch/i386/i386/cons.c"
else
	arch_locore="$src/arch/$ARCH/locore.s"
	# pmap/machdep are folded into the port's smp.c/ctx.c for now; a stub
	# keeps the link line stable until the per-arch MMU layer lands.
	arch_pmap="$src/arch/$ARCH/ctx.c"
	arch_machdep="$src/arch/$ARCH/smp.c"
	arch_cons="$src/arch/$ARCH/cons.c"
fi

sources=(
	"asm:$arch_locore"
	"c:$arch_pmap"
	"c:$arch_machdep"
	"c:$arch_cons"
	"c:$src/lib/bcmp.c"
	"c:$src/lib/strcmp.c"
	"c:$src/lib/strlen.c"
	"c:$src/lib/strings.c"
	"c:$src/sys/usermode.c"
	"asm:$src/arch/$ARCH/usermode_asm.s"
	"c:$bld/embed.c"
	"c:$src/driver/pc/pccon.c"
	"c:$src/sys/stubs.c"
	"c:$src/sys/glue.c"
	"c:$src/sys/mon.c"
	"c:$src/sys/intr.c"
	"c:$src/sys/ipi.c"
	"c:$src/sys/intr_route.c"
	"c:$src/arch/$ARCH/acpi.c"
	"c:$src/arch/$ARCH/ioapic.c"
	"c:$src/driver/pc/atapi.c"
	"c:$src/driver/pc/ata.c"
	"c:$src/fs/isofs.c"
	"c:$src/fs/ffs/ffs.c"
	"c:$src/fs/jlfs/jlfs.c"
	"c:$src/fs/ffs/install.c"
	"c:$src/fs/tmpfs.c"
	"c:$src/lib/kstr.c"
	# subsys/ personality layer removed: syscalls dispatch straight to
	# bsd45_syscall(); struct sysregs now lives in include/sys/platform.h
	"c:$src/thread/kthread.c"
	"c:$src/thread/sync.c"
	"c:$src/thread/kipc.c"
	"c:$src/thread/softirq.c"
	"asm:$src/arch/$ARCH/kswitch.s"
	"asm:$src/arch/$ARCH/x86.asm"
	"asm:$src/arch/$ARCH/smp_ipi.s"
	# kernel/hal removed: context + timer folded into arch/i386, no IPL layer
	"c:$src/arch/$ARCH/smp.c"
	"c:$src/arch/$ARCH/atomic.c"
	"c:$src/arch/$ARCH/ctx.c"
	"c:$src/arch/$ARCH/timer.c"
	"c:$src/vm/zcomp.c"
	"c:$src/vm/mem_plan.c"
	"c:$src/fs/aio.c"
	"c:$src/fs/vfs_bio.c"
	"c:$src/fs/vfs_cache.c"
	"c:$src/vm/pagecache.c"
	"c:$src/fs/vfs.c"
)
# S503: for the non-i386 ports arch_pmap/arch_machdep point at ctx.c/smp.c,
# which are also listed explicitly below.  Deduplicate by path so those two
# objects are compiled and linked once (duplicate definitions otherwise).
declare -A _seen_src=()
_dedup=()
for _spec in "${sources[@]}"; do
	_f="${_spec#*:}"
	[ -n "${_seen_src[$_f]:-}" ] && continue
	_seen_src[$_f]=1
	_dedup+=("$_spec")
done
sources=("${_dedup[@]}")
unset _seen_src _dedup _f _spec
for spec in "${sources[@]}"; do
	kind="${spec%%:*}"; file="${spec#*:}"
	out="$obj/$(basename "${file%.*}").o"
	if [ -n "$only" ] && [ "$(basename "$out")" != "$only" ]; then
		continue		# --only: leave the other objects alone
	fi
	# S438: a failed compile must not leave the previous object behind.
	rm -f "$out"
	# keep at most $JOBS compilers running
	while [ "$(jobs -rp | wc -l)" -ge "$JOBS" ]; do
		wait -n 2>/dev/null || break
	done
	if [ "$kind" = "asm" ]; then
		assemble "$file" "$out" &
	else
		compile_c "$file" "$out" &
	fi
done
wait
fail=$((fail + $(wc -l < "$FAILED" 2>/dev/null | tr -d ' ')))

# Link order follows the source list; with --only the untouched objects are
# reused.  A file that failed has no object and is simply left out - the
# failure count above already turned this into a non-zero exit.
for spec in "${sources[@]}"; do
	file="${spec#*:}"
	out="$obj/$(basename "${file%.*}").o"
	[ -f "$out" ] && objects+=("$out")
done

if [ "$fail" -ne 0 ]; then echo "$fail file(s) failed" >&2; exit 1; fi
if [ "$no_link" -ne 0 ]; then echo "objects built"; exit 0; fi

# ---------------------------------------------------------------- link
step "linking"
if [ "$TOOLCHAIN" = mingw ]; then
	# PE/COFF target: every *static* zero-initialised array lands in .data$*
	# with its bytes, so `static char heap[256KB]` really costs 256 KB in the
	# image (a Linux ELF toolchain puts the same object in .bss).  Rewriting
	# those sections as .bss is a pure representation change and is what keeps
	# the staged file inside the 576 KB below 0x90000.
	fixer="$ws/tools/pe_bss_fix.py"
	if py="$(find_python)" && [ -f "$fixer" ]; then
		"$py" "$fixer" --recurse "$obj" || { echo "pe_bss_fix.py failed" >&2; exit 1; }
	else
		echo "warning: no working python3 - zero-initialised static arrays stay in .data" >&2
		echo "         the kernel image will be ~450 KB larger than it should be" >&2
	fi

	ldflags=(-m i386pe --image-base 0xFE000000 -Ttext 0xFE101000
		--subsystem console -e start --gc-sections
		# the kernel is loaded at a fixed address by stage2, and binutils
		# >= 2.4x refuses a base-reloc table for images with 8-bit fixups
		--disable-reloc-section
		--file-alignment 0x1000 --section-alignment 0x1000)

	# pass 1: discover the section layout with a harmless _end
	"$LD" "${ldflags[@]}" --defsym _end=0xFE180000 --defsym _edata=0xFE140000 \
		--defsym _etext=0xFE140000 -o "$bld/kernel.pe" "${objects[@]}" 2>&1 |
		head -40
	[ -f "$bld/kernel.pe" ] || { echo "link pass1 failed" >&2; exit 1; }

	max_end=0; text_end=0; data_end=0
	while read -r _idx name size vma _rest; do
		case "$name" in .*) ;; *) continue ;; esac
		[ ${#size} -eq 8 ] && [ ${#vma} -eq 8 ] || continue
		sz=$((16#$size)); va=$((16#$vma))
		case "$name" in .text) text_end=$((va + sz)) ;; esac
		case "$name" in .bss)  data_end=$va ;; esac
		case "$name" in .reloc) continue ;; esac
		[ $((va + sz)) -gt "$max_end" ] && max_end=$((va + sz))
	done < <("$OBJDUMP" -h "$bld/kernel.pe")

	end_addr=$(( ((max_end + 0xFFF) / 0x1000) * 0x1000 ))
	[ "$text_end" -eq 0 ] && text_end=0xFE101000
	[ "$data_end" -eq 0 ] && data_end=$max_end
	printf 'sections end %x, _end %x, _edata %x, _etext %x\n' \
		"$max_end" "$end_addr" "$data_end" "$text_end"

	"$LD" "${ldflags[@]}" \
		"--defsym=_end=0x$(printf %x "$end_addr")" \
		"--defsym=_edata=0x$(printf %x "$data_end")" \
		"--defsym=_etext=0x$(printf %x "$text_end")" \
		-o "$bld/kernel.pe" "${objects[@]}" 2>&1 | head -40
	[ -f "$bld/kernel.pe" ] || { echo "link pass2 failed" >&2; exit 1; }

	"$OBJCOPY" -O elf32-i386 -R .idata -R .reloc "$bld/kernel.pe" "$bld/bsd45.elf" ||
		{ echo "objcopy failed" >&2; exit 1; }
else
	# Native/cross ELF: gcc already emitted target ELF, so the script does
	# the layout that kernel.ld describes and ld resolves _etext/_edata/_end.
	# The four BSD45 architecture ports have their own linker script and
	# ld emulation; i386 keeps the historic elf_i386/boot/i386 layout.
	case "$ARCH" in
		amd64) ld_emu=elf_x86_64 ;;
		arm)   ld_emu=armelf ;;
		mips)  ld_emu=elf32-tradlittlemips ;;
		riscv) ld_emu=elf32-littleriscv ;;
		sparc) ld_emu=elf32-sparc ;;
		tahoe|vax)
			echo "no GNU ld emulation exists for $ARCH" >&2
			echo "link with the port's own toolchain (see kernel/arch/$ARCH/README.md)" >&2
			exit 1 ;;
		*)     ld_emu=elf_i386 ;;
	esac
	ld_script="$ws/boot/$ARCH/kernel.ld"
	[ -f "$ld_script" ] || ld_script="$ws/boot/i386/kernel.ld"
	"$LD" -m "$ld_emu" -T "$ld_script" -e start --gc-sections \
		-o "$bld/bsd45.elf" "${objects[@]}" \
		"$("$CC" "${TARGET32[@]}" -print-libgcc-file-name)" ||
		{ echo "link failed" >&2; exit 1; }
fi

mkdir -p "$ws/out"
cp -f "$bld/bsd45.elf" "$ws/out/BSD45.ELF" 2>/dev/null
echo "built $bld/bsd45.elf ($(fsize "$bld/bsd45.elf") bytes)"
"$OBJDUMP" -h "$bld/bsd45.elf" | head -12
