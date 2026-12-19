#!/bin/sh
export PAL_DISABLE_ASSERTS=1
cd /mnt/edg30
/bin/rm -f /mnt/tmp/wave3/sccomp/compiler.o /mnt/tmp/wave3/shared/satellite.o
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.wave3 > /mnt/tmp/wave3_make.out 2>&1
W3=$?
echo W3_RC=$W3
if [ $W3 -ne 0 ]; then
    tail -80 /mnt/tmp/wave3_make.out
fi
TMPDIR=/mnt/tmp /bin/sh /mnt/edg30/link_csc.sh > /mnt/tmp/link_csc.log 2>&1
LINK=$?
echo LINK_CSC_RC=$LINK
tail -20 /mnt/tmp/link_csc.log
if [ $W3 -eq 0 ] && [ $LINK -eq 0 ]; then
    sh /mnt/edg30/test_csc.sh
fi
