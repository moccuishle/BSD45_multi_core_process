#!/bin/sh
# S577: rebuild the complete guest-side CLR toolchain/runtime after the JLFS
# image was reset to the source-only baseline: EDG 3.0 cfe, EDG C++ runtime,
# PAL, CLR utilcode/vm + vm/i386, wave-1 pal/palrt/idl/asm, wave-2 CLR, FJIT,
# run_host, then the partial and final links.
export TMPDIR=/mnt/tmp
export PAL_DISABLE_ASSERTS=1
/bin/mkdir -p /mnt/tmp /mnt/tmp/more /mnt/tmp/clr/vm/i386 /mnt/tmp/wave2 /mnt/tmp/wave3 /mnt/tmp/fjit
cd /mnt/edg30

echo RB_START

echo RB_EDG
/bin/sh /mnt/edg30/build_edg.sh > /mnt/tmp/rb_edg.log 2>&1
echo EDG_RC=$?

echo RB_RT
/bin/sh /mnt/edg30/build_rt.sh > /mnt/tmp/rb_rt.log 2>&1
echo RT_RC=$?

echo RB_PAL
cd /mnt/sscli/pal-c89/unix
TMPDIR=/mnt/tmp /bin/make -j6 -f makefile.bsd45 > /mnt/tmp/rb_pal.log 2>&1
echo PAL_RC=$?

echo RB_CLR
cd /mnt/edg30
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.clr > /mnt/tmp/rb_clr.log 2>&1
echo CLR_RC=$?

echo RB_MORE
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.more > /mnt/tmp/rb_more.log 2>&1
echo MORE_RC=$?

echo RB_I386
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.clr DIRS="vm/i386" > /mnt/tmp/rb_i386.log 2>&1
echo I386_RC=$?

echo RB_W2
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.wave2 > /mnt/tmp/rb_w2.log 2>&1
echo W2_RC=$?

echo RB_FJIT
TMPDIR=/mnt/tmp /bin/make -j6 -k -f makefile.fjit > /mnt/tmp/rb_fjit.log 2>&1
echo FJIT_RC=$?

echo RB_HOST
TMPDIR=/mnt/tmp /usr/bin/gcc -c -o /mnt/tmp/run_host.o /mnt/edg30/stubs/run_host.c > /mnt/tmp/rb_host.log 2>&1
echo HOST_CC_RC=$?

echo RB_CTORS
TMPDIR=/mnt/tmp /usr/bin/gcc -c -o /mnt/tmp/rt_ctors.o /mnt/edg30/stubs/rt_ctors.c > /mnt/tmp/rb_ctors.log 2>&1
echo CTOR_CC_RC=$?

echo RB_LINK
TMPDIR=/mnt/tmp /bin/sh /mnt/edg30/link_cee.sh > /mnt/tmp/rb_link_cee.log 2>&1
echo LINK_CEE_RC=$?

echo RB_LINK2
TMPDIR=/mnt/tmp /usr/bin/gcc -Wl,--allow-multiple-definitions /mnt/tmp/cee_partial.o /mnt/tmp/fjit/fjit/fjit.o /mnt/tmp/fjit/fjit/fjitcompiler.o /mnt/tmp/fjit/fjit/fjitencode.o /mnt/tmp/fjit/fjit/fjitverifier.o /mnt/tmp/fjit/fjit/x86fjitasm.o /mnt/tmp/rt_ctors.o /mnt/tmp/run_host.o /mnt/edg30/libedgrt.a /mnt/sscli/pal-c89/unix/librotor_pal.a -o /mnt/tmp/runtime_wks > /mnt/tmp/rb_link2.log 2>&1
echo LINK_RUNTIME_RC=$?
ls /mnt/tmp/runtime_wks

echo RB_ALLDONE
