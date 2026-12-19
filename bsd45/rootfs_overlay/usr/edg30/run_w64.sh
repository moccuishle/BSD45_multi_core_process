#!/bin/sh
export PAL_DISABLE_ASSERTS=1
cd /mnt/edg30
echo W64_COPY
cat /mnt/tmp/mscorlib.dll > /mnt/tmp/mcopy.dll 2> /mnt/tmp/mcopy.err
echo COPY_RC=$?
cat /mnt/tmp/mcopy.err
/bin/rm -f /mnt/tmp/wave3/sccomp/import.o
TMPDIR=/mnt/tmp /bin/make -f makefile.wave3 /mnt/tmp/wave3/sccomp/import.o > /mnt/tmp/w64_make.out 2>&1
echo MAKE_RC=$?
tail -5 /mnt/tmp/w64_make.out
TMPDIR=/mnt/tmp /bin/sh /mnt/edg30/link_csc.sh > /mnt/tmp/link_csc.log 2>&1
LINK=$?
echo LINK_CSC_RC=$LINK
tail -8 /mnt/tmp/link_csc.log
if [ $LINK -eq 0 ]; then
    sh /mnt/edg30/test_csc.sh
fi
echo W64_DONE
