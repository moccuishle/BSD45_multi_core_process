/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * Definitions for SLIP interface data structures
 * 
 * (This exists so programs like slstats can get at the definition
 *  of sl_softc.)
 */
/* 作用：SLIP 串行线路接口软状态 */
struct sl_softc {
	/* ifnet/sc_if：设备软状态字段 ifnet（类型 struct）；信号上下文：网络接口 */
	struct	ifnet sc_if;		/* network-visible interface */
	/* ifqueue/sc_fastq：设备软状态字段 ifqueue（类型 struct）；信号上下文：fastq */
	struct	ifqueue sc_fastq;	/* interactive output queue */
	/* tty/sc_ttyp：控制终端；信号上下文：ttyp */
	struct	tty *sc_ttyp;		/* pointer to tty structure */
	/* u_char/sc_mp：设备软状态字段 u_char（类型 u_char）；信号上下文：mbuf 指针 */
	u_char	*sc_mp;			/* pointer to next available buf char */
	/* u_char/sc_ep：设备软状态字段 u_char（类型 u_char）；信号上下文：ep */
	u_char	*sc_ep;			/* pointer to last available buf char */
	/* u_char/sc_buf：设备软状态字段 u_char（类型 u_char）；信号上下文：数据缓冲区 */
	u_char	*sc_buf;		/* input buffer */
	/* u_int/sc_flags：设备软状态字段 u_int（类型 u_int）；信号上下文：标志位集合 */
	u_int	sc_flags;		/* see below */
	/* u_int/sc_escape：设备软状态字段 u_int（类型 u_int）；信号上下文：escape */
	u_int	sc_escape;	/* =1 if last char input was FRAME_ESCAPE */
	/* sc_lasttime：信号上下文：lasttime */
	long	sc_lasttime;		/* last time a char arrived */
	/* sc_abortcount：信号上下文：abortcount */
	long	sc_abortcount;		/* number of abort esacpe chars */
	/* sc_starttime：信号上下文：starttime */
	long	sc_starttime;		/* time of first abort in window */
#ifdef INET				/* XXX */
	struct	slcompress sc_comp;	/* tcp compression data */
#endif
	caddr_t	sc_bpf;			/* BPF data */
};

/* internal flags */
#define	SC_ERROR	0x0001		/* had an input error */

/* visible flags */
#define	SC_COMPRESS	IFF_LINK0	/* compress TCP traffic */
#define	SC_NOICMP	IFF_LINK1	/* supress ICMP traffic */
#define	SC_AUTOCOMP	IFF_LINK2	/* auto-enable TCP compression */

#ifdef KERNEL
void	slattach __P((void));
void	slclose __P((struct tty *));
void	slinput __P((int, struct tty *));
int	slioctl __P((struct ifnet *, u_long, caddr_t));
int	slopen __P((dev_t, struct tty *));
int	sloutput __P((struct ifnet *,
	    struct mbuf *, struct sockaddr *, struct rtentry *));
void	slstart __P((struct tty *));
int	sltioctl __P((struct tty *, u_long, caddr_t, int));
#endif /* KERNEL */
