/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifndef _SYS_UIO_H_
#define	_SYS_UIO_H_

/*
 * XXX
 * iov_base should be a void *.
 */
/* 作用：系统接口定义中使用的 iovec 结构，字段含义见各成员注释 */
struct iovec {
	/* iov_base：iov：基址 */
	char	*iov_base;	/* Base address. */
	/* size_t/iov_len：对象/缓冲区大小：t；iov：数据长度（字节） */
	size_t	 iov_len;	/* Length. */
};

enum	uio_rw { UIO_READ, UIO_WRITE };

/* Segment flag values. */
enum uio_seg {
	UIO_USERSPACE,		/* from user data space */
	UIO_SYSSPACE,		/* from system space */
	UIO_USERISPACE		/* from user I space */
};

#ifdef KERNEL
/* 作用：系统接口定义中使用的 uio 结构，字段含义见各成员注释 */
struct uio {
	/* iovec/uio_iov：系统接口定义字段 iovec（类型 struct）；系统接口定义字段 uio_iov（类型 struct） */
	struct	iovec *uio_iov;
	/* uio_iovcnt：系统接口定义字段 uio_iovcnt（类型 int） */
	int	uio_iovcnt;
	/* off_t/uio_offset：偏移量：t；uio：对象内偏移 */
	off_t	uio_offset;
	/* uio_resid：系统接口定义字段 uio_resid（类型 int） */
	int	uio_resid;
	/* uio_seg/uio_segflg：系统接口定义字段 uio_seg（类型 enum）；系统接口定义字段 uio_segflg（类型 enum） */
	enum	uio_seg uio_segflg;
	/* uio_rw/uio_rw：系统接口定义字段 uio_rw（类型 enum）；系统接口定义字段 uio_rw（类型 enum） */
	enum	uio_rw uio_rw;
	/* process/uio_procp：系统接口定义字段 process（类型 struct）；系统接口定义字段 uio_procp（类型 struct） */
	struct	process *uio_procp;
};

/*
 * Limits
 */
#define UIO_MAXIOV	1024		/* max 1K of iov's */
#define UIO_SMALLIOV	8		/* 8 on stack, else malloc */
#endif /* KERNEL */

#ifndef	KERNEL
#include <sys/cdefs.h>

__BEGIN_DECLS
ssize_t	readv __P((int, const struct iovec *, int));
ssize_t	writev __P((int, const struct iovec *, int));
__END_DECLS
#endif /* !KERNEL */
#endif /* !_SYS_UIO_H_ */
