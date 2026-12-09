/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#define	MSG_BSIZE	(4096 - 3 * sizeof(long))
/* 作用：系统接口定义中使用的 msgbuf 结构，字段含义见各成员注释 */
struct	msgbuf {
#define	MSG_MAGIC	0x063061
	long	msg_magic;
	/* msg_bufx：系统接口定义字段 msg_bufx（类型 long） */
	long	msg_bufx;		/* write pointer */
	/* msg_bufr：系统接口定义字段 msg_bufr（类型 long） */
	long	msg_bufr;		/* read pointer */
	/* msg_bufc/MSG_BSIZE：系统接口定义字段 msg_bufc（类型 char）；系统接口定义字段 MSG_BSIZE（类型 char） */
	char	msg_bufc[MSG_BSIZE];	/* buffer */
};
#ifdef KERNEL
struct	msgbuf *msgbufp;
#endif
