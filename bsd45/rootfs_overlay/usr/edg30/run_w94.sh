#!/bin/sh
export PAL_DISABLE_ASSERTS=1
cd /mnt/sscli/pal-c89/unix
echo W94_PAL_BUILD
/bin/rm -f obj/init/pal.o librotor_pal.a
TMPDIR=/mnt/tmp /bin/make -j6 -f makefile.bsd45 > /mnt/tmp/w94_pal.out 2>&1
echo PAL_RC=$?
tail -8 /mnt/tmp/w94_pal.out
echo W94_RELINK
cd /mnt/edg30
TMPDIR=/mnt/tmp /usr/bin/gcc -Wl,--allow-multiple-definitions /mnt/tmp/cee_partial.o /mnt/tmp/fjit/fjit/fjit.o /mnt/tmp/fjit/fjit/fjitcompiler.o /mnt/tmp/fjit/fjit/fjitencode.o /mnt/tmp/fjit/fjit/fjitverifier.o /mnt/tmp/fjit/fjit/x86fjitasm.o /mnt/tmp/run_host.o /mnt/edg30/libedgrt.a /mnt/sscli/pal-c89/unix/librotor_pal.a -o /mnt/tmp/runtime_wks > /mnt/tmp/w94_link.out 2>&1
echo HOST_LINK_RC=$?
tail -8 /mnt/tmp/w94_link.out
echo W94_RUN
cd /mnt/tmp
/mnt/tmp/runtime_wks /mnt/tmp/hello.exe > /mnt/tmp/w94_run.out 2>&1
echo HOST_RUN_RC=$?
cat /mnt/tmp/w94_run.out
echo W94_DONE
