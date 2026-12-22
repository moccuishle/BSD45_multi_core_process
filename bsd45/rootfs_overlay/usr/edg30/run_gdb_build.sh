#!/bin/sh
# Build gdb-4.7 for BSD45 inside the guest (i386-unknown-bsd host/target).
# IMPORTANT: TMPDIR must be on the JLFS data disk; the guest /tmp is a 64 KiB
# tmpfs and gcc/as fail with truncated output ("I/O error"/"parse error").
G=/mnt/edg30/gdb-4.7.LBL
export TMPDIR=/mnt/tmp
export PATH=/usr/bin:/bin:$PATH
echo GDBBUILD_START
# libiberty: regenerate the generated files with the ported awk/sed/grep and
# pre-build needed-list + config.h.  The custom /bin/make expands HOST_OFILES
# at parse time, so needed-list must already exist before the main make.
echo STEP_libiberty_prep
cd $G/libiberty || exit 1
rm -f needed.awk needed2.awk lneeded-list needed-list lconfig.h config.h errors dummy *.o libiberty.a
rm -f $G/gdb/*.o $G/gdb/gdb $G/gdb/init.c $G/gdb/init.o
# rebuild the stale/placeholder archives in the support dirs from scratch
rm -f $G/mmalloc/libmmalloc.a $G/mmalloc/*.o
rm -f $G/bfd/libbfd.a $G/bfd/*.o
rm -f $G/opcodes/libopcodes.a $G/opcodes/*.o
rm -f $G/readline/libreadline.a $G/readline/*.o
/bin/make -j1 CC=/usr/bin/gcc AR=/usr/bin/ar RANLIB=/usr/bin/ranlib needed-list config.h
echo RC_libiberty_prep=$?
sed -n '1,6p' needed-list
for d in libiberty bfd opcodes readline glob mmalloc gdb; do
	LOG=/mnt/tmp/gdb_$d.log
	echo STEP_$d
	cd $G/$d || break
	if [ "$d" = "gdb" ]; then
		/bin/make -j6 CC=/usr/bin/gcc AR=/usr/bin/ar RANLIB=/usr/bin/ranlib AS=/usr/bin/as CFLAGS="-g -O -I. -I./../include -I./../bfd -I./../readline -I./../mmalloc -I./../libiberty" > $LOG 2>&1
	else
		/bin/make -j6 CC=/usr/bin/gcc AR=/usr/bin/ar RANLIB=/usr/bin/ranlib AS=/usr/bin/as > $LOG 2>&1
	fi
	echo RC_$d=$?
	tail -8 $LOG
done
echo GDBBUILD_DONE
