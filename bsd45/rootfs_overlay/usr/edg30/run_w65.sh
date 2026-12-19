#!/bin/sh
export PAL_DISABLE_ASSERTS=1
cd /mnt/edg30
echo W65_W2
/bin/rm -f /mnt/tmp/wave2/md/enc/stgtiggerstorage.o /mnt/tmp/wave2/md/enc/stgio.o
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.wave2 /mnt/tmp/wave2/md/enc/stgtiggerstorage.o /mnt/tmp/wave2/md/enc/stgio.o > /mnt/tmp/w65_make.out 2>&1
echo W2_MAKE_RC=$?
tail -10 /mnt/tmp/w65_make.out
TMPDIR=/mnt/tmp /bin/sh /mnt/edg30/link_cee.sh > /mnt/tmp/link_more.log 2>&1
echo LINK_CEE_RC=$?
tail -4 /mnt/tmp/link_more.log
TMPDIR=/mnt/tmp /bin/sh /mnt/edg30/link_csc.sh > /mnt/tmp/link_csc.log 2>&1
LINK=$?
echo LINK_CSC_RC=$LINK
tail -4 /mnt/tmp/link_csc.log
if [ $LINK -eq 0 ]; then
    sh /mnt/edg30/test_csc.sh
fi
echo W65_DONE
