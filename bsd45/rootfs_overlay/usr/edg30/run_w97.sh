#!/bin/sh
G=/mnt/edg30/gdb-4.7.LBL
LOG=/mnt/tmp/gdb_build.log
: > $LOG
echo W97_START
for d in libiberty bfd opcodes readline glob mmalloc gdb; do
	echo "=== $d ===" >> $LOG
	echo STEP_$d
	cd $G/$d
	/bin/make -j6 CC=/usr/bin/gcc AR=/usr/bin/ar RANLIB=/usr/bin/ranlib AS=/usr/bin/as >> $LOG 2>&1
	echo RC_$d=$?
done
echo W97_LOGTAIL
tail -40 $LOG
echo W97_DONE
