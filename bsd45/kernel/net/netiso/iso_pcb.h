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
/* $Header: iso_pcb.h,v 4.3 88/06/29 15:00:01 hagens Exp $ */
/* $Source: /usr/argo/sys/netiso/RCS/iso_pcb.h,v $ */

#define	MAXX25CRUDLEN	16	/* 16 bytes of call request user data */

/*
 * Common structure pcb for argo protocol implementation.
 */
/* 作用：网络协议栈中使用的 isopcb 结构，字段含义见各成员注释 */
struct isopcb {
	/* isopcb/isop_next/isop_prev：网络协议栈字段 isopcb（类型 struct）；isop：指向下一个节点；isop：指向前一个节点 */
	struct	isopcb			*isop_next,*isop_prev; /* pointers to other pcb's */
	/* isopcb/isop_head：网络协议栈字段 isopcb（类型 struct）；isop：链表头 */
	struct	isopcb			*isop_head;	/* pointer back to chain of pcbs for 
								this protocol */
	/* socket/isop_socket：网络协议栈字段 socket（类型 struct）；网络协议栈字段 isop_socket（类型 struct） */
	struct	socket			*isop_socket;	/* back pointer to socket */
	/* sockaddr_iso/isop_laddr：网络协议栈字段 sockaddr_iso（类型 struct）；网络协议栈字段 isop_laddr（类型 struct） */
	struct	sockaddr_iso	*isop_laddr;
	/* sockaddr_iso/isop_faddr：网络协议栈字段 sockaddr_iso（类型 struct）；网络协议栈字段 isop_faddr（类型 struct） */
	struct	sockaddr_iso	*isop_faddr;
	/* 作用：网络协议栈中使用的 route_iso 结构，字段含义见各成员注释 */
	struct	route_iso {
		/* rtentry/ro_rt：网络协议栈字段 rtentry（类型 struct）；网络协议栈字段 ro_rt（类型 struct） */
		struct	rtentry 	*ro_rt;
		/* sockaddr_iso/ro_dst：网络协议栈字段 sockaddr_iso（类型 struct）；ro：目的地址 */
		struct	sockaddr_iso ro_dst;
	}						isop_route;			/* CLNP routing entry */
	/* mbuf/isop_options：网络协议栈字段 mbuf（类型 struct）；isop：选项标志 */
	struct	mbuf			*isop_options;		/* CLNP options */
	/* mbuf/isop_optindex：网络协议栈字段 mbuf（类型 struct）；网络协议栈字段 isop_optindex（类型 struct） */
	struct	mbuf			*isop_optindex;		/* CLNP options index */
	/* mbuf/isop_clnpcache：网络协议栈字段 mbuf（类型 struct）；网络协议栈字段 isop_clnpcache（类型 struct） */
	struct	mbuf			*isop_clnpcache;	/* CLNP cached hdr */
	/* caddr_t/isop_chan：网络协议栈字段 caddr_t（类型 caddr_t）；网络协议栈字段 isop_chan（类型 caddr_t） */
	caddr_t					isop_chan;		/* actually struct pklcb * */
	/* u_short/isop_refcnt：网络协议栈字段 u_short（类型 u_short）；isop：引用计数 */
	u_short					isop_refcnt;		/* mult TP4 tpcb's -> here */
	/* u_short/isop_lport：网络协议栈字段 u_short（类型 u_short）；网络协议栈字段 isop_lport（类型 u_short） */
	u_short					isop_lport;			/* MISLEADLING work var */
	/* u_short/isop_tuba_cached：网络协议栈字段 u_short（类型 u_short）；网络协议栈字段 isop_tuba_cached（类型 u_short） */
	u_short					isop_tuba_cached;	/* for tuba address ref cnts */
	/* isop_x25crud_len：isop：x25crud：数据长度（字节） */
	int						isop_x25crud_len;	/* x25 call request ud */
	/* isop_x25crud/MAXX25CRUDLEN：网络协议栈字段 isop_x25crud（类型 char）；网络协议栈字段 MAXX25CRUDLEN（类型 char） */
	char					isop_x25crud[MAXX25CRUDLEN];
	/* ifaddr/isop_ifa：网络协议栈字段 ifaddr（类型 struct）；网络协议栈字段 isop_ifa（类型 struct） */
	struct ifaddr			*isop_ifa;		/* ESIS interface assoc w/sock */
	/* sockaddr_iso/isop_sladdr/isop_sfaddr：网络协议栈字段 sockaddr_iso（类型 struct）；网络协议栈字段 isop_sladdr（类型 struct）；网络协议栈字段 isop_sfaddr（类型 struct） */
	struct	sockaddr_iso	isop_sladdr,		/* preallocated laddr */
							isop_sfaddr;		/* preallocated faddr */
};

#ifdef sotorawcb
/*
 * Common structure pcb for raw clnp protocol access.
 * Here are clnp specific extensions to the raw control block,
 * and space is allocated to the necessary sockaddrs.
 */
/* 作用：网络协议栈中使用的 rawisopcb 结构，字段含义见各成员注释 */
struct rawisopcb {
	/* rawcb/risop_rcb：网络协议栈字段 rawcb（类型 struct）；网络协议栈字段 risop_rcb（类型 struct） */
	struct	rawcb risop_rcb;		/* common control block prefix */
	/* risop_flags：risop：标志位集合 */
	int		risop_flags;			/* flags, e.g. raw sockopts */
	/* isopcb/risop_isop：网络协议栈字段 isopcb（类型 struct）；网络协议栈字段 risop_isop（类型 struct） */
	struct	isopcb risop_isop;		/* space for bound addresses, routes etc.*/
};
#endif

#define	sotoisopcb(so)	((struct isopcb *)(so)->so_pcb)
#define	sotorawisopcb(so)	((struct rawisopcb *)(so)->so_pcb)

#ifdef KERNEL
struct	isopcb *iso_pcblookup();
#endif
