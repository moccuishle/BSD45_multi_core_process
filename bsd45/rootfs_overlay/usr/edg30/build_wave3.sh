#!/bin/sh
cd /mnt/edg30
/bin/mkdir -p /mnt/tmp /mnt/tmp/wave3
# S576-20: fncbind.cpp / scc.cpp (or the consoleoutput.cpp it includes) may
# have changed through the patch script; header deps are not in the makefile.
/bin/rm -f /mnt/tmp/wave3/sccomp/dllmain.o /mnt/tmp/wave3/sccomp/controller.o /mnt/tmp/wave3/sccomp/options.o /mnt/tmp/wave3/sccomp/error.o /mnt/tmp/wave3/sccomp/compiler.o /mnt/tmp/wave3/sccomp/import.o /mnt/tmp/wave3/sccomp/pefile.o /mnt/tmp/wave3/sccomp/namemgr.o /mnt/tmp/wave3/sccomp/factory.o /mnt/tmp/wave3/sccomp/sccomp.o /mnt/tmp/wave3/shared/satellite.o /mnt/tmp/wave3/scc/scc.o /mnt/tmp/wave3/scc/compilerhost.o
echo W3_START
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.wave3 > /mnt/tmp/wave3_make.out 2>&1
echo "W3_RC=$?"
TMPDIR=/mnt/tmp /usr/bin/gcc -O -c /mnt/edg30/stubs/csc_stubs.c -o /mnt/tmp/csc_stubs.o > /mnt/tmp/csc_stubs.log 2>&1
echo "CSC_STUBS_RC=$?"
TMPDIR=/mnt/tmp /usr/bin/gcc -O -c /mnt/edg30/stubs/csc_ctors.c -o /mnt/tmp/csc_ctors.o >> /mnt/tmp/csc_stubs.log 2>&1
echo "CSC_CTORS_RC=$?"
echo W3_LINK
TMPDIR=/mnt/tmp /bin/sh /mnt/edg30/link_csc.sh > /mnt/tmp/link_csc.log 2>&1
echo "LINK_CSC_RC=$?"
tail -25 /mnt/tmp/link_csc.log
echo W3_ALLDONE_0
