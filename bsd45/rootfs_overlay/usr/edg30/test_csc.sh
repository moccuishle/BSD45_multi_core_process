#!/bin/sh
export PAL_DISABLE_ASSERTS=1
cd /mnt/tmp
echo CSC_T_START
/mnt/tmp/csc_wks -help > /mnt/tmp/csc_help.txt 2>&1
echo H_RC=$?
cat /mnt/tmp/csc_help.txt
/mnt/tmp/csc_wks -nologo -out:/mnt/tmp/hello.exe /mnt/edg30/hello.cs > /mnt/tmp/csc_hello.txt 2>&1
echo O_RC=$?
cat /mnt/tmp/csc_hello.txt
echo CSC_T_DONE
