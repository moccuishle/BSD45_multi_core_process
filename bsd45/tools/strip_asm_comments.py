#!/usr/bin/env python3
"""The 4.4BSD /usr/bin/cpp predates C++ `//` comments, but the SSCLI
vm/i386 GAS assembly sources and the two headers they include
(vm/i386/asmconstants.h, inc/switches.h) use `//` for comments.  Guest cpp
either reports a parse error on a line with `//` or treats a later `/*`
inside such a line as an unterminated comment (all `//` occurrences in these
five files are plain comments; no string literal contains one).

Strip `//` to end of line in place.  Idempotent; safe for the C++ builds
(only comments are removed).
"""
import os, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, 'rootfs_overlay', 'usr', 'shared-source-cli-2.0-master',
                   'clr', 'src')
FILES = [
    os.path.join(SRC, 'vm', 'i386', 'asmhelpers.s'),
    os.path.join(SRC, 'vm', 'i386', 'jithelp.s'),
    os.path.join(SRC, 'vm', 'i386', 'gmsasm.s'),
    os.path.join(SRC, 'vm', 'i386', 'asmconstants.h'),
    os.path.join(SRC, 'inc', 'switches.h'),
]

for p in FILES:
    raw = open(p, 'rb').read()
    lines = raw.split(b'\n')
    out = []
    changed = 0
    for ln in lines:
        i = ln.find(b'//')
        if i >= 0:
            ln = ln[:i].rstrip()
            changed += 1
        out.append(ln)
    new = b'\n'.join(out)
    if new != raw:
        open(p, 'wb').write(new)
    print('%-30s stripped %d lines' % (os.path.basename(p), changed))
