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
