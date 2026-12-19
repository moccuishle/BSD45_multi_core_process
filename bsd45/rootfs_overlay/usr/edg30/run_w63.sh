#!/bin/sh
export PAL_DISABLE_ASSERTS=1
cd /mnt/edg30
TMPDIR=/mnt/tmp /bin/sh /mnt/edg30/link_csc.sh > /mnt/tmp/link_csc.log 2>&1
LINK=$?
echo LINK_CSC_RC=$LINK
tail -30 /mnt/tmp/link_csc.log
if [ $LINK -eq 0 ]; then
    sh /mnt/edg30/test_csc.sh
fi
echo W63_DONE
