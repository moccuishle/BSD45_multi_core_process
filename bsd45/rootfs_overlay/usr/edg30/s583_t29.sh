#!/bin/sh
export PAL_DISABLE_ASSERTS=1
export PATH=/usr/bin:/bin:$PATH
cd /mnt/tmp
echo S583T29_START
/usr/bin/cpp -P -DPLATFORM_UNIX -D_X86_ -I/mnt/sscli/clr/src/vm/i386 -I/mnt/sscli/clr/src/inc /mnt/sscli/clr/src/vm/i386/asmhelpers.s > /mnt/tmp/asmh.pp.s 2>/mnt/tmp/asmh.cpp.log
echo CPP_RC=$?
cat /mnt/tmp/asmh.cpp.log
/usr/bin/gcc -c /mnt/tmp/asmh.pp.s -o /mnt/tmp/wave2/asm/asmhelpers.o > /mnt/tmp/asmh.as.log 2>&1
echo AS_RC=$?
cat /mnt/tmp/asmh.as.log
tail -5 /mnt/tmp/asmh.pp.s
echo S583T29_DONE
