#!/bin/sh
export PAL_DISABLE_ASSERTS=1
cd /mnt/edg30
echo W72_W2
/bin/rm -f /mnt/tmp/wave2/md/enc/stgio.o
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.wave2 /mnt/tmp/wave2/md/enc/stgio.o > /mnt/tmp/w72_w2.out 2>&1
echo W2_RC=$?
tail -8 /mnt/tmp/w72_w2.out
TMPDIR=/mnt/tmp /bin/sh /mnt/edg30/link_cee.sh > /mnt/tmp/link_more.log 2>&1
echo LINK_CEE_RC=$?
tail -3 /mnt/tmp/link_more.log
TMPDIR=/mnt/tmp /bin/sh /mnt/edg30/link_csc.sh > /mnt/tmp/link_csc.log 2>&1
LINK=$?
echo LINK_CSC_RC=$LINK
tail -3 /mnt/tmp/link_csc.log
if [ $LINK -eq 0 ]; then
    echo W72_TEST
    /mnt/tmp/csc_wks -help > /mnt/tmp/csc_help.txt 2>&1
    echo W72_H_RC=$?
    /mnt/tmp/csc_wks -nologo -out:/mnt/tmp/hello.exe /mnt/edg30/hello.cs > /mnt/tmp/csc_hello.txt 2>&1
    echo W72_O_RC=$?
fi
echo W72_DONE
