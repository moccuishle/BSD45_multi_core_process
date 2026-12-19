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
# BSD45_OBJDIR lets the unified Makefile keep one object tree per port, so
# `make arch=x86` followed by `make arch=mips` cannot link stale foreign
# objects.  The default stays build/obj for the historic i386 path.
obj="${BSD45_OBJDIR:-$bld/obj}"
mkdir -p "$bld" "$obj"
# S525: one ELF per port.  Every arch used to write build/bsd45.elf, so
# `make arch=x86` followed by `make arch=mips` left a MIPS image where
# build_iso.ps1 expects the i386 kernel.  i386 keeps the historic name for the
# ISO/stage2 scripts; the cross ports get build/bsd45-<arch>.elf.
# 中文：每个端口一个 ELF。此前所有 arch 都写 build/bsd45.elf，先 x86 再 mips
# 会把 i386 内核覆盖成 MIPS 镜像，build_iso.ps1 会静默打进错误内核。i386 保留
# 历史名字给 ISO/stage2 脚本，交叉端口改用 build/bsd45-<arch>.elf。
kelf="$bld/bsd45.elf"
if [ "$ARCH" != i386 ]; then
	kelf="$bld/bsd45-$ARCH.elf"
fi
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
fsize() { stat -c %s "$1" 2>/dev/null || wc -c < "$1"; }
fail=0

# ---------------------------------------------------------------- headers
# S506: headers are real files, not build products.  <machine/*.h> is read
# straight from the selected port:
#   kernel/arch/$ARCH/include/machine/*.h   per-port machine headers
#   kernel/include/machine/*.h              arch-neutral (ansi/float/limits/
#                                           endian/stdarg)
# There is no layer merge and no fallback to include/i386: a port without its
# own machine headers fails here instead of silently inheriting x86.
step "headers"
[ -d "$src/arch/$ARCH/include/machine" ] || {
	echo "missing $src/arch/$ARCH/include/machine" >&2
	echo "  every port must ship its own <machine/*.h> (see kernel/arch/README)" >&2
	exit 1
}
# ---------------------------------------------------------------- assym.s
# S506: assym.s and vector.s are generated once from genassym.c / the interrupt
# table, then committed next to the port's headers.  The build only checks that
# they are present; it does not run genassym.
step "assym"
for f in "$src/arch/$ARCH/include/assym.s" "$src/arch/$ARCH/include/vector.s"; do
	[ -s "$f" ] || {
		echo "missing $f" >&2
		echo "  generate it once and commit it (S506)" >&2
		exit 1
	}
done
# ---------------------------------------------------------------- blobs
# S506: embed.c is generated once from boot/ + arch/$ARCH/ap_tramp.s and then
# committed.  The kernel build no longer assembles the blobs or writes C.
[ -f "$src/arch/$ARCH/embed.c" ] || {
	echo "missing $src/arch/$ARCH/embed.c" >&2
	echo "  generate it once and commit it (S506)" >&2
	exit 1
}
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
	-nostdinc -I "$src/arch/$ARCH/include" -I "$src/include" -I "$src"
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
		-I "$src/arch/$ARCH/include" -I "$src/include" -I "$src" -I "$src/arch" -I "$src/fs" \
		-I "$src/driver" -I "$src/net" -DKERNEL -DLOCORE \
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
	# S534: usermode.c split along 4.5BSD module lines.
	"c:$src/vm/vm_init.c"
	"c:$src/vm/vm_page.c"
	"c:$src/vm/vm_map.c"
	"c:$src/vm/vm_fault.c"
	"c:$src/vm/vm_mmap.c"
	"c:$src/vm/vm_glue.c"
	"c:$src/vm/vm_meter.c"
	"c:$src/vm/vm_kern.c"
	"c:$src/vm/vm_pageout.c"
	"c:$src/sys/kern_exec.c"
	"c:$src/sys/kern_fork.c"
	"c:$src/sys/kern_exit.c"
	"c:$src/sys/kern_sig.c"
	"c:$src/sys/sys_process.c"
	"c:$src/sys/kern_proc.c"
	"c:$src/sys/kern_lock.c"
	"c:$src/sys/kern_clock.c"
	"c:$src/sys/kern_syscall.c"
	"c:$src/sys/kern_tty.c"
	"c:$src/thread/thread_sched.c"
	"c:$src/thread/thread_life.c"
	"c:$src/fs/vfs_fd.c"
	"c:$src/fs/vfs_pipe.c"
	"c:$src/fs/vfs_aio.c"
	"c:$src/fs/vfs_lookup.c"
	"c:$src/fs/vfs_page.c"
	"c:$src/fs/vfs_stat.c"
	"asm:$src/arch/$ARCH/usermode_asm.s"
	"c:$src/arch/$ARCH/embed.c"
	"c:$src/driver/pc/pccon.c"
	"c:$src/sys/stubs.c"
	"c:$src/sys/glue.c"
	# trap entry is machine-dependent and lives under arch/<port>/trap.c
	"c:$src/arch/$ARCH/trap.c"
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
	"asm:$src/arch/$ARCH/system.asm"
	"asm:$src/arch/$ARCH/smp_ipi.s"
	# kernel/hal removed: context + timer folded into arch/i386, no IPL layer
	"c:$src/arch/$ARCH/smp.c"
	"c:$src/arch/$ARCH/atomic.c"
	"c:$src/arch/$ARCH/ctx.c"
	"c:$src/arch/$ARCH/pmap_as.c"
	"c:$src/arch/$ARCH/timer.c"
	"c:$src/vm/zcomp.c"
	"c:$src/vm/mem_plan.c"
	"c:$src/fs/aio.c"
	"c:$src/fs/vfs_bio.c"
	"c:$src/fs/vfs_cache.c"
	"c:$src/vm/pagecache.c"
	"c:$src/fs/vfs.c"
)
# S528: the ARM port bridges the COM1 port window onto the QEMU virt PL011.
if [ "$ARCH" = arm ]; then
	sources+=("c:$src/arch/arm/uart.c")
fi
# S541: only ARM carries a separate arch/<port>/vectors.s today; the other
# ports keep their exception entry in locore.s/system.asm.  Adding the file
# unconditionally made amd64/mips/i386 fail with "vectors.s (missing)".
if [ -f "$src/arch/$ARCH/vectors.s" ]; then
	sources+=("asm:$src/arch/$ARCH/vectors.s")
fi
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

	"$OBJCOPY" -O elf32-i386 -R .idata -R .reloc "$bld/kernel.pe" "$kelf" ||
		{ echo "objcopy failed" >&2; exit 1; }
else
	# Native/cross ELF: gcc already emitted target ELF, so the script does
	# the layout that kernel.ld describes and ld resolves _etext/_edata/_end.
	# The four BSD45 architecture ports have their own linker script and
	# ld emulation; i386 keeps the historic elf_i386/boot/i386 layout.
	case "$ARCH" in
		amd64) ld_emu=elf_x86_64 ;;
		arm)   ld_emu=armelf ;;
		mips)  ld_emu=elf32ltsmip ;;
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
	# A clang-driven cross port (mips via tools/mipsel-clang) cannot name a
	# target libgcc: -print-libgcc-file-name returns the host archive.  The
	# freestanding kernel does not link libgcc, so the driver can omit it.
	libgcc="$("$CC" "${TARGET32[@]}" -print-libgcc-file-name)"
	if [ -n "${CROSS_NO_LIBGCC:-}" ]; then
		libgcc=""
	fi
	# S526: with -fleading-underscore gcc asks for ___aeabi_uidiv{,mod} while
	# arm-none-eabi libgcc exports the two-underscore ABI names.  Alias them
	# instead of dropping the flag (the assembly and the generic symbol names
	# all depend on it).
	# 中文：-fleading-underscore 下 gcc 引用 ___aeabi_uidiv{,mod}，而
	# arm-none-eabi libgcc 导出的是双下划线 ABI 名；用 defsym 起别名，不能去掉
	# 该 flag（汇编与通用符号名都依赖它）。
	ld_extra=()
	if [ "$ARCH" = arm ]; then
		ld_extra=(
			--defsym ___aeabi_uidiv=__aeabi_uidiv
			--defsym ___aeabi_uidivmod=__aeabi_uidivmod
			--defsym ___aeabi_idiv=__aeabi_idiv
			--defsym ___aeabi_idivmod=__aeabi_idivmod
			--defsym ___aeabi_uldivmod=__aeabi_uldivmod
			--defsym ___aeabi_ldivmod=__aeabi_ldivmod
		)
	fi
	if [ "$ARCH" = amd64 ]; then
		# tools/amd64-ld generates the _name/name aliases from the objects
		# (including _main=main); nothing extra is needed here.
		ld_extra=()
	fi
	# S528 note: `-e start' wins over ENTRY() in the script, so the ELF entry
	# stays 0xC0100000; QEMU's loader maps it onto the p_paddr load address
	# (0x40100000), which is why locore.s starts with the MMU off but still
	# has to compute the VA-PA delta.
	# 中文：`-e start` 会覆盖链接脚本里的 ENTRY()，ELF 入口仍是 0xC0100000；
	# QEMU 装载器把它落到 p_paddr 装载地址（0x40100000），所以 locore.s 在 MMU
	# 关闭时启动，必须自己算出 VA-PA 差值。
	"$LD" -m "$ld_emu" -T "$ld_script" -e start --gc-sections \
		-o "$kelf" "${objects[@]}" "${ld_extra[@]}" $libgcc ||
		{ echo "link failed" >&2; exit 1; }
fi

mkdir -p "$ws/out"
if [ "$ARCH" = i386 ]; then
	cp -f "$kelf" "$ws/out/BSD45.ELF" 2>/dev/null
fi
echo "built $kelf ($(fsize "$kelf") bytes)"
"$OBJDUMP" -h "$kelf" | head -12
