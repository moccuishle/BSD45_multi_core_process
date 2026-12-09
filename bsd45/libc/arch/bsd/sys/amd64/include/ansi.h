/*-
 * S533/A4: AMD64 userland ANSI fundamental types (LP64).
 *
 * The 32-bit ports keep <machine/ansi.h> from sys/hp300; on amd64 the data
 * model is LP64, so size_t/ssize_t/ptrdiff_t are 64-bit and va_list is the
 * SysV register-save structure rather than a char *.
 * 中文：amd64 采用 LP64 数据模型：size_t/ssize_t/ptrdiff_t 为 64 位，
 * va_list 使用 SysV 的寄存器保存区，而不是 32 位端口的 char *。
 */
#ifndef	_ANSI_H_
#define	_ANSI_H_

#define	_BSD_CLOCK_T_	unsigned long		/* clock() */
#define	_BSD_PTRDIFF_T_	long			/* ptr1 - ptr2 */
#define	_BSD_SIZE_T_	unsigned long		/* sizeof() */
#define	_BSD_SSIZE_T_	long			/* byte count or error */
#define	_BSD_TIME_T_	long			/* time() */
#define	_BSD_VA_LIST_	__builtin_va_list	/* va_list */

#define	_BSD_WCHAR_T_	int			/* wchar_t */
#define	_BSD_RUNE_T_	int			/* rune_t */

#endif	/* _ANSI_H_ */
