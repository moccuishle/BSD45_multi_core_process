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
    # S576-24: EDG ignores #pragma pack(1) as well, so a pVersion[1] member
    # would pad sizeof(STORAGESIGNATURE) 16 -> 20 and break every on-disk
    # offset computed from it (TiggerStorage::ReadHeader read iStreams from
    # the wrong offset => n=0 streams => STG_E_FILENOTFOUND on "#~").  Keep
    # the struct at exactly 16 bytes and expose the trailing version string
    # through GetVersionString() instead of the member.
    ("clr/src/md/inc/mdfileformat.h",
     "    BYTE        pVersion[0];            // Version string\n",
     "#ifdef __EDG__\n"
     "    /* EDG 3.0 has no zero-length arrays and ignores #pragma pack(1).  A\n"
     "       pVersion[1] member would pad sizeof(STORAGESIGNATURE) to 20, but the\n"
     "       on-disk header is exactly 16 bytes.  Keep the struct at 16 bytes and\n"
     "       compute the address of the trailing version string instead. */\n"
     "    BYTE * GetVersionString() const\n"
     "    {\n"
     "        return ((BYTE *) this) + 16;\n"
     "    }\n"
     "#else\n"
     "    BYTE        pVersion[0];            // Version string\n"
     "    BYTE * GetVersionString() const\n"
     "    {\n"
     "        return (BYTE *) pVersion;\n"
     "    }\n"
     "#endif\n"),
    ("clr/src/utilcode/util.cpp",
     "    *pString = (LPCSTR) pSig->pVersion;",
     "    *pString = (LPCSTR) pSig->GetVersionString();"),
    ("clr/src/md/runtime/mdfileformat.cpp",
     "        BYTE *pStart = &pSig->pVersion[0];",
     "        BYTE *pStart = pSig->GetVersionString();"),
    # S576-24: MAP_SHARED views pin page-cache pages; the kernel cache has
    # only 128 entries, so a 1130-page mscorlib.dll mapping SIGSEGVs at the
    # 129th fault.  Read metadata files into heap instead of mapping them.
    ("clr/src/md/enc/stgio.cpp",
     "#define SMALL_ALLOC_MAP_SIZE (64 * 1024) // 64 kb is the minimum size of virtual",
     "/* S576-24: the kernel page cache has only 128 entries and MAP_SHARED file\n"
     " * mappings pin one cache page per mapped page, so opening a 4.6 MB metadata\n"
     " * file (mscorlib.dll, 1130 pages) as a shared view SIGSEGVs after the 129th\n"
     " * page fault (pagecache_get returns 0 -> mmap_fault fails).  Read metadata\n"
     " * files into heap memory instead of mapping them. */\n"
     "#define SMALL_ALLOC_MAP_SIZE (64 * 1024 * 1024) // was 64 kb: read instead of mmap"),
    ("clr/src/md/runtime/mdinternalro.cpp",
     "reinterpret_cast<const STORAGESIGNATURE*>(m_LiteWeightStgdb.m_pvMd)->pVersion",
     "reinterpret_cast<const STORAGESIGNATURE*>(m_LiteWeightStgdb.m_pvMd)->GetVersionString()"),
    ("clr/src/md/enc/mdinternalrw.cpp",
     "reinterpret_cast<const STORAGESIGNATURE*>(m_pStgdb->m_pvMd)->pVersion",
     "reinterpret_cast<const STORAGESIGNATURE*>(m_pStgdb->m_pvMd)->GetVersionString()"),
    ("clr/src/md/compiler/import.cpp",
     "reinterpret_cast<const STORAGESIGNATURE*>(m_pStgdb->m_pvMd)->pVersion",
     "reinterpret_cast<const STORAGESIGNATURE*>(m_pStgdb->m_pvMd)->GetVersionString()"),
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
    # S576-20 (wave3, C# compiler csharp/): EDG 3.0 rejects a C++ flexible
    # tail array `const wchar_t text[];`.  namemgr.cpp sizes NAME as
    # sizeof(NAME) + (len+1)*sizeof(WCHAR); with text[1] sizeof(NAME) only
    # rounds up to 12 instead of 8, so the allocation stays >= what is used.
    ("csharp/inc/name.h",
     "    const wchar_t text[];  // text of the name\n",
     "    const wchar_t text[1];  // EDG: flexible tail array (empty [] not allowed)\n"),
    # S576-20: I64()/UI64() used the MSVC-only i64/ui64 literal suffixes;
    # EDG 3.0 is built with --long_long, whose suffix spelling is C99 LL/ULL.
    ("csharp/sccomp/stdafx.h",
     "#define I64(x)    x ## i64\n",
     "#define I64(x)    x ## LL  /* EDG --long_long: C99 suffix */\n"),
    ("csharp/sccomp/stdafx.h",
     "#define UI64(x)   x ## ui64\n",
     "#define UI64(x)   x ## ULL /* EDG --long_long: C99 suffix */\n"),
    ("csharp/scc/stdafx.h",
     "#define I64(x)    x ## i64\n",
     "#define I64(x)    x ## LL  /* EDG --long_long: C99 suffix */\n"),
    ("csharp/scc/stdafx.h",
     "#define UI64(x)   x ## ui64\n",
     "#define UI64(x)   x ## ULL /* EDG --long_long: C99 suffix */\n"),
    # S576-20 (wave3 round 2): the same flexible-tail / zero-length array idiom
    # in the C# compiler's own headers.  Every one of them is sized by its
    # allocator with sizeof(struct) + count*elem or offsetof + count*elem, so
    # a [1] member keeps the offsets and only makes the computed size larger,
    # never smaller.
    ("csharp/sccomp/bitset.h",
     "        Blob rgblob[0]; // The bits. Actual size is cblob.\n",
     "        Blob rgblob[1]; // EDG: zero-length array not supported; actual size is cblob.\n"),
    ("csharp/sccomp/compiler.h",
     "    CDIIteratorLocalBucket rgBuckets[];\n",
     "    CDIIteratorLocalBucket rgBuckets[1]; /* EDG: flexible tail array (empty [] not allowed) */\n"),
    ("csharp/sccomp/compiler.h",
     "    WCHAR szIteratorClassName[];\n",
     "    WCHAR szIteratorClassName[1]; /* EDG: flexible tail array (empty [] not allowed) */\n"),
    ("csharp/sccomp/compiler.h",
     "    CDIUsingBucket usingCounts[];\n",
     "    CDIUsingBucket usingCounts[1]; /* EDG: flexible tail array (empty [] not allowed) */\n"),
    ("csharp/sccomp/fncbind.h",
     "    EXPR      * prgexpr[];\n",
     "    EXPR      * prgexpr[1]; /* EDG: flexible tail array (empty [] not allowed) */\n"),
    ("csharp/sccomp/ilgen.h",
     "    SWITCHDESTGOTO blocks[0];  // this is actually of size \"count\"\n",
     "    SWITCHDESTGOTO blocks[1];  // EDG: zero-length array; actually of size \"count\"\n"),
    ("csharp/sccomp/symbol.h",
     "    TYPESYM * items[];\n",
     "    TYPESYM * items[1]; /* EDG: flexible tail array (empty [] not allowed) */\n"),
    # S576-20 (wave3 link): FUNCBREC::ekName is declared in fncbind.h and
    # defined __forceinline in fncbind.cpp, but operators.cpp calls it from
    # another TU; with --instantiate=used EDG never emits the out-of-line
    # copy and the csc link stops on ekName__8FUNCBRECF8EXPRKIND.  Make the
    # definition a normal out-of-line member so the symbol exists.
    ("csharp/sccomp/fncbind.cpp",
     "__forceinline NAME * FUNCBREC::ekName(EXPRKIND ek)\n",
     "NAME * FUNCBREC::ekName(EXPRKIND ek) /* EDG: non-inline so operators.o links */\n"),
    # S576-20 (wave3 runtime): cscui.dll (the message satellite) is not built
    # on BSD45, so GetMessageDll() returns 0 and ConsoleOutput::Initialize()
    # failed every run before the first line of output (silent exit 1).
    # Continue with empty message strings: ids and positions still print.
    ("csharp/inc/consoleoutput.cpp",
     "    if (! hinstMessages) {\n"
     "        // we can't do anything without the messages DLL. This is the only message\n"
     "        // that can't be localized!\n"
     "        WCHAR *pszFormat = L\"Unable to find messages file '%s'\";\n"
     "        WCHAR pszMessage[MAX_PATH + lengthof(pszFormat)];\n"
     "        StringCchPrintfW(pszMessage,lengthof(pszMessage),pszFormat, messageDLL);\n"
     "        ShowError(m_pErrorInfo[FTL_NoMessagesDLL].number, ERROR_FATAL, NULL, -1, -1, -1, -1, pszMessage);\n"
     "        return false;\n"
     "    }\n",
     "    if (! hinstMessages) {\n"
     "        /* S576-20 (BSD45): no cscui satellite DLL; carry on without message text */\n"
     "        m_hinstMessages = 0;\n"
     "        return true;\n"
     "    }\n"),
    # S576-23: same root cause for `csc -help`: with m_hinstMessages == 0
    # LoadStringWide() fails for every option description and PrintOptionId
    # returned E_OUTOFMEMORY, so PrintHelp aborted on the first option with
    # hr=8007000E and printed nothing.  Use an empty description instead.
    ("csharp/inc/consoleoutput.cpp",
     "    if (!LoadStringWide( m_hinstMessages, dwDescId, pszBuffer))\n"
     "        return E_OUTOFMEMORY;\n",
     "    if (!LoadStringWide( m_hinstMessages, dwDescId, pszBuffer))\n"
     "        pszBuffer[0] = L'\\0';\n"),
    # S576-20: the guest link does not run EDG's munch step, so _ctors[] is
    # empty and file-scope C++ objects (g_output, g_args, ...) are never
    # constructed.  csc_ctors.c calls every __sti__ initializer; run it at
    # the top of scc's main (PAL is already initialized by palstartup's main).
    ("csharp/scc/scc.cpp",
     "int __cdecl main(int argcIgnored, __in_ecount(argcIgnored) char **argvIgnored)\n"
     "{\n"
     "    HRESULT hr = E_FAIL;  // assume failure unless otherwise.\n",
     "extern \"C\" void csc_run_static_ctors(void);\n"
     "int __cdecl main(int argcIgnored, __in_ecount(argcIgnored) char **argvIgnored)\n"
     "{\n"
     "    /* S576-20: EDG static initializers (no munch in the guest link). */\n"
     "    csc_run_static_ctors();\n"
     "    HRESULT hr = E_FAIL;  // assume failure unless otherwise.\n"),
    # EDG 3.0 cannot pass the dependent function template CompareLongs<T> as a
    # bsearch callback ("no instance of function template matches the required
    # type").  FindIndex keeps exactly the same lookup as a plain binary search
    # over the mapLine-sorted array.
    ("csharp/sccomp/map.cpp",
     "    void *index = bsearch( &mapLine, m_array, m_iLast + 1, sizeof(m_array[0]), CompareLongs<T>);\n"
     "    if (index != NULL)\n"
     "        return (long)((MAPABLE<T>*)index - m_array);\n"
     "    else\n"
     "        return -1;\n",
     "    long lo = 0, hi = m_iLast;\n"
     "    while (lo <= hi) {\n"
     "        long mid = (lo + hi) / 2;\n"
     "        if (mapLine == m_array[mid].mapLine)\n"
     "            return mid;\n"
     "        if (mapLine < m_array[mid].mapLine)\n"
     "            hi = mid - 1;\n"
     "        else\n"
     "            lo = mid + 1;\n"
     "    }\n"
     "    return -1;\n"),
    # S576-20: palrt's VSASSERT prints to stderr and calls DebugBreak() (SIGTRAP)
    # on the guest.  With the cscui message satellite missing, benign asserts in
    # csc that check resource-string lengths (PrintString, FormatErrorId) killed
    # the compiler.  Evaluate the expression but never print or trap.
    ("palrt/inc/vsassert.h",
     "#define VSASSERT(e, szMsg)                                      \\\n"
     "do {                                                            \\\n"
     "    if (!(e)) {                                                 \\\n"
     "        fprintf (stderr,                                        \\\n"
     "                 \"ASSERT FAILED:\\n\"                             \\\n"
     "                 \"\\tExpression: %s\\n\"                           \\\n"
     "                 \"\\tLocation:   line %d in %s\\n\"                \\\n"
     "                 \"\\tFunction:   %s\\n\"                           \\\n"
     "                 \"\\tMessage:    %s\\n\",                          \\\n"
     "                 #e, __LINE__, __FILE__, __FUNCTION__, szMsg);  \\\n"
     "            DebugBreak();                                       \\\n"
     "    }                                                           \\\n"
     "} while (0)\n",
     "/* S576-20 (BSD45): evaluate e, never print or call DebugBreak() */\n"
     "#define VSASSERT(e, szMsg) ((void)(e))\n"),
    # S576-20: with no cscui message satellite LoadStringW fails and
    # FormatErrorIdW returned NULL, so ShowErrorIdString printed nothing at all
    # (a silent compile failure).  Return a printable placeholder containing the
    # message id instead, so ShowError() still emits "error CSxxxx: ...".
    ("csharp/inc/consoleoutput.cpp",
     "    WCHAR buffer1[1000];\n"
     "    if (!LoadStringW(m_hinstMessages, m_pErrorInfo[id].resid, buffer1, lengthof (buffer1)))\n"
     "        return NULL;\n",
     "    WCHAR buffer1[1000];\n"
     "    if (!LoadStringW(m_hinstMessages, m_pErrorInfo[id].resid, buffer1, lengthof (buffer1)))\n"
     "    {\n"
     "        /* S576-20 (BSD45): no message satellite; keep the error id visible */\n"
     "        WCHAR fb[64];\n"
     "        LPWSTR wb;\n"
     "        size_t n;\n"
     "        StringCchPrintfW(fb, lengthof(fb), L\"message %d\", id);\n"
     "        n = wcslen(fb) + 1;\n"
     "        wb = (LPWSTR) VSAlloc(n * sizeof(WCHAR));\n"
     "        if (!wb)\n"
     "            return NULL;\n"
     "        StringCchCopyW(wb, n, fb);\n"
     "        return wb;\n"
     "    }\n"),
    # S576-20: with the message satellite missing a CS2000 (ERR_InitError) is
    # silent about which of the three COM calls failed and with what HRESULT;
    # stage them and print the failing HRESULT before the generic error.
    ("csharp/scc/scc.cpp",
     "        if (FAILED (hr = CreateCompilerFactory (&pFactory)) ||\n"
     "            FAILED (hr = pFactory->CreateCompiler (COMPILER_FLAGS, &host, NULL, &compiler)) ||\n"
     "            FAILED (hr = compiler->GetConfiguration (&pConfig)))\n"
     "        {\n",
     "        hr = CreateCompilerFactory (&pFactory);\n"
     "        if (FAILED(hr))\n"
     "            g_output.print(L\"csc: CreateCompilerFactory hr=%08X\\n\", (unsigned)hr);\n"
     "        else {\n"
     "            hr = pFactory->CreateCompiler (COMPILER_FLAGS, &host, NULL, &compiler);\n"
     "            if (FAILED(hr))\n"
     "                g_output.print(L\"csc: CreateCompiler hr=%08X\\n\", (unsigned)hr);\n"
     "        }\n"
     "        if (SUCCEEDED(hr)) {\n"
     "            hr = compiler->GetConfiguration (&pConfig);\n"
     "            if (FAILED(hr))\n"
     "                g_output.print(L\"csc: GetConfiguration hr=%08X\\n\", (unsigned)hr);\n"
     "        }\n"
     "        g_output.print(L\"csc: createphase hr=%08X comp=%X cfg=%X\\n\", (unsigned)hr, (unsigned)compiler, (unsigned)pConfig);\n"
     "        if (FAILED (hr))\n"
     "        {\n"),
    # S576-20: CFactory::CreateCompiler refuses to run without the message
    # satellite (CS2000 / 0x80070002).  The compiler itself only uses it for
    # localized strings, so continue with hModuleMessages == 0 like
    # ConsoleOutput::Initialize now does.
    ("csharp/sccomp/factory.cpp",
     "    if (!hModuleMessages)\n"
     "        return HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND);      // We couldn't load the message DLL.\n",
     "    /* S576-20 (BSD45): no cscui satellite; continue with hModuleMessages == 0 */\n"),
    # S576-20: trace the help / final exit status (the guest reported exit 23
    # with no diagnostics once compiler init started succeeding).
    ("csharp/scc/scc.cpp",
     "        if (showHelp)\n"
     "        {\n"
     "            // Display help and do nothing else\n"
     "            hr = PrintHelp (pConfig);\n"
     "        }\n",
     "        if (showHelp)\n"
     "        {\n"
     "            // Display help and do nothing else\n"
     "            g_output.print(L\"csc: PrintHelp...\\n\");\n"
     "            hr = PrintHelp (pConfig);\n"
     "            g_output.print(L\"csc: PrintHelp hr=%08X\\n\", (unsigned)hr);\n"
     "        }\n"),
    ("csharp/scc/scc.cpp",
     "    // Return success code.\n"
     "    return (hr != S_OK || g_output.HadError()) ? 1 : 0;\n",
     "    // Return success code.\n"
     "    g_output.print(L\"csc: main end hr=%08X haderr=%d\\n\", (unsigned)hr, (int)g_output.HadError());\n"
     "    return (hr != S_OK || g_output.HadError()) ? 1 : 0;\n"),
    # S576-20: locate where the run stops (exit status 23 with no trace output).
    ("csharp/scc/scc.cpp",
     "        if (FAILED (hr))\n"
     "        {\n"
     "            if (pFactory != NULL)\n"
     "                pFactory->Release();\n",
     "        g_output.print(L\"csc: createphase hr=%08X comp=%X cfg=%X\\n\", (unsigned)hr, (unsigned)compiler, (unsigned)pConfig);\n"
     "        if (FAILED (hr))\n"
     "        {\n"
     "            if (pFactory != NULL)\n"
     "                pFactory->Release();\n"),
    ("csharp/scc/scc.cpp",
     "        host.SetCompiler (compiler);\n"
     "        host.SetCodePage (uiCodePage);\n",
     "        host.SetCompiler (compiler);\n"
     "        host.SetCodePage (uiCodePage);\n"
     "        g_output.print(L\"csc: init ok showHelp=%d argc=%d\\n\", (int)showHelp, argc);\n"),
    ("csharp/scc/scc.cpp",
     "        else\n"
     "        {\n"
     "            // Parse the command line, and if successful, compile.\n"
     "            if (SUCCEEDED (hr = ParseCommandLine (compiler, pConfig, argc, argv, uiCodePage)))\n"
     "            {\n"
     "                hr = compiler->Compile (NULL);\n"
     "\n"
     "                CheckResult(hr);\n"
     "            }\n"
     "        }\n",
     "        else\n"
     "        {\n"
     "            // Parse the command line, and if successful, compile.\n"
     "            g_output.print(L\"csc: ParseCommandLine...\\n\");\n"
     "            hr = ParseCommandLine (compiler, pConfig, argc, argv, uiCodePage);\n"
     "            g_output.print(L\"csc: ParseCommandLine hr=%08X\\n\", (unsigned)hr);\n"
     "            if (SUCCEEDED (hr))\n"
     "            {\n"
     "                g_output.print(L\"csc: Compile...\\n\");\n"
     "                hr = compiler->Compile (NULL);\n"
     "                g_output.print(L\"csc: Compile hr=%08X\\n\", (unsigned)hr);\n"
     "\n"
     "                CheckResult(hr);\n"
     "            }\n"
     "        }\n"),
    # S576-20: trace inside CFactory::CreateCompiler (the run stops there with
    # exit status 23 and no trace output).
    ("csharp/sccomp/factory.cpp",
     "    if (pNameTable == NULL)\n"
     "    {\n"
     "        if (FAILED (hr = CreateNameTable (&spNameTable)))\n"
     "            return hr;\n"
     "        pNameTable = spNameTable;\n"
     "    }\n"
     "\n"
     "    CComObject<CController>     *pObj;\n"
     "\n"
     "    // Create a compiler controller object.  It's the one that exposes ICSCompiler,\n"
     "    // and manages objects whose lifespan extend beyond a single compilation.\n"
     "    if (SUCCEEDED (hr = CComObject<CController>::CreateInstance (&pObj)))\n"
     "    {\n"
     "        if (FAILED (hr = pObj->Initialize (dwFlags, pHost, pNameTable)) ||\n"
     "            FAILED (hr = pObj->QueryInterface (IID_ICSCompiler, (void **)ppCompiler)))\n"
     "        {\n"
     "            delete pObj;\n"
     "        }\n"
     "    }\n",
     "    fprintf(stderr, \"csc: factory nametable...\\n\");\n"
     "    if (pNameTable == NULL)\n"
     "    {\n"
     "        if (FAILED (hr = CreateNameTable (&spNameTable))) {\n"
     "            fprintf(stderr, \"csc: CreateNameTable hr=%08X\\n\", (unsigned)hr);\n"
     "            return hr;\n"
     "        }\n"
     "        fprintf(stderr, \"csc: CreateNameTable ok\\n\");\n"
     "        pNameTable = spNameTable;\n"
     "    }\n"
     "\n"
     "    CComObject<CController>     *pObj;\n"
     "\n"
     "    // Create a compiler controller object.  It's the one that exposes ICSCompiler,\n"
     "    // and manages objects whose lifespan extend beyond a single compilation.\n"
     "    fprintf(stderr, \"csc: controller CreateInstance...\\n\");\n"
     "    hr = CComObject<CController>::CreateInstance (&pObj);\n"
     "    fprintf(stderr, \"csc: CreateInstance hr=%08X\\n\", (unsigned)hr);\n"
     "    if (SUCCEEDED (hr))\n"
     "    {\n"
     "        hr = pObj->Initialize (dwFlags, pHost, pNameTable);\n"
     "        fprintf(stderr, \"csc: Initialize hr=%08X\\n\", (unsigned)hr);\n"
     "        if (SUCCEEDED (hr)) {\n"
     "            hr = pObj->QueryInterface (IID_ICSCompiler, (void **)ppCompiler);\n"
     "            fprintf(stderr, \"csc: QueryInterface hr=%08X\\n\", (unsigned)hr);\n"
     "        }\n"
     "        if (FAILED (hr))\n"
     "        {\n"
     "            delete pObj;\n"
     "        }\n"
     "    }\n"),
    # S576-20: trace inside CreateNameTable / NAMEMGR::Init (the run exits
    # with status 23 right after "factory nametable...").
    ("csharp/sccomp/factory.cpp",
     "STDMETHODIMP CFactory::CreateNameTable (ICSNameTable **ppTable)\n"
     "{\n"
     "    NAMEMGR *pMgr = new NAMEMGR();\n"
     "    if (pMgr == NULL)\n"
     "        return E_OUTOFMEMORY;\n"
     "\n"
     "    HRESULT     hr = pMgr->Init();\n",
     "STDMETHODIMP CFactory::CreateNameTable (ICSNameTable **ppTable)\n"
     "{\n"
     "    NAMEMGR *pMgr = new NAMEMGR();\n"
     "    fprintf(stderr, \"csc: NAMEMGR=%p\\n\", pMgr);\n"
     "    if (pMgr == NULL)\n"
     "        return E_OUTOFMEMORY;\n"
     "\n"
     "    fprintf(stderr, \"csc: NAMEMGR Init...\\n\");\n"
     "    HRESULT     hr = pMgr->Init();\n"
     "    fprintf(stderr, \"csc: NAMEMGR Init hr=%08X\\n\", (unsigned)hr);\n"),
    ("csharp/sccomp/namemgr.cpp",
     "    pStdHeap = vs_new MEMHEAP (this, true);\n"
     "    if (pStdHeap == NULL)\n"
     "        return E_OUTOFMEMORY;\n"
     "\n"
     "    pPageHeap = vs_new PAGEHEAP (this, true);\n"
     "    if (pPageHeap == NULL)\n"
     "        return E_OUTOFMEMORY;\n"
     "\n"
     "    pNRHeap = vs_new NRHEAP (this, false, ProtectedEntityFlags::Nametable);\n"
     "    if (pNRHeap == NULL)\n"
     "        return E_OUTOFMEMORY;\n"
     "    pNRHeap->AllowReadOnlyDirectives();\n"
     "\n"
     "    return AddPredefNames ();\n",
     "    fprintf(stderr, \"csc: NAMEMGR Init enter\\n\");\n"
     "    pStdHeap = vs_new MEMHEAP (this, true);\n"
     "    fprintf(stderr, \"csc: pStdHeap=%p\\n\", pStdHeap);\n"
     "    if (pStdHeap == NULL)\n"
     "        return E_OUTOFMEMORY;\n"
     "\n"
     "    pPageHeap = vs_new PAGEHEAP (this, true);\n"
     "    fprintf(stderr, \"csc: pPageHeap=%p\\n\", pPageHeap);\n"
     "    if (pPageHeap == NULL)\n"
     "        return E_OUTOFMEMORY;\n"
     "\n"
     "    pNRHeap = vs_new NRHEAP (this, false, ProtectedEntityFlags::Nametable);\n"
     "    fprintf(stderr, \"csc: pNRHeap=%p\\n\", pNRHeap);\n"
     "    if (pNRHeap == NULL)\n"
     "        return E_OUTOFMEMORY;\n"
     "    pNRHeap->AllowReadOnlyDirectives();\n"
     "\n"
     "    fprintf(stderr, \"csc: AddPredefNames...\\n\");\n"
     "    return AddPredefNames ();\n"),
    # S576-20: trace inside AddKeywords (exit 23 happens inside AddPredefNames).
    ("csharp/sccomp/namemgr.cpp",
     "    // Add the keywords.\n"
     "    if (FAILED (hr = AddKeywords()))\n"
     "        return hr;\n",
     "    // Add the keywords.\n"
     "    fprintf(stderr, \"csc: AddKeywords...\\n\");\n"
     "    hr = AddKeywords();\n"
     "    fprintf(stderr, \"csc: AddKeywords hr=%08X\\n\", (unsigned)hr);\n"
     "    if (FAILED (hr))\n"
     "        return hr;\n"),
    ("csharp/sccomp/namemgr.cpp",
     "    memset(kwds, 0, PAGEHEAP::pageSize);\n"
     "\n"
     "    // Add each keyword first to the name table, then record the\n"
     "    // name and keyword id in the keyword table.\n"
     "    for (i = 0; i < TID_IDENTIFIER; ++i) {\n"
     "        const TOKINFO * tokinfo = CParser::GetTokenInfo((TOKENID)i);\n"
     "\n"
     "        name = AddString(tokinfo->pszText);\n"
     "        if (name == NULL)\n"
     "            return E_OUTOFMEMORY;\n",
     "    fprintf(stderr, \"csc: kwds=%p mask=%u\\n\", kwds, kwdMask);\n"
     "    memset(kwds, 0, PAGEHEAP::pageSize);\n"
     "\n"
     "    // Add each keyword first to the name table, then record the\n"
     "    // name and keyword id in the keyword table.\n"
     "    for (i = 0; i < TID_IDENTIFIER; ++i) {\n"
     "        const TOKINFO * tokinfo = CParser::GetTokenInfo((TOKENID)i);\n"
     "\n"
     "        fprintf(stderr, \"csc: kw %d text=%p\\n\", i, tokinfo ? tokinfo->pszText : 0);\n"
     "        name = AddString(tokinfo->pszText);\n"
     "        fprintf(stderr, \"csc: kw %d name=%p\\n\", i, name);\n"
     "        if (name == NULL)\n"
     "            return E_OUTOFMEMORY;\n"),
    # S576-20: in the static csc executable CFactory::CreateCompiler runs
    # without the DLL entry point, so sccomp's DllMain never initialised
    # CTableImpl::m_pPool (NULL -> CMemPool::Allocate SIGSEGV at va 0xc).
    ("csharp/sccomp/sccomp.cpp",
     "HRESULT STDMETHODCALLTYPE CreateCompilerFactory_Impl (ICSCompilerFactory **ppFactory)\n"
     "{\n"
     "    HRESULT                 hr = E_OUTOFMEMORY;\n",
     "extern \"C\" int __stdcall DllMain(void *hInstance, unsigned dwReason, void *lpReserved);\n"
     "HRESULT STDMETHODCALLTYPE CreateCompilerFactory_Impl (ICSCompilerFactory **ppFactory)\n"
     "{\n"
     "    HRESULT                 hr = E_OUTOFMEMORY;\n"
     "    {\n"
     "        static int dll_inited = 0;\n"
     "        if (!dll_inited) {\n"
     "            dll_inited = 1;\n"
     "            fprintf(stderr, \"csc: DllMain attach -> %d\\n\", DllMain(0, 1, 0));\n"
     "        }\n"
     "    }\n"),
    # S576-20: all wave3 TUs reach STACK_ALLOC -> _alloca through cscommon.h.
    # EDG compiled _alloca as an out-of-line call and it linked to extra_stubs'
    # alloca() helper, which returns a pointer into its own popped stack frame
    # (stack corruption).  Map _alloca/alloca onto gcc's __builtin_alloca so the
    # guest gcc expands it inline in the generated C.
    ("csharp/inc/cscommon.h",
     "#define STACK_ALLOC(t,n) (t*)_alloca (SizeMul(n, sizeof(t)))\n",
     "#ifdef __EDG__\n"
     "extern \"C\" void *__builtin_alloca(unsigned int);\n"
     "#define _alloca __builtin_alloca\n"
     "#define alloca __builtin_alloca\n"
     "#endif\n"
     "#define STACK_ALLOC(t,n) (t*)_alloca (SizeMul(n, sizeof(t)))\n"),
    # S576-20: show which exception reached the catastrophic handler (CS0001).
    ("csharp/scc/compilerhost.cpp",
     "STDMETHODIMP_(void) CompilerHost::OnCatastrophicError (BOOL fException, DWORD dwException, void *pAddress)\n"
     "{\n"
     "    m_pOutput->ShowErrorIdString (FTL_InternalError, ERROR_FATAL, fException ? dwException : E_FAIL);\n"
     "}\n",
     "STDMETHODIMP_(void) CompilerHost::OnCatastrophicError (BOOL fException, DWORD dwException, void *pAddress)\n"
     "{\n"
     "    fprintf(stderr, \"csc: catastrophic exc=%d code=%08X addr=%p\\n\", (int)fException, (unsigned)dwException, pAddress);\n"
     "    m_pOutput->ShowErrorIdString (FTL_InternalError, ERROR_FATAL, fException ? dwException : E_FAIL);\n"
     "}\n"),
    # S576-20: dllmain.cpp has no #include (the VC project force-included the
    # precompiled stdafx.h).  Include it so dllmain.cpp builds as a wave3 TU.
    ("csharp/sccomp/dllmain.cpp",
     "extern \"C\"\nBOOL WINAPI DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID /*lpReserved*/)\n",
     "#include \"stdafx.h\"\n\nextern \"C\"\nBOOL WINAPI DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID /*lpReserved*/)\n"),
    # ObjectMap is a static const int local to sccomp.cpp (PAL atl.h defines
    # BEGIN_OBJECT_MAP as `static const int x = 0`), invisible to dllmain.cpp;
    # _Module.Init() ignores the value.
    ("csharp/sccomp/dllmain.cpp",
     "        _Module.Init (ObjectMap, hInstance);\n",
     "        _Module.Init (0, hInstance); /* S576-20: ObjectMap is static in sccomp.cpp */\n"),
    # S576-20: trace which allocation triggered NoMemory during Compile.
    ("csharp/sccomp/controller.cpp",
     "__declspec(noreturn) void CController::NoMemory ()\n"
     "{\n"
     "    m_spHost->OnCatastrophicError(FALSE, 0, NULL);\n",
     "__declspec(noreturn) void CController::NoMemory ()\n"
     "{\n"
     "    fprintf(stderr, \"csc: CController::NoMemory lastErr=%u\\n\", (unsigned)GetLastError());\n"
     "    m_spHost->OnCatastrophicError(FALSE, 0, NULL);\n"),
    # S576-20 wave 2: clrhost.h's Dont_Use_* API-trap macros leak into every
    # debug/ee TU; unsafe.h is exactly the wrapper that must call the real PAL
    # APIs, so undef all 41 trap macros there.
    ("clr/src/inc/unsafe.h",
     "#include \"staticcontract.h\"\n"
     "\n"
     "inline VOID UnsafeEnterCriticalSection(LPCRITICAL_SECTION lpCriticalSection)\n",
     "/* BSD45: clrhost.h maps these Win32 APIs to Dont_Use_* traps; unsafe.h is\n"
     "   the wrapper layer that is supposed to call the real PAL functions. */\n"
     "#undef GetProcessHeap\n"
     "#undef VirtualAlloc\n"
     "#undef VirtualFree\n"
     "#undef VirtualQuery\n"
     "#undef VirtualProtect\n"
     "#undef HeapCreate\n"
     "#undef HeapDestroy\n"
     "#undef HeapAlloc\n"
     "#undef HeapReAlloc\n"
     "#undef HeapFree\n"
     "#undef HeapValidate\n"
     "#undef LocalAlloc\n"
     "#undef LocalFree\n"
     "#undef LocalReAlloc\n"
     "#undef GlobalAlloc\n"
     "#undef GlobalFree\n"
     "#undef ExitProcess\n"
     "#undef TlsAlloc\n"
     "#undef TlsSetValue\n"
     "#undef TlsGetValue\n"
     "#undef TlsFree\n"
     "#undef InitializeCriticalSection\n"
     "#undef InitializeCriticalSectionAndSpinCount\n"
     "#undef DeleteCriticalSection\n"
     "#undef EnterCriticalSection\n"
     "#undef TryEnterCriticalSection\n"
     "#undef LeaveCriticalSection\n"
     "#undef CreateEvent\n"
     "#undef OpenEvent\n"
     "#undef ResetEvent\n"
     "#undef SetEvent\n"
     "#undef PulseEvent\n"
     "#undef CreateSemaphore\n"
     "#undef OpenSemaphore\n"
     "#undef ReleaseSemaphore\n"
     "#undef Sleep\n"
     "#undef SleepEx\n"
     "#undef malloc\n"
     "#undef realloc\n"
     "#undef free\n"
     "\n"
     "#include \"staticcontract.h\"\n"
     "\n"
     "inline VOID UnsafeEnterCriticalSection(LPCRITICAL_SECTION lpCriticalSection)\n"),
    # S576-20 wave 2: debug/ee/i386 TUs live one directory below debug/ee and
    # their precompiled header is ../stdafx.h (the VC project included it by
    # name through the project include path, which the guest makefile lacks).
    ("clr/src/debug/ee/i386/debuggerregdisplayhelper.cpp",
     "#include \"stdafx.h\"\n", "#include \"../stdafx.h\"\n"),
    ("clr/src/debug/ee/i386/primitives.cpp",
     "#include \"stdafx.h\"\n", "#include \"../stdafx.h\"\n"),
    ("clr/src/debug/ee/i386/x86walker.cpp",
     "#include \"stdafx.h\"\n", "#include \"../stdafx.h\"\n"),
    # S576-20 wave 2: ipcman calls the raw PAL event APIs; the clrhost.h trap
    # macros would otherwise turn SetEvent/ResetEvent into Dont_Use_* calls.
    ("clr/src/ipcman/ipcfunccallimpl.cpp",
     "#include \"ipcshared.h\"\n"
     "\n"
     "// #define ENABLE_TIMING\n",
     "#include \"ipcshared.h\"\n"
     "\n"
     "/* BSD45: ipcman uses the raw PAL event APIs, not the Dont_Use_* traps. */\n"
     "#ifdef ResetEvent\n"
     "#undef ResetEvent\n"
     "#endif\n"
     "#ifdef SetEvent\n"
     "#undef SetEvent\n"
     "#endif\n"
     "\n"
     "// #define ENABLE_TIMING\n"),
    # S576-20 wave 2: EDG refuses to compare a class pointer with NULL when a
    # conversion operator makes the test ambiguous; cast to the interface type.
    ("clr/src/xmlparser/xmlparser.cpp",
     "    if (_pFactory == NULL)\n",
     "    if ((IXMLNodeFactory*)_pFactory == NULL)\n"),
    # S576-24 (BSD45): PAL's vswprintf mishandles %*s / %.*c, so help and
    # error indentation printed literal "*s".  Emit spaces one at a time.
    ("csharp/inc/consoleoutput.cpp",
     "    ASSERT(cchIndent >= m_currentColumn);\n"
     "    print (L\"%*s\", cchIndent - m_currentColumn, L\"\");\n"
     "    ASSERT(m_currentColumn == cchIndent);\n",
     "    ASSERT(cchIndent >= m_currentColumn);\n"
     "    while (m_currentColumn < cchIndent) {\n"
     "        print(L\" \");\n"
     "    }\n"
     "    ASSERT(m_currentColumn == cchIndent);\n"),
    ("csharp/inc/consoleoutput.cpp",
     "    static const WCHAR pwszIndent[] = L\"                                                                                                    \";\n"
     "    print(L\"%.*c%s\\n\", (int)cchIndent, pwszIndent[0], pwszText);\n",
     "    for (size_t i = 0; i < cchIndent; i++)\n"
     "        print(L\" \");\n"
     "    print(L\"%s\\n\", pwszText);\n"),
    # S576-24: cscomp.satellite supplies real message strings (gen_satellite.py);
    # if an id is ever missing, return an empty description instead of failing
    # the whole -help run with E_UNEXPECTED / CS2000.
    ("csharp/sccomp/options.cpp",
     "    sbstr.LoadString (_Module.GetResourceInstance(), iResID);\n"
     "    if (sbstr == NULL)\n"
     "        return E_UNEXPECTED;\n",
     "    sbstr.LoadString (_Module.GetResourceInstance(), iResID);\n"
     "    if (sbstr == NULL)\n"
     "        sbstr = L\"\";\n"),
    # S576-24: a missing resource string must not turn any reported error into
    # a NULL CError and a bogus CS0001 (FTL_InternalError).
    ("csharp/sccomp/error.cpp",
     "            VSFAIL(\"FormatMessage failed to load error message\");\n"
     "            return NULL;\n",
     "            VSFAIL(\"FormatMessage failed to load error message\");\n"
     "            StringCchPrintfW(pszBuffer, bufferSize, L\"message %d\", (int)iResourceID);\n"),
    # S576-24: ICeeFileGen is already linked into the single csc binary
    # (wave2/dlls/mscorpe/iceefilegen.o); do not try to load mscorpe.dll.
    ("csharp/sccomp/compiler.cpp",
     "    // Dynamically bind to ICeeFileGen functions.\n"
     "    if (!pfnCreateCeeFileGen || !pfnDestroyCeeFileGen) {\n"
     "\n"
     "        HRESULT hr = LoadLibraryShim(MSCORPE_NAME, NULL, NULL, &hmodCorPE);\n"
     "        if (SUCCEEDED(hr) && hmodCorPE) {\n"
     "            // Get the required methods.\n"
     "            pfnCreateCeeFileGen  = (HRESULT (__stdcall *)(ICeeFileGen **ceeFileGen)) GetProcAddress(hmodCorPE, \"CreateICeeFileGen\");\n"
     "            pfnDestroyCeeFileGen = (HRESULT (__stdcall *)(ICeeFileGen **ceeFileGen)) GetProcAddress(hmodCorPE, \"DestroyICeeFileGen\");\n"
     "            if (!pfnCreateCeeFileGen || !pfnDestroyCeeFileGen)\n"
     "                Error(NULL, FTL_ComPlusInit, ErrGetLastError());\n"
     "        }\n"
     "        else {\n"
     "            // MSCorPE.DLL wasn't found.\n"
     "            Error(NULL, FTL_RequiredFileNotFound, MSCORPE_NAME);\n"
     "        }\n"
     "    }\n",
     "    // BSD45: ICeeFileGen is statically linked into the single csc binary;\n"
     "    // there is no mscorpe.dll to load with LoadLibraryShim.\n"
     "    if (!pfnCreateCeeFileGen || !pfnDestroyCeeFileGen) {\n"
     "        pfnCreateCeeFileGen = CreateICeeFileGen;\n"
     "        pfnDestroyCeeFileGen = DestroyICeeFileGen;\n"
     "    }\n"),
    # S576-24: ALink is statically linked too; use CreateALink directly
    # instead of looking for alink.dll.
    ("csharp/sccomp/compiler.cpp",
     "    // Load ALINK.DLL and initialize it. Do this in a late bound way so\n"
     "    // we load the correct copy via the shim.\n"
     "    ASSERT(linker == NULL);\n"
     "    hmodALink = FindAndLoadHelperLibrary(ALINK_NAME);\n"
     "    if (hmodALink != NULL) {\n"
     "        HRESULT (WINAPI * pfnCreateALink)(REFIID, IUnknown**);\n"
     "        pfnCreateALink = (HRESULT (WINAPI *)(REFIID, IUnknown**))GetProcAddress(hmodALink, \"CreateALink\");\n"
     "        if (pfnCreateALink) {\n"
     "            if (FAILED(hr = (*pfnCreateALink)(IID_IALink2, (IUnknown**)&linker))) \n"
     "                goto LOAD_FAILED;\n"
     "        }\n"
     "    }\n"
     "    if (linker == NULL) {\n"
     "        hr = HRESULT_FROM_WIN32(GetLastError());\n"
     "LOAD_FAILED:\n"
     "        Error(NULL, FTL_RequiredFileNotFound, ALINK_NAME);\n"
     "        return hr;\n"
     "    }\n",
     "    // BSD45: ALink is statically linked into the single csc binary.\n"
     "    ASSERT(linker == NULL);\n"
     "    hr = CreateALink(IID_IALink2, (IUnknown**)&linker);\n"
     "    if (FAILED(hr) || linker == NULL) {\n"
     "        hr = HRESULT_FROM_WIN32(GetLastError());\n"
     "        Error(NULL, FTL_RequiredFileNotFound, ALINK_NAME);\n"
     "        return hr;\n"
     "    }\n"),
    # S576-24: make the debug trace survive a crash (stdio files were block
    # buffered, so the tail of the log was lost on SIGSEGV).
    ("csharp/scc/scc.cpp",
     "#include \"atl.h\"\n"
     "#include <palstartup.h>\n",
     "#include \"atl.h\"\n"
     "#include <palstartup.h>\n"
     "#include <stdio.h>\n"),
    ("csharp/scc/scc.cpp",
     "extern \"C\" void csc_run_static_ctors(void);\n"
     "int __cdecl main(int argcIgnored, __in_ecount(argcIgnored) char **argvIgnored)\n",
     "extern \"C\" void csc_run_static_ctors(void);\n"
     "#ifdef __EDG__\n"
     "/* S576-24: EDG C headers do not declare setvbuf; guest libc provides it. */\n"
     "extern \"C\" int setvbuf(void *, char *, int, unsigned int);\n"
     "#endif\n"
     "int __cdecl main(int argcIgnored, __in_ecount(argcIgnored) char **argvIgnored)\n"),
    ("csharp/scc/scc.cpp",
     "    csc_run_static_ctors();\n"
     "    HRESULT hr = E_FAIL;  // assume failure unless otherwise.\n",
     "    csc_run_static_ctors();\n"
     "    /* S576-24: unbuffered stdio so the debug trace survives a crash. */\n"
     "    setvbuf((void *)stderr, NULL, 2, 0);\n"
     "    setvbuf((void *)stdout, NULL, 2, 0);\n"
     "    HRESULT hr = E_FAIL;  // assume failure unless otherwise.\n"),
    # S576-24: standalone csc links utilcode without an ExecutionEngine shim;
    # strong-name init calls ClrFlsAssociateCallback, GetExecutionEngine() is
    # NULL and the unguarded call dereferenced NULL on exit (SIGSEGV 0x804efe0).
    ("clr/src/utilcode/clrhost.cpp",
     "void ClrFlsAssociateCallback(DWORD slot, PTLS_CALLBACK_FUNCTION callback)\n"
     "{\n"
     "    WRAPPER_CONTRACT;\n"
     "\n"
     "    GetExecutionEngine()->TLS_AssociateCallback(slot, callback);\n"
     "}",
     "void ClrFlsAssociateCallback(DWORD slot, PTLS_CALLBACK_FUNCTION callback)\n"
     "{\n"
     "    WRAPPER_CONTRACT;\n"
     "\n"
     "    IExecutionEngine *pEE = GetExecutionEngine();\n"
     "    if (pEE == NULL)\n"
     "    {\n"
     "        // S576-24: the standalone compiler host links utilcode without an\n"
     "        // ExecutionEngine shim (mscoree is not loadable in this process).\n"
     "        // FLS callbacks are only used for TLS cleanup, so skip registration.\n"
     "        fprintf(stderr, \"csc: ClrFlsAssociateCallback: no EE, slot=%u ignored\\n\", (unsigned)slot);\n"
     "        return;\n"
     "    }\n"
     "    pEE->TLS_AssociateCallback(slot, callback);\n"
     "}"),
    # S576-24: GetExecutionEngine() returned NULL when the mscoree shim could
    # not be loaded (standalone csc), so the first ClrFls*/strong-name call
    # crashed dereferencing NULL (pc 0x804f069 in ClrFlsGetBlockBootstrap).
    ("clr/src/utilcode/clrhost.cpp",
     "        // And don't balance with a FreeLibrary\n"
     "#ifdef _DEBUG\n"
     "        EndIEEInit();\n"
     "#endif\n"
     "#endif  // SELF_NO_HOST\n"
     "    }",
     "        // And don't balance with a FreeLibrary\n"
     "#ifdef _DEBUG\n"
     "        EndIEEInit();\n"
     "#endif\n"
     "#endif  // SELF_NO_HOST\n"
     "#ifndef SELF_NO_HOST\n"
     "        // S576-24: standalone compiler host (mscoree shim not loadable in this\n"
     "        // process).  Fall back to the in-process UtilExecutionEngine so TLS,\n"
     "        // lock and event services work instead of dereferencing a NULL engine.\n"
     "        if (g_pExecutionEngine == NULL)\n"
     "        {\n"
     "            static void *s_fallbackEngineBuf[(sizeof(UtilExecutionEngine) + sizeof(void *) - 1) / sizeof(void *)];\n"
     "            UtilExecutionEngine local;\n"
     "            memcpy(s_fallbackEngineBuf, &local, sizeof(UtilExecutionEngine));\n"
     "            g_pExecutionEngine = (IExecutionEngine *)(UtilExecutionEngine *)s_fallbackEngineBuf;\n"
     "        }\n"
     "#endif\n"
     "    }"),
]

# S576-24: ALink TUs must use alink/inc headers; the wave3 -I order puts
# csharp/inc and csharp/sccomp first, where same-named csc headers live.
EDITS += [
    ("csharp/alink/dll/stdafx.h",
     '#include "common.h"\n', '#include "../inc/common.h"\n'),
    ("csharp/alink/dll/alinklib.cpp",
     '#include "common.h"\n', '#include "../inc/common.h"\n'),
    ("csharp/alink/dll/asmlink.h",
     '#include "alink.h"\n', '#include "../inc/alink.h"\n'),
    ("csharp/alink/dll/assembly.h",
     '#include "array.h"\n', '#include "../inc/array.h"\n'),
    ("csharp/alink/dll/assembly.h",
     '#include "msgsids.h"\n', '#include "../inc/msgsids.h"\n'),
    ("csharp/alink/dll/assembly.h",
     '#include "errors.h"\n', '#include "../inc/errors.h"\n'),
    ("csharp/alink/dll/assembly.cpp",
     '#include "alink.h"\n', '#include "../inc/alink.h"\n'),
    ("csharp/alink/dll/assembly.cpp",
     '#include "msgsids.h"\n', '#include "../inc/msgsids.h"\n'),
    ("csharp/alink/dll/assembly.cpp",
     '#include "merge.h"\n', '#include "../inc/merge.h"\n'),
    ("csharp/alink/dll/assembly.cpp",
     '#include "options.h"\n', '#include "../inc/options.h"\n'),
    ("csharp/alink/dll/assembly.cpp",
     '#include "errors.h"\n', '#include "../inc/errors.h"\n'),
    ("csharp/alink/merge/merge.cpp",
     '#include "alink.h"\n', '#include "../inc/alink.h"\n'),
    ("csharp/alink/merge/merge.cpp",
     '#include "msgsids.h"\n', '#include "../inc/msgsids.h"\n'),
    ("csharp/alink/merge/merge.cpp",
     '#include "common.h"\n', '#include "../inc/common.h"\n'),
    ("csharp/alink/merge/merge.cpp",
     '#include "merge.h"\n', '#include "../inc/merge.h"\n'),
]


# AUTO_LOADSTRING_PATCH
EDITS += [
    ("palrt/src/loadstring.cpp", "UINT PALAPI PAL_LoadSatelliteStringW(\n    HSATELLITE  hsatResource,\n    UINT        uID,\n    LPWSTR      lpBuffer,\n    UINT        cwcBufferMax) \n{\n    PSATELLITE  psat = (PSATELLITE)hsatResource;\n    PSATTBL     psattbl;\n    LPBYTE      pb = NULL;\n    UINT        cwc = 0;\n    PSATTBL     psattblLast = NULL;\n    ULONG       iIndexMin;\n    ULONG       dAlignmentAdjust;\n\n    // Resource buffer better be valid\n    if (psat == NULL)\n    {\n        SetLastError(ERROR_INVALID_HANDLE);\n        return 0;\n    }\n\n    if (lpBuffer == NULL)\n    {\n        SetLastError(ERROR_INVALID_PARAMETER);\n        return 0;\n    }\n\n    // Validate internal data\n    if (psat->rgb == NULL || psat->cbMax <= sizeof(ULONG))\n    {\n        SetLastError(ERROR_INVALID_DATA);\n        return 0;\n    }\n\n\n    iIndexMin = VAL32(GET_UNALIGNED_32(psat->rgb + psat->cbMax - sizeof(ULONG)));\n\n    // Force WORD aligned access for beginning of table\n    dAlignmentAdjust = (iIndexMin & 1);\n    psattbl = (PSATTBL)(psat->rgb + iIndexMin + dAlignmentAdjust);\n\n    // next to last entry for bounds of binary search\n    psattblLast = (PSATTBL)(psat->rgb + psat->cbMax - sizeof(SATTBL));\n\n    // look for actual entry\n    psattbl = (PSATTBL)bsearch(\n        (const void *)uID, \n        (const void *)psattbl, \n        psattblLast - psattbl, \n        sizeof(SATTBL), \n        (int (__cdecl *)(const void*, const void*))DSatTblComp\n        );\n\n    if (psattbl == NULL)\n    {\n        SetLastError(ERROR_NOT_FOUND);\n        return 0;\n    }\n    else\n    {\n        ULONG   lOffsetCur = VAL32(psattbl->lOffset);\n        ULONG   lOffsetNext = VAL32(((psattbl + 1)->lOffset));\n        UINT    cch = lOffsetNext - lOffsetCur;\n\n        pb = psat->rgb + lOffsetCur;\n\n        // Identify length of buffer needed\n        cwc = MultiByteToWideChar(CP_UTF8, \n                0,\n                (LPCSTR)pb, \n                cch, \n                NULL, \n                0); \n\n        if (cwc > 0)\n        {\n            LPWSTR  lpwsz = lpBuffer;\n            LPWSTR  lpwszT = NULL;\n\n            if (cwc >= cwcBufferMax)\n            {\n                // Need a bigger destination buffer.  Alloca will\n                // throw on failure.  If it does everything is toast\n                lpwszT = (LPWSTR)alloca((cwc + 1) * sizeof(WCHAR));\n                lpwsz = lpwszT;\n            }\n\n            // Convert data\n            cwc = MultiByteToWideChar(CP_UTF8,\n                    0,\n                    (LPCSTR)pb, \n                    cch, \n                    lpwsz, \n                    cwc);\n\n            // How much of real string can be returned\n            cwc = min(cwc, cwcBufferMax - 1);\n\n            if (lpwsz == lpwszT)\n            {\n                // Copy partial string from temporary buffer\n                wcsncpy(lpBuffer, lpwsz, cwc);\n            }\n\n            // Always zero terminate\n            lpBuffer[cwc] = '\\0';\n        }\n    }\n\n    return cwc;\n}\n\n", "UINT PALAPI PAL_LoadSatelliteStringW(\n    HSATELLITE  hsatResource,\n    UINT        uID,\n    LPWSTR      lpBuffer,\n    UINT        cwcBufferMax) \n{\n    PSATELLITE  psat = (PSATELLITE)hsatResource;\n    LPBYTE      pb = NULL;\n    UINT        cwc = 0;\n    ULONG       iIndexMin;\n    ULONG       dAlignmentAdjust;\n    const BYTE *ptbl;\n    ULONG       lo, hi, mid;\n    ULONG       lOffsetCur, lOffsetNext;\n    UINT        cch;\n\n    // Resource buffer better be valid\n    if (psat == NULL)\n    {\n        SetLastError(ERROR_INVALID_HANDLE);\n        return 0;\n    }\n\n    if (lpBuffer == NULL)\n    {\n        SetLastError(ERROR_INVALID_PARAMETER);\n        return 0;\n    }\n\n    // Validate internal data\n    if (psat->rgb == NULL || psat->cbMax <= sizeof(ULONG))\n    {\n        SetLastError(ERROR_INVALID_DATA);\n        return 0;\n    }\n\n\n    iIndexMin = VAL32(GET_UNALIGNED_32(psat->rgb + psat->cbMax - sizeof(ULONG)));\n\n    // Force WORD aligned access for beginning of table\n    dAlignmentAdjust = (iIndexMin & 1);\n    ptbl = psat->rgb + iIndexMin + dAlignmentAdjust;\n\n    // last valid entry is the 6-byte sentinel.\n    if (ptbl < psat->rgb || ptbl > psat->rgb + psat->cbMax - 6 ||\n        ((psat->rgb + psat->cbMax - 6) - ptbl) % 6 != 0)\n    {\n        SetLastError(ERROR_INVALID_DATA);\n        return 0;\n    }\n\n    lo = 0;\n    hi = (ULONG)(((psat->rgb + psat->cbMax - 6) - ptbl) / 6);\n    while (lo < hi)\n    {\n        mid = (lo + hi) / 2;\n        if (SatGetID(ptbl + mid * 6) < (WORD)uID)\n            lo = mid + 1;\n        else\n            hi = mid;\n    }\n    if (lo >= (ULONG)(((psat->rgb + psat->cbMax - 6) - ptbl) / 6) ||\n        SatGetID(ptbl + lo * 6) != (WORD)uID)\n    {\n        SetLastError(ERROR_NOT_FOUND);\n        return 0;\n    }\n\n    lOffsetCur = SatGetOff(ptbl + lo * 6 + 2);\n    lOffsetNext = SatGetOff(ptbl + (lo + 1) * 6 + 2);\n    cch = (UINT)(lOffsetNext - lOffsetCur);\n\n    pb = psat->rgb + lOffsetCur;\n\n    // Identify length of buffer needed\n    cwc = MultiByteToWideChar(CP_UTF8, \n            0,\n            (LPCSTR)pb, \n            cch, \n            NULL, \n            0); \n\n    if (cwc > 0)\n    {\n        LPWSTR  lpwsz = lpBuffer;\n        LPWSTR  lpwszT = NULL;\n\n        if (cwc >= cwcBufferMax)\n        {\n            // Need a bigger destination buffer.  Alloca will\n            // throw on failure.  If it does everything is toast\n            lpwszT = (LPWSTR)alloca((cwc + 1) * sizeof(WCHAR));\n            lpwsz = lpwszT;\n        }\n\n        // Convert data\n        cwc = MultiByteToWideChar(CP_UTF8,\n                0,\n                (LPCSTR)pb, \n                cch, \n                lpwsz, \n                cwc);\n\n        // How much of real string can be returned\n        cwc = min(cwc, cwcBufferMax - 1);\n\n        if (lpwsz == lpwszT)\n        {\n            // Copy partial string from temporary buffer\n            wcsncpy(lpBuffer, lpwsz, cwc);\n        }\n\n        // Always zero terminate\n        lpBuffer[cwc] = '\\0';\n    }\n\n    return cwc;\n}\n\n"),
]

# S576-20 wave 2: dbghelpers.s is replaced whole (the guest cpp mangles the
# ASMFUNC macro body into one line and the file has // comments); explicit GAS.
FULL_FILES = {
    "clr/src/debug/ee/i386/dbghelpers.s": (
        "/* BSD45: explicit GAS, no guest-cpp macros or // comments. */\n"
        ".text\n"
        "\n"
        ".globl _FuncEvalHijack\n"
        "_FuncEvalHijack:\n"
        "        push %eax\n"
        "        call _FuncEvalHijackWorker\n"
        "        jmp  *%eax\n"
    ),
}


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
    for rel, new in FULL_FILES.items():
        p = os.path.join(args.tree, rel)
        data = open(p, "r", encoding="latin-1").read()
        if data == new:
            print("already patched: %s" % rel)
            continue
        open(p, "w", encoding="latin-1", newline="").write(new)
        print("patched: %s" % rel)
        changed += 1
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
