/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/* 作用：TCP 调试记录（保存历史控制块与报文首部） */
struct	tcp_debug {
	/* n_time/td_time：n：时间戳；td：时间戳 */
	n_time	td_time;
	/* td_act：网络协议栈字段 td_act（类型 short） */
	short	td_act;
	/* td_ostate：网络协议栈字段 td_ostate（类型 short） */
	short	td_ostate;
	/* caddr_t/td_tcb：网络协议栈字段 caddr_t（类型 caddr_t）；网络协议栈字段 td_tcb（类型 caddr_t） */
	caddr_t	td_tcb;
	/* tcpiphdr/td_ti：网络协议栈字段 tcpiphdr（类型 struct）；网络协议栈字段 td_ti（类型 struct） */
	struct	tcpiphdr td_ti;
	/* td_req：网络协议栈字段 td_req（类型 short） */
	short	td_req;
	/* tcpcb/td_cb：网络协议栈字段 tcpcb（类型 struct）；网络协议栈字段 td_cb（类型 struct） */
	struct	tcpcb td_cb;
};

#define	TA_INPUT 	0
#define	TA_OUTPUT	1
#define	TA_USER		2
#define	TA_RESPOND	3
#define	TA_DROP		4

#ifdef TANAMES
char	*tanames[] =
    { "input", "output", "user", "respond", "drop" };
#endif

#define	TCP_NDEBUG 100
struct	tcp_debug tcp_debug[TCP_NDEBUG];
int	tcp_debx;
