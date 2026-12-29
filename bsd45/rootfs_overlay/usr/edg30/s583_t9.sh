#!/bin/sh
cd /mnt/tmp
rm -rf /tmp/.rotor-pal-*
/mnt/edg30/gdb-4.7.LBL/gdb/gdb -batch -x /mnt/edg30/s583_g2.cmd > /mnt/tmp/s583_g2.out 2>&1
echo GDB2_RC=$?
ls -l /mnt/tmp/main_jit.bin
tail -5 /mnt/tmp/s583_g2.out
echo S583T9_DONE
