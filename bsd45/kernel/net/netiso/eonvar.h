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

#define EON_986_VERSION 0x3
#define EON_VERSION 0x1

#define EON_CACHESIZE 30

#define E_FREE 	1
#define E_LINK	2
#define E_ES 	3
#define E_IS 	4
 

/* 
 * this overlays a sockaddr_iso
 */

/* 作用：EON（OSI over IP）地址 */
struct sockaddr_eon {
	/* u_char/seon_len：网络协议栈字段 u_char（类型 u_char）；seon：数据长度（字节） */
	u_char 			seon_len;	/* Length */
	/* u_char/seon_family：网络协议栈字段 u_char（类型 u_char）；seon：地址族 */
	u_char 			seon_family;	/* AF_ISO */
	/* u_char/seon_status：网络协议栈字段 u_char（类型 u_char）；seon：状态 */
	u_char			seon_status;	/* overlays session suffixlen */
#define EON_ESLINK_UP		0x1
#define EON_ESLINK_DOWN		0x2
#define EON_ISLINK_UP		0x10
#define EON_ISLINK_DOWN		0x20
/* no change is neither up or down */
	u_char			seon_pad1;	/* 0, overlays tsfxlen */
	/* u_char/seon_adrlen：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 seon_adrlen（类型 u_char） */
	u_char			seon_adrlen;
	/* u_char/seon_afi：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 seon_afi（类型 u_char） */
	u_char			seon_afi;		/* 47 */
	/* u_char/seon_idi：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 seon_idi（类型 u_char） */
	u_char			seon_idi[2];	/* 0006 */
	/* u_char/seon_vers：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 seon_vers（类型 u_char） */
	u_char			seon_vers;		/* 03 */
	/* u_char/seon_glbnum：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 seon_glbnum（类型 u_char） */
	u_char			seon_glbnum[2];	/* see RFC 1069 */
	/* u_char/seon_RDN：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 seon_RDN（类型 u_char） */
	u_char			seon_RDN[2];	/* see RFC 1070 */
	/* u_char/seon_pad2：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 seon_pad2（类型 u_char） */
	u_char			seon_pad2[3];	/* see RFC 1070 */
	/* u_char/seon_LAREA：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 seon_LAREA（类型 u_char） */
	u_char			seon_LAREA[2];	/* see RFC 1070 */
	/* u_char/seon_pad3：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 seon_pad3（类型 u_char） */
	u_char			seon_pad3[2];	/* see RFC 1070 */
		/* right now ip addr is  aligned  -- be careful --
		 * future revisions may have it u_char[4]
		 */
	/* u_int/seon_ipaddr：网络协议栈字段 u_int（类型 u_int）；网络协议栈字段 seon_ipaddr（类型 u_int） */
	u_int			seon_ipaddr;	/* a.b.c.d */
	/* u_char/seon_protoid：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 seon_protoid（类型 u_char） */
	u_char			seon_protoid;	/* NSEL */
};

#ifdef EON_TEMPLATE
struct sockaddr_eon eon_template = {
	sizeof (eon_template), AF_ISO, 0, 0, 0x14,
	0x47, 0x0, 0x6, 0x3, 0
};
#endif

#define DOWNBITS ( EON_ESLINK_DOWN | EON_ISLINK_DOWN )
#define UPBITS ( EON_ESLINK_UP | EON_ISLINK_UP )

#define	SIOCSEONCORE _IOWR('i',10, struct iso_ifreq) /* EON core member */
#define	SIOCGEONCORE _IOWR('i',11, struct iso_ifreq) /* EON core member */

/* 作用：eon_hdr 的数据首部，定义报文/记录头部的字段布局 */
struct eon_hdr {
	/* u_char/eonh_vers：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 eonh_vers（类型 u_char） */
	u_char 	eonh_vers; /* value 1 */
	/* u_char/eonh_class：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 eonh_class（类型 u_char） */
	u_char 	eonh_class;  /* address multicast class, below */
#define		EON_NORMAL_ADDR		0x0
#define		EON_MULTICAST_ES	0x1
#define		EON_MULTICAST_IS	0x2
#define		EON_BROADCAST		0x3
	u_short eonh_csum;  /* osi checksum (choke)*/
};
/* 作用：网络协议栈中使用的 eon_iphdr 结构，字段含义见各成员注释 */
struct eon_iphdr {
	/* ip/ei_ip：IP 协议；ei：IP 协议 */
	struct	ip	ei_ip;
	/* eon_hdr/ei_eh：网络协议栈字段 eon_hdr（类型 struct）；网络协议栈字段 ei_eh（类型 struct） */
	struct	eon_hdr	ei_eh;
};
#define EONIPLEN (sizeof(struct eon_hdr) + sizeof(struct ip))

/* stole these 2 fields of the flags for I-am-ES and I-am-IS */
#define	IFF_ES	0x400
#define	IFF_IS	0x800

/* 作用：eon_stat 的运行统计计数器集合 */
struct eon_stat {
	/* es_in_multi_es：附加段寄存器：in：multi：附加段寄存器 */
	int	es_in_multi_es;
	/* es_in_multi_is：附加段寄存器：in：multi：is */
	int	es_in_multi_is;
	/* es_in_broad：附加段寄存器：in：broad */
	int	es_in_broad;
	/* es_in_normal：附加段寄存器：in：normal */
	int	es_in_normal;
	/* es_out_multi_es：附加段寄存器：out：multi：附加段寄存器 */
	int	es_out_multi_es;
	/* es_out_multi_is：附加段寄存器：out：multi：is */
	int	es_out_multi_is;
	/* es_out_broad：附加段寄存器：out：broad */
	int	es_out_broad;
	/* es_out_normal：附加段寄存器：out：normal */
	int	es_out_normal;
	/* es_ipout：附加段寄存器：ipout */
	int	es_ipout;

	/* es_icmp/PRC_NCMDS：附加段寄存器：icmp；网络协议栈字段 PRC_NCMDS（类型 int） */
	int	es_icmp[PRC_NCMDS];
	/* errors */
	/* es_badcsum：附加段寄存器：badcsum */
	int	es_badcsum;
	/* es_badhdr：附加段寄存器：badhdr */
	int	es_badhdr;
} eonstat;

#undef IncStat
#define IncStat(xxx) eonstat.xxx++

/* 作用：网络协议栈中使用的 qhdr 结构，字段含义见各成员注释 */
typedef struct qhdr {
	/* qhdr/link/rlink：网络协议栈字段 qhdr（类型 struct）；任务链接字段；网络协议栈字段 rlink（类型 struct） */
	struct qhdr *link, *rlink;
} *queue_t;

/* 作用：网络协议栈中使用的 eon_llinfo 结构，字段含义见各成员注释 */
struct eon_llinfo {
	/* qhdr/el_qhdr：网络协议栈字段 qhdr（类型 struct）；网络协议栈字段 el_qhdr（类型 struct） */
	struct	qhdr el_qhdr;		/* keep all in a list */
	/* el_flags：el：标志位集合 */
	int	el_flags;		/* cache valid ? */
	/* el_snpaoffset：网络协议栈字段 el_snpaoffset（类型 int） */
	int	el_snpaoffset;		/* IP address contained in dst nsap */
	/* rtentry/el_rt：网络协议栈字段 rtentry（类型 struct）；网络协议栈字段 el_rt（类型 struct） */
	struct	rtentry *el_rt;		/* back pointer to parent route */
	/* eon_iphdr/el_ei：网络协议栈字段 eon_iphdr（类型 struct）；网络协议栈字段 el_ei（类型 struct） */
	struct	eon_iphdr el_ei;	/* precomputed portion of hdr */
	/* route/el_iproute：网络协议栈字段 route（类型 struct）；网络协议栈字段 el_iproute（类型 struct） */
	struct	route el_iproute;	/* if direct route cache IP info */
					/* if gateway, cache secondary route */
};
#define el_iphdr el_ei.ei_ip
#define el_eonhdr el_ei.ei_eh
