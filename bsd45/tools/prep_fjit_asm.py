#!/usr/bin/env python3
"""prep_fjit_asm.py - pre-expand clr/src/fjit/i386/x86fjitasm.s for BSD45.

Same two problems as tools/prep_guest_asm.py:
  * PLATFORM_UNIX in the drop emits unmangled `name` but BSD45 a.out gcc
    prefixes C symbols with `_`;
  * the ASMFUNC macro expands to `.globl name ; name: ;` which guest gas 1.38
    mis-parses, and guest cpp mangles multi-line macro bodies.
Apply the edits in memory, run the host cpp once, write the plain assembly to
rootfs_overlay/usr/edg30/fjit/x86fjitasm.s (staged into the guest as
/edg30/fjit/x86fjitasm.s).
"""
import os
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, 'rootfs_overlay', 'usr', 'shared-source-cli-2.0-master',
                   'clr', 'src', 'fjit', 'i386', 'x86fjitasm.s')
FJIT = os.path.join(ROOT, 'rootfs_overlay', 'usr', 'shared-source-cli-2.0-master',
                    'clr', 'src', 'fjit')
INC = os.path.join(ROOT, 'rootfs_overlay', 'usr', 'shared-source-cli-2.0-master',
                   'clr', 'src', 'inc')
OUT = os.path.join(ROOT, 'rootfs_overlay', 'usr', 'edg30', 'fjit', 'x86fjitasm.s')

OLD_MANGLE = '#define STDMANGLE(name,args) name\n'
NEW_MANGLE = '#define STDMANGLE(name,args) _##name\n'
OLD_ASMFUNC = ("#define ASMFUNC(name)             \\\n"
               "        .globl name             ; \\\n"
               "name: ;\n")
NEW_ASMFUNC = "#define ASMFUNC(name) name: .globl name\n"


def find_cpp():
    env = os.environ.get('CPP')
    cands = [env] if env else []
    cands += [r'C:\msys64\ucrt64\bin\cpp.exe',
              r'C:\msys64\mingw64\bin\cpp.exe',
              shutil.which('cpp') or '']
    for c in cands:
        if c and os.path.exists(c):
            return c
    sys.exit('host cpp not found (set CPP=...)')


def main():
    cpp = find_cpp()
    src = open(SRC, encoding='latin-1').read()
    assert OLD_MANGLE in src, 'STDMANGLE anchor missing'
    src = src.replace(OLD_MANGLE, NEW_MANGLE, 1)
    assert OLD_ASMFUNC in src, 'ASMFUNC anchor missing'
    src = src.replace(OLD_ASMFUNC, NEW_ASMFUNC, 1)
    tmp = OUT + '.pre.s'
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    open(tmp, 'w', encoding='latin-1', newline='').write(src)
    env = dict(os.environ)
    env['PATH'] = os.path.dirname(cpp) + os.pathsep + env.get('PATH', '')
    r = subprocess.run([cpp, '-P', '-undef', '-DPLATFORM_UNIX', '-D_X86_',
                        '-I' + os.path.dirname(SRC), '-I' + FJIT, '-I' + INC, tmp],
                       capture_output=True, env=env)
    if r.returncode != 0:
        sys.exit('cpp failed: ' + r.stderr.decode('latin-1'))
    text = r.stdout.decode('latin-1')
    lines = [ln for ln in text.splitlines() if ln.strip()]
    open(OUT, 'w', encoding='latin-1', newline='\n').write('\n'.join(lines) + '\n')
    os.remove(tmp)
    print('wrote', OUT, len(lines), 'lines')


if __name__ == '__main__':
    main()
