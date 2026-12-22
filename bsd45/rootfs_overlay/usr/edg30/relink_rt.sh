#!/bin/sh
# S577 W102: rebuild extra_stubs.o (select/fd_poll) and run_host.o, relink
# cee_partial.o + runtime_wks, then run hello.exe.
export PAL_DISABLE_ASSERTS=1
export TMPDIR=/mnt/tmp
export PATH=/usr/bin:/bin:$PATH
cd /mnt/edg30
echo W102_START
gcc -c -o /mnt/tmp/wave2/stubs/extra_stubs.o /mnt/edg30/stubs/extra_stubs.c
echo STUB_CC_RC=$?
gcc -c -o /mnt/tmp/run_host.o /mnt/edg30/stubs/run_host.c
echo HOST_CC_RC=$?
gcc -c -o /mnt/tmp/rt_ctors.o /mnt/edg30/stubs/rt_ctors.c
echo CTOR_CC_RC=$?
sh /mnt/edg30/link_cee.sh
echo LINK_CEE_RC=$?
gcc -Wl,--allow-multiple-definitions /mnt/tmp/cee_partial.o /mnt/tmp/fjit/fjit/fjit.o /mnt/tmp/fjit/fjit/fjitcompiler.o /mnt/tmp/fjit/fjit/fjitencode.o /mnt/tmp/fjit/fjit/fjitverifier.o /mnt/tmp/fjit/fjit/x86fjitasm.o /mnt/tmp/run_host.o /mnt/tmp/rt_ctors.o /mnt/edg30/libedgrt.a /mnt/sscli/pal-c89/unix/librotor_pal.a -o /mnt/tmp/runtime_wks
echo HOST_LINK_RC=$?
ls -l /mnt/tmp/runtime_wks
cd /mnt/tmp
/mnt/tmp/runtime_wks /mnt/tmp/hello.exe
echo HOST_RUN_RC=$?
echo W102_DONE
