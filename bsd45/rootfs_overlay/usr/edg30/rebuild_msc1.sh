#!/bin/sh
# rebuild_msc1.sh - rebuild extra_stubs.o (real finite()), relink cee_partial.o
# and csc_wks, then run the guest BCL build (build_mscorlib.sh).
export PAL_DISABLE_ASSERTS=1
export TMPDIR=/mnt/tmp
export PATH=/usr/bin:/bin:$PATH
cd /mnt/edg30
echo RB_STUB
/usr/bin/gcc -c -o /mnt/tmp/wave2/stubs/extra_stubs.o /mnt/edg30/stubs/extra_stubs.c
echo RB_STUB_RC=$?
sh /mnt/edg30/link_cee.sh
echo RB_LINK_CEE_RC=$?
sh /mnt/edg30/link_csc.sh
echo RB_LINK_CSC_RC=$?
sh /mnt/edg30/build_mscorlib.sh
echo RB_DONE_0
