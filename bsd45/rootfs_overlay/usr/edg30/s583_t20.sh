#!/bin/sh
export PAL_DISABLE_ASSERTS=1
export PATH=/usr/bin:/bin:$PATH
cd /mnt/tmp
echo S583T20_START
/mnt/edg30/gdb-4.7.LBL/gdb/gdb -batch -x /mnt/edg30/s583_g4.cmd > /mnt/tmp/s583_g5.out 2>&1
echo GDB_RC=$?
cat /mnt/tmp/s583_g5.out
echo S583T20_DONE
