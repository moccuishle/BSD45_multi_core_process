#!/bin/sh
export PAL_DISABLE_ASSERTS=1
export PATH=/usr/bin:/bin:$PATH
echo S583T14_START
cd /mnt/edg30
rm -f /mnt/tmp/more/palrt/src/decimal.o
TMPDIR=/mnt/tmp /bin/make -f makefile.more /mnt/tmp/more/palrt/src/decimal.o
echo DEC_RC=$?
sh /mnt/edg30/link_cee.sh
echo LINKCEE_RC=$?
sh /mnt/edg30/link_csc.sh
echo LINKCSC_RC=$?
sh /mnt/edg30/relink_rt.sh
echo RELINK_RC=$?
cd /mnt/tmp
/mnt/tmp/csc_wks -nologo -out:/mnt/tmp/diag2.exe /mnt/edg30/s583_diag2.cs
echo DSCC_RC=$?
rm -f /mnt/tmp/.rotor-pal-0--1--1/.rotor_pal_shmlockfile
rm -f /mnt/tmp/.rotor-pal-0--1--1/.rotor_pal_shm_segment_1
rm -f /mnt/tmp/.rotor-pal-0--1--1/.file_mapping*
rm -f /mnt/tmp/.rotor-pal-0--1--1/.shm*
rmdir /mnt/tmp/.rotor-pal-0--1--1
/mnt/tmp/runtime_wks /mnt/tmp/diag2.exe
echo DIAG2_RC=$?
rm -f /mnt/tmp/.rotor-pal-0--1--1/.rotor_pal_shmlockfile
rm -f /mnt/tmp/.rotor-pal-0--1--1/.rotor_pal_shm_segment_1
rm -f /mnt/tmp/.rotor-pal-0--1--1/.file_mapping*
rm -f /mnt/tmp/.rotor-pal-0--1--1/.shm*
rmdir /mnt/tmp/.rotor-pal-0--1--1
/mnt/tmp/runtime_wks /mnt/tmp/s583test.exe
echo TEST_RC=$?
echo S583T14_DONE
