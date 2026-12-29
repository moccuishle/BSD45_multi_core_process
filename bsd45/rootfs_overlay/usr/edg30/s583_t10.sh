#!/bin/sh
cd /mnt/tmp
export PAL_DISABLE_ASSERTS=1
rm -rf /tmp/.rotor-pal-*
/mnt/edg30/gdb-4.7.LBL/gdb/gdb -batch -x /mnt/edg30/s583_g3.cmd > /mnt/tmp/s583_g3.out 2>&1
echo GDB3_RC=$?
cat /mnt/tmp/s583_g3.out
echo S583T10_DONE
