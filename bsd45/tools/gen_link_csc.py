#!/usr/bin/env python3
"""Generate build/link_csc.sh - link the SSCLI C# compiler (csharp/) from the
wave3 objects + the wave2 CLR partial link.

The 53 csharp objects (sccomp 36 incl. dllmain + shared 9 + unilib 6 +
scc 2) come from makefile.wave3; the CLR/PAL runtime they call into is exactly what the wave2
link already folded into /tmp/cee_partial.o (utilcode, vm, md, mscorpe,
pal, palrt, idl, extra stubs, asm helpers), so the partial link puts the
csharp objects FIRST (their main/PAL_startup_main wins over the stub main in
cee_partial.o under ld --allow-multiple-definitions) and then links the two
static libraries the same way cee_wks was linked.
"""
import os

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CSH = '/mnt/tmp/wave3'

SCC_SRCS = ('alloc bitset clsdrec compiler complus controller cscmgd dllmain '
            'emitter error factory fncbind fncpbind ilgen import inputset '
            'inttree lexer map memlook metaattr metahelp namemgr nullable '
            'operators options parser pefile sccomp simpleparser sourceparser '
            'srcdata srcmod symmgr textparser typebind').split()
SHARED_SRCS = 'checksum file locks mempool_wrap node positiondata satellite strbuild table'.split()
UNILIB_SRCS = 'ucase ucasemt ugentab uniapi utable utf'.split()
SCCEXE_SRCS = 'scc compilerhost'.split()
ALINK_SRCS = 'alinklib asmlink assembly resfile'.split()
ALINK_MERGE_SRCS = 'merge'.split()

# S576-24: alink/dll + alink/merge are compiled against alink's OWN (non-
# polymorphic) classes CDataMember/CTokenMap/CResource/PEFile (alink/inc/
# merge.h).  Those collide by mangled name with sccomp's PEFile (an IUnknown
# with a vtable).  Under guest ld "last definition wins" the trailing merge.o
# used to override sccomp's PEFile ctor/dtor -> PEFile::PEFile() from merge.o
# (no vptr store) ran, so the compiler's PEFile object kept vptr==0 and
# CeeGen::AddNotificationHandler(this) crashed at va 0x8.  Keep alink objects
# FIRST so sccomp's definitions are the ones that win.
objs = []
objs += ['%s/alink/dll/%s.o' % (CSH, s) for s in ALINK_SRCS]
objs += ['%s/alink/merge/%s.o' % (CSH, s) for s in ALINK_MERGE_SRCS]
objs += ['%s/sccomp/%s.o' % (CSH, s) for s in SCC_SRCS]
objs += ['%s/shared/%s.o' % (CSH, s) for s in SHARED_SRCS]
objs += ['%s/unilib/%s.o' % (CSH, s) for s in UNILIB_SRCS]
objs += ['%s/scc/%s.o' % (CSH, s) for s in SCCEXE_SRCS]

# Guest ld keeps the definition it meets LAST in file order (the symbol's
# refs list is prepended, ld.c addref, and the first entry in that list wins),
# so the wave-2 partial goes first and the csharp objects last: scc.o's
# PAL_startup `main` then beats the stub main inside cee_partial.o.
lines = ['#!/bin/sh', 'set -e', 'echo LINK_CSC_1', 'cd /mnt/edg30',
         'TMPDIR=/mnt/tmp /usr/bin/ld --allow-multiple-definitions -r -o /mnt/tmp/csc_partial.o '
         '/mnt/tmp/cee_partial.o /mnt/tmp/csc_stubs.o /mnt/tmp/csc_ctors.o '
         + ' '.join(objs),
         'echo LINK_CSC_2',
         # S577: cee_partial.o pulls in the JIT interface (getJit lives in
         # fjit.o), so link the FJIT objects like runtime_wks.  Do NOT add
         # run_host.o here: its main() would win over scc.o's main.
         'TMPDIR=/mnt/tmp /usr/bin/gcc -Wl,--allow-multiple-definitions '
         '/mnt/tmp/csc_partial.o '
         '/mnt/tmp/fjit/fjit/fjit.o /mnt/tmp/fjit/fjit/fjitcompiler.o '
         '/mnt/tmp/fjit/fjit/fjitencode.o /mnt/tmp/fjit/fjit/fjitverifier.o '
         '/mnt/tmp/fjit/fjit/x86fjitasm.o '
         '/mnt/edg30/libedgrt.a '
         '/mnt/sscli/pal-c89/unix/librotor_pal.a -o /mnt/tmp/csc_wks',
         'echo LINK_CSC_OK']
data = '\n'.join(lines) + '\n'
for sub in (('build', 'link_csc.sh'), ('rootfs_overlay', 'usr', 'edg30', 'link_csc.sh')):
    dest = os.path.join(ROOT, *sub)
    os.makedirs(os.path.dirname(dest), exist_ok=True)
    open(dest, 'w', newline='\n').write(data)
print('csc objects', len(objs))
