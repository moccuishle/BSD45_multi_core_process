/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * UDP kernel structures and variables.
 */
/* 作用：UDP over IP 合并首部 */
struct	udpiphdr {
	/* ipovly/ui_i：网络协议栈字段 ipovly（类型 struct）；网络协议栈字段 ui_i（类型 struct） */
	struct 	ipovly ui_i;		/* overlaid ip structure */
	/* udphdr/ui_u：网络协议栈字段 udphdr（类型 struct）；网络协议栈字段 ui_u（类型 struct） */
	struct	udphdr ui_u;		/* udp header */
};
#define	ui_next		ui_i.ih_next
#define	ui_prev		ui_i.ih_prev
#define	ui_x1		ui_i.ih_x1
#define	ui_pr		ui_i.ih_pr
#define	ui_len		ui_i.ih_len
#define	ui_src		ui_i.ih_src
#define	ui_dst		ui_i.ih_dst
#define	ui_sport	ui_u.uh_sport
#define	ui_dport	ui_u.uh_dport
#define	ui_ulen		ui_u.uh_ulen
#define	ui_sum		ui_u.uh_sum

/* 作用：UDP 统计 */
struct	udpstat {
				/* input statistics: */
	/* u_long/udps_ipackets：u：超长名称计数；网络协议栈字段 udps_ipackets（类型 u_long） */
	u_long	udps_ipackets;		/* total input packets */
	/* u_long/udps_hdrops：u：超长名称计数；网络协议栈字段 udps_hdrops（类型 u_long） */
	u_long	udps_hdrops;		/* packet shorter than header */
	/* u_long/udps_badsum：u：超长名称计数；网络协议栈字段 udps_badsum（类型 u_long） */
	u_long	udps_badsum;		/* checksum error */
	/* u_long/udps_badlen：u：超长名称计数；网络协议栈字段 udps_badlen（类型 u_long） */
	u_long	udps_badlen;		/* data length larger than packet */
	/* u_long/udps_noport：u：超长名称计数；网络协议栈字段 udps_noport（类型 u_long） */
	u_long	udps_noport;		/* no socket on port */
	/* u_long/udps_noportbcast：u：超长名称计数；网络协议栈字段 udps_noportbcast（类型 u_long） */
	u_long	udps_noportbcast;	/* of above, arrived as broadcast */
	/* u_long/udps_fullsock：u：超长名称计数；网络协议栈字段 udps_fullsock（类型 u_long） */
	u_long	udps_fullsock;		/* not delivered, input socket full */
	/* u_long/udpps_pcbcachemiss：u：超长名称计数；网络协议栈字段 udpps_pcbcachemiss（类型 u_long） */
	u_long	udpps_pcbcachemiss;	/* input packets missing pcb cache */
				/* output statistics: */
	/* u_long/udps_opackets：u：超长名称计数；网络协议栈字段 udps_opackets（类型 u_long） */
	u_long	udps_opackets;		/* total output packets */
};

/*
 * Names for UDP sysctl objects
 */
#define	UDPCTL_CHECKSUM		1	/* checksum UDP packets */
#define UDPCTL_MAXID		2

#define UDPCTL_NAMES { \
	{ 0, 0 }, \
	{ "checksum", CTLTYPE_INT }, \
}

#ifdef KERNEL
struct	inpcb udb;
struct	udpstat udpstat;

void	 udp_ctlinput __P((int, struct sockaddr *, struct ip *));
void	 udp_init __P((void));
void	 udp_input __P((struct mbuf *, int));
int	 udp_output __P((struct inpcb *,
	    struct mbuf *, struct mbuf *, struct mbuf *));
int	 udp_sysctl __P((int *, u_int, void *, size_t *, void *, size_t));
int	 udp_usrreq __P((struct socket *,
	    int, struct mbuf *, struct mbuf *, struct mbuf *));
#endif
