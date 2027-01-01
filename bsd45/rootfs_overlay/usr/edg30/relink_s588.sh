#!/bin/sh
# S588: relink runtime_wks with the guest libc socket object (lc_socket.o)
# placed after the prebuilt patched cee_partial.o so the real socket/bind/
# listen/accept/connect/send/recv/... symbols override the old ENOSYS stubs.
export PATH=/usr/bin:/bin:$PATH
export PAL_DISABLE_ASSERTS=1
export TMPDIR=/mnt/tmp
cd /mnt/tmp
if [ ! -f /mnt/tmp/lc_socket.o ]; then
    ar x /usr/lib/libc.a lc_socket.o
    echo S588_AR_RC=$?
fi
ls /mnt/tmp/lc_socket.o
gcc -Wl,--allow-multiple-definitions \
  /mnt/tmp/cee_partial.o \
  /mnt/tmp/fjit/fjit/fjit.o \
  /mnt/tmp/fjit/fjit/fjitcompiler.o \
  /mnt/tmp/fjit/fjit/fjitencode.o \
  /mnt/tmp/fjit/fjit/fjitverifier.o \
  /mnt/tmp/fjit/fjit/x86fjitasm.o \
  /mnt/tmp/rt_ctors.o \
  /mnt/edg30/libedgrt.a \
  /mnt/sscli/pal-c89/unix/librotor_pal.a \
  /mnt/tmp/s585_override.o \
  /mnt/tmp/lc_socket.o \
  /mnt/tmp/run_host_new.o \
  -o /mnt/tmp/runtime_wks_s588
echo S588_LD_RC=$?
cp /mnt/tmp/runtime_wks_s588 /mnt/tmp/runtime_wks
echo S588_CP_RC=$?
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
/mnt/tmp/runtime_wks /mnt/tmp/hello.exe > /mnt/tmp/s588_hello.log 2>&1
echo S588_HELLO_RC=$?
grep "Hello from BSD45 C#" /mnt/tmp/s588_hello.log && echo S588_HELLO_OK || echo S588_HELLO_BAD
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
/mnt/tmp/csc_wks -nologo -out:/mnt/tmp/s588test.exe /mnt/edg30/s588test.cs > /mnt/tmp/s588_csc.log 2>&1
echo S588_CSC_RC=$?
if [ ! -f /mnt/tmp/s588test.exe ]; then cat /mnt/tmp/s588_csc.log; fi
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
/mnt/tmp/runtime_wks /mnt/tmp/s588test.exe > /mnt/tmp/s588_run.log 2>&1
echo S588_RUN_RC=$?
cat /mnt/tmp/s588_run.log
rm -rf /tmp/.rotor-pal-* /mnt/tmp/.rotor-pal-*
echo S588_RUN_DONE
