/* Freestanding <stdarg.h> for the BSD45 userland build.
 *
 * Two very different compilers consume this header:
 *
 *  - the host cross build (gcc 13, -nostdinc) which has __builtin_va_list and
 *    the __builtin_va_* intrinsics, so the standard definitions below work;
 *  - the in-guest gcc 2.3.3 of the BSD45 toolchain, which has neither
 *    __builtin_va_list nor __builtin_va_copy.  GCC 2 implements varargs by
 *    pointer arithmetic over __builtin_next_arg, so ship that form for it.
 *
 * SSCLI's rotor_pal.h installs its own va_list/va_start/va_arg before
 * including this file; those must not be redefined or the PAL port build dies
 * on "parse error before va_list".
 * 中文：这个头文件同时服务两个编译器——宿主交叉构建用的 gcc 13（有
 * __builtin_va_list），以及客机 BSD45 工具链里的 gcc 2.3.3（两者都没有，
 * 只能按 GCC 2 的指针算术实现）。SSCLI 的 rotor_pal.h 会先装好自己的
 * va_list/va_start/va_arg，这里不能再定义一遍，否则 PAL 移植构建直接
 * "parse error before va_list"。
 */
#ifndef _STDARG_H_
#define	_STDARG_H_

#if defined(__GNUC__) && (__GNUC__ < 3)

#ifndef va_arg
typedef char *va_list;
#define	__gnuc_va_list	va_list
#define	__va_size(type) \
	(((sizeof(type) + sizeof(int) - 1) / sizeof(int)) * sizeof(int))
#define	va_copy(dst, src)	((dst) = (src))
#endif
/*
 * S576-20: va_start is independent of va_arg.  PAL's palinternal.h undefines
 * only va_start/va_end before including <stdarg.h>, so gating va_start on
 * "#ifndef va_arg" left it undefined and every variadic function in the PAL
 * C runtime (PAL_fprintf, DBG_printf_gcc) compiled a call to an empty
 * va_start() stub -> va_list stayed NULL -> libc vfprintf SIGSEGV.
 * gcc 2.3.3's __builtin_next_arg takes NO arguments.
 */
#ifndef va_start
#define	va_start(list, v)	((list) = (va_list) __builtin_next_arg())
#endif
#ifndef __va_size
#define	__va_size(type) \
	(((sizeof(type) + sizeof(int) - 1) / sizeof(int)) * sizeof(int))
#endif
#ifndef va_arg
#define	va_arg(ap, type) \
	(*(type *)((ap) += __va_size(type), (ap) - __va_size(type)))
#endif
#ifndef va_end
#define	va_end(list)
#endif
#ifndef va_copy
#define	va_copy(dst, src)	((dst) = (src))
#endif

#else /* gcc 3 and later */

typedef __builtin_va_list va_list;

#define	va_start(ap, last)	__builtin_va_start((ap), (last))
#define	va_arg(ap, type)	__builtin_va_arg((ap), type)
#define	va_end(ap)		__builtin_va_end(ap)
#define	va_copy(dst, src)	__builtin_va_copy((dst), (src))

#endif

#endif /* _STDARG_H_ */