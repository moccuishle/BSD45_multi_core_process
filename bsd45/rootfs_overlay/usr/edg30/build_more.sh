#!/bin/sh
# wave 1 build driver (guest): pal C++, palrt, idl, vm/i386 cpp + gas asm, then link.
cd /mnt/edg30
/bin/mkdir -p /mnt/tmp /mnt/tmp/more /mnt/tmp/clr/vm/i386
echo STEP1_MORE
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.more > /mnt/tmp/more_make.out 2>&1
echo "MORE_RC=$?"
echo STEP2_I386
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.clr DIRS="vm/i386" > /mnt/tmp/i386_make.out 2>&1
echo "I386_RC=$?"
echo STEP3_LINK
TMPDIR=/mnt/tmp /bin/sh /mnt/edg30/link_cee.sh > /mnt/tmp/link_more.log 2>&1
echo "LINK_RC=$?"
echo MORE_$(echo ALLDONE)_0
