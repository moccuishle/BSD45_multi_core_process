#!/bin/sh
export PAL_DISABLE_ASSERTS=1
export PATH=/usr/bin:/bin:$PATH
echo S583T5_START
rm -f /mnt/tmp/fjit/fjit/fjit.o
cd /mnt/edg30
TMPDIR=/mnt/tmp /bin/make -f makefile.fjit /mnt/tmp/fjit/fjit/fjit.o
echo FJIT_CC_RC=$?
ls -l /mnt/tmp/fjit/fjit/fjit.o
cd /mnt/tmp
sh /mnt/edg30/relink_rt.sh
echo RELINK_RC=$?
/mnt/tmp/csc_wks -nologo -out:/mnt/tmp/diag.exe /mnt/edg30/s583_diag.cs
echo DSCC_RC=$?
rm -f /mnt/tmp/.rotor-pal-0--1--1/.rotor_pal_shmlockfile
rm -f /mnt/tmp/.rotor-pal-0--1--1/.rotor_pal_shm_segment_1
rm -f /mnt/tmp/.rotor-pal-0--1--1/.file_mapping*
rm -f /mnt/tmp/.rotor-pal-0--1--1/.shm*
rmdir /mnt/tmp/.rotor-pal-0--1--1
/mnt/tmp/runtime_wks /mnt/tmp/diag.exe
echo DIAG_RC=$?
rm -f /mnt/tmp/.rotor-pal-0--1--1/.rotor_pal_shmlockfile
rm -f /mnt/tmp/.rotor-pal-0--1--1/.rotor_pal_shm_segment_1
rm -f /mnt/tmp/.rotor-pal-0--1--1/.file_mapping*
rm -f /mnt/tmp/.rotor-pal-0--1--1/.shm*
rmdir /mnt/tmp/.rotor-pal-0--1--1
/mnt/tmp/runtime_wks /mnt/tmp/s583test.exe
echo TEST_RC=$?
echo S583T5_DONE
