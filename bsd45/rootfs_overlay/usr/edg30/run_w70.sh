#!/bin/sh
export PAL_DISABLE_ASSERTS=1
cd /mnt/edg30
echo W70_W3
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.wave3 /mnt/tmp/wave3/scc/scc.o > /mnt/tmp/w70_w3.out 2>&1
echo W3_RC=$?
tail -25 /mnt/tmp/w70_w3.out
TMPDIR=/mnt/tmp /bin/sh /mnt/edg30/link_csc.sh > /mnt/tmp/link_csc.log 2>&1
LINK=$?
echo LINK_CSC_RC=$LINK
tail -3 /mnt/tmp/link_csc.log
if [ $LINK -eq 0 ]; then
    echo W70_TEST
    /mnt/tmp/csc_wks -help > /mnt/tmp/csc_help.txt 2>&1
    echo W70_H_RC=$?
    /mnt/tmp/csc_wks -nologo -out:/mnt/tmp/hello.exe /mnt/edg30/hello.cs > /mnt/tmp/csc_hello.txt 2>&1
    echo W70_O_RC=$?
fi
echo W70_DONE
