/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * Kernel resident routing tables.
 * 
 * The routing tables are initialized when interface addresses
 * are set by making entries for all directly connected interfaces.
 */

/*
 * A route consists of a destination address and a reference
 * to a routing entry.  These are often held by protocols
 * in their control blocks, e.g. inpcb.
 */
/* 作用：路由查找结果缓存（路由项） */
struct route {
	/* rtentry/ro_rt：网络协议栈字段 rtentry（类型 struct）；网络协议栈字段 ro_rt（类型 struct） */
	struct	rtentry *ro_rt;
	/* sockaddr/ro_dst：网络协议栈字段 sockaddr（类型 struct）；ro：目的地址 */
	struct	sockaddr ro_dst;
};

/*
 * These numbers are used by reliable protocols for determining
 * retransmission behavior and are included in the routing structure.
 */
/* 作用：路由度量值（RTT、窗口、MTU 等） */
struct rt_metrics {
	/* u_long/rmx_locks：u：超长名称计数；网络协议栈字段 rmx_locks（类型 u_long） */
	u_long	rmx_locks;	/* Kernel must leave these values alone */
	/* u_long/rmx_mtu：u：超长名称计数；网络协议栈字段 rmx_mtu（类型 u_long） */
	u_long	rmx_mtu;	/* MTU for this path */
	/* u_long/rmx_hopcount：u：超长名称计数；网络协议栈字段 rmx_hopcount（类型 u_long） */
	u_long	rmx_hopcount;	/* max hops expected */
	/* u_long/rmx_expire：u：超长名称计数；网络协议栈字段 rmx_expire（类型 u_long） */
	u_long	rmx_expire;	/* lifetime for route, e.g. redirect */
	/* u_long/rmx_recvpipe：u：超长名称计数；网络协议栈字段 rmx_recvpipe（类型 u_long） */
	u_long	rmx_recvpipe;	/* inbound delay-bandwith product */
	/* u_long/rmx_sendpipe：u：超长名称计数；网络协议栈字段 rmx_sendpipe（类型 u_long） */
	u_long	rmx_sendpipe;	/* outbound delay-bandwith product */
	/* u_long/rmx_ssthresh：u：超长名称计数；网络协议栈字段 rmx_ssthresh（类型 u_long） */
	u_long	rmx_ssthresh;	/* outbound gateway buffer limit */
	/* u_long/rmx_rtt：u：超长名称计数；网络协议栈字段 rmx_rtt（类型 u_long） */
	u_long	rmx_rtt;	/* estimated round trip time */
	/* u_long/rmx_rttvar：u：超长名称计数；网络协议栈字段 rmx_rttvar（类型 u_long） */
	u_long	rmx_rttvar;	/* estimated rtt variance */
	/* u_long/rmx_pksent：u：超长名称计数；网络协议栈字段 rmx_pksent（类型 u_long） */
	u_long	rmx_pksent;	/* packets sent using this route */
};

/*
 * rmx_rtt and rmx_rttvar are stored as microseconds;
 * RTTTOPRHZ(rtt) converts to a value suitable for use
 * by a protocol slowtimo counter.
 */
#define	RTM_RTTUNIT	1000000	/* units for rtt, rttvar, as units per sec */
#define	RTTTOPRHZ(r)	((r) / (RTM_RTTUNIT / PR_SLOWHZ))

/*
 * We distinguish between routes to hosts and routes to networks,
 * preferring the former if available.  For each route we infer
 * the interface to use from the gateway address supplied when
 * the route was entered.  Routes that forward packets through
 * gateways are marked so that the output routines know to address the
 * gateway rather than the ultimate destination.
 */
#ifndef RNF_NORMAL
#include <net/radix.h>
#endif
/* 作用：内核路由表条目 */
struct rtentry {
	/* radix_node/rt_nodes：网络协议栈字段 radix_node（类型 struct）；网络协议栈字段 rt_nodes（类型 struct） */
	struct	radix_node rt_nodes[2];	/* tree glue, and other values */
#define	rt_key(r)	((struct sockaddr *)((r)->rt_nodes->rn_key))
#define	rt_mask(r)	((struct sockaddr *)((r)->rt_nodes->rn_mask))
	struct	sockaddr *rt_gateway;	/* value */
	/* rt_flags：rt：标志位集合 */
	short	rt_flags;		/* up/down?, host/net */
	/* rt_refcnt：rt：引用计数 */
	short	rt_refcnt;		/* # held references */
	/* u_long/rt_use：u：超长名称计数；网络协议栈字段 rt_use（类型 u_long） */
	u_long	rt_use;			/* raw # packets forwarded */
	/* ifnet/rt_ifp：网络协议栈字段 ifnet（类型 struct）；rt：网络接口指针 */
	struct	ifnet *rt_ifp;		/* the answer: interface to use */
	/* ifaddr/rt_ifa：网络协议栈字段 ifaddr（类型 struct）；网络协议栈字段 rt_ifa（类型 struct） */
	struct	ifaddr *rt_ifa;		/* the answer: interface to use */
	/* sockaddr/rt_genmask：网络协议栈字段 sockaddr（类型 struct）；网络协议栈字段 rt_genmask（类型 struct） */
	struct	sockaddr *rt_genmask;	/* for generation of cloned routes */
	/* caddr_t/rt_llinfo：网络协议栈字段 caddr_t（类型 caddr_t）；网络协议栈字段 rt_llinfo（类型 caddr_t） */
	caddr_t	rt_llinfo;		/* pointer to link level info cache */
	/* rt_metrics/rt_rmx：网络协议栈字段 rt_metrics（类型 struct）；网络协议栈字段 rt_rmx（类型 struct） */
	struct	rt_metrics rt_rmx;	/* metrics used by rx'ing protocols */
	/* rtentry/rt_gwroute：网络协议栈字段 rtentry（类型 struct）；网络协议栈字段 rt_gwroute（类型 struct） */
	struct	rtentry *rt_gwroute;	/* implied entry for gatewayed routes */
};

/*
 * Following structure necessary for 4.3 compatibility;
 * We should eventually move it to a compat file.
 */
/* 作用：网络协议栈中使用的 ortentry 结构，字段含义见各成员注释 */
struct ortentry {
	/* u_long/rt_hash：u：超长名称计数；网络协议栈字段 rt_hash（类型 u_long） */
	u_long	rt_hash;		/* to speed lookups */
	/* sockaddr/rt_dst：网络协议栈字段 sockaddr（类型 struct）；rt：目的地址 */
	struct	sockaddr rt_dst;	/* key */
	/* sockaddr/rt_gateway：网络协议栈字段 sockaddr（类型 struct）；网络协议栈字段 rt_gateway（类型 struct） */
	struct	sockaddr rt_gateway;	/* value */
	/* rt_flags：rt：标志位集合 */
	short	rt_flags;		/* up/down?, host/net */
	/* rt_refcnt：rt：引用计数 */
	short	rt_refcnt;		/* # held references */
	/* u_long/rt_use：u：超长名称计数；网络协议栈字段 rt_use（类型 u_long） */
	u_long	rt_use;			/* raw # packets forwarded */
	/* ifnet/rt_ifp：网络协议栈字段 ifnet（类型 struct）；rt：网络接口指针 */
	struct	ifnet *rt_ifp;		/* the answer: interface to use */
};

#define	RTF_UP		0x1		/* route usable */
#define	RTF_GATEWAY	0x2		/* destination is a gateway */
#define	RTF_HOST	0x4		/* host entry (net otherwise) */
#define	RTF_REJECT	0x8		/* host or net unreachable */
#define	RTF_DYNAMIC	0x10		/* created dynamically (by redirect) */
#define	RTF_MODIFIED	0x20		/* modified dynamically (by redirect) */
#define RTF_DONE	0x40		/* message confirmed */
#define RTF_MASK	0x80		/* subnet mask present */
#define RTF_CLONING	0x100		/* generate new routes on use */
#define RTF_XRESOLVE	0x200		/* external daemon resolves name */
#define RTF_LLINFO	0x400		/* generated by ARP or ESIS */
#define RTF_STATIC	0x800		/* manually added */
#define RTF_BLACKHOLE	0x1000		/* just discard pkts (during updates) */
#define RTF_PROTO2	0x4000		/* protocol specific routing flag */
#define RTF_PROTO1	0x8000		/* protocol specific routing flag */


/*
 * Routing statistics.
 */
/* 作用：路由处理统计 */
struct	rtstat {
	/* rts_badredirect：网络协议栈字段 rts_badredirect（类型 short） */
	short	rts_badredirect;	/* bogus redirect calls */
	/* rts_dynamic：网络协议栈字段 rts_dynamic（类型 short） */
	short	rts_dynamic;		/* routes created by redirects */
	/* rts_newgateway：网络协议栈字段 rts_newgateway（类型 short） */
	short	rts_newgateway;		/* routes modified by redirects */
	/* rts_unreach：网络协议栈字段 rts_unreach（类型 short） */
	short	rts_unreach;		/* lookups which failed */
	/* rts_wildcard：网络协议栈字段 rts_wildcard（类型 short） */
	short	rts_wildcard;		/* lookups satisfied by a wildcard */
};
/*
 * Structures for routing messages.
 */
/* 作用：路由消息头，用于内核与用户态交换路由信息 */
struct rt_msghdr {
	/* u_short/rtm_msglen：网络协议栈字段 u_short（类型 u_short）；网络协议栈字段 rtm_msglen（类型 u_short） */
	u_short	rtm_msglen;	/* to skip over non-understood messages */
	/* u_char/rtm_version：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 rtm_version（类型 u_char） */
	u_char	rtm_version;	/* future binary compatibility */
	/* u_char/rtm_type：网络协议栈字段 u_char（类型 u_char）；rtm：类型 */
	u_char	rtm_type;	/* message type */
	/* u_short/rtm_index：网络协议栈字段 u_short（类型 u_short）；rtm：索引 */
	u_short	rtm_index;	/* index for associated ifp */
	/* rtm_flags：rtm：标志位集合 */
	int	rtm_flags;	/* flags, incl. kern & message, e.g. DONE */
	/* rtm_addrs：网络协议栈字段 rtm_addrs（类型 int） */
	int	rtm_addrs;	/* bitmask identifying sockaddrs in msg */
	/* pid_t/rtm_pid：进程 ID：t；rtm：进程 ID */
	pid_t	rtm_pid;	/* identify sender */
	/* rtm_seq：rtm：序号 */
	int	rtm_seq;	/* for sender to identify action */
	/* rtm_errno：网络协议栈字段 rtm_errno（类型 int） */
	int	rtm_errno;	/* why failed */
	/* rtm_use：网络协议栈字段 rtm_use（类型 int） */
	int	rtm_use;	/* from rtentry */
	/* u_long/rtm_inits：u：超长名称计数；网络协议栈字段 rtm_inits（类型 u_long） */
	u_long	rtm_inits;	/* which metrics we are initializing */
	/* rt_metrics/rtm_rmx：网络协议栈字段 rt_metrics（类型 struct）；网络协议栈字段 rtm_rmx（类型 struct） */
	struct	rt_metrics rtm_rmx; /* metrics themselves */
};

#define RTM_VERSION	3	/* Up the ante and ignore older versions */

#define RTM_ADD		0x1	/* Add Route */
#define RTM_DELETE	0x2	/* Delete Route */
#define RTM_CHANGE	0x3	/* Change Metrics or flags */
#define RTM_GET		0x4	/* Report Metrics */
#define RTM_LOSING	0x5	/* Kernel Suspects Partitioning */
#define RTM_REDIRECT	0x6	/* Told to use different route */
#define RTM_MISS	0x7	/* Lookup failed on this address */
#define RTM_LOCK	0x8	/* fix specified metrics */
#define RTM_OLDADD	0x9	/* caused by SIOCADDRT */
#define RTM_OLDDEL	0xa	/* caused by SIOCDELRT */
#define RTM_RESOLVE	0xb	/* req to resolve dst to LL addr */
#define RTM_NEWADDR	0xc	/* address being added to iface */
#define RTM_DELADDR	0xd	/* address being removed from iface */
#define RTM_IFINFO	0xe	/* iface going up/down etc. */

#define RTV_MTU		0x1	/* init or lock _mtu */
#define RTV_HOPCOUNT	0x2	/* init or lock _hopcount */
#define RTV_EXPIRE	0x4	/* init or lock _hopcount */
#define RTV_RPIPE	0x8	/* init or lock _recvpipe */
#define RTV_SPIPE	0x10	/* init or lock _sendpipe */
#define RTV_SSTHRESH	0x20	/* init or lock _ssthresh */
#define RTV_RTT		0x40	/* init or lock _rtt */
#define RTV_RTTVAR	0x80	/* init or lock _rttvar */

/*
 * Bitmask values for rtm_addr.
 */
#define RTA_DST		0x1	/* destination sockaddr present */
#define RTA_GATEWAY	0x2	/* gateway sockaddr present */
#define RTA_NETMASK	0x4	/* netmask sockaddr present */
#define RTA_GENMASK	0x8	/* cloning mask sockaddr present */
#define RTA_IFP		0x10	/* interface name sockaddr present */
#define RTA_IFA		0x20	/* interface addr sockaddr present */
#define RTA_AUTHOR	0x40	/* sockaddr for author of redirect */
#define RTA_BRD		0x80	/* for NEWADDR, broadcast or p-p dest addr */

/*
 * Index offsets for sockaddr array for alternate internal encoding.
 */
#define RTAX_DST	0	/* destination sockaddr present */
#define RTAX_GATEWAY	1	/* gateway sockaddr present */
#define RTAX_NETMASK	2	/* netmask sockaddr present */
#define RTAX_GENMASK	3	/* cloning mask sockaddr present */
#define RTAX_IFP	4	/* interface name sockaddr present */
#define RTAX_IFA	5	/* interface addr sockaddr present */
#define RTAX_AUTHOR	6	/* sockaddr for author of redirect */
#define RTAX_BRD	7	/* for NEWADDR, broadcast or p-p dest addr */
#define RTAX_MAX	8	/* size of array to allocate */

/* 作用：路由消息中的地址集合（按 sockaddr 索引） */
struct rt_addrinfo {
	/* rti_addrs：网络协议栈字段 rti_addrs（类型 int） */
	int	rti_addrs;
	/* sockaddr/rti_info/RTAX_MAX：网络协议栈字段 sockaddr（类型 struct）；网络协议栈字段 rti_info（类型 struct）；网络协议栈字段 RTAX_MAX（类型 struct） */
	struct	sockaddr *rti_info[RTAX_MAX];
};

/* 作用：路由套接字控制块 */
struct route_cb {
	/* ip_count：IP 协议：计数 */
	int	ip_count;
	/* ns_count：名称服务：计数 */
	int	ns_count;
	/* iso_count：iso：计数 */
	int	iso_count;
	/* any_count：any：计数 */
	int	any_count;
};

#ifdef KERNEL
#define	RTFREE(rt) \
	if ((rt)->rt_refcnt <= 1) \
		rtfree(rt); \
	else \
		(rt)->rt_refcnt--;

struct	route_cb route_cb;
struct	rtstat	rtstat;
struct	radix_node_head *rt_tables[AF_MAX+1];

struct socket;

void	 route_init __P((void));
int	 route_output __P((struct mbuf *, struct socket *));
int	 route_usrreq __P((struct socket *,
	    int, struct mbuf *, struct mbuf *, struct mbuf *));
void	 rt_ifmsg __P((struct ifnet *));
void	 rt_maskedcopy __P((struct sockaddr *,
	    struct sockaddr *, struct sockaddr *));
void	 rt_missmsg __P((int, struct rt_addrinfo *, int, int));
void	 rt_newaddrmsg __P((int, struct ifaddr *, int, struct rtentry *));
int	 rt_setgate __P((struct rtentry *,
	    struct sockaddr *, struct sockaddr *));
void	 rt_setmetrics __P((u_long, struct rt_metrics *, struct rt_metrics *));
void	 rtable_init __P((void **));
void	 rtalloc __P((struct route *));
struct rtentry *
	 rtalloc1 __P((struct sockaddr *, int));
void	 rtfree __P((struct rtentry *));
int	 rtinit __P((struct ifaddr *, int, int));
int	 rtioctl __P((u_long, caddr_t, struct process *));
int	 rtredirect __P((struct sockaddr *, struct sockaddr *,
	    struct sockaddr *, int, struct sockaddr *, struct rtentry **));
int	 rtrequest __P((int, struct sockaddr *,
	    struct sockaddr *, struct sockaddr *, int, struct rtentry **));
#endif
