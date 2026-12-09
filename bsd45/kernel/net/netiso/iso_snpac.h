/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/***********************************************************
		Copyright IBM Corporation 1987

                      All Rights Reserved

Permission to use, copy, modify, and distribute this software and its 
documentation for any purpose and without fee is hereby granted, 
provided that the above copyright notice appear in all copies and that
both that copyright notice and this permission notice appear in 
supporting documentation, and that the name of IBM not be
used in advertising or publicity pertaining to distribution of the
software without specific, written prior permission.  

IBM DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE, INCLUDING
ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS, IN NO EVENT SHALL
IBM BE LIABLE FOR ANY SPECIAL, INDIRECT OR CONSEQUENTIAL DAMAGES OR
ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS,
WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION,
ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS
SOFTWARE.

******************************************************************/

/*
 * ARGO Project, Computer Sciences Dept., University of Wisconsin - Madison
 */

#define	MAX_SNPALEN		8			/* curiously equal to sizeof x.121 (
										plus 1 for nibble len) addr */
/* 作用：子网接入点请求 */
struct snpa_req {
	/* iso_addr/sr_isoa：iso：地址；网络协议栈字段 sr_isoa（类型 struct） */
	struct iso_addr	sr_isoa;		/* nsap address */
	/* u_char/sr_len：网络协议栈字段 u_char（类型 u_char）；sr：数据长度（字节） */
	u_char			sr_len;			/* length of snpa */
	/* u_char/sr_snpa/MAX_SNPALEN：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 sr_snpa（类型 u_char）；网络协议栈字段 MAX_SNPALEN（类型 u_char） */
	u_char			sr_snpa[MAX_SNPALEN];	/* snpa associated 
												with nsap address */
	/* u_char/sr_flags：网络协议栈字段 u_char（类型 u_char）；sr：标志位集合 */
	u_char			sr_flags;		/* true if entry is valid */
	/* u_short/sr_ht：网络协议栈字段 u_short（类型 u_short）；网络协议栈字段 sr_ht（类型 u_short） */
	u_short			sr_ht;			/* holding time */
};

#define	SNPA_VALID		0x01
#define	SNPA_ES			0x02
#define SNPA_IS			0x04
#define	SNPA_PERM		0x10

/* 作用：系统类型请求（OSI 网络服务） */
struct systype_req {
	/* sr_holdt：网络协议栈字段 sr_holdt（类型 short） */
	short	sr_holdt;		/* holding timer */
	/* sr_configt：网络协议栈字段 sr_configt（类型 short） */
	short	sr_configt;		/* configuration timer */
	/* sr_esconfigt：网络协议栈字段 sr_esconfigt（类型 short） */
	short	sr_esconfigt;	/* suggested ES configuration timer */
	/* sr_type：sr：类型 */
	char	sr_type;		/* SNPA_ES or SNPA_IS */
};

/* 作用：网络协议栈中使用的 esis_req 结构，字段含义见各成员注释 */
struct esis_req {
	/* er_ht：网络协议栈字段 er_ht（类型 short） */
	short	er_ht;			/* holding time */
	/* u_char/er_flags：网络协议栈字段 u_char（类型 u_char）；er：标志位集合 */
	u_char	er_flags;		/* type and validity */
};
/*
 * Space for this structure gets added onto the end of a route
 * going to an ethernet or other 802.[45x] device.
 */

/* 作用：网络协议栈中使用的 llinfo_llc 结构，字段含义见各成员注释 */
struct llinfo_llc {
	/* llinfo_llc/lc_next：网络协议栈字段 llinfo_llc（类型 struct）；lc：指向下一个节点 */
	struct	llinfo_llc *lc_next;	/* keep all llc routes linked */
	/* llinfo_llc/lc_prev：网络协议栈字段 llinfo_llc（类型 struct）；lc：指向前一个节点 */
	struct	llinfo_llc *lc_prev;	/* keep all llc routes linked */
	/* rtentry/lc_rt：网络协议栈字段 rtentry（类型 struct）；网络协议栈字段 lc_rt（类型 struct） */
	struct	rtentry *lc_rt;			/* backpointer to route */
	/* esis_req/lc_er：网络协议栈字段 esis_req（类型 struct）；网络协议栈字段 lc_er（类型 struct） */
	struct	esis_req lc_er;			/* holding time, etc */
#define lc_ht		lc_er.er_ht
#define lc_flags	lc_er.er_flags
};


/* ISO arp IOCTL data structures */

#define	SIOCSSTYPE 	_IOW('a', 39, struct systype_req) /* set system type */
#define	SIOCGSTYPE 	_IOR('a', 40, struct systype_req) /* get system type */

#ifdef	KERNEL
struct llinfo_llc llinfo_llc;	/* head for linked lists */
#endif	/* KERNEL */
