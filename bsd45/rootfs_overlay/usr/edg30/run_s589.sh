#!/bin/sh
# S589: network hardening regression (nettest, nettest2, longer netstress)
# plus CLR relink with the new libc select/poll/socket object.
export PATH=/usr/bin:/bin:$PATH
echo S589_START
/bin/nettest.elf
echo S589_NETTEST_RC=$?
/bin/netst2.elf
echo S589_NETTEST2_RC=$?
/bin/netstr.elf
echo S589_NETSTRESS_RC=$?
sh /mnt/edg30/relink_s588.sh
echo S589_RELINK_RC=$?
echo S589_DONE
