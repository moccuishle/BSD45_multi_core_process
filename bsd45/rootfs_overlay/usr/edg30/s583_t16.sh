#!/bin/sh
export PAL_DISABLE_ASSERTS=1
export PATH=/usr/bin:/bin:$PATH
echo S583T16_START
sh /mnt/edg30/relink_rt.sh
echo RELINK_RC=$?
cd /mnt/tmp
/mnt/tmp/csc_wks -nologo -out:/mnt/tmp/s583test.exe /mnt/edg30/s583test.cs
echo TSCC_RC=$?
rm -f /mnt/tmp/.rotor-pal-0--1--1/.rotor_pal_shmlockfile
rm -f /mnt/tmp/.rotor-pal-0--1--1/.rotor_pal_shm_segment_1
rm -f /mnt/tmp/.rotor-pal-0--1--1/.file_mapping*
rm -f /mnt/tmp/.rotor-pal-0--1--1/.shm*
rmdir /mnt/tmp/.rotor-pal-0--1--1
/mnt/tmp/runtime_wks /mnt/tmp/s583test.exe
echo TEST_RC=$?
echo S583T16_DONE
