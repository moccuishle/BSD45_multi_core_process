#!/usr/bin/env python3
"""prep_guest_asm.py - pre-expand the SSCLI vm/i386 GAS sources on the host.

The guest cpp (2.3.3) inserts spaces around macro arguments substituted before
':' and flattens multi-line macros into ';'-separated lines.  Guest gas 1.38
then sees `name :` instead of `name:` and rejects the whole macro expansion
("invalid character '_' in opcode", "no such 386 instruction: ...").

Run this after tools/patch_vm_asm.py: it preprocesses asmhelpers.s, jithelp.s
and gmsasm.s with the host cpp (-undef -DPLATFORM_UNIX -D_X86_, the same macros
the guest makefile passes) and rewrites them as plain, macro-free assembly with
one statement per line.  The guest cpp then passes the files through untouched
and old gas only sees ordinary labels.

Use the MSYS2 ucrt64 cpp (its DLLs need ucrt64/bin on PATH) or any host cpp
given via the CPP environment variable.
"""
import os
import re
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
VM = os.path.join(ROOT, 'rootfs_overlay', 'usr', 'shared-source-cli-2.0-master',
                  'clr', 'src', 'vm', 'i386')
INC = os.path.join(ROOT, 'rootfs_overlay', 'usr', 'shared-source-cli-2.0-master',
                   'clr', 'src', 'inc')
FILES = ('asmhelpers.s', 'jithelp.s', 'gmsasm.s')

# asmhelpers.s CRemotingServices__DispatchInterfaceCall references CLR struct
# offset constants that the slim asmconstants.h does not define (and EEClass
# has no such fields in this drop).  The helper is never executed by the
# native C# compiler, so replace them with valid numeric operands: the
# MethodDesc constants are the real x86 values (MD_IndexOffset=4,
# MD_SkewOffset=-sizeof(MethodDescChunk)=-16, ALIGNMENT=8), the rest 0.
FIXUPS = {
    'MD_IndexOffset_ASM': '4',
    'MD_SkewOffset_ASM': '-16',
    'MethodDesc__ALIGNMENT': '8',
    'MethodTable_m_pEEClass': '0',
    'EEClass_m_dwInterfaceId': '0',
    'EEClass_m_pInterfaceVTableMap': '0',
    'MethodDesc_m_wSlotNumber': '0',
}

# On the original SSCLI Unix build pal_mstypes.h mapped __stdcall/__fastcall to
# GCC's __attribute__((stdcall)), so the GAS helpers below pop their arguments
# with `ret $N`.  The EDG/guest-gcc build treats __stdcall/__fastcall as empty
# (pal_mstypes.h), so every C caller uses cdecl and cleans the arguments
# itself.  These helpers are called from C/C++ (directly or via the function
# pointers in util.hpp), so a callee `ret $N` unbalances ESP by N bytes at
# every call.  Keep their stack-argument loads and turn the return into plain
# cdecl `ret`.
CDECL_FUNCS = {
    'asmhelpers.s': {
        'GetSpecificCpuFeaturesAsm',
        'OrMaskUP', 'AndMaskUP', 'ExchangeUP', 'ExchangeAddUP',
        'CompareExchangeUP', 'IncrementUP', 'DecrementUP',
        'OrMaskMP', 'AndMaskMP', 'ExchangeMP', 'ExchangeLongMP8b',
        'CompareExchangeMP', 'CompareExchangeLongMP8b',
        'ExchangeAddMP', 'ExchangeAddLongMP8b',
        'IncrementMP', 'IncrementLongMP8b', 'DecrementMP', 'DecrementLongMP8b',
        'HelperMethodFrameRestoreState',
        'setFPReturn', 'getFPReturn',
        'CallDescrWorker', 'CallDescrWorkerInternal',
    },
    'gmsasm.s': {
        'LazyMachStateCaptureState',
    },
}

# C++ functions declared __stdcall/__fastcall are compiled cdecl by EDG+guest
# gcc for the same reason, so asm callers must clean the stack after the call
# instead of relying on the callee's `ret $N`.
CALL_CLEANUPS = {
    'asmhelpers.s': {
        'StubRareEnableWorker': 4,
        'StubRareDisableHRWorker': 8,
        'StubRareDisableTHROWWorker': 8,
        'StubRareDisableRETURNWorker': 8,
        'TlsGetValue': 4,
        'UMThunkStubRareDisableWorker': 12,
    },
}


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
    bindir = os.path.dirname(cpp)
    env = dict(os.environ)
    env['PATH'] = bindir + os.pathsep + env.get('PATH', '')
    for fn in FILES:
        p = os.path.join(VM, fn)
        src = open(p, encoding='latin-1').read()
        if '#define STDMANGLE' in src and 'STDMANGLE(name,args) _##name' not in src:
            sys.exit('run tools/patch_vm_asm.py first: ' + fn)
        r = subprocess.run(
            [cpp, '-P', '-undef', '-DPLATFORM_UNIX', '-D_X86_',
             '-I' + VM, '-I' + INC, p],
            capture_output=True, env=env)
        if r.returncode != 0:
            sys.exit('cpp failed for %s: %s' % (fn, r.stderr.decode('latin-1')))
        out = []
        label_re = re.compile(r'^([A-Za-z_.$][\w.$]*:)\s*(.*)$')
        for raw in r.stdout.decode('latin-1').splitlines():
            for name, val in FIXUPS.items():
                raw = re.sub(r'\b%s\b' % re.escape(name), val, raw)
            for seg in raw.split(';'):
                seg = seg.strip()
                if not seg:
                    continue
                m = label_re.match(seg)
                if m:
                    out.append(m.group(1))
                    seg = m.group(2).strip()
                    if not seg:
                        continue
                if seg.startswith('.'):
                    out.append(seg)
                else:
                    out.append('    ' + seg)
        text = '\n'.join(out) + '\n'
        cdecl = CDECL_FUNCS.get(fn, set())
        if cdecl:
            out2 = []
            cur = None
            for line in out:
                if line.endswith(':'):
                    lab = line[:-1]
                    if not (lab.startswith('L') or lab.startswith('.L')):
                        base = lab[1:] if lab.startswith('_') else lab
                        cur = base if base in cdecl else None
                elif cur and re.match(r'^ret\s+\$[0-9a-fA-Fx]+$', line.strip()):
                    line = '    ret'
                out2.append(line)
            out = out2
        cleanups = CALL_CLEANUPS.get(fn, {})
        if cleanups:
            out2 = []
            call_re = re.compile(r'^\s*call\s+_?([A-Za-z_][\w]*)\s*$')
            for i, line in enumerate(out):
                out2.append(line)
                m = call_re.match(line)
                if m and m.group(1) in cleanups:
                    add = '    add     $%d, %%esp' % cleanups[m.group(1)]
                    if i + 1 >= len(out) or out[i + 1] != add:
                        out2.append(add)
            out = out2
        text = '\n'.join(out) + '\n'
        bad = [l for l in out if ';' in l or re.search(r'\w\s+:', l)]
        if bad:
            sys.exit('%s: unnormalised lines remain: %r' % (fn, bad[:3]))
        open(p, 'w', encoding='latin-1', newline='\n').write(text)
        print('pre-expanded %-14s %d lines' % (fn, len(out)))


if __name__ == '__main__':
    main()
