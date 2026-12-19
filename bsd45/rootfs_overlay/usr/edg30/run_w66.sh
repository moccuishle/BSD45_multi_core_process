#!/bin/sh
export PAL_DISABLE_ASSERTS=1
cd /mnt/edg30
echo W66_W1
/bin/rm -f /mnt/tmp/clr/utilcode/util.o
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.clr /mnt/tmp/clr/utilcode/util.o > /mnt/tmp/w66_w1.out 2>&1
echo W1_RC=$?
tail -5 /mnt/tmp/w66_w1.out
echo W66_W2
/bin/rm -f /mnt/tmp/wave2/md/enc/stgtiggerstorage.o /mnt/tmp/wave2/md/enc/stgio.o /mnt/tmp/wave2/md/enc/liteweightstgdbrw.o /mnt/tmp/wave2/md/enc/mdinternalrw.o /mnt/tmp/wave2/md/runtime/liteweightstgdb.o /mnt/tmp/wave2/md/runtime/mdfileformat.o /mnt/tmp/wave2/md/runtime/mdinternalro.o /mnt/tmp/wave2/md/runtime/mdinternaldisp.o /mnt/tmp/wave2/md/compiler/import.o
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.wave2 /mnt/tmp/wave2/md/enc/stgtiggerstorage.o /mnt/tmp/wave2/md/enc/stgio.o /mnt/tmp/wave2/md/enc/liteweightstgdbrw.o /mnt/tmp/wave2/md/enc/mdinternalrw.o /mnt/tmp/wave2/md/runtime/liteweightstgdb.o /mnt/tmp/wave2/md/runtime/mdfileformat.o /mnt/tmp/wave2/md/runtime/mdinternalro.o /mnt/tmp/wave2/md/runtime/mdinternaldisp.o /mnt/tmp/wave2/md/compiler/import.o > /mnt/tmp/w66_w2.out 2>&1
echo W2_RC=$?
tail -12 /mnt/tmp/w66_w2.out
echo W66_LINK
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
echo W66_DONE
