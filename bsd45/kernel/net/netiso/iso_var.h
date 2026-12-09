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
/* $Header: iso_var.h,v 4.2 88/06/29 15:00:08 hagens Exp $
 * $Source: /usr/argo/sys/netiso/RCS/iso_var.h,v $
 */

/*
 *	Interface address, iso version. One of these structures is 
 *	allocated for each interface with an osi address. The ifaddr
 *	structure conatins the protocol-independent part
 *	of the structure, and is assumed to be first.
 */
/* 作用：网络协议栈中使用的 iso_ifaddr 结构，字段含义见各成员注释 */
struct iso_ifaddr {
	/* ifaddr/ia_ifa：网络协议栈字段 ifaddr（类型 struct）；网络协议栈字段 ia_ifa（类型 struct） */
	struct ifaddr		ia_ifa;		/* protocol-independent info */
#define ia_ifp		ia_ifa.ifa_ifp
#define	ia_flags	ia_ifa.ifa_flags
	int					ia_snpaoffset;
	/* iso_ifaddr/ia_next：网络协议栈字段 iso_ifaddr（类型 struct）；ia：指向下一个节点 */
	struct iso_ifaddr	*ia_next;	/* next in list of iso addresses */
	/* sockaddr_iso/ia_addr：网络协议栈字段 sockaddr_iso（类型 struct）；ia：地址 */
	struct	sockaddr_iso ia_addr;	/* reserve space for interface name */
	/* sockaddr_iso/ia_dstaddr：网络协议栈字段 sockaddr_iso（类型 struct）；ia：目的地址 */
	struct	sockaddr_iso ia_dstaddr; /* reserve space for broadcast addr */
#define	ia_broadaddr	ia_dstaddr
	struct	sockaddr_iso ia_sockmask; /* reserve space for general netmask */
};

/* 作用：网络协议栈中使用的 iso_aliasreq 结构，字段含义见各成员注释 */
struct	iso_aliasreq {
	/* ifra_name/IFNAMSIZ：ifra：名称字符串；网络协议栈字段 IFNAMSIZ（类型 char） */
	char	ifra_name[IFNAMSIZ];		/* if name, e.g. "en0" */
	/* sockaddr_iso/ifra_addr：网络协议栈字段 sockaddr_iso（类型 struct）；ifra：地址 */
	struct	sockaddr_iso ifra_addr;
	/* sockaddr_iso/ifra_dstaddr：网络协议栈字段 sockaddr_iso（类型 struct）；ifra：目的地址 */
	struct	sockaddr_iso ifra_dstaddr;
	/* sockaddr_iso/ifra_mask：网络协议栈字段 sockaddr_iso（类型 struct）；ifra：位掩码 */
	struct	sockaddr_iso ifra_mask;
	/* ifra_snpaoffset：网络协议栈字段 ifra_snpaoffset（类型 int） */
	int	ifra_snpaoffset;
};

/* 作用：网络协议栈中使用的 iso_ifreq 结构，字段含义见各成员注释 */
struct	iso_ifreq {
	/* ifr_name/IFNAMSIZ：ifr：名称字符串；网络协议栈字段 IFNAMSIZ（类型 char） */
	char	ifr_name[IFNAMSIZ];		/* if name, e.g. "en0" */
	/* sockaddr_iso/ifr_Addr：网络协议栈字段 sockaddr_iso（类型 struct）；网络协议栈字段 ifr_Addr（类型 struct） */
	struct	sockaddr_iso ifr_Addr;
};

/*
 *	Given a pointer to an iso_ifaddr (ifaddr),
 *	return a pointer to the addr as a sockaddr_iso
 */
/*
#define	IA_SIS(ia) ((struct sockaddr_iso *)(ia.ia_ifa->ifa_addr))
 * works if sockaddr_iso becomes variable sized.
 */
#define	IA_SIS(ia) (&(((struct iso_ifaddr *)ia)->ia_addr))

#define	SIOCDIFADDR_ISO	_IOW('i',25, struct iso_ifreq)	/* delete IF addr */
#define	SIOCAIFADDR_ISO	_IOW('i',26, struct iso_aliasreq)/* add/chg IFalias */
#define	SIOCGIFADDR_ISO	_IOWR('i',33, struct iso_ifreq)	/* get ifnet address */
#define	SIOCGIFDSTADDR_ISO _IOWR('i',34, struct iso_ifreq) /* get dst address */
#define	SIOCGIFNETMASK_ISO _IOWR('i',37, struct iso_ifreq) /* get dst address */

/*
 * This stuff should go in if.h or if_llc.h or someplace else,
 * but for now . . .
 */

/* 作用：网络协议栈中使用的 llc_etherhdr 结构，字段含义见各成员注释 */
struct llc_etherhdr {
	/* dst：目的地址 */
	char dst[6];
	/* src：源地址 */
	char src[6];
	/* len：数据长度（字节） */
	char len[2];
	/* llc_dsap：网络协议栈字段 llc_dsap（类型 char） */
	char llc_dsap;
	/* llc_ssap：网络协议栈字段 llc_ssap（类型 char） */
	char llc_ssap;
	/* llc_ui_byte：网络协议栈字段 llc_ui_byte（类型 char） */
	char llc_ui_byte;
};

/* 作用：snpa_hdr 的数据首部，定义报文/记录头部的字段布局 */
struct snpa_hdr {
	/* ifnet/snh_ifp：网络协议栈字段 ifnet（类型 struct）；snh：网络接口指针 */
	struct	ifnet *snh_ifp;
	/* snh_dhost：网络协议栈字段 snh_dhost（类型 char） */
	char	snh_dhost[6];
	/* snh_shost：网络协议栈字段 snh_shost（类型 char） */
	char	snh_shost[6];
	/* snh_flags：snh：标志位集合 */
	short	snh_flags;
};
#ifdef KERNEL
struct iso_ifaddr	*iso_ifaddr;	/* linked list of iso address ifaces */
struct iso_ifaddr	*iso_localifa();	/* linked list of iso address ifaces */
struct ifqueue 		clnlintrq;		/* clnl packet input queue */
#endif /* KERNEL */
