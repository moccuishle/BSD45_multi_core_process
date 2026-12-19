#!/bin/sh
cd /mnt/edg30
/bin/mkdir -p /mnt/tmp /mnt/tmp/wave2
# JLFS reports mtime 0, so make cannot see changed asm/stub sources.
/bin/rm -f /mnt/tmp/wave2/asm/asmhelpers.o /mnt/tmp/wave2/stubs/extra_stubs.o /mnt/tmp/wave2/md/enc/stgtiggerstorage.o /mnt/tmp/wave2/md/enc/stgio.o /mnt/tmp/wave2/md/enc/liteweightstgdbrw.o /mnt/tmp/wave2/md/enc/mdinternalrw.o /mnt/tmp/wave2/md/runtime/liteweightstgdb.o /mnt/tmp/wave2/md/runtime/mdfileformat.o /mnt/tmp/wave2/md/runtime/mdinternalro.o /mnt/tmp/wave2/md/runtime/mdinternaldisp.o /mnt/tmp/wave2/md/compiler/import.o
echo W2_START
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.wave2 > /mnt/tmp/wave2_make.out 2>&1
echo "W2_RC=$?"
echo W2_LINK
TMPDIR=/mnt/tmp /bin/sh /mnt/edg30/link_cee.sh > /mnt/tmp/link_more.log 2>&1
echo "LINK_RC=$?"
echo W2_ALLDONE_0
