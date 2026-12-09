/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * Kernel variables for tcp.
 */

/*
 * Tcp control block, one per tcp; fields:
 */
/* 作用：TCP 控制块，保存 TCP 连接状态、序号、窗口与定时器 */
struct tcpcb {
	/* tcpiphdr/seg_next：网络协议栈字段 tcpiphdr（类型 struct）；seg：指向下一个节点 */
	struct	tcpiphdr *seg_next;	/* sequencing queue */
	/* tcpiphdr/seg_prev：网络协议栈字段 tcpiphdr（类型 struct）；seg：指向前一个节点 */
	struct	tcpiphdr *seg_prev;
	/* t_state：t：状态 */
	short	t_state;		/* state of this connection */
	/* t_timer/TCPT_NTIMERS：网络协议栈字段 t_timer（类型 short）；网络协议栈字段 TCPT_NTIMERS（类型 short） */
	short	t_timer[TCPT_NTIMERS];	/* tcp timers */
	/* t_rxtshift：网络协议栈字段 t_rxtshift（类型 short） */
	short	t_rxtshift;		/* log(2) of rexmt exp. backoff */
	/* t_rxtcur：网络协议栈字段 t_rxtcur（类型 short） */
	short	t_rxtcur;		/* current retransmit value */
	/* t_dupacks：网络协议栈字段 t_dupacks（类型 short） */
	short	t_dupacks;		/* consecutive dup acks recd */
	/* u_short/t_maxseg：网络协议栈字段 u_short（类型 u_short）；网络协议栈字段 t_maxseg（类型 u_short） */
	u_short	t_maxseg;		/* maximum segment size */
	/* t_force：网络协议栈字段 t_force（类型 char） */
	char	t_force;		/* 1 if forcing out a byte */
	/* u_short/t_flags：网络协议栈字段 u_short（类型 u_short）；t：标志位集合 */
	u_short	t_flags;
#define	TF_ACKNOW	0x0001		/* ack peer immediately */
#define	TF_DELACK	0x0002		/* ack, but try to delay it */
#define	TF_NODELAY	0x0004		/* don't delay packets to coalesce */
#define	TF_NOOPT	0x0008		/* don't use tcp options */
#define	TF_SENTFIN	0x0010		/* have sent FIN */
#define	TF_REQ_SCALE	0x0020		/* have/will request window scaling */
#define	TF_RCVD_SCALE	0x0040		/* other side has requested scaling */
#define	TF_REQ_TSTMP	0x0080		/* have/will request timestamps */
#define	TF_RCVD_TSTMP	0x0100		/* a timestamp was received in SYN */
#define	TF_SACK_PERMIT	0x0200		/* other side said I could SACK */

	struct	tcpiphdr *t_template;	/* skeletal packet for transmit */
	/* inpcb/t_inpcb：网络协议栈字段 inpcb（类型 struct）；网络协议栈字段 t_inpcb（类型 struct） */
	struct	inpcb *t_inpcb;		/* back pointer to internet pcb */
/*
 * The following fields are used as in the protocol specification.
 * See RFC783, Dec. 1981, page 21.
 */
/* send sequence variables */
	/* tcp_seq/snd_una：TCP 协议：序号；网络协议栈字段 snd_una（类型 tcp_seq） */
	tcp_seq	snd_una;		/* send unacknowledged */
	/* tcp_seq/snd_nxt：TCP 协议：序号；网络协议栈字段 snd_nxt（类型 tcp_seq） */
	tcp_seq	snd_nxt;		/* send next */
	/* tcp_seq/snd_up：TCP 协议：序号；网络协议栈字段 snd_up（类型 tcp_seq） */
	tcp_seq	snd_up;			/* send urgent pointer */
	/* tcp_seq/snd_wl1：TCP 协议：序号；网络协议栈字段 snd_wl1（类型 tcp_seq） */
	tcp_seq	snd_wl1;		/* window update seg seq number */
	/* tcp_seq/snd_wl2：TCP 协议：序号；网络协议栈字段 snd_wl2（类型 tcp_seq） */
	tcp_seq	snd_wl2;		/* window update seg ack number */
	/* tcp_seq/iss：TCP 协议：序号；网络协议栈字段 iss（类型 tcp_seq） */
	tcp_seq	iss;			/* initial send sequence number */
	/* u_long/snd_wnd：u：超长名称计数；网络协议栈字段 snd_wnd（类型 u_long） */
	u_long	snd_wnd;		/* send window */
/* receive sequence variables */
	/* u_long/rcv_wnd：u：超长名称计数；网络协议栈字段 rcv_wnd（类型 u_long） */
	u_long	rcv_wnd;		/* receive window */
	/* tcp_seq/rcv_nxt：TCP 协议：序号；网络协议栈字段 rcv_nxt（类型 tcp_seq） */
	tcp_seq	rcv_nxt;		/* receive next */
	/* tcp_seq/rcv_up：TCP 协议：序号；网络协议栈字段 rcv_up（类型 tcp_seq） */
	tcp_seq	rcv_up;			/* receive urgent pointer */
	/* tcp_seq/irs：TCP 协议：序号；网络协议栈字段 irs（类型 tcp_seq） */
	tcp_seq	irs;			/* initial receive sequence number */
/*
 * Additional variables for this implementation.
 */
/* receive variables */
	/* tcp_seq/rcv_adv：TCP 协议：序号；网络协议栈字段 rcv_adv（类型 tcp_seq） */
	tcp_seq	rcv_adv;		/* advertised window */
/* retransmit variables */
	/* tcp_seq/snd_max：TCP 协议：序号；snd：最大值 */
	tcp_seq	snd_max;		/* highest sequence number sent;
					 * used to recognize retransmits
					 */
/* congestion control (for slow start, source quench, retransmit after loss) */
	/* u_long/snd_cwnd：u：超长名称计数；网络协议栈字段 snd_cwnd（类型 u_long） */
	u_long	snd_cwnd;		/* congestion-controlled window */
	/* u_long/snd_ssthresh：u：超长名称计数；网络协议栈字段 snd_ssthresh（类型 u_long） */
	u_long	snd_ssthresh;		/* snd_cwnd size threshhold for
					 * for slow start exponential to
					 * linear switch
					 */
/*
 * transmit timing stuff.  See below for scale of srtt and rttvar.
 * "Variance" is actually smoothed difference.
 */
	/* u_short/t_idle：网络协议栈字段 u_short（类型 u_short）；网络协议栈字段 t_idle（类型 u_short） */
	u_short	t_idle;			/* inactivity time */
	/* t_rtt：网络协议栈字段 t_rtt（类型 short） */
	short	t_rtt;			/* round trip time */
	/* tcp_seq/t_rtseq：TCP 协议：序号；网络协议栈字段 t_rtseq（类型 tcp_seq） */
	tcp_seq	t_rtseq;		/* sequence number being timed */
	/* t_srtt：网络协议栈字段 t_srtt（类型 short） */
	short	t_srtt;			/* smoothed round-trip time */
	/* t_rttvar：网络协议栈字段 t_rttvar（类型 short） */
	short	t_rttvar;		/* variance in round-trip time */
	/* u_short/t_rttmin：网络协议栈字段 u_short（类型 u_short）；网络协议栈字段 t_rttmin（类型 u_short） */
	u_short	t_rttmin;		/* minimum rtt allowed */
	/* u_long/max_sndwnd：u：超长名称计数；最大值：sndwnd */
	u_long	max_sndwnd;		/* largest window peer has offered */

/* out-of-band data */
	/* t_oobflags：网络协议栈字段 t_oobflags（类型 char） */
	char	t_oobflags;		/* have some */
	/* t_iobc：网络协议栈字段 t_iobc（类型 char） */
	char	t_iobc;			/* input character */
#define	TCPOOB_HAVEDATA	0x01
#define	TCPOOB_HADDATA	0x02
	short	t_softerror;		/* possible error not yet reported */

/* RFC 1323 variables */
	/* u_char/snd_scale：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 snd_scale（类型 u_char） */
	u_char	snd_scale;		/* window scaling for send window */
	/* u_char/rcv_scale：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 rcv_scale（类型 u_char） */
	u_char	rcv_scale;		/* window scaling for recv window */
	/* u_char/request_r_scale：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 request_r_scale（类型 u_char） */
	u_char	request_r_scale;	/* pending window scaling */
	/* u_char/requested_s_scale：网络协议栈字段 u_char（类型 u_char）；requested：套接字/文件描述符参数：scale */
	u_char	requested_s_scale;
	/* u_long/ts_recent：u：超长名称计数；网络协议栈字段 ts_recent（类型 u_long） */
	u_long	ts_recent;		/* timestamp echo data */
	/* u_long/ts_recent_age：u：超长名称计数；网络协议栈字段 ts_recent_age（类型 u_long） */
	u_long	ts_recent_age;		/* when last updated */
	/* tcp_seq/last_ack_sent：TCP 协议：序号；末项：ack：sent */
	tcp_seq	last_ack_sent;

/* TUBA stuff */
	/* caddr_t/t_tuba_pcb：网络协议栈字段 caddr_t（类型 caddr_t）；t：tuba：进程控制块 */
	caddr_t	t_tuba_pcb;		/* next level down pcb for TCP over z */
};

#define	intotcpcb(ip)	((struct tcpcb *)(ip)->inp_ppcb)
#define	sototcpcb(so)	(intotcpcb(sotoinpcb(so)))

/*
 * The smoothed round-trip time and estimated variance
 * are stored as fixed point numbers scaled by the values below.
 * For convenience, these scales are also used in smoothing the average
 * (smoothed = (1/scale)sample + ((scale-1)/scale)smoothed).
 * With these scales, srtt has 3 bits to the right of the binary point,
 * and thus an "ALPHA" of 0.875.  rttvar has 2 bits to the right of the
 * binary point, and is smoothed with an ALPHA of 0.75.
 */
#define	TCP_RTT_SCALE		8	/* multiplier for srtt; 3 bits frac. */
#define	TCP_RTT_SHIFT		3	/* shift for srtt; 3 bits frac. */
#define	TCP_RTTVAR_SCALE	4	/* multiplier for rttvar; 2 bits */
#define	TCP_RTTVAR_SHIFT	2	/* multiplier for rttvar; 2 bits */

/*
 * The initial retransmission should happen at rtt + 4 * rttvar.
 * Because of the way we do the smoothing, srtt and rttvar
 * will each average +1/2 tick of bias.  When we compute
 * the retransmit timer, we want 1/2 tick of rounding and
 * 1 extra tick because of +-1/2 tick uncertainty in the
 * firing of the timer.  The bias will give us exactly the
 * 1.5 tick we need.  But, because the bias is
 * statistical, we have to test that we don't drop below
 * the minimum feasible timer (which is 2 ticks).
 * This macro assumes that the value of TCP_RTTVAR_SCALE
 * is the same as the multiplier for rttvar.
 */
#define	TCP_REXMTVAL(tp) \
	(((tp)->t_srtt >> TCP_RTT_SHIFT) + (tp)->t_rttvar)

/* XXX
 * We want to avoid doing m_pullup on incoming packets but that
 * means avoiding dtom on the tcp reassembly code.  That in turn means
 * keeping an mbuf pointer in the reassembly queue (since we might
 * have a cluster).  As a quick hack, the source & destination
 * port numbers (which are no longer needed once we've located the
 * tcpcb) are overlayed with an mbuf pointer.
 */
#define REASS_MBUF(ti) (*(struct mbuf **)&((ti)->ti_t))

/*
 * TCP statistics.
 * Many of these should be kept per connection,
 * but that's inconvenient at the moment.
 */
/* 作用：TCP 统计 */
struct	tcpstat {
	/* u_long/tcps_connattempt：u：超长名称计数；网络协议栈字段 tcps_connattempt（类型 u_long） */
	u_long	tcps_connattempt;	/* connections initiated */
	/* u_long/tcps_accepts：u：超长名称计数；网络协议栈字段 tcps_accepts（类型 u_long） */
	u_long	tcps_accepts;		/* connections accepted */
	/* u_long/tcps_connects：u：超长名称计数；网络协议栈字段 tcps_connects（类型 u_long） */
	u_long	tcps_connects;		/* connections established */
	/* u_long/tcps_drops：u：超长名称计数；网络协议栈字段 tcps_drops（类型 u_long） */
	u_long	tcps_drops;		/* connections dropped */
	/* u_long/tcps_conndrops：u：超长名称计数；网络协议栈字段 tcps_conndrops（类型 u_long） */
	u_long	tcps_conndrops;		/* embryonic connections dropped */
	/* u_long/tcps_closed：u：超长名称计数；网络协议栈字段 tcps_closed（类型 u_long） */
	u_long	tcps_closed;		/* conn. closed (includes drops) */
	/* u_long/tcps_segstimed：u：超长名称计数；网络协议栈字段 tcps_segstimed（类型 u_long） */
	u_long	tcps_segstimed;		/* segs where we tried to get rtt */
	/* u_long/tcps_rttupdated：u：超长名称计数；网络协议栈字段 tcps_rttupdated（类型 u_long） */
	u_long	tcps_rttupdated;	/* times we succeeded */
	/* u_long/tcps_delack：u：超长名称计数；网络协议栈字段 tcps_delack（类型 u_long） */
	u_long	tcps_delack;		/* delayed acks sent */
	/* u_long/tcps_timeoutdrop：u：超长名称计数；网络协议栈字段 tcps_timeoutdrop（类型 u_long） */
	u_long	tcps_timeoutdrop;	/* conn. dropped in rxmt timeout */
	/* u_long/tcps_rexmttimeo：u：超长名称计数；网络协议栈字段 tcps_rexmttimeo（类型 u_long） */
	u_long	tcps_rexmttimeo;	/* retransmit timeouts */
	/* u_long/tcps_persisttimeo：u：超长名称计数；网络协议栈字段 tcps_persisttimeo（类型 u_long） */
	u_long	tcps_persisttimeo;	/* persist timeouts */
	/* u_long/tcps_keeptimeo：u：超长名称计数；网络协议栈字段 tcps_keeptimeo（类型 u_long） */
	u_long	tcps_keeptimeo;		/* keepalive timeouts */
	/* u_long/tcps_keepprobe：u：超长名称计数；网络协议栈字段 tcps_keepprobe（类型 u_long） */
	u_long	tcps_keepprobe;		/* keepalive probes sent */
	/* u_long/tcps_keepdrops：u：超长名称计数；网络协议栈字段 tcps_keepdrops（类型 u_long） */
	u_long	tcps_keepdrops;		/* connections dropped in keepalive */

	/* u_long/tcps_sndtotal：u：超长名称计数；网络协议栈字段 tcps_sndtotal（类型 u_long） */
	u_long	tcps_sndtotal;		/* total packets sent */
	/* u_long/tcps_sndpack：u：超长名称计数；网络协议栈字段 tcps_sndpack（类型 u_long） */
	u_long	tcps_sndpack;		/* data packets sent */
	/* u_long/tcps_sndbyte：u：超长名称计数；网络协议栈字段 tcps_sndbyte（类型 u_long） */
	u_long	tcps_sndbyte;		/* data bytes sent */
	/* u_long/tcps_sndrexmitpack：u：超长名称计数；网络协议栈字段 tcps_sndrexmitpack（类型 u_long） */
	u_long	tcps_sndrexmitpack;	/* data packets retransmitted */
	/* u_long/tcps_sndrexmitbyte：u：超长名称计数；网络协议栈字段 tcps_sndrexmitbyte（类型 u_long） */
	u_long	tcps_sndrexmitbyte;	/* data bytes retransmitted */
	/* u_long/tcps_sndacks：u：超长名称计数；网络协议栈字段 tcps_sndacks（类型 u_long） */
	u_long	tcps_sndacks;		/* ack-only packets sent */
	/* u_long/tcps_sndprobe：u：超长名称计数；网络协议栈字段 tcps_sndprobe（类型 u_long） */
	u_long	tcps_sndprobe;		/* window probes sent */
	/* u_long/tcps_sndurg：u：超长名称计数；网络协议栈字段 tcps_sndurg（类型 u_long） */
	u_long	tcps_sndurg;		/* packets sent with URG only */
	/* u_long/tcps_sndwinup：u：超长名称计数；网络协议栈字段 tcps_sndwinup（类型 u_long） */
	u_long	tcps_sndwinup;		/* window update-only packets sent */
	/* u_long/tcps_sndctrl：u：超长名称计数；网络协议栈字段 tcps_sndctrl（类型 u_long） */
	u_long	tcps_sndctrl;		/* control (SYN|FIN|RST) packets sent */

	/* u_long/tcps_rcvtotal：u：超长名称计数；网络协议栈字段 tcps_rcvtotal（类型 u_long） */
	u_long	tcps_rcvtotal;		/* total packets received */
	/* u_long/tcps_rcvpack：u：超长名称计数；网络协议栈字段 tcps_rcvpack（类型 u_long） */
	u_long	tcps_rcvpack;		/* packets received in sequence */
	/* u_long/tcps_rcvbyte：u：超长名称计数；网络协议栈字段 tcps_rcvbyte（类型 u_long） */
	u_long	tcps_rcvbyte;		/* bytes received in sequence */
	/* u_long/tcps_rcvbadsum：u：超长名称计数；网络协议栈字段 tcps_rcvbadsum（类型 u_long） */
	u_long	tcps_rcvbadsum;		/* packets received with ccksum errs */
	/* u_long/tcps_rcvbadoff：u：超长名称计数；网络协议栈字段 tcps_rcvbadoff（类型 u_long） */
	u_long	tcps_rcvbadoff;		/* packets received with bad offset */
	/* u_long/tcps_rcvshort：u：超长名称计数；网络协议栈字段 tcps_rcvshort（类型 u_long） */
	u_long	tcps_rcvshort;		/* packets received too short */
	/* u_long/tcps_rcvduppack：u：超长名称计数；网络协议栈字段 tcps_rcvduppack（类型 u_long） */
	u_long	tcps_rcvduppack;	/* duplicate-only packets received */
	/* u_long/tcps_rcvdupbyte：u：超长名称计数；网络协议栈字段 tcps_rcvdupbyte（类型 u_long） */
	u_long	tcps_rcvdupbyte;	/* duplicate-only bytes received */
	/* u_long/tcps_rcvpartduppack：u：超长名称计数；网络协议栈字段 tcps_rcvpartduppack（类型 u_long） */
	u_long	tcps_rcvpartduppack;	/* packets with some duplicate data */
	/* u_long/tcps_rcvpartdupbyte：u：超长名称计数；网络协议栈字段 tcps_rcvpartdupbyte（类型 u_long） */
	u_long	tcps_rcvpartdupbyte;	/* dup. bytes in part-dup. packets */
	/* u_long/tcps_rcvoopack：u：超长名称计数；网络协议栈字段 tcps_rcvoopack（类型 u_long） */
	u_long	tcps_rcvoopack;		/* out-of-order packets received */
	/* u_long/tcps_rcvoobyte：u：超长名称计数；网络协议栈字段 tcps_rcvoobyte（类型 u_long） */
	u_long	tcps_rcvoobyte;		/* out-of-order bytes received */
	/* u_long/tcps_rcvpackafterwin：u：超长名称计数；网络协议栈字段 tcps_rcvpackafterwin（类型 u_long） */
	u_long	tcps_rcvpackafterwin;	/* packets with data after window */
	/* u_long/tcps_rcvbyteafterwin：u：超长名称计数；网络协议栈字段 tcps_rcvbyteafterwin（类型 u_long） */
	u_long	tcps_rcvbyteafterwin;	/* bytes rcvd after window */
	/* u_long/tcps_rcvafterclose：u：超长名称计数；网络协议栈字段 tcps_rcvafterclose（类型 u_long） */
	u_long	tcps_rcvafterclose;	/* packets rcvd after "close" */
	/* u_long/tcps_rcvwinprobe：u：超长名称计数；网络协议栈字段 tcps_rcvwinprobe（类型 u_long） */
	u_long	tcps_rcvwinprobe;	/* rcvd window probe packets */
	/* u_long/tcps_rcvdupack：u：超长名称计数；网络协议栈字段 tcps_rcvdupack（类型 u_long） */
	u_long	tcps_rcvdupack;		/* rcvd duplicate acks */
	/* u_long/tcps_rcvacktoomuch：u：超长名称计数；网络协议栈字段 tcps_rcvacktoomuch（类型 u_long） */
	u_long	tcps_rcvacktoomuch;	/* rcvd acks for unsent data */
	/* u_long/tcps_rcvackpack：u：超长名称计数；网络协议栈字段 tcps_rcvackpack（类型 u_long） */
	u_long	tcps_rcvackpack;	/* rcvd ack packets */
	/* u_long/tcps_rcvackbyte：u：超长名称计数；网络协议栈字段 tcps_rcvackbyte（类型 u_long） */
	u_long	tcps_rcvackbyte;	/* bytes acked by rcvd acks */
	/* u_long/tcps_rcvwinupd：u：超长名称计数；网络协议栈字段 tcps_rcvwinupd（类型 u_long） */
	u_long	tcps_rcvwinupd;		/* rcvd window update packets */
	/* u_long/tcps_pawsdrop：u：超长名称计数；网络协议栈字段 tcps_pawsdrop（类型 u_long） */
	u_long	tcps_pawsdrop;		/* segments dropped due to PAWS */
	/* u_long/tcps_predack：u：超长名称计数；网络协议栈字段 tcps_predack（类型 u_long） */
	u_long	tcps_predack;		/* times hdr predict ok for acks */
	/* u_long/tcps_preddat：u：超长名称计数；网络协议栈字段 tcps_preddat（类型 u_long） */
	u_long	tcps_preddat;		/* times hdr predict ok for data pkts */
	/* u_long/tcps_pcbcachemiss：u：超长名称计数；网络协议栈字段 tcps_pcbcachemiss（类型 u_long） */
	u_long	tcps_pcbcachemiss;
	/* u_long/tcps_persistdrop：u：超长名称计数；网络协议栈字段 tcps_persistdrop（类型 u_long） */
	u_long	tcps_persistdrop;	/* timeout in persist state */
	/* u_long/tcps_badsyn：u：超长名称计数；网络协议栈字段 tcps_badsyn（类型 u_long） */
	u_long	tcps_badsyn;		/* bogus SYN, e.g. premature ACK */
};

#ifdef KERNEL
struct	inpcb tcb;		/* head of queue of active tcpcb's */
struct	tcpstat tcpstat;	/* tcp statistics */
u_long	tcp_now;		/* for RFC 1323 timestamps */

int	 tcp_attach __P((struct socket *));
void	 tcp_canceltimers __P((struct tcpcb *));
struct tcpcb *
	 tcp_close __P((struct tcpcb *));
void	 tcp_ctlinput __P((int, struct sockaddr *, struct ip *));
int	 tcp_ctloutput __P((int, struct socket *, int, int, struct mbuf **));
struct tcpcb *
	 tcp_disconnect __P((struct tcpcb *));
struct tcpcb *
	 tcp_drop __P((struct tcpcb *, int));
void	 tcp_dooptions __P((struct tcpcb *,
	    u_char *, int, struct tcpiphdr *, int *, u_long *, u_long *));
void	 tcp_drain __P((void));
void	 tcp_fasttimo __P((void));
void	 tcp_init __P((void));
void	 tcp_input __P((struct mbuf *, int));
int	 tcp_mss __P((struct tcpcb *, u_int));
struct tcpcb *
	 tcp_newtcpcb __P((struct inpcb *));
void	 tcp_notify __P((struct inpcb *, int));
int	 tcp_output __P((struct tcpcb *));
void	 tcp_pulloutofband __P((struct socket *,
	    struct tcpiphdr *, struct mbuf *));
void	 tcp_quench __P((struct inpcb *, int));
int	 tcp_reass __P((struct tcpcb *, struct tcpiphdr *, struct mbuf *));
void	 tcp_respond __P((struct tcpcb *,
	    struct tcpiphdr *, struct mbuf *, u_long, u_long, int));
void	 tcp_setpersist __P((struct tcpcb *));
void	 tcp_slowtimo __P((void));
struct tcpiphdr *
	 tcp_template __P((struct tcpcb *));
struct tcpcb *
	 tcp_timers __P((struct tcpcb *, int));
void	 tcp_trace __P((int, int, struct tcpcb *, struct tcpiphdr *, int));
struct tcpcb *
	 tcp_usrclosed __P((struct tcpcb *));
int	 tcp_usrreq __P((struct socket *,
	    int, struct mbuf *, struct mbuf *, struct mbuf *));
void	 tcp_xmit_timer __P((struct tcpcb *, int));
#endif
