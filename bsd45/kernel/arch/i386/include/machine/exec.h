/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/* Size of a page in an object file. */
#define	__LDPGSZ	4096

/* Valid magic number check. */
#define	N_BADMAG(ex) \
	((ex).a_magic != NMAGIC && (ex).a_magic != OMAGIC && \
	    (ex).a_magic != ZMAGIC)

/* Address of the bottom of the text segment. */
#define N_TXTADDR(X)	0

/* Address of the bottom of the data segment. */
#define N_DATADDR(ex) \
	(N_TXTADDR(ex) + ((ex).a_magic == OMAGIC ? (ex).a_text \
	: __LDPGSZ + ((ex).a_text - 1 & ~(__LDPGSZ - 1))))

/* Text segment offset. */
#define	N_TXTOFF(ex) \
	((ex).a_magic == ZMAGIC ? __LDPGSZ : sizeof(struct exec))

/* Data segment offset. */
#define	N_DATOFF(ex) \
	(N_TXTOFF(ex) + ((ex).a_magic != ZMAGIC ? (ex).a_text : \
	__LDPGSZ + ((ex).a_text - 1 & ~(__LDPGSZ - 1))))

/* Symbol table offset. */
#define N_SYMOFF(ex) \
	(N_TXTOFF(ex) + (ex).a_text + (ex).a_data + (ex).a_trsize + \
	    (ex).a_drsize)

/* String table offset. */
#define	N_STROFF(ex) 	(N_SYMOFF(ex) + (ex).a_syms)

/* Description of the object file header (a.out format). */
/* 作用：a.out 可执行文件头，记录各段大小、符号表与入口地址 */
struct exec {
#define	OMAGIC	0407		/* old impure format */
#define	NMAGIC	0410		/* read-only text */
#define	ZMAGIC	0413		/* demand load format */
	long	a_magic;	/* magic number */

	/* u_long/a_text：u：超长名称计数；a.out 头：代码段大小 */
	u_long	a_text;		/* text segment size */
	/* u_long/a_data：u：超长名称计数；a.out 头：数据区 */
	u_long	a_data;		/* initialized data size */
	/* u_long/a_bss：u：超长名称计数；a.out 头：未初始化数据段大小 */
	u_long	a_bss;		/* uninitialized data size */
	/* u_long/a_syms：u：超长名称计数；a.out 头：符号表大小 */
	u_long	a_syms;		/* symbol table size */
	/* u_long/a_entry：u：超长名称计数；a.out 头：链表条目 */
	u_long	a_entry;	/* entry point */
	/* u_long/a_trsize：u：超长名称计数；a.out 头：正文重定位大小 */
	u_long	a_trsize;	/* text relocation size */
	/* u_long/a_drsize：u：超长名称计数；a.out 头：数据重定位大小 */
	u_long	a_drsize;	/* data relocation size */
};
