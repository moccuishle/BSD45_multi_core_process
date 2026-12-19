#!/bin/sh
export PAL_DISABLE_ASSERTS=1
cd /mnt/edg30
echo W88_CLR_BUILD
/bin/rm -f /mnt/tmp/clr/vm/appdomain.o /mnt/tmp/clr/vm/ceemain.o
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.clr DIRS="vm" > /mnt/tmp/w88_clr.out 2>&1
echo CLR_RC=$?
tail -8 /mnt/tmp/w88_clr.out
echo W88_HOST_CC
TMPDIR=/mnt/tmp /usr/bin/gcc -c -o /mnt/tmp/run_host.o /mnt/edg30/stubs/run_host.c > /mnt/tmp/w88_cc.out 2>&1
echo HOST_CC_RC=$?
cat /mnt/tmp/w88_cc.out
echo W88_LINK
TMPDIR=/mnt/tmp /usr/bin/gcc -Wl,--allow-multiple-definitions /mnt/tmp/cee_partial.o /mnt/tmp/clr/vm/appdomain.o /mnt/tmp/clr/vm/ceemain.o /mnt/tmp/clr/vm/codeman.o /mnt/tmp/clr/vm/fjit_eetwain.o /mnt/tmp/fjit/fjit/fjit.o /mnt/tmp/fjit/fjit/fjitcompiler.o /mnt/tmp/fjit/fjit/fjitencode.o /mnt/tmp/fjit/fjit/fjitverifier.o /mnt/tmp/fjit/fjit/x86fjitasm.o /mnt/tmp/run_host.o /mnt/edg30/libedgrt.a /mnt/sscli/pal-c89/unix/librotor_pal.a -o /mnt/tmp/runtime_wks > /mnt/tmp/w88_link.out 2>&1
echo HOST_LINK_RC=$?
tail -25 /mnt/tmp/w88_link.out
echo W88_RUN
cd /mnt/tmp
/mnt/tmp/runtime_wks /mnt/tmp/hello.exe > /mnt/tmp/w88_run.out 2>&1
echo HOST_RUN_RC=$?
cat /mnt/tmp/w88_run.out
echo W88_DONE
