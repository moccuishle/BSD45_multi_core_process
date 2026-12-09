/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * Common structure pcb for internet protocol implementation.
 * Here are stored pointers to local and foreign host table
 * entries, local and foreign socket numbers, and pointers
 * up (to a socket structure) and down (to a protocol-specific)
 * control block.
 */
/* 作用：Internet 协议控制块，保存 IP/端口对与套接字关联 */
struct inpcb {
	/* inpcb/inp_next/inp_prev：网络协议栈字段 inpcb（类型 struct）；inp：指向下一个节点；inp：指向前一个节点 */
	struct	inpcb *inp_next,*inp_prev;
					/* pointers to other pcb's */
	/* inpcb/inp_head：网络协议栈字段 inpcb（类型 struct）；inp：链表头 */
	struct	inpcb *inp_head;	/* pointer back to chain of inpcb's
					   for this protocol */
	/* in_addr/inp_faddr：in：地址；网络协议栈字段 inp_faddr（类型 struct） */
	struct	in_addr inp_faddr;	/* foreign host table entry */
	/* u_short/inp_fport：网络协议栈字段 u_short（类型 u_short）；网络协议栈字段 inp_fport（类型 u_short） */
	u_short	inp_fport;		/* foreign port */
	/* in_addr/inp_laddr：in：地址；网络协议栈字段 inp_laddr（类型 struct） */
	struct	in_addr inp_laddr;	/* local host table entry */
	/* u_short/inp_lport：网络协议栈字段 u_short（类型 u_short）；网络协议栈字段 inp_lport（类型 u_short） */
	u_short	inp_lport;		/* local port */
	/* socket/inp_socket：网络协议栈字段 socket（类型 struct）；网络协议栈字段 inp_socket（类型 struct） */
	struct	socket *inp_socket;	/* back pointer to socket */
	/* caddr_t/inp_ppcb：网络协议栈字段 caddr_t（类型 caddr_t）；网络协议栈字段 inp_ppcb（类型 caddr_t） */
	caddr_t	inp_ppcb;		/* pointer to per-protocol pcb */
	/* route/inp_route：网络协议栈字段 route（类型 struct）；网络协议栈字段 inp_route（类型 struct） */
	struct	route inp_route;	/* placeholder for routing entry */
	/* inp_flags：inp：标志位集合 */
	int	inp_flags;		/* generic IP/datagram flags */
	/* ip/inp_ip：IP 协议；inp：IP 协议 */
	struct	ip inp_ip;		/* header prototype; should have more */
	/* mbuf/inp_options：网络协议栈字段 mbuf（类型 struct）；inp：选项标志 */
	struct	mbuf *inp_options;	/* IP options */
	/* ip_moptions/inp_moptions：IP 协议：moptions；网络协议栈字段 inp_moptions（类型 struct） */
	struct	ip_moptions *inp_moptions; /* IP multicast options */
};

/* flags in inp_flags: */
#define	INP_RECVOPTS		0x01	/* receive incoming IP options */
#define	INP_RECVRETOPTS		0x02	/* receive IP options for reply */
#define	INP_RECVDSTADDR		0x04	/* receive IP dst address */
#define	INP_CONTROLOPTS		(INP_RECVOPTS|INP_RECVRETOPTS|INP_RECVDSTADDR)
#define	INP_HDRINCL		0x08	/* user supplies entire IP header */

#define	INPLOOKUP_WILDCARD	1
#define	INPLOOKUP_SETLOCAL	2

#define	sotoinpcb(so)	((struct inpcb *)(so)->so_pcb)

#ifdef KERNEL
int	 in_losing __P((struct inpcb *));
int	 in_pcballoc __P((struct socket *, struct inpcb *));
int	 in_pcbbind __P((struct inpcb *, struct mbuf *));
int	 in_pcbconnect __P((struct inpcb *, struct mbuf *));
int	 in_pcbdetach __P((struct inpcb *));
int	 in_pcbdisconnect __P((struct inpcb *));
struct inpcb *
	 in_pcblookup __P((struct inpcb *,
	    struct in_addr, u_int, struct in_addr, u_int, int));
int	 in_pcbnotify __P((struct inpcb *, struct sockaddr *,
	    u_int, struct in_addr, u_int, int, void (*)(struct inpcb *, int)));
void	 in_rtchange __P((struct inpcb *, int));
int	 in_setpeeraddr __P((struct inpcb *, struct mbuf *));
int	 in_setsockaddr __P((struct inpcb *, struct mbuf *));
#endif
