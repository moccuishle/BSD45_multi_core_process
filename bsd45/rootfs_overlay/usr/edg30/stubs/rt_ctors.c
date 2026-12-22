/*
 * rt_ctors.c - call the EDG static initializers (__sti__*) of the objects
 * linked into runtime_wks (S577).
 *
 * Same reason as csc_ctors.c: the EDG runtime expects the pre-link "munch"
 * step to fill the _ctors[] table, which the guest link does not run, so
 * file-scope C++ objects in cee_partial.o are never constructed.  The first
 * one to bite was mdinternaldisp.cpp's global ModIntPairList MIPList: its
 * m_pTail stayed NULL (bss) and ModIntPairList::Append wrote through it
 * (va=0x8) while BindToSystem opened mscorlib.dll.
 *
 * The list is the 11 __sti__ entry points present in runtime_wks, in link
 * (address) order; names were read from the guest binary's a.out symtab
 * with the guest gdb (info functions __sti__).
 */
extern void __sti__ccomprc_cpp_dca91260(void);
extern void __sti__clrhost_cpp_nothrow(void);
extern void __sti__appdomain_cpp_dca91260(void);
extern void __sti__corhost_cpp_3126d356(void);
extern void __sti__customattribute_cpp_dca91260(void);
extern void __sti__frames_cpp_dca91260(void);
extern void __sti__stackwalk_cpp_dca91260(void);
extern void __sti__vars_cpp_bb8cb4b2(void);
extern void __sti__mdinternaldisp_cpp_MIPList(void);
extern void __sti__asmidmgr_cpp_dca91260(void);
extern void __sti__hostpcymgr_cpp_dca91260(void);

void rt_run_static_ctors(void)
{
    __sti__ccomprc_cpp_dca91260();
    __sti__clrhost_cpp_nothrow();
    __sti__appdomain_cpp_dca91260();
    __sti__corhost_cpp_3126d356();
    __sti__customattribute_cpp_dca91260();
    __sti__frames_cpp_dca91260();
    __sti__stackwalk_cpp_dca91260();
    __sti__vars_cpp_bb8cb4b2();
    __sti__mdinternaldisp_cpp_MIPList();
    __sti__asmidmgr_cpp_dca91260();
    __sti__hostpcymgr_cpp_dca91260();
}
