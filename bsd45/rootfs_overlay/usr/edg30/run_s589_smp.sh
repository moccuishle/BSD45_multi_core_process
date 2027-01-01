#!/bin/sh
# S589 SMP run: network tests only (CLR regression stays single-core).
export PATH=/usr/bin:/bin:$PATH
echo S589_SMP_START
/bin/nettest.elf
echo S589_SMP_NETTEST_RC=$?
/bin/netst2.elf
echo S589_SMP_NETTEST2_RC=$?
/bin/netstr.elf
echo S589_SMP_NETSTRESS_RC=$?
echo S589_SMP_DONE
