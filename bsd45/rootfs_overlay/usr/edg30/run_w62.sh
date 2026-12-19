#!/bin/sh
export PAL_DISABLE_ASSERTS=1
cd /mnt/edg30
TMPDIR=/mnt/tmp /usr/bin/gcc -O -c /mnt/edg30/stubs/csc_stubs.c -o /mnt/tmp/csc_stubs.o > /mnt/tmp/csc_stubs_w62.log 2>&1
echo CSC_STUBS_RC=$?
tail -15 /mnt/tmp/csc_stubs_w62.log
TMPDIR=/mnt/tmp /bin/sh /mnt/edg30/link_csc.sh > /mnt/tmp/link_csc.log 2>&1
LINK=$?
echo LINK_CSC_RC=$LINK
tail -30 /mnt/tmp/link_csc.log
if [ $LINK -eq 0 ]; then
    sh /mnt/edg30/test_csc.sh
fi
echo W62_DONE
