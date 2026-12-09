/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * Structure of a 10Mb/s Ethernet header.
 */
/* 作用：以太网帧首部 */
struct	ether_header {
	/* u_char/ether_dhost：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 ether_dhost（类型 u_char） */
	u_char	ether_dhost[6];
	/* u_char/ether_shost：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 ether_shost（类型 u_char） */
	u_char	ether_shost[6];
	/* u_short/ether_type：网络协议栈字段 u_short（类型 u_short）；ether：类型 */
	u_short	ether_type;
};

#define	ETHERTYPE_PUP		0x0200	/* PUP protocol */
#define	ETHERTYPE_IP		0x0800	/* IP protocol */
#define ETHERTYPE_ARP		0x0806	/* Addr. resolution protocol */
#define ETHERTYPE_REVARP	0x8035	/* reverse Addr. resolution protocol */

/*
 * The ETHERTYPE_NTRAILER packet types starting at ETHERTYPE_TRAIL have
 * (type-ETHERTYPE_TRAIL)*512 bytes of data followed
 * by an ETHER type (as given above) and then the (variable-length) header.
 */
#define	ETHERTYPE_TRAIL		0x1000		/* Trailer packet */
#define	ETHERTYPE_NTRAILER	16

#define	ETHERMTU	1500
#define	ETHERMIN	(60-14)

#ifdef KERNEL
/*
 * Macro to map an IP multicast address to an Ethernet multicast address.
 * The high-order 25 bits of the Ethernet address are statically assigned,
 * and the low-order 23 bits are taken from the low end of the IP address.
 */
#define ETHER_MAP_IP_MULTICAST(ipaddr, enaddr) \
	/* struct in_addr *ipaddr; */ \
	/* u_char enaddr[6];	   */ \
{ \
	(enaddr)[0] = 0x01; \
	(enaddr)[1] = 0x00; \
	(enaddr)[2] = 0x5e; \
	(enaddr)[3] = ((u_char *)ipaddr)[1] & 0x7f; \
	(enaddr)[4] = ((u_char *)ipaddr)[2]; \
	(enaddr)[5] = ((u_char *)ipaddr)[3]; \
}
#endif

/*
 * Ethernet Address Resolution Protocol.
 *
 * See RFC 826 for protocol description.  Structure below is adapted
 * to resolving internet addresses.  Field names used correspond to 
 * RFC 826.
 */
/* 作用：以太网 ARP 报文 */
struct	ether_arp {
	/* arphdr/ea_hdr：网络协议栈字段 arphdr（类型 struct）；网络协议栈字段 ea_hdr（类型 struct） */
	struct	arphdr ea_hdr;	/* fixed-size header */
	/* u_char/arp_sha：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 arp_sha（类型 u_char） */
	u_char	arp_sha[6];	/* sender hardware address */
	/* u_char/arp_spa：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 arp_spa（类型 u_char） */
	u_char	arp_spa[4];	/* sender protocol address */
	/* u_char/arp_tha：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 arp_tha（类型 u_char） */
	u_char	arp_tha[6];	/* target hardware address */
	/* u_char/arp_tpa：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 arp_tpa（类型 u_char） */
	u_char	arp_tpa[4];	/* target protocol address */
};
#define	arp_hrd	ea_hdr.ar_hrd
#define	arp_pro	ea_hdr.ar_pro
#define	arp_hln	ea_hdr.ar_hln
#define	arp_pln	ea_hdr.ar_pln
#define	arp_op	ea_hdr.ar_op


/*
 * Structure shared between the ethernet driver modules and
 * the address resolution code.  For example, each ec_softc or il_softc
 * begins with this structure.
 */
/* 作用：以太网接口公共结构（含接口与硬件地址） */
struct	arpcom {
	/* ifnet/ac_if：网络协议栈字段 ifnet（类型 struct）；浮点累加器控制字：网络接口 */
	struct 	ifnet ac_if;		/* network-visible interface */
	/* u_char/ac_enaddr：网络协议栈字段 u_char（类型 u_char）；浮点累加器控制字：enaddr */
	u_char	ac_enaddr[6];		/* ethernet hardware address */
	/* in_addr/ac_ipaddr：in：地址；浮点累加器控制字：ipaddr */
	struct	in_addr ac_ipaddr;	/* copy of ip address- XXX */
	/* ether_multi/ac_multiaddrs：网络协议栈字段 ether_multi（类型 struct）；浮点累加器控制字：multiaddrs */
	struct	ether_multi *ac_multiaddrs; /* list of ether multicast addrs */
	/* ac_multicnt：浮点累加器控制字：multicnt */
	int	ac_multicnt;		/* length of ac_multiaddrs list */	
};

/* 作用：ARP 地址解析表项 */
struct llinfo_arp {				
	/* llinfo_arp/la_next：网络协议栈字段 llinfo_arp（类型 struct）；la：指向下一个节点 */
	struct	llinfo_arp *la_next;
	/* llinfo_arp/la_prev：网络协议栈字段 llinfo_arp（类型 struct）；la：指向前一个节点 */
	struct	llinfo_arp *la_prev;
	/* rtentry/la_rt：网络协议栈字段 rtentry（类型 struct）；网络协议栈字段 la_rt（类型 struct） */
	struct	rtentry *la_rt;
	/* mbuf/la_hold：网络协议栈字段 mbuf（类型 struct）；网络协议栈字段 la_hold（类型 struct） */
	struct	mbuf *la_hold;		/* last packet until resolved/timeout */
	/* la_asked：网络协议栈字段 la_asked（类型 long） */
	long	la_asked;		/* last time we QUERIED for this addr */
#define la_timer la_rt->rt_rmx.rmx_expire /* deletion time in seconds */
};

/* 作用：ARP 使用的增强 sockaddr_in */
struct sockaddr_inarp {
	/* u_char/sin_len：网络协议栈字段 u_char（类型 u_char）；sin：数据长度（字节） */
	u_char	sin_len;
	/* u_char/sin_family：网络协议栈字段 u_char（类型 u_char）；sin：地址族 */
	u_char	sin_family;
	/* u_short/sin_port：网络协议栈字段 u_short（类型 u_short）；sin：端口号 */
	u_short sin_port;
	/* in_addr/sin_addr：in：地址；sin：地址 */
	struct	in_addr sin_addr;
	/* in_addr/sin_srcaddr：in：地址；sin：源地址 */
	struct	in_addr sin_srcaddr;
	/* u_short/sin_tos：网络协议栈字段 u_short（类型 u_short）；网络协议栈字段 sin_tos（类型 u_short） */
	u_short	sin_tos;
	/* u_short/sin_other：网络协议栈字段 u_short（类型 u_short）；网络协议栈字段 sin_other（类型 u_short） */
	u_short	sin_other;
#define SIN_PROXY 1
};
/*
 * IP and ethernet specific routing flags
 */
#define	RTF_USETRAILERS	RTF_PROTO1	/* use trailers */
#define RTF_ANNOUNCE	RTF_PROTO2	/* announce new arp entry */

#ifdef	KERNEL
u_char	etherbroadcastaddr[6];
u_char	ether_ipmulticast_min[6];
u_char	ether_ipmulticast_max[6];
struct	ifqueue arpintrq;

struct	llinfo_arp llinfo_arp;		/* head of the llinfo queue */

void	arp_rtrequest __P((int, struct rtentry *, struct sockaddr *));
void	arpintr __P((void));
int	arpresolve __P((struct arpcom *,
	    struct rtentry *, struct mbuf *, struct sockaddr *, u_char *));
void	arpwhohas __P((struct arpcom *, struct in_addr *));

int	ether_addmulti __P((struct ifreq *, struct arpcom *));
int	ether_delmulti __P((struct ifreq *, struct arpcom *));

/*
 * Ethernet multicast address structure.  There is one of these for each
 * multicast address or range of multicast addresses that we are supposed
 * to listen to on a particular interface.  They are kept in a linked list,
 * rooted in the interface's arpcom structure.  (This really has nothing to
 * do with ARP, or with the Internet address family, but this appears to be
 * the minimally-disrupting place to put it.)
 */
/* 作用：网络协议栈中使用的 ether_multi 结构，字段含义见各成员注释 */
struct ether_multi {
	/* u_char/enm_addrlo：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 enm_addrlo（类型 u_char） */
	u_char	enm_addrlo[6];		/* low  or only address of range */
	/* u_char/enm_addrhi：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 enm_addrhi（类型 u_char） */
	u_char	enm_addrhi[6];		/* high or only address of range */
	/* arpcom/enm_ac：网络协议栈字段 arpcom（类型 struct）；enm：浮点累加器控制字 */
	struct	arpcom *enm_ac;		/* back pointer to arpcom */
	/* u_int/enm_refcount：网络协议栈字段 u_int（类型 u_int）；网络协议栈字段 enm_refcount（类型 u_int） */
	u_int	enm_refcount;		/* no. claims to this addr/range */
	/* ether_multi/enm_next：网络协议栈字段 ether_multi（类型 struct）；enm：指向下一个节点 */
	struct	ether_multi *enm_next;	/* ptr to next ether_multi */
};

/*
 * Structure used by macros below to remember position when stepping through
 * all of the ether_multi records.
 */
/* 作用：网络协议栈中使用的 ether_multistep 结构，字段含义见各成员注释 */
struct ether_multistep {
	/* ether_multi/e_enm：网络协议栈字段 ether_multi（类型 struct）；a.out 头：enm */
	struct ether_multi  *e_enm;
};

/*
 * Macro for looking up the ether_multi record for a given range of Ethernet
 * multicast addresses connected to a given arpcom structure.  If no matching
 * record is found, "enm" returns NULL.
 */
#define ETHER_LOOKUP_MULTI(addrlo, addrhi, ac, enm) \
	/* u_char addrlo[6]; */ \
	/* u_char addrhi[6]; */ \
	/* struct arpcom *ac; */ \
	/* struct ether_multi *enm; */ \
{ \
	for ((enm) = (ac)->ac_multiaddrs; \
	    (enm) != NULL && \
	    (bcmp((enm)->enm_addrlo, (addrlo), 6) != 0 || \
	     bcmp((enm)->enm_addrhi, (addrhi), 6) != 0); \
		(enm) = (enm)->enm_next); \
}

/*
 * Macro to step through all of the ether_multi records, one at a time.
 * The current position is remembered in "step", which the caller must
 * provide.  ETHER_FIRST_MULTI(), below, must be called to initialize "step"
 * and get the first record.  Both macros return a NULL "enm" when there
 * are no remaining records.
 */
#define ETHER_NEXT_MULTI(step, enm) \
	/* struct ether_multistep step; */  \
	/* struct ether_multi *enm; */  \
{ \
	if (((enm) = (step).e_enm) != NULL) \
		(step).e_enm = (enm)->enm_next; \
}

#define ETHER_FIRST_MULTI(step, ac, enm) \
	/* struct ether_multistep step; */ \
	/* struct arpcom *ac; */ \
	/* struct ether_multi *enm; */ \
{ \
	(step).e_enm = (ac)->ac_multiaddrs; \
	ETHER_NEXT_MULTI((step), (enm)); \
}

#endif
