#!/bin/sh
sh /mnt/edg30/build_wave3.sh
export PAL_DISABLE_ASSERTS=1
sh /mnt/edg30/test_csc.sh
echo RUN55_DONE
