/*-
 * S533/A4: AMD64 userland limits (LP64).
 * 中文：amd64 用户态 limits（LP64）。
 */
#ifndef	_MACHINE_LIMITS_H_
#define	_MACHINE_LIMITS_H_

#define	SCHAR_MAX	127
#define	SCHAR_MIN	(-128)
#define	UCHAR_MAX	255
#define	CHAR_MAX	127
#define	CHAR_MIN	(-128)
#define	USHRT_MAX	65535
#define	SHRT_MAX	32767
#define	SHRT_MIN	(-32768)
#define	UINT_MAX	0xffffffff
#define	INT_MAX		2147483647
#define	INT_MIN		(-2147483647-1)
#define	ULONG_MAX	0xffffffffffffffffUL
#define	LONG_MAX	0x7fffffffffffffffL
#define	LONG_MIN	(-LONG_MAX-1L)

#if !defined(_ANSI_SOURCE)
#define	SSIZE_MAX	LONG_MAX
#if !defined(_POSIX_SOURCE)
#define	SIZE_T_MAX	ULONG_MAX
#define	UQUAD_MAX	((u_quad_t)0-1)
#define	QUAD_MAX	((quad_t)(UQUAD_MAX >> 1))
#define	QUAD_MIN	(-QUAD_MAX-1)
#endif
#endif

#endif	/* _MACHINE_LIMITS_H_ */
