#!/bin/sh
export PAL_DISABLE_ASSERTS=1
echo W75_MORE
sh /mnt/edg30/build_more.sh
echo W75_WAVE2
sh /mnt/edg30/build_wave2.sh
echo W75_WAVE3
sh /mnt/edg30/build_wave3.sh
echo W75_TEST
sh /mnt/edg30/test_csc.sh
echo W75_DONE
