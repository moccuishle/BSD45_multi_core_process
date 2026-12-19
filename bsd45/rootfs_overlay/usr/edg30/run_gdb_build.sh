#!/bin/sh
# Build gdb-4.7 for BSD45 inside the guest (i386-unknown-bsd host/target).
# IMPORTANT: TMPDIR must be on the JLFS data disk; the guest /tmp is a 64 KiB
# tmpfs and gcc/as fail with truncated output ("I/O error"/"parse error").
G=/mnt/edg30/gdb-4.7.LBL
export TMPDIR=/mnt/tmp
echo GDBBUILD_START
for d in libiberty bfd opcodes readline glob mmalloc gdb; do
	LOG=/mnt/tmp/gdb_$d.log
	echo STEP_$d
	cd $G/$d || break
	/bin/make -j6 CC=/usr/bin/gcc AR=/usr/bin/ar RANLIB=/usr/bin/ranlib AS=/usr/bin/as > $LOG 2>&1
	echo RC_$d=$?
	tail -8 $LOG
done
echo GDBBUILD_DONE
