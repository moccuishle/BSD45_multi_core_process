/*-
 * malloc.h - 4.4BSD malloc interface.
 *
 * The C library proper declares the malloc family in <stdlib.h>; this header
 * exists because a lot of older third-party C code (EDG's util/mk_errinfo.c
 * among them) includes <malloc.h> directly.  It is a thin wrapper so there is
 * exactly one declaration of each function in the system.
 */
#ifndef _MALLOC_H_
#define _MALLOC_H_

#include <sys/cdefs.h>
#include <stddef.h>
#include <stdlib.h>

__BEGIN_DECLS
/* valloc(3) is implemented in libc/valloc.c; memalign(3) is not, so it is
 * deliberately left undeclared rather than promised by the header. */
void	*valloc(size_t);
__END_DECLS

#endif /* !_MALLOC_H_ */