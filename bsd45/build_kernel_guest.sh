#!/bin/sh
# build_kernel_guest.sh - build the 4.5BSD-Lite2 i386 kernel *inside* BSD45
# with the guest toolchain itself (gcc 2.3.3 + gas 1.38 + ld 1.38).
#
# build_kernel.ps1 / build_kernel.sh hand a 2020s gcc the full modern flag
# set, but the in-guest compiler is from 1993: its option tables are small
# (toplev.c f_options + lang_options, config/i386.h TARGET_SWITCHES, see
# rootfs_overlay/usr/gcc-2.3.3) and an unknown -f/-m switch is a hard error
# ("cc1: Invalid option"), not a warning.  So this script passes only what
# gcc 2.3.3 actually implements.  The switches that disappear are either
# irrelevant on that compiler (-fno-stack-protector: no stack protector yet,
# -ffunction-sections/-fdata-sections: a.out has no such sections,
# -mno-sse/-mno-mmx: no SSE/MMX yet) or replaced by source-level shims in
# kernel/include/sys/cdefs.h.
#
# usage (guest console):
#   PATH=/bin:/usr/bin; export PATH
#   sh /mnt/usr/src/build_kernel_guest.sh            # compile every object
#   OBJ=/mnt/build/obj only=vfs.c sh /mnt/usr/...    # one object
#
# SRC  defaults to /mnt/usr/src/sys (the JLFS copy of kernel/), OUT to
# /mnt/build, so objects land on the writable ATA disk and survive a reboot.
SRC=${SRC:-/mnt/usr/src/sys}
OUT=${OUT:-/mnt/build}
OBJ=${OBJ:-$OUT/obj}
CC=${CC:-gcc}
only=${only:-}

# The guest compilers live in /usr/bin, but gcc 2.3.3 looks for cc1/as/ld in
# STANDARD_EXEC_PREFIX (/usr/libexec/gcc2) unless GCC_EXEC_PREFIX says
# otherwise.  TMPDIR keeps cpp/cc1 scratch files off the 64 KB/node tmpfs.
GCC_EXEC_PREFIX=/usr/bin/
export GCC_EXEC_PREFIX
TMPDIR=$OUT/tmp
export TMPDIR
mkdir -p "$OBJ" "$TMPDIR" || exit 1

inc="-nostdinc -I$SRC/arch/i386/include -I$SRC/include -I$SRC -I$SRC/arch"
inc="$inc -I$SRC/fs -I$SRC/driver -I$SRC/net"
# -m386 = plain 80386 code (build_kernel.ps1's -march=i386), -fno-builtin
# stops cc1 from turning strlen()/memcpy() loops into library calls.
CFLAGS="-O2 -m386 -fno-builtin $inc -DKERNEL -DARCH_i386"
AFLAGS="-m386 -x assembler-with-cpp $inc -DKERNEL -DLOCORE"

# kind:path - the same set build_kernel.sh compiles for i386, in link order.
# Paths are relative to SRC so the list stays readable at 80 columns.
sources="
asm:arch/i386/isa/locore.s
c:arch/i386/isa/pmap.c
c:arch/i386/isa/machdep.c
c:arch/i386/i386/cons.c
c:lib/bcmp.c
c:lib/strcmp.c
c:lib/strlen.c
c:lib/strings.c
c:vm/vm_init.c
c:vm/vm_page.c
c:vm/vm_map.c
c:vm/vm_fault.c
c:vm/vm_mmap.c
c:vm/vm_glue.c
c:vm/vm_meter.c
c:vm/vm_kern.c
c:vm/vm_pageout.c
c:sys/kern_exec.c
c:sys/kern_fork.c
c:sys/kern_exit.c
c:sys/kern_sig.c
c:sys/kern_proc.c
c:sys/kern_lock.c
c:sys/kern_clock.c
c:sys/kern_syscall.c
c:sys/kern_tty.c
c:thread/thread_sched.c
c:thread/thread_life.c
c:fs/vfs_fd.c
c:fs/vfs_pipe.c
c:fs/vfs_aio.c
c:fs/vfs_lookup.c
c:fs/vfs_page.c
c:fs/vfs_stat.c
asm:arch/i386/usermode_asm.s
c:arch/i386/embed.c
c:driver/pc/pccon.c
c:sys/stubs.c
c:sys/glue.c
c:arch/i386/trap.c
c:sys/mon.c
c:sys/intr.c
c:sys/ipi.c
c:sys/intr_route.c
c:arch/i386/acpi.c
c:arch/i386/ioapic.c
c:driver/pc/atapi.c
c:driver/pc/ata.c
c:fs/isofs.c
c:fs/ffs/ffs.c
c:fs/jlfs/jlfs.c
c:fs/ffs/install.c
c:fs/tmpfs.c
c:lib/kstr.c
c:thread/kthread.c
c:thread/sync.c
c:thread/kipc.c
c:thread/softirq.c
asm:arch/i386/kswitch.s
asm:arch/i386/system.asm
asm:arch/i386/smp_ipi.s
c:arch/i386/smp.c
c:arch/i386/atomic.c
c:arch/i386/ctx.c
c:arch/i386/pmap_as.c
c:arch/i386/timer.c
c:vm/zcomp.c
c:vm/mem_plan.c
c:fs/aio.c
c:fs/vfs_bio.c
c:fs/vfs_cache.c
c:vm/pagecache.c
c:fs/vfs.c
"

cd "$SRC" || exit 1
objs=""
for spec in $sources; do
	kind=${spec%%:*}
	f=${spec#*:}
	b=${f##*/}
	o=$OBJ/${b%.*}.o
	objs="$objs $o"
	if [ -n "$only" ] && [ "${b%.*}.o" != "$only" ]; then
		continue
	fi
	# a failed compile must not leave the previous object behind
	rm -f "$o"
	if [ "$kind" = "asm" ]; then
		$CC $AFLAGS -c -o "$o" "$f"
	else
		$CC $CFLAGS -c -o "$o" "$f"
	fi
	st=$?
	if [ $st -ne 0 ]; then
		echo "FAIL $f rc=$st"
	else
		echo "ok $f"
	fi
done
# link: gcc 2.3.3 has no -ffunction-sections/-fdata-sections, so the objects
# still carry the Lite2 leftovers that the host link discards with
# --gc-sections.  Those leftovers reference symbols this port does not
# implement (cdevsw, kmem_alloc, ...), and they sit in code the host image
# does not contain either, so -noinhibit-exec makes ld 1.38 write the output
# anyway.  ld 1.38 spells long options with a single dash.
# Objects are passed in $sources order (locore.o first), not the alphabetical
# obj/*.o glob: that is the order build_kernel.ps1 links them in, and it puts
# `start' at the beginning of .text.
if [ -z "$only" ]; then
	echo "LINKING"
	ld -Ttext fe101000 -e start -noinhibit-exec \
	    -o "$OUT/bsd45.elf" $objs
	echo "LINK-RC=$?"
fi
echo "BUILD DONE"
