#!/bin/sh
cd /mnt/tmp
export PAL_DISABLE_ASSERTS=1
/mnt/tmp/csc_wks -nologo -out:/mnt/tmp/x.exe /mnt/edg30/s583_diag2.cs
echo DIRECT_RC=$?
/mnt/edg30/gdb-4.7.LBL/gdb/gdb -batch -x /mnt/edg30/s583_g4.cmd > /mnt/tmp/s583_g4.out 2>&1
echo GDB4_RC=$?
cat /mnt/tmp/s583_g4.out
echo S583T11_DONE
