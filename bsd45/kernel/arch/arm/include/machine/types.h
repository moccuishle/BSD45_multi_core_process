/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifndef	_MACHTYPES_H_
#define	_MACHTYPES_H_

#if !defined(_ANSI_SOURCE) && !defined(_POSIX_SOURCE)
/* 作用：体系结构相关代码中使用的 _physadr 结构，字段含义见各成员注释 */
typedef struct _physadr {
	/* r：体系结构相关代码字段 r（类型 int） */
	int r[1];
} *physadr;

/* 作用：上下文切换用的机器相关寄存器标签（setjmp/longjmp 风格） */
typedef struct label_t {
	/* val：数值 */
	int val[6];
} label_t;
#endif

typedef	unsigned long	vm_offset_t;
typedef	unsigned long	vm_size_t;

/*
 * Basic integral types.  Omit the typedef if
 * not possible for a machine/compiler combination.
 */
typedef	__signed char		   int8_t;
typedef	unsigned char		 u_int8_t;
typedef	short			  int16_t;
typedef	unsigned short		u_int16_t;
typedef	int			  int32_t;
typedef	unsigned int		u_int32_t;
typedef	long long		  int64_t;
typedef	unsigned long long	u_int64_t;

/*
 * register_t is the machine word that trap/syscall frames carry.  This used to
 * be appended to the generated copy by the build; it is part of the real header
 * now (S506).
 */
typedef	int			register_t;
typedef	unsigned int		u_register_t;

#endif	/* _MACHTYPES_H_ */
