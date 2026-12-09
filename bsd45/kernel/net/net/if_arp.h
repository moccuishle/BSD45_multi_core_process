/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * Address Resolution Protocol.
 *
 * See RFC 826 for protocol description.  ARP packets are variable
 * in size; the arphdr structure defines the fixed-length portion.
 * Protocol type values are the same as those for 10 Mb/s Ethernet.
 * It is followed by the variable-sized fields ar_sha, arp_spa,
 * arp_tha and arp_tpa in that order, according to the lengths
 * specified.  Field names used correspond to RFC 826.
 */
/* 作用：网络协议栈中使用的 arphdr 结构，字段含义见各成员注释 */
struct	arphdr {
	/* u_short/ar_hrd：网络协议栈字段 u_short（类型 u_short）；网络协议栈字段 ar_hrd（类型 u_short） */
	u_short	ar_hrd;		/* format of hardware address */
#define ARPHRD_ETHER 	1	/* ethernet hardware format */
#define ARPHRD_FRELAY 	15	/* frame relay hardware format */
	u_short	ar_pro;		/* format of protocol address */
	/* u_char/ar_hln：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 ar_hln（类型 u_char） */
	u_char	ar_hln;		/* length of hardware address */
	/* u_char/ar_pln：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 ar_pln（类型 u_char） */
	u_char	ar_pln;		/* length of protocol address */
	/* u_short/ar_op：网络协议栈字段 u_short（类型 u_short）；ar：操作码 */
	u_short	ar_op;		/* one of: */
#define	ARPOP_REQUEST	1	/* request to resolve address */
#define	ARPOP_REPLY	2	/* response to previous request */
#define	ARPOP_REVREQUEST 3	/* request protocol address given hardware */
#define	ARPOP_REVREPLY	4	/* response giving protocol address */
#define ARPOP_INVREQUEST 8 	/* request to identify peer */
#define ARPOP_INVREPLY	9	/* response identifying peer */
/*
 * The remaining fields are variable in size,
 * according to the sizes above.
 */
#ifdef COMMENT_ONLY
	u_char	ar_sha[];	/* sender hardware address */
	/* u_char/ar_spa：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 ar_spa（类型 u_char） */
	u_char	ar_spa[];	/* sender protocol address */
	/* u_char/ar_tha：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 ar_tha（类型 u_char） */
	u_char	ar_tha[];	/* target hardware address */
	/* u_char/ar_tpa：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 ar_tpa（类型 u_char） */
	u_char	ar_tpa[];	/* target protocol address */
#endif
};

/*
 * ARP ioctl request
 */
/* 作用：网络协议栈中使用的 arpreq 结构，字段含义见各成员注释 */
struct arpreq {
	/* sockaddr/arp_pa：网络协议栈字段 sockaddr（类型 struct）；网络协议栈字段 arp_pa（类型 struct） */
	struct	sockaddr arp_pa;		/* protocol address */
	/* sockaddr/arp_ha：网络协议栈字段 sockaddr（类型 struct）；网络协议栈字段 arp_ha（类型 struct） */
	struct	sockaddr arp_ha;		/* hardware address */
	/* arp_flags：arp：标志位集合 */
	int	arp_flags;			/* flags */
};
/*  arp_flags and at_flags field values */
#define	ATF_INUSE	0x01	/* entry in use */
#define ATF_COM		0x02	/* completed entry (enaddr valid) */
#define	ATF_PERM	0x04	/* permanent entry */
#define	ATF_PUBL	0x08	/* publish entry (respond for other host) */
#define	ATF_USETRAILERS	0x10	/* has requested trailers */
