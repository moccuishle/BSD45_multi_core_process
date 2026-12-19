#!/usr/bin/env python3
"""Idempotent patches for the SSCLI vm/i386 GAS .s files on BSD45.

On PLATFORM_UNIX the drop emits unmangled symbols (`name`), which matches ELF
gcc.  BSD45 uses 4.4BSD a.out where C symbols carry a leading underscore and
gcc 2.3.3 emits `_name`, so make the PLATFORM_UNIX branch prepend `_`.
Everything else (AT&T syntax, .globl/.text/.align only) is accepted by the
guest assembler as is.
"""
import os, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
VM = os.path.join(ROOT, 'rootfs_overlay', 'usr', 'shared-source-cli-2.0-master',
                  'clr', 'src', 'vm', 'i386')

EDITS = {
    'asmhelpers.s': [
        ("#ifdef PLATFORM_UNIX\n#define STDMANGLE(name,args) name\n#define CMANGLE(name) name\n",
         "#ifdef PLATFORM_UNIX\n#define STDMANGLE(name,args) _##name\n#define CMANGLE(name) _##name\n"),
    ],
    'jithelp.s': [
        ("#ifdef PLATFORM_UNIX\n#define STDMANGLE(name,args) name\n#define STDMANGLEIMM(name,args) $##name\n#define CMANGLE(name) name\n",
         "#ifdef PLATFORM_UNIX\n#define STDMANGLE(name,args) _##name\n#define STDMANGLEIMM(name,args) $_##name\n#define CMANGLE(name) _##name\n"),
    ],
    'gmsasm.s': [
        ("#ifdef PLATFORM_UNIX\n#define STDMANGLE(name,args) name\n",
         "#ifdef PLATFORM_UNIX\n#define STDMANGLE(name,args) _##name\n"),
    ],
}

# S576-16: the ASMFUNC macro expanded to `.globl name ; name: ;` on one line;
# the guest gas 1.38 (read.c treats ';' as end-of-line) mis-parses that form
# ("invalid character '_' in opcode").  A label followed by a directive on the
# same line is accepted by gas 1.38: `name: .globl name`.
_ASMFUNC_OLD = ("#define ASMFUNC(name)             \\\n"
                "        .globl name             ; \\\n"
                "name: ;\n")
_ASMFUNC_NEW = "#define ASMFUNC(name) name: .globl name\n"
for _fn in ('asmhelpers.s', 'jithelp.s', 'gmsasm.s'):
    EDITS[_fn].append((_ASMFUNC_OLD, _ASMFUNC_NEW))
# MASM had explicit dword/qword ptr; the GNU .s dropped the size suffix and
# gas 1.38 then matches no template ("operands given don't match...").
EDITS['asmhelpers.s'] += [
    ("    fst     (%esp)\n", "    fsts    (%esp)\n"),
    ("    fstp    (%esp)\n", "    fstpl   (%esp)\n"),
    ("    fld     4(%esp)\n", "    fldl    4(%esp)\n"),
]

def main():
    for fn, edits in EDITS.items():
        p = os.path.join(VM, fn)
        s = open(p, encoding='latin-1').read()
        if '#define STDMANGLE' not in s:
            print('already pre-expanded', fn)
            continue
        for old, new in edits:
            if new in s and old not in s:
                continue
            if old not in s:
                print('MISSING', fn, repr(old[:40])); sys.exit(1)
            s = s.replace(old, new, 1)
        open(p, 'w', encoding='latin-1', newline='').write(s)
        print('patched', fn)
main()
