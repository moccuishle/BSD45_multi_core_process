/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * Udp protocol header.
 * Per RFC 768, September, 1981.
 */
/* 作用：UDP 数据报首部 */
struct udphdr {
	/* u_short/uh_sport：网络协议栈字段 u_short（类型 u_short）；网络协议栈字段 uh_sport（类型 u_short） */
	u_short	uh_sport;		/* source port */
	/* u_short/uh_dport：网络协议栈字段 u_short（类型 u_short）；网络协议栈字段 uh_dport（类型 u_short） */
	u_short	uh_dport;		/* destination port */
	/* uh_ulen：网络协议栈字段 uh_ulen（类型 short） */
	short	uh_ulen;		/* udp length */
	/* u_short/uh_sum：网络协议栈字段 u_short（类型 u_short）；网络协议栈字段 uh_sum（类型 u_short） */
	u_short	uh_sum;			/* udp checksum */
};
