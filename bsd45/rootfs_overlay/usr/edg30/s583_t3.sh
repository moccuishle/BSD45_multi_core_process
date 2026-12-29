#!/bin/sh
export PAL_DISABLE_ASSERTS=1
export PATH=/usr/bin:/bin:$PATH
cd /mnt/tmp
echo S583T3_START
/mnt/tmp/csc_wks -nologo -out:/mnt/tmp/t2.exe /mnt/edg30/t2.cs
echo CSC_""RC=$?
rm -f /mnt/tmp/.rotor-pal-0--1--1/.rotor_pal_shmlockfile
rm -f /mnt/tmp/.rotor-pal-0--1--1/.rotor_pal_shm_segment_1
rm -f /mnt/tmp/.rotor-pal-0--1--1/.file_mapping*
rm -f /mnt/tmp/.rotor-pal-0--1--1/.shm*
rmdir /mnt/tmp/.rotor-pal-0--1--1
/mnt/tmp/runtime_wks /mnt/tmp/t2.exe
echo TEST_""RC=$?
echo S583T3_DONE
