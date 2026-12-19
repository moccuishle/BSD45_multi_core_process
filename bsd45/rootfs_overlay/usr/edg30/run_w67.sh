#!/bin/sh
export PAL_DISABLE_ASSERTS=1
cd /mnt/edg30
echo W67_BUILD
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.wave2 /mnt/tmp/wave2/md/runtime/mdfileformat.o > /mnt/tmp/w67_make.out 2>&1
echo MAKE_RC=$?
tail -5 /mnt/tmp/w67_make.out
TMPDIR=/mnt/tmp /bin/sh /mnt/edg30/link_cee.sh > /mnt/tmp/link_more.log 2>&1
echo LINK_CEE_RC=$?
tail -3 /mnt/tmp/link_more.log
TMPDIR=/mnt/tmp /bin/sh /mnt/edg30/link_csc.sh > /mnt/tmp/link_csc.log 2>&1
LINK=$?
echo LINK_CSC_RC=$LINK
tail -3 /mnt/tmp/link_csc.log
if [ $LINK -eq 0 ]; then
    sh /mnt/edg30/test_csc.sh
fi
echo W67_DONE
