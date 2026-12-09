/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * Overlay for ip header used by other protocols (tcp, udp).
 */
/* 作用：IP 首部覆盖层（协议内部复用字段） */
struct ipovly {
	/* caddr_t/ih_next/ih_prev：网络协议栈字段 caddr_t（类型 caddr_t）；ih：指向下一个节点；ih：指向前一个节点 */
	caddr_t	ih_next, ih_prev;	/* for protocol sequence q's */
	/* u_char/ih_x1：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 ih_x1（类型 u_char） */
	u_char	ih_x1;			/* (unused) */
	/* u_char/ih_pr：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 ih_pr（类型 u_char） */
	u_char	ih_pr;			/* protocol */
	/* ih_len：ih：数据长度（字节） */
	short	ih_len;			/* protocol length */
	/* in_addr/ih_src：in：地址；ih：源地址 */
	struct	in_addr ih_src;		/* source internet address */
	/* in_addr/ih_dst：in：地址；ih：目的地址 */
	struct	in_addr ih_dst;		/* destination internet address */
};

/*
 * Ip reassembly queue structure.  Each fragment
 * being reassembled is attached to one of these structures.
 * They are timed out after ipq_ttl drops to 0, and may also
 * be reclaimed if memory becomes tight.
 */
/* 作用：IP 分片重组队列 */
struct ipq {
	/* ipq/next/prev：网络协议栈字段 ipq（类型 struct）；指向下一个节点；指向前一个节点 */
	struct	ipq *next,*prev;	/* to other reass headers */
	/* u_char/ipq_ttl：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 ipq_ttl（类型 u_char） */
	u_char	ipq_ttl;		/* time for reass q to live */
	/* u_char/ipq_p：网络协议栈字段 u_char（类型 u_char）；ipq：指针 */
	u_char	ipq_p;			/* protocol of this fragment */
	/* u_short/ipq_id：网络协议栈字段 u_short（类型 u_short）；ipq：标识符 */
	u_short	ipq_id;			/* sequence id for reassembly */
	/* ipasfrag/ipq_next/ipq_prev：网络协议栈字段 ipasfrag（类型 struct）；ipq：指向下一个节点；ipq：指向前一个节点 */
	struct	ipasfrag *ipq_next,*ipq_prev;
					/* to ip headers of fragments */
	/* in_addr/ipq_src/ipq_dst：in：地址；ipq：源地址；ipq：目的地址 */
	struct	in_addr ipq_src,ipq_dst;
};

/*
 * Ip header, when holding a fragment.
 *
 * Note: ipf_next must be at same offset as ipq_next above
 */
/* 作用：IP 分片重组片段 */
struct	ipasfrag {
#if BYTE_ORDER == LITTLE_ENDIAN 
	u_char	ip_hl:4,
		ip_v:4;
#endif
#if BYTE_ORDER == BIG_ENDIAN 
	u_char	ip_v:4,
		ip_hl:4;
#endif
	u_char	ipf_mff;		/* XXX overlays ip_tos: use low bit
					 * to avoid destroying tos;
					 * copied from (ip_off&IP_MF) */
	/* ip_len：IP 协议：数据长度（字节） */
	short	ip_len;
	/* u_short/ip_id：网络协议栈字段 u_short（类型 u_short）；IP 协议：标识符 */
	u_short	ip_id;
	/* ip_off：IP 协议：偏移量 */
	short	ip_off;
	/* u_char/ip_ttl：网络协议栈字段 u_char（类型 u_char）；IP 协议：ttl */
	u_char	ip_ttl;
	/* u_char/ip_p：网络协议栈字段 u_char（类型 u_char）；IP 协议：指针 */
	u_char	ip_p;
	/* u_short/ip_sum：网络协议栈字段 u_short（类型 u_short）；IP 协议：sum */
	u_short	ip_sum;
	/* ipasfrag/ipf_next：网络协议栈字段 ipasfrag（类型 struct）；ipf：指向下一个节点 */
	struct	ipasfrag *ipf_next;	/* next fragment */
	/* ipasfrag/ipf_prev：网络协议栈字段 ipasfrag（类型 struct）；ipf：指向前一个节点 */
	struct	ipasfrag *ipf_prev;	/* previous fragment */
};

/*
 * Structure stored in mbuf in inpcb.ip_options
 * and passed to ip_output when ip options are in use.
 * The actual length of the options (including ipopt_dst)
 * is in m_len.
 */
#define MAX_IPOPTLEN	40

/* 作用：IP 选项缓存 */
struct ipoption {
	/* in_addr/ipopt_dst：in：地址；ipopt：目的地址 */
	struct	in_addr ipopt_dst;	/* first-hop dst if source routed */
	/* ipopt_list/MAX_IPOPTLEN：ipopt：链表；网络协议栈字段 MAX_IPOPTLEN（类型 char） */
	char	ipopt_list[MAX_IPOPTLEN];	/* options proper */
};

/*
 * Structure attached to inpcb.ip_moptions and
 * passed to ip_output when IP multicast options are in use.
 */
/* 作用：套接字级 IP 组播选项 */
struct ip_moptions {
	/* ifnet/imo_multicast_ifp：网络协议栈字段 ifnet（类型 struct）；imo：multicast：网络接口指针 */
	struct	ifnet *imo_multicast_ifp; /* ifp for outgoing multicasts */
	/* u_char/imo_multicast_ttl：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 imo_multicast_ttl（类型 u_char） */
	u_char	imo_multicast_ttl;	/* TTL for outgoing multicasts */
	/* u_char/imo_multicast_loop：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 imo_multicast_loop（类型 u_char） */
	u_char	imo_multicast_loop;	/* 1 => hear sends if a member */
	/* u_short/imo_num_memberships：网络协议栈字段 u_short（类型 u_short）；imo：数量：memberships */
	u_short	imo_num_memberships;	/* no. memberships this socket */
	/* in_multi/imo_membership/IP_MAX_MEMBERSHIPS：网络协议栈字段 in_multi（类型 struct）；网络协议栈字段 imo_membership（类型 struct）；网络协议栈字段 IP_MAX_MEMBERSHIPS（类型 struct） */
	struct	in_multi *imo_membership[IP_MAX_MEMBERSHIPS];
};

/* 作用：IP 协议统计 */
struct	ipstat {
	/* u_long/ips_total：u：超长名称计数；网络协议栈字段 ips_total（类型 u_long） */
	u_long	ips_total;		/* total packets received */
	/* u_long/ips_badsum：u：超长名称计数；网络协议栈字段 ips_badsum（类型 u_long） */
	u_long	ips_badsum;		/* checksum bad */
	/* u_long/ips_tooshort：u：超长名称计数；网络协议栈字段 ips_tooshort（类型 u_long） */
	u_long	ips_tooshort;		/* packet too short */
	/* u_long/ips_toosmall：u：超长名称计数；网络协议栈字段 ips_toosmall（类型 u_long） */
	u_long	ips_toosmall;		/* not enough data */
	/* u_long/ips_badhlen：u：超长名称计数；网络协议栈字段 ips_badhlen（类型 u_long） */
	u_long	ips_badhlen;		/* ip header length < data size */
	/* u_long/ips_badlen：u：超长名称计数；网络协议栈字段 ips_badlen（类型 u_long） */
	u_long	ips_badlen;		/* ip length < ip header length */
	/* u_long/ips_fragments：u：超长名称计数；网络协议栈字段 ips_fragments（类型 u_long） */
	u_long	ips_fragments;		/* fragments received */
	/* u_long/ips_fragdropped：u：超长名称计数；网络协议栈字段 ips_fragdropped（类型 u_long） */
	u_long	ips_fragdropped;	/* frags dropped (dups, out of space) */
	/* u_long/ips_fragtimeout：u：超长名称计数；网络协议栈字段 ips_fragtimeout（类型 u_long） */
	u_long	ips_fragtimeout;	/* fragments timed out */
	/* u_long/ips_forward：u：超长名称计数；网络协议栈字段 ips_forward（类型 u_long） */
	u_long	ips_forward;		/* packets forwarded */
	/* u_long/ips_cantforward：u：超长名称计数；网络协议栈字段 ips_cantforward（类型 u_long） */
	u_long	ips_cantforward;	/* packets rcvd for unreachable dest */
	/* u_long/ips_redirectsent：u：超长名称计数；网络协议栈字段 ips_redirectsent（类型 u_long） */
	u_long	ips_redirectsent;	/* packets forwarded on same net */
	/* u_long/ips_noproto：u：超长名称计数；网络协议栈字段 ips_noproto（类型 u_long） */
	u_long	ips_noproto;		/* unknown or unsupported protocol */
	/* u_long/ips_delivered：u：超长名称计数；网络协议栈字段 ips_delivered（类型 u_long） */
	u_long	ips_delivered;		/* datagrams delivered to upper level*/
	/* u_long/ips_localout：u：超长名称计数；网络协议栈字段 ips_localout（类型 u_long） */
	u_long	ips_localout;		/* total ip packets generated here */
	/* u_long/ips_odropped：u：超长名称计数；网络协议栈字段 ips_odropped（类型 u_long） */
	u_long	ips_odropped;		/* lost packets due to nobufs, etc. */
	/* u_long/ips_reassembled：u：超长名称计数；网络协议栈字段 ips_reassembled（类型 u_long） */
	u_long	ips_reassembled;	/* total packets reassembled ok */
	/* u_long/ips_fragmented：u：超长名称计数；网络协议栈字段 ips_fragmented（类型 u_long） */
	u_long	ips_fragmented;		/* datagrams sucessfully fragmented */
	/* u_long/ips_ofragments：u：超长名称计数；网络协议栈字段 ips_ofragments（类型 u_long） */
	u_long	ips_ofragments;		/* output fragments created */
	/* u_long/ips_cantfrag：u：超长名称计数；网络协议栈字段 ips_cantfrag（类型 u_long） */
	u_long	ips_cantfrag;		/* don't fragment flag was set, etc. */
	/* u_long/ips_badoptions：u：超长名称计数；网络协议栈字段 ips_badoptions（类型 u_long） */
	u_long	ips_badoptions;		/* error in option processing */
	/* u_long/ips_noroute：u：超长名称计数；网络协议栈字段 ips_noroute（类型 u_long） */
	u_long	ips_noroute;		/* packets discarded due to no route */
	/* u_long/ips_badvers：u：超长名称计数；网络协议栈字段 ips_badvers（类型 u_long） */
	u_long	ips_badvers;		/* ip version != 4 */
	/* u_long/ips_rawout：u：超长名称计数；网络协议栈字段 ips_rawout（类型 u_long） */
	u_long	ips_rawout;		/* total raw ip packets generated */
};

#ifdef KERNEL
/* flags passed to ip_output as last parameter */
#define	IP_FORWARDING		0x1		/* most of ip header exists */
#define	IP_RAWOUTPUT		0x2		/* raw ip header exists */
#define	IP_ROUTETOIF		SO_DONTROUTE	/* bypass routing tables */
#define	IP_ALLOWBROADCAST	SO_BROADCAST	/* can send broadcast packets */

struct	ipstat	ipstat;
struct	ipq	ipq;			/* ip reass. queue */
u_short	ip_id;				/* ip packet ctr, for ids */
int	ip_defttl;			/* default IP ttl */

int	 in_control __P((struct socket *, u_long, caddr_t, struct ifnet *));
int	 ip_ctloutput __P((int, struct socket *, int, int, struct mbuf **));
void	 ip_deq __P((struct ipasfrag *));
int	 ip_dooptions __P((struct mbuf *));
void	 ip_drain __P((void));
void	 ip_enq __P((struct ipasfrag *, struct ipasfrag *));
void	 ip_forward __P((struct mbuf *, int));
void	 ip_freef __P((struct ipq *));
void	 ip_freemoptions __P((struct ip_moptions *));
int	 ip_getmoptions __P((int, struct ip_moptions *, struct mbuf **));
void	 ip_init __P((void));
int	 ip_mforward __P((struct mbuf *, struct ifnet *));
int	 ip_optcopy __P((struct ip *, struct ip *));
int	 ip_output __P((struct mbuf *,
	    struct mbuf *, struct route *, int, struct ip_moptions *));
int	 ip_pcbopts __P((struct mbuf **, struct mbuf *));
struct ip *
	 ip_reass __P((struct ipasfrag *, struct ipq *));
struct in_ifaddr *
	 ip_rtaddr __P((struct in_addr));
int	 ip_setmoptions __P((int, struct ip_moptions **, struct mbuf *));
void	 ip_slowtimo __P((void));
struct mbuf *
	 ip_srcroute __P((void));
void	 ip_stripoptions __P((struct mbuf *, struct mbuf *));
int	 ip_sysctl __P((int *, u_int, void *, size_t *, void *, size_t));
void	 ipintr __P((void));
int	 rip_ctloutput __P((int, struct socket *, int, int, struct mbuf **));
void	 rip_init __P((void));
void	 rip_input __P((struct mbuf *));
int	 rip_output __P((struct mbuf *, struct socket *, u_long));
int	 rip_usrreq __P((struct socket *,
	    int, struct mbuf *, struct mbuf *, struct mbuf *));
#endif
