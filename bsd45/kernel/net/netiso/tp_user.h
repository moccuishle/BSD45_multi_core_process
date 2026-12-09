/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/***********************************************************
		Copyright IBM Corporation 1987

                      All Rights Reserved

Permission to use, copy, modify, and distribute this software and its 
documentation for any purpose and without fee is hereby granted, 
provided that the above copyright notice appear in all copies and that
both that copyright notice and this permission notice appear in 
supporting documentation, and that the name of IBM not be
used in advertising or publicity pertaining to distribution of the
software without specific, written prior permission.  

IBM DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE, INCLUDING
ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS, IN NO EVENT SHALL
IBM BE LIABLE FOR ANY SPECIAL, INDIRECT OR CONSEQUENTIAL DAMAGES OR
ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS,
WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION,
ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS
SOFTWARE.

******************************************************************/

/*
 * ARGO Project, Computer Sciences Dept., University of Wisconsin - Madison
 */
/* 
 * ARGO TP
 *
 * $Header: tp_user.h,v 5.2 88/11/04 15:44:44 nhall Exp $
 * $Source: /usr/argo/sys/netiso/RCS/tp_user.h,v $
 *
 * These are the values a real-live user ;-) needs. 
 */

#ifndef _TYPES_
#include  <sys/types.h>
#endif

#ifndef __TP_USER__
#define __TP_USER__

/* 作用：OSI 连接参数协商值 */
struct tp_conn_param {
	/* PER CONNECTION parameters */
	/* p_Nretrans：指针：Nretrans */
	short	p_Nretrans; 
	/* p_dr_ticks：指针：dr：时钟滴答数 */
	short	p_dr_ticks;

	/* p_cc_ticks：指针：cc：时钟滴答数 */
	short	p_cc_ticks;
	/* p_dt_ticks：指针：dt：时钟滴答数 */
	short	p_dt_ticks;

	/* p_x_ticks：指针：X 坐标：时钟滴答数 */
	short	p_x_ticks;
	/* p_cr_ticks：指针：cr：时钟滴答数 */
	short	p_cr_ticks;

	/* p_keepalive_ticks：指针：keepalive：时钟滴答数 */
	short	p_keepalive_ticks;
	/* p_sendack_ticks：指针：sendack：时钟滴答数 */
	short	p_sendack_ticks;

	/* p_ref_ticks：指针：引用计数：时钟滴答数 */
	short	p_ref_ticks;
	/* p_inact_ticks：指针：inact：时钟滴答数 */
	short	p_inact_ticks;

	/* p_ptpdusize：指针：ptpdusize */
	short	p_ptpdusize;	/* preferred tpdusize/128 */
	/* p_winsize：指针：winsize */
	short	p_winsize;

	/* u_char/p_tpdusize：网络协议栈字段 u_char（类型 u_char）；指针：tpdusize */
	u_char	p_tpdusize; 	/* log 2 of size */

	/* u_char/p_ack_strat：网络协议栈字段 u_char（类型 u_char）；指针：ack：strat */
	u_char	p_ack_strat;	/* see comments in tp_pcb.h */
	/* u_char/p_rx_strat：网络协议栈字段 u_char（类型 u_char）；指针：rx：strat */
	u_char	p_rx_strat;	/* see comments in tp_pcb.h */
	/* u_char/p_class：网络协议栈字段 u_char（类型 u_char）；指针：class */
	u_char	p_class;	 	/* class bitmask */
	/* u_char/p_xtd_format：网络协议栈字段 u_char（类型 u_char）；指针：xtd：format */
	u_char	p_xtd_format;
	/* u_char/p_xpd_service：网络协议栈字段 u_char（类型 u_char）；指针：xpd：service */
	u_char	p_xpd_service;
	/* u_char/p_use_checksum：网络协议栈字段 u_char（类型 u_char）；指针：use：checksum */
	u_char	p_use_checksum;
	/* u_char/p_use_nxpd：网络协议栈字段 u_char（类型 u_char）；指针：use：nxpd */
	u_char	p_use_nxpd; 	/* netwk expedited data: not implemented */
	/* u_char/p_use_rcc：网络协议栈字段 u_char（类型 u_char）；指针：use：rcc */
	u_char	p_use_rcc;	/* receipt confirmation: not implemented */
	/* u_char/p_use_efc：网络协议栈字段 u_char（类型 u_char）；指针：use：efc */
	u_char	p_use_efc;	/* explicit flow control: not implemented */
	/* u_char/p_no_disc_indications：网络协议栈字段 u_char（类型 u_char）；指针：no：disc：indications */
	u_char	p_no_disc_indications;	/* don't deliver indic on disc */
	/* u_char/p_dont_change_params：网络协议栈字段 u_char（类型 u_char）；指针：dont：change：params */
	u_char	p_dont_change_params;	/* use these params as they are */
	/* u_char/p_netservice：网络协议栈字段 u_char（类型 u_char）；指针：netservice */
	u_char	p_netservice;
	/* u_char/p_version：网络协议栈字段 u_char（类型 u_char）；指针：version */
	u_char	p_version;	/* only here for checking */
};

/*
 * These sockopt level definitions should be considered for socket.h
 */
#define	SOL_TRANSPORT	0xfffe
#define	SOL_NETWORK	0xfffd

/* get/set socket opt commands */
#define		TPACK_WINDOW	0x0 /* ack only on full window */
#define		TPACK_EACH		0x1 /* ack every packet */

#define		TPRX_USE_CW		0x8 /* use congestion window transmit */
#define		TPRX_EACH		0x4 /* retrans each packet of a set */
#define		TPRX_FASTSTART	0x1 /* don't use slow start */

#define TPOPT_INTERCEPT		0x200
#define TPOPT_FLAGS			0x300
#define TPOPT_CONN_DATA		0x400 
#define TPOPT_DISC_DATA		0x500 
#define TPOPT_CFRM_DATA		0x600 
#define TPOPT_CDDATA_CLEAR	0x700 
#define TPOPT_MY_TSEL		0x800 
#define TPOPT_PEER_TSEL		0x900 
#define TPOPT_PERF_MEAS		0xa00
#define TPOPT_PSTATISTICS	0xb00
#define TPOPT_PARAMS		0xc00 /* to replace a bunch of the others */
#define TPOPT_DISC_REASON	0xe00

/* 作用：网络协议栈中使用的 tp_disc_reason 结构，字段含义见各成员注释 */
struct tp_disc_reason {
	/* cmsghdr/dr_hdr：网络协议栈字段 cmsghdr（类型 struct）；网络协议栈字段 dr_hdr（类型 struct） */
	struct cmsghdr dr_hdr;
	/* u_int/dr_reason：网络协议栈字段 u_int（类型 u_int）；网络协议栈字段 dr_reason（类型 u_int） */
	u_int	dr_reason;
};

/* 
 ***********************flags**********************************
 */

/* read only flags */
#define TPFLAG_NLQOS_PDN		(u_char)0x01
#define TPFLAG_PEER_ON_SAMENET	(u_char)0x02
#define TPFLAG_GENERAL_ADDR		(u_char)0x04 /* bound to wildcard addr */


/* 
 ***********************end flags******************************
 */


#endif /* __TP_USER__ */
