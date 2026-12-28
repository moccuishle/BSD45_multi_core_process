/*
 * eh_tls.c - per-thread storage for the EDG C++ exception-handling state
 * (S577-18).  See eh_tls.h for the background.
 *
 * Compiled straight with /usr/bin/gcc by makefile.rt (no cfe translation);
 * plain C89 plus the BSD45 libc pthread TLS calls.  There is no destructor:
 * each live thread allocates its block once on first EH use and keeps it for
 * its lifetime (a few dozen bytes), which avoids any use-after-free when the
 * state is touched during thread teardown.
 */
#include "eh_tls.h"

extern int pthread_key_create(int *key, void (*destructor)(void *));
extern void *pthread_getspecific(int key);
extern int pthread_setspecific(int key, const void *value);
extern void *calloc(unsigned int n, unsigned int size);

static int __edg_eh_key = -1;

struct __edg_eh_tls_state *
__edg_eh_state(void)
{
    struct __edg_eh_tls_state *st;
    int k;

    if (__edg_eh_key < 0) {
        k = -1;
        if (pthread_key_create(&k, 0) == 0)
            __edg_eh_key = k;
    }
    if (__edg_eh_key < 0)
        return (struct __edg_eh_tls_state *)0;
    st = (struct __edg_eh_tls_state *)pthread_getspecific(__edg_eh_key);
    if (st == (struct __edg_eh_tls_state *)0) {
        st = (struct __edg_eh_tls_state *)calloc(1, sizeof *st);
        if (st != (struct __edg_eh_tls_state *)0)
            (void)pthread_setspecific(__edg_eh_key, st);
    }
    return st;
}

void *
__edg_eh_stack_slot(void)
{
    struct __edg_eh_tls_state *st;

    st = __edg_eh_state();
    if (st == (struct __edg_eh_tls_state *)0)
        return (void *)0;
    return (void *)&st->stack_entry;
}

/*
 * S578: ResumeAtJitEHHelper jumps directly into a JIT catch handler with a
 * fresh stack pointer, abandoning the native EDG C++ frames that were active
 * on the unwound path (SEH dispatch, filters, ResumeAtJitEH...).  Those
 * frames never run their epilogues, so the thread's EH stack top is left
 * pointing into stack memory that is about to be reused; the next EDG
 * throw then walks a stale an_eh_stack_entry and crashes.  Walk the chain
 * (next is at offset 0 for every entry kind) and drop every entry located
 * below the new stack pointer, leaving the innermost entry that belongs to
 * a live frame above it.
 */
extern int sprintf(char *buf, const char *fmt, ...);
extern long write(int fd, const char *buf, long len);
extern long strlen(const char *s);

static void
eh_dbg(const char *fmt, unsigned long a, unsigned long b, unsigned long c)
{
    char bf[128];

    (void)sprintf(bf, fmt, a, b, c);
    (void)write(2, bf, strlen(bf));
}

void
__edg_eh_stack_trim(void *new_esp, void *new_ebp)
{
    void *slot;
    unsigned char *p;
    unsigned char *n;
    unsigned long sp;
    unsigned long bp;
    int i;

    slot = __edg_eh_stack_slot();
    if (slot == (void *)0)
        return;
    sp = (unsigned long)new_esp;
    bp = (unsigned long)new_ebp;
    if (bp > sp)
        sp = bp;
    p = *(unsigned char **)slot;
    eh_dbg("TRIM bound=%x top=%x\n", sp, (unsigned long)p, 0);
    for (i = 0; p != (unsigned char *)0 && i < 24; i++) {
        n = *(unsigned char **)p;
        eh_dbg("  chain p=%x n=%x k=%x\n", (unsigned long)p,
               (unsigned long)n, (unsigned long)p[4]);
        if ((unsigned long)p >= sp)
            break;
        p = n;
    }
    eh_dbg("TRIM keep=%x k=%x\n", (unsigned long)p,
           p ? (unsigned long)p[4] : 0, 0);
    *(unsigned char **)slot = p;
    {
        struct __edg_eh_tls_state *st = __edg_eh_state();
        if (st != (struct __edg_eh_tls_state *)0) {
            if (p != (unsigned char *)0 && p[4] == 0)
                st->region = *(unsigned short *)(p + 0x38);
            else if (p == (unsigned char *)0)
                st->region = 0xffff;
            eh_dbg("TRIM region=%x\n", (unsigned long)st->region, 0, 0);
        }
    }
}
