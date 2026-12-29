#!/bin/sh
cd /mnt/tmp
rm -rf /tmp/.rotor-pal-*
/mnt/edg30/gdb-4.7.LBL/gdb/gdb -batch -x /mnt/edg30/s583_g1.cmd > /mnt/tmp/s583_g1.out 2>&1
echo GDB_RC=$?
cat /mnt/tmp/s583_g1.out
echo S583T7_DONE
