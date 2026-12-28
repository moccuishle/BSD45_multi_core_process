/*
 * eh_tls.h - per-thread storage for the EDG C++ exception-handling state
 * (S577-18).
 *
 * cfe lowers C++ try/throw/catch to plain C that keeps four file-scope
 * globals (see src/lower_eh.c): __eh_curr_region, __curr_eh_stack_entry,
 * __catch_clause_number and __caught_object_address.  The generated
 * <name>.int.c refers to them by name, so with SSCLI's worker threads they
 * race: the main thread's ___throw read 0x56e58959 (bytes of a function
 * prologue) out of __curr_eh_stack_entry after another thread had pushed
 * and popped its own frame.
 *
 * fix_eh_intc.sh (via eh_fix.awk) deletes the declarations/definitions of
 * those names from every generated .int.c and prepends an #include of this
 * header.  The macros here turn each remaining use into an access to the
 * calling thread's state block, obtained from __edg_eh_state() (pthread TLS).
 *
 * The three scalar/void* names have fixed types that match cfe's output
 * (a_region_number is unsigned short).  __curr_eh_stack_entry is NOT
 * defined here: cfe names the EH stack entry type per translation unit
 * (struct __T151378748 in one file, the typedef an_eh_stack_entry_ptr in
 * another), so eh_fix.awk emits a per-file macro of the form
 *
 *   #define __curr_eh_stack_entry (*(<declared type> *)__edg_eh_stack_slot())
 *
 * using the type it cut from that file's own declaration.  The result is an
 * lvalue of the declared pointer type, so assignment, comparison and
 * "->" member access all keep working with no incompatible-pointer warnings.
 */
#ifndef __EDG_EH_TLS_H_INCLUDED__
#define __EDG_EH_TLS_H_INCLUDED__

struct __edg_eh_tls_state {
    unsigned short region;
    int catch_clause_number;
    void *caught_object_address;
    void *stack_entry;          /* only through __edg_eh_stack_slot() */
};

extern struct __edg_eh_tls_state *__edg_eh_state(void);
extern void *__edg_eh_stack_slot(void);
extern void __edg_eh_stack_trim(void *new_esp, void *new_ebp);

#define __eh_curr_region        (__edg_eh_state()->region)
#define __catch_clause_number   (__edg_eh_state()->catch_clause_number)
#define __caught_object_address (__edg_eh_state()->caught_object_address)

#endif /* __EDG_EH_TLS_H_INCLUDED__ */
