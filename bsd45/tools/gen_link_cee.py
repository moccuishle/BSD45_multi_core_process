#!/usr/bin/env python3
"""Generate build/link_cee.sh: partial-link (ld -r, 24 objs each) all CLR /
PAL / palrt / asm objects into /mnt/tmp/cee_partial.o, then gcc-link with
libedgrt.a + librotor_pal.a into /mnt/tmp/cee_wks.

Object lists are derived from the tracked source tree so the script always
matches what the guest makefiles produce.
"""
import os, glob

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
def host(*p): return os.path.join(ROOT, *p)

objs = []
# CLR utilcode + vm: all *.cpp the way makefile.clr picks them, independent of
# any host-side build/guest_artifacts snapshot (fresh-clone recovery).
CLRROOT = host('rootfs_overlay', 'usr', 'shared-source-cli-2.0-master', 'clr', 'src')
UTIL_SKIP = ('overrides.cpp', 'securitywrapper.cpp', 'tls.cpp')
for f in sorted(glob.glob(os.path.join(CLRROOT, 'utilcode', '*.cpp'))):
    if os.path.basename(f) not in UTIL_SKIP:
        objs.append('/mnt/tmp/clr/utilcode/%s.o' % os.path.basename(f)[:-4])
for f in sorted(glob.glob(os.path.join(CLRROOT, 'vm', '*.cpp'))):
    if os.path.basename(f) not in ('gcee.cpp', 'gcsmp.cpp'):
        objs.append('/mnt/tmp/clr/vm/%s.o' % os.path.basename(f)[:-4])
# wave 1: vm/i386 C++ (makefile.clr DIRS=vm/i386)
for f in sorted(glob.glob(os.path.join(CLRROOT, 'vm', 'i386', '*.cpp'))):
    objs.append('/mnt/tmp/clr/vm/i386/%s.o' % os.path.basename(f)[:-4])
# wave 1: vm/i386 GAS asm
for f in ('jithelp', 'gmsasm'):
    objs.append('/mnt/tmp/more/asm/%s.o' % f)
# wave 1: PAL C++ modules
for f in ('unix/debug/debug', 'unix/exception/cpp_exceptions', 'unix/loader/module',
          'unix/loader/modulename', 'unix/map/virtual'):
    objs.append('/mnt/tmp/more/pal/%s.o' % f)
# wave 1: palrt
src = host('rootfs_overlay', 'usr', 'shared-source-cli-2.0-master', 'palrt', 'src')
for f in sorted(glob.glob(os.path.join(src, '*.cpp'))):
    objs.append('/mnt/tmp/more/palrt/src/%s.o' % os.path.basename(f)[:-4])
objs.append('/mnt/tmp/more/palrt/static/guid.o')
# wave 1: prebuilt MIDL IID tables
idl = host('rootfs_overlay', 'usr', 'shared-source-cli-2.0-master', 'prebuilt', 'idl')
for f in sorted(glob.glob(os.path.join(idl, '*_i.c'))):
    objs.append('/mnt/tmp/more/idl/%s.o' % os.path.basename(f)[:-2])  # .c -> stem

# wave 2: remaining CLR components + extra stubs (makefile.wave2)
CLRROOT = host('rootfs_overlay', 'usr', 'shared-source-cli-2.0-master', 'clr', 'src')
W2DIRS = ['classlibnative/float', 'classlibnative/nls',
          'ipcman', 'profile/counters',
          'dlls/mscoree', 'dlls/shim', 'dlls/mscorpe',
          'md/runtime', 'md/enc', 'md/compiler', 'md/ceefilegen',
          'fusion/asmcache', 'fusion/binder', 'fusion/download', 'fusion/mparse', 'fusion/utils',
          'debug/ee', 'debug/ee/i386', 'xmlparser']
w2 = []
for d in W2DIRS:
    for f in sorted(glob.glob(os.path.join(CLRROOT, d, '*.cpp'))):
        base = os.path.basename(f)
        if base in ('stdafx.cpp', 'niimprt.cpp'):
            continue
        w2.append('/mnt/tmp/wave2/%s/%s.o' % (d, base[:-4]))
objs += w2
objs.append('/mnt/tmp/wave2/stubs/extra_stubs.o')
objs.append('/mnt/tmp/wave2/asm/asmhelpers.o')
objs.append('/mnt/tmp/wave2/asm/dbghelpers.o')

lines = ['#!/bin/sh', 'set -e', 'echo LINK_STAGE1', 'cd /mnt/edg30']
CH = 24
parts = []
for i in range(0, len(objs), CH):
    part = '/mnt/tmp/ldpart_%02d.o' % (i // CH)
    parts.append(part)
    lines.append('TMPDIR=/mnt/tmp /usr/bin/ld --allow-multiple-definitions -r -o %s %s'
                 % (part, ' '.join(objs[i:i+CH])))
lines.append('echo LINK_STAGE2')
lines.append('TMPDIR=/mnt/tmp /usr/bin/ld --allow-multiple-definitions -r -o /mnt/tmp/cee_partial.o ' + ' '.join(parts))
lines.append('echo LINK_STAGE3')
lines.append('TMPDIR=/mnt/tmp /usr/bin/gcc -Wl,--allow-multiple-definitions /mnt/tmp/cee_partial.o /mnt/edg30/libedgrt.a /mnt/sscli/pal-c89/unix/librotor_pal.a -o /mnt/tmp/cee_wks')
lines.append('echo LINK_OK')
data = '\n'.join(lines) + '\n'
for sub in (('build', 'link_cee.sh'), ('rootfs_overlay', 'usr', 'edg30', 'link_cee.sh')):
    dest = host(*sub)
    os.makedirs(os.path.dirname(dest), exist_ok=True)
    open(dest, 'w', newline='\n').write(data)
print('objects', len(objs), 'parts', len(parts))
