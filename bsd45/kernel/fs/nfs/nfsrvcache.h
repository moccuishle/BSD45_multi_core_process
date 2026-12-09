/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */


#ifndef _NFS_NFSRVCACHE_H_
#define _NFS_NFSRVCACHE_H_

/*
 * Definitions for the server recent request cache
 */

#define	NFSRVCACHESIZ	64

/* 作用：NFS 相关的 nfsrvcache 结构 */
struct nfsrvcache {
	/* TAILQ_ENTRY/nfsrvcache/rc_lru：文件系统字段 TAILQ_ENTRY（类型 TAILQ_ENTRY(nfsrvcache)）；文件系统字段 nfsrvcache（类型 TAILQ_ENTRY(nfsrvcache)）；文件系统字段 rc_lru（类型 TAILQ_ENTRY(nfsrvcache)） */
	TAILQ_ENTRY(nfsrvcache) rc_lru;		/* LRU chain */
	/* LIST_ENTRY/nfsrvcache/rc_hash：文件系统字段 LIST_ENTRY（类型 LIST_ENTRY(nfsrvcache)）；文件系统字段 nfsrvcache（类型 LIST_ENTRY(nfsrvcache)）；文件系统字段 rc_hash（类型 LIST_ENTRY(nfsrvcache)） */
	LIST_ENTRY(nfsrvcache) rc_hash;		/* Hash chain */
	/* u_long/rc_xid：u：超长名称计数；文件系统字段 rc_xid（类型 u_long） */
	u_long	rc_xid;				/* rpc id number */
	union {
		struct mbuf *ru_repmb;		/* Reply mbuf list OR */
		int ru_repstat;			/* Reply status */
	} rc_un;
	/* nethostaddr/rc_haddr：文件系统字段 nethostaddr（类型 union）；文件系统字段 rc_haddr（类型 union） */
	union nethostaddr rc_haddr;		/* Host address */
	/* rc_proc：rc：进程指针 */
	short	rc_proc;			/* rpc proc number */
	/* u_char/rc_state：文件系统字段 u_char（类型 u_char）；rc：状态 */
	u_char	rc_state;		/* Current state of request */
	/* u_char/rc_flag：文件系统字段 u_char（类型 u_char）；rc：标志位 */
	u_char	rc_flag;		/* Flag bits */
};

#define	rc_reply	rc_un.ru_repmb
#define	rc_status	rc_un.ru_repstat
#define	rc_inetaddr	rc_haddr.had_inetaddr
#define	rc_nam		rc_haddr.had_nam

/* Cache entry states */
#define	RC_UNUSED	0
#define	RC_INPROG	1
#define	RC_DONE		2

/* Return values */
#define	RC_DROPIT	0
#define	RC_REPLY	1
#define	RC_DOIT		2
#define	RC_CHECKIT	3

/* Flag bits */
#define	RC_LOCKED	0x01
#define	RC_WANTED	0x02
#define	RC_REPSTATUS	0x04
#define	RC_REPMBUF	0x08
#define	RC_NQNFS	0x10
#define	RC_INETADDR	0x20
#define	RC_NAM		0x40

#endif
