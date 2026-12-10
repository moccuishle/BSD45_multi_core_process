/*
 * hostinc/hostcompat.h -- forced-include shim (gcc -include) so that the
 * 1988-vintage pcc sources compile against a modern Windows C library.
 *
 *  - 4.3BSD's signal interface (struct sigvec / sigvec()) does not exist
 *    on the host; scan.c installs an FPE handler with it.
 *  - NULL is still "((void *)0)" in the host headers, but scan.c uses
 *    dimtab[NULL] as an index.
 */
#ifndef _HOSTCOMPAT_H_
#define _HOSTCOMPAT_H_

#include <signal.h>

struct sigvec {
    void (*sv_handler)();
    int sv_mask;
    int sv_flags;
};

static int host_sigvec(int s, struct sigvec *v, struct sigvec *o)
{
    (void)o;
    if (v)
        (void)signal(s, (void (*)(int))v->sv_handler);
    return 0;
}

#define sigvec(s, v, o) host_sigvec((s), (v), (o))

#undef  NULL
#define NULL 0

#endif
