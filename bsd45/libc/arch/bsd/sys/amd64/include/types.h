/*-
 * S533/A4: AMD64 userland machine types (LP64).
 * 中文：amd64 用户态机器相关类型（LP64）。
 */
#ifndef	_MACHTYPES_H_
#define	_MACHTYPES_H_

#if !defined(_ANSI_SOURCE) && !defined(_POSIX_SOURCE)
typedef struct _physadr {
	int r[1];
} *physadr;

typedef struct label_t {
	long val[6];
} label_t;
#endif

typedef	unsigned long	vm_offset_t;
typedef	unsigned long	vm_size_t;

/*
 * Basic integral types.  long is 64-bit here, so int64_t does not need
 * the 32-bit port's "long long" spelling.
 * 中文：long 已是 64 位，int64_t 无需沿用 32 位端口的 long long 写法。
 */
typedef	__signed char		   int8_t;
typedef	unsigned char		 u_int8_t;
typedef	short			  int16_t;
typedef	unsigned short		u_int16_t;
typedef	int			  int32_t;
typedef	unsigned int		u_int32_t;
typedef	long			  int64_t;
typedef	unsigned long		u_int64_t;

#endif	/* _MACHTYPES_H_ */
