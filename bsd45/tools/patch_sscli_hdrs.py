#!/usr/bin/env python3
"""patch_sscli_hdrs.py - minimal EDG-3.0 / C89 compatibility patches to the
extracted SSCLI 2.0 source tree (the tree itself is not tracked by git).

Applied so far (idempotent):
  1. prebuilt/idl/mscoree.h
     WAITORTIMERCALLBACK is re-typedef'd under `#if (_MSC_VER < 1300 || ...)`
     while palrt/inc/rotor_palrt.h already declares the identical type.
     EDG 3.0 rejects the redeclaration; guard the MIDL copy with !__EDG__.
  2. clr/src/inc/corhdr.h
     IMAGE_COR_MIH_ENTRY ends with `BYTE MIHData[0];`.  EDG 3.0 implements
     ISO C++ (no zero-length arrays, ms mode not compiled in), so declare
     the trailing member as size 1 with a comment; the structure is only
     used as a header prefix for variable-length data.

Compile flags that go with these patches for EDG 3.0 (cfe):
  -D__signed=signed                 # headers use __signed (GCC keyword)
  -D__inline=inline                 # EDG has no MS __inline unless --microsoft
  --no_wchar_t_keyword              # PAL typedefs wchar_t (16-bit) itself
  -DPLATFORM_UNIX -D_X86_ -DUNICODE -D_UNICODE -DHAVE_CONFIG_H
  -I clr/src/inc -I clr/src/utilcode -I palrt/inc -I pal-c89/inc
  -I pal-c89/unix/include -I pal-c89/unix -I /mnt/sscli/hdr
  -I /mnt/sscli/prebuilt/idl
"""
import argparse
import os
import sys

EDITS = [
    ("prebuilt/idl/mscoree.h",
     "#if (_MSC_VER < 1300 || _WIN32_WINNT < 0x0500)\n"
     "typedef VOID ( __stdcall *WAITORTIMERCALLBACK )( \n",
     "#if (_MSC_VER < 1300 || _WIN32_WINNT < 0x0500) && !defined(__EDG__)\n"
     "typedef VOID ( __stdcall *WAITORTIMERCALLBACK )( \n"),
    ("clr/src/inc/corhdr.h",
     "    BYTE    MIHData[0];\n",
     "    BYTE    MIHData[1]; /* EDG: zero-length array not supported; trailing data */\n"),
    # S576-D: EDG 3.0 implements ISO C++ (no zero-length arrays; the MS
    # extension is not compiled in).  Both members are trailing flexible
    # arrays sized 1 with the comment kept: callers only use them as a
    # header prefix for variable-length data.
    ("clr/src/inc/arraylist.h",
     "*m_array[0];",
     "*m_array[1]; /* EDG: zero-length array not supported; flexible tail */"),
    ("clr/src/inc/memorypool.h",
     "Element elements[0];",
     "Element elements[1]; /* EDG: zero-length array not supported; flexible tail */"),
    # S576-D round 2: the same trailing-array idiom in the metadata reader
    # header (blocks format1 / prettyprintsig / sighelper / sigparser / util).
    ("clr/src/md/inc/mdfileformat.h",
     "    BYTE        pVersion[0];",
     "    BYTE        pVersion[1]; /* EDG: zero-length array not supported; trailing data */"),
    # util.cpp: the MSVC inline-asm branch is guarded only by !__GNUC__; EDG
    # also lacks __asm blocks, so let it take the portable spinlock branch.
    ("clr/src/utilcode/util.cpp",
     "#if defined(_X86_) && !defined(__GNUC__)\n",
     "#if defined(_X86_) && !defined(__GNUC__) && !defined(__EDG__)\n"),
    # stgpool.cpp: the shrink-to-fit tail uses MSVC CRT _msize/_expand which
    # the PAL C runtime does not provide; skip the optional contraction.
    ("clr/src/utilcode/stgpool.cpp",
     "#ifndef NO_CRT\n",
     "#if 0 /* EDG/PAL: _msize/_expand unavailable; skip optional contraction */\n"),
]


def main():
    here = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    ap = argparse.ArgumentParser()
    ap.add_argument("--tree",
                    default=os.path.join(here, "rootfs_overlay", "usr",
                                         "shared-source-cli-2.0-master"))
    args = ap.parse_args()
    if not os.path.isdir(args.tree):
        sys.stderr.write("SSCLI tree not found: %s\n" % args.tree)
        return 1
    changed = 0
    for rel, old, new in EDITS:
        p = os.path.join(args.tree, rel)
        data = open(p, "r", encoding="latin-1").read()
        if new in data:
            print("already patched: %s" % rel)
            continue
        if old not in data:
            raise SystemExit("anchor not found in %s" % rel)
        data = data.replace(old, new, 1)
        open(p, "w", encoding="latin-1", newline="").write(data)
        print("patched: %s" % rel)
        changed += 1
    print("done (%d file(s) changed)" % changed)
    return 0


if __name__ == "__main__":
    sys.exit(main())
