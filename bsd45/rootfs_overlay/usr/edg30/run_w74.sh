#!/bin/sh
export PAL_DISABLE_ASSERTS=1
cd /mnt/edg30
echo W74_LINK
TMPDIR=/mnt/tmp /bin/sh /mnt/edg30/link_csc.sh > /mnt/tmp/link_csc.log 2>&1
LINK=$?
echo LINK_CSC_RC=$LINK
tail -6 /mnt/tmp/link_csc.log
if [ $LINK -eq 0 ]; then
    echo W74_TEST
    /mnt/tmp/csc_wks -nologo -out:/mnt/tmp/hello.exe /mnt/edg30/hello.cs > /mnt/tmp/csc_hello.txt 2>&1
    echo W74_O_RC=$?
    head -30 /mnt/tmp/csc_hello.txt
    /bin/ls -l /mnt/tmp/hello.exe
    echo W74_END
fi
echo W74_DONE
