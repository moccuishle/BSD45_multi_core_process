#!/bin/sh
# rebuild_msc2.sh - rebuild csc_stubs.o (palrt DllMain init), relink csc_wks,
# then run the guest BCL build (build_mscorlib.sh).
export PAL_DISABLE_ASSERTS=1
export TMPDIR=/mnt/tmp
export PATH=/usr/bin:/bin:$PATH
echo RB2_STUBS
/usr/bin/gcc -O -c /mnt/edg30/stubs/csc_stubs.c -o /mnt/tmp/csc_stubs.o
echo RB2_STUBS_RC=$?
sh /mnt/edg30/link_csc.sh
echo RB2_LINK_CSC_RC=$?
sh /mnt/edg30/build_mscorlib.sh
echo RB2_DONE_0
