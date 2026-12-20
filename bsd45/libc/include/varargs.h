/* Freestanding <varargs.h> for the BSD45 guest toolchain (gcc 2.3.3).
 * Pre-ANSI varargs interface used by old code such as gdb-4.7's concat.c.
 * Mirrors gcc-2.3.3's own gvarargs.h (the compiler's built-in convention):
 * va_dcl ends with an ellipsis so cc1 marks the K&R function as varargs and
 * the last named arg is literally __builtin_va_alist.  Using
 * __builtin_next_arg() here instead makes cc1 reject the function as
 * "va_start used in function with fixed args". */
#ifndef _VARARGS_H_
#define _VARARGS_H_

#if defined(__GNUC__) && (__GNUC__ < 3)

#ifndef va_alist
#define va_alist  __builtin_va_alist
#endif
#ifndef va_dcl
#define va_dcl    int __builtin_va_alist; ...
#endif
#ifndef _VA_LIST_
#define _VA_LIST_
typedef char *va_list;
#endif
#ifndef va_start
#define va_start(AP)  ((AP) = (char *) &__builtin_va_alist)
#endif
#ifndef va_end
#define va_end(AP)
#endif
#ifndef __va_rounded_size
#define __va_rounded_size(TYPE) \
	(((sizeof (TYPE) + sizeof (int) - 1) / sizeof (int)) * sizeof (int))
#endif
#ifndef va_arg
#define va_arg(AP, TYPE)						\
	((AP) = (char *) ((char *) (AP) + __va_rounded_size (TYPE)),	\
	 *((TYPE *) (void *) ((char *) (AP) - __va_rounded_size (TYPE))))
#endif
#ifndef va_copy
#define va_copy(dst, src) ((dst) = (src))
#endif

#else

#error "varargs.h is pre-ANSI and only for the GCC 2.x guest compiler"

#endif

#endif /* _VARARGS_H_ */
