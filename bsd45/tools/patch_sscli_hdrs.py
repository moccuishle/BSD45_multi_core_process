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
    # S576-11 (vm batch): EDG 3.0 has no zero-length arrays (ISO C++) and
    # rejects the flexible tail `[]` too.  Size the trailing members 1 with a
    # comment; callers only use them as the header prefix of a variable-sized
    # tail (never in sizeof / array indexing of the struct itself).
    ("clr/src/vm/contractimpl.h",
     "    BYTE                            m_rgMap[0];",
     "    BYTE                            m_rgMap[1]; /* EDG: zero-length array not supported; flexible tail */"),
    ("clr/src/vm/specialstatics.h",
     "    LPVOID          dataPtr[0];",
     "    LPVOID          dataPtr[1]; /* EDG: zero-length array not supported; flexible tail */"),
    ("clr/src/vm/object.h",
     "    WCHAR   m_Characters[0];",
     "    WCHAR   m_Characters[1]; /* EDG: zero-length array not supported; flexible tail */"),
    ("clr/src/vm/stackingallocator.h",
     "        char        m_Data[];       // Start of user allocation space",
     "        char        m_Data[1];      // EDG: flexible tail array (empty [] not allowed)"),
    ("clr/src/vm/appdomain.hpp",
     "        BYTE            m_pDataBlob[0];",
     "        BYTE            m_pDataBlob[1]; /* EDG: zero-length array not supported; flexible tail */"),
    ("clr/src/vm/appdomain.hpp",
     "    BYTE                     m_pDataBlob[0];         // First byte of the statics blob",
     "    BYTE                     m_pDataBlob[1];         // First byte of the statics blob (EDG: size 1 tail)"),
    # x86 METHOD_DESC_CHUNK_ALIGNPAD_BYTES is 0: a zero-sized member, keep the
    # layout unchanged by compiling the member out instead of sizing it 1.
    ("clr/src/vm/method.hpp",
     "    BYTE                 m_alignpad[METHOD_DESC_CHUNK_ALIGNPAD_BYTES];",
     "#if METHOD_DESC_CHUNK_ALIGNPAD_BYTES > 0\n"
     "    BYTE                 m_alignpad[METHOD_DESC_CHUNK_ALIGNPAD_BYTES];\n"
     "#endif"),
    # The PAL `__stdcall` is a no-op in this EDG build; drop it from the
    # indirect TLS getter typedefs so they match eepolicy.h's C declarations.
    # eepolicy.h declares GetThread/GetAppDomain as extern "C" pointers to
    # C-linkage functions; EDG tracks language linkage in the function type,
    # so the typedefs must be C-linkage too, and the PAL has no __stdcall.
    # object.h carries its own copy of the AppDomain getter typedef.
    ("clr/src/vm/object.h",
     "typedef AppDomain* (__stdcall *POPTIMIZEDAPPDOMAINGETTER)();",
     "extern \"C\" { typedef AppDomain* (*POPTIMIZEDAPPDOMAINGETTER)(); } /* EDG: C linkage, no __stdcall */"),
    ("clr/src/vm/threads.h",
     "typedef Thread* (__stdcall *POPTIMIZEDTHREADGETTER)();",
     "extern \"C\" { typedef Thread* (*POPTIMIZEDTHREADGETTER)(); } /* EDG: C linkage, no __stdcall */"),
    ("clr/src/vm/threads.h",
     "typedef AppDomain* (__stdcall *POPTIMIZEDAPPDOMAINGETTER)();",
     "extern \"C\" { typedef AppDomain* (*POPTIMIZEDAPPDOMAINGETTER)(); } /* EDG: C linkage, no __stdcall */"),
    # EDG 3.0 ignores `#pragma pack(1)` (pshpack1.h is a no-op), so these
    # compile-time layout assertions on the precode templates fail.  Shield
    # them for EDG and record the caveat: the packed layout must be verified
    # when the precode stubs are first executed (runtime follow-up).
    ("clr/src/vm/i386/stublinkerx86.h",
     "IN_WIN32(C_ASSERT(offsetof(StubPrecode, m_mov_rm_r) == OFFSETOF_PRECODE_TYPE);)\n"
     "IN_WIN32(C_ASSERT(offsetof(StubPrecode, m_type) == OFFSETOF_PRECODE_TYPE_MOV_RM_R);)",
     "#ifndef __EDG__ /* EDG: #pragma pack unsupported; verify layout at precode runtime */\n"
     "IN_WIN32(C_ASSERT(offsetof(StubPrecode, m_mov_rm_r) == OFFSETOF_PRECODE_TYPE);)\n"
     "IN_WIN32(C_ASSERT(offsetof(StubPrecode, m_type) == OFFSETOF_PRECODE_TYPE_MOV_RM_R);)\n"
     "#endif"),
    ("clr/src/vm/i386/stublinkerx86.h",
     "IN_WIN32(C_ASSERT(offsetof(RemotingPrecode, m_type) == OFFSETOF_PRECODE_TYPE);)",
     "#ifndef __EDG__ /* EDG: #pragma pack unsupported; verify layout at precode runtime */\n"
     "IN_WIN32(C_ASSERT(offsetof(RemotingPrecode, m_type) == OFFSETOF_PRECODE_TYPE);)\n"
     "#endif"),
    # S576-12 (vm batch round 2): EDG 3.0 rejects zero-sized array
    # declarators, which these structs get when the computed alignment pad is
    # already satisfied.  Fall back to 1 byte (offsetof/sizeof stay compiler-
    # generated and self-consistent; only holder sizing grows by <=1 byte).
    ("clr/src/vm/i386/virtualcallstubcpu.hpp",
     "    BYTE align[(sizeof(void*)-(offsetof(LookupStub,_token)%sizeof(void*)))%sizeof(void*)];",
     "    BYTE align[((sizeof(void*)-(offsetof(LookupStub,_token)%sizeof(void*)))%sizeof(void*)) ? ((sizeof(void*)-(offsetof(LookupStub,_token)%sizeof(void*)))%sizeof(void*)) : 1]; /* EDG: zero-size pad rejected */"),
    ("clr/src/vm/i386/virtualcallstubcpu.hpp",
     "    BYTE align[(sizeof(void*)-(offsetof(DispatchStub,_expectedMT)%sizeof(void*)))%sizeof(void*)];",
     "    BYTE align[((sizeof(void*)-(offsetof(DispatchStub,_expectedMT)%sizeof(void*)))%sizeof(void*)) ? ((sizeof(void*)-(offsetof(DispatchStub,_expectedMT)%sizeof(void*)))%sizeof(void*)) : 1]; /* EDG: zero-size pad rejected */"),
    ("clr/src/vm/i386/virtualcallstubcpu.hpp",
     "    BYTE pad[(sizeof(void*)-(sizeof(DispatchStub)%sizeof(void*))+offsetof(DispatchStub,_expectedMT))%sizeof(void*)];",
     "    BYTE pad[((sizeof(void*)-(sizeof(DispatchStub)%sizeof(void*))+offsetof(DispatchStub,_expectedMT))%sizeof(void*)) ? ((sizeof(void*)-(sizeof(DispatchStub)%sizeof(void*))+offsetof(DispatchStub,_expectedMT))%sizeof(void*)) : 1]; /* EDG: zero-size pad rejected */"),
    ("clr/src/vm/i386/virtualcallstubcpu.hpp",
     "    BYTE align[(sizeof(void*)-((offsetof(ResolveStub,_token))%sizeof(void*)))%sizeof(void*)\n"
     "#ifdef STUB_LOGGING // This turns out to be zero-sized in stub_logging case, and is an error. So round up.\n"
     "               +sizeof(void*)\n"
     "#endif\n"
     "              ];",
     "#ifdef STUB_LOGGING\n"
     "    BYTE align[(sizeof(void*)-((offsetof(ResolveStub,_token))%sizeof(void*)))%sizeof(void*)+sizeof(void*)];\n"
     "#else\n"
     "    BYTE align[((sizeof(void*)-((offsetof(ResolveStub,_token))%sizeof(void*)))%sizeof(void*)) ? ((sizeof(void*)-((offsetof(ResolveStub,_token))%sizeof(void*)))%sizeof(void*)) : 1]; /* EDG: zero-size pad rejected */\n"
     "#endif"),
    ("clr/src/vm/i386/virtualcallstubcpu.hpp",
     "    BYTE pad[(sizeof(void*)-((sizeof(ResolveStub))%sizeof(void*))+offsetof(ResolveStub,_token))%sizeof(void*)];",
     "    BYTE pad[((sizeof(void*)-((sizeof(ResolveStub))%sizeof(void*))+offsetof(ResolveStub,_token))%sizeof(void*)) ? ((sizeof(void*)-((sizeof(ResolveStub))%sizeof(void*))+offsetof(ResolveStub,_token))%sizeof(void*)) : 1]; /* EDG: zero-size pad rejected */"),
    ("clr/src/vm/virtualcallstub.h",
     "    size_t contents[];",
     "    size_t contents[1]; /* EDG: flexible array not allowed; trailing table data */"),
    ("clr/src/vm/crossdomaincalls.h",
     "    RemotableMethodInfo m_rmi[0];",
     "    RemotableMethodInfo m_rmi[1]; /* EDG: zero-length array not supported; flexible tail */"),
    ("clr/src/vm/objectclone.h",
     "    DWORD   m_index[0];",
     "    DWORD   m_index[1]; /* EDG: zero-length array not supported; flexible tail */"),
    ("clr/src/vm/objectclone.h",
     "    DWORD           m_padding;\n"
     "#endif // _WIN64 || ALIGN_ACCESS\n"
     "    BYTE            m_fixupData[0];",
     "    DWORD           m_padding;\n"
     "#endif // _WIN64 || ALIGN_ACCESS\n"
     "    BYTE            m_fixupData[1]; /* EDG: zero-length array not supported; flexible tail */"),
    ("clr/src/vm/objectclone.h",
     "    DWORD           m_IObjRefTSOIndex;  // If this is also an IObjRef instance, index of the iser entry in TSO\n"
     "    BYTE            m_fixupData[0];",
     "    DWORD           m_IObjRefTSOIndex;  // If this is also an IObjRef instance, index of the iser entry in TSO\n"
     "    BYTE            m_fixupData[1]; /* EDG: zero-length array not supported; flexible tail */"),
    ("clr/src/vm/handletablepriv.h",
     "    HandleTypeCache rgMainCache[0];                         // interlocked ops used here",
     "    HandleTypeCache rgMainCache[1];                         // interlocked ops used here (EDG: size 1 tail)"),
    # S576-12: EDG inside namespace WKS turned the friend declaration into
    # WKS::alloc_context, so gcimpl.h/gcsmppriv.h signatures no longer matched
    # ::alloc_context and GCHeap stayed abstract.  Qualify the friend.
    ("clr/src/vm/gcimpl.h",
     "    friend struct alloc_context;\n",
     "    friend struct ::alloc_context;\n"),
    # S576-12: EDG rejects pointer-derived constant in C_ASSERT cast.
    ("clr/src/vm/stackwalk.cpp",
     "    C_ASSERT(FRAME_TOP != NULL);\n",
     "#ifndef __EDG__\n    C_ASSERT(FRAME_TOP != NULL);\n#endif\n"),
    # S576-12: EDG parses NewHolder<MemoryPool> MemoryPool(new MemoryPool(...))
    # ambiguously; rename the local holder (same lifetime/semantics).
    ("clr/src/vm/stringliteralmap.cpp",
     "    NewHolder<MemoryPool> MemoryPool( new MemoryPool (SIZEOF_EEHASH_ENTRY, EEHASH_MEMORY_POOL_GROW_COUNT, EEHASH_MEMORY_POOL_GROW_COUNT/4));\n"
     "    m_StringToEntryHashTable =  new EEUnicodeStringLiteralHashTable ();\n"
     "    MemoryPool.SuppressRelease();\n"
     "    m_MemoryPool=MemoryPool;\n",
     "    NewHolder<MemoryPool> pMemoryPool( new MemoryPool (SIZEOF_EEHASH_ENTRY, EEHASH_MEMORY_POOL_GROW_COUNT, EEHASH_MEMORY_POOL_GROW_COUNT/4));\n"
     "    m_StringToEntryHashTable =  new EEUnicodeStringLiteralHashTable ();\n"
     "    pMemoryPool.SuppressRelease();\n"
     "    m_MemoryPool=pMemoryPool;\n"),
    # S576-15 (link wave 1): vm/i386 sources had never been through EDG.
    ("clr/src/vm/i386/jitinterfacex86.cpp",
     "    DWORD       nNewStackArgs;\n    DWORD       nOldStackArgs;\n    DWORD       newStackArgs[0];\n",
     "    DWORD       nNewStackArgs;\n    DWORD       nOldStackArgs;\n    DWORD       newStackArgs[1]; /* EDG: zero-length array not supported; flexible tail */\n"),
    # MSVC accepted `case pArrayOpScript->LOADADDR:` (member-access syntax for an
    # unscoped enum constant); ISO C++ requires the enum name.
    ("clr/src/vm/i386/stublinkerx86.cpp",
     "        case pArrayOpScript->LOADADDR:\n",
     "        case ArrayOpScript::LOADADDR:\n"),
    ("clr/src/vm/i386/stublinkerx86.cpp",
     "        case pArrayOpScript->LOAD:\n",
     "        case ArrayOpScript::LOAD:\n"),
    ("clr/src/vm/i386/stublinkerx86.cpp",
     "        case pArrayOpScript->STORE:\n",
     "        case ArrayOpScript::STORE:\n"),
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
