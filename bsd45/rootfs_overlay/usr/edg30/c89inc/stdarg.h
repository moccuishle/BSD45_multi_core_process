/* stdarg.h for gcc 2.3.3 compiling cfe-generated .int.c files.
 *
 * The generated C already carries `typedef char *va_list;` (emitted when cfe
 * translates pal-c89/inc/rotor_pal.h), so this header must not typedef
 * va_list again: gcc 2.3.3 rejects a duplicate typedef in C mode.
 * Its own gstdarg.h implements varargs with __builtin_next_arg(), which takes
 * no arguments in gcc 2.3.3 (the previous header called it with one and made
 * every varargs .int.c fail with "too many arguments to function").
 */
#ifndef _EDG30_C89_STDARG_H
#define _EDG30_C89_STDARG_H

#ifndef va_start
#define __va_size(type) \
	(((sizeof(type) + sizeof(int) - 1) / sizeof(int)) * sizeof(int))
#define va_start(list, v)	((list) = (va_list) __builtin_next_arg())
#define va_arg(ap, type) \
	(*(type *)((ap) += __va_size(type), (ap) - __va_size(type)))
#define va_end(list)
#define va_copy(dst, src)	((dst) = (src))
#endif

#endif /* _EDG30_C89_STDARG_H */
