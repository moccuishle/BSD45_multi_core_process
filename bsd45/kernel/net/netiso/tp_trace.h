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
 * $Header: tp_trace.h,v 5.1 88/10/12 12:21:51 root Exp $
 * $Source: /usr/argo/sys/netiso/RCS/tp_trace.h,v $
 *
 * 
 * Definitions needed for the protocol trace mechanism.
 */

#ifndef __TP_TRACE__
#define __TP_TRACE__


#define TPPTsendack	1
#define TPPTgotack	2
#define TPPTXack	3
#define TPPTgotXack	4
#define TPPTack		5
#define TPPTindicate	6
#define TPPTusrreq	7
#define TPPTmisc	8
#define TPPTpcb		9
#define TPPTref		10
#define TPPTtpduin	11
#define TPPTparam	12
#define TPPTertpdu	13
#define TPPTdriver	14
#define TPPTtpduout	15

#include <netiso/tp_pcb.h>

/* this #if is to avoid lint */

#if  defined(TP_TRACEFILE)||!defined(KERNEL)

#include <netiso/tp_tpdu.h>

#define TPTRACE_STRLEN 50


/* for packet tracing */
/* 作用：网络协议栈中使用的 tp_timeval 结构，字段含义见各成员注释 */
struct tp_timeval {
	/* SeqNum/tptv_seq：序号：数量；tptv：序号 */
	SeqNum	tptv_seq;
	/* u_int/tptv_kind：网络协议栈字段 u_int（类型 u_int）；网络协议栈字段 tptv_kind（类型 u_int） */
	u_int tptv_kind;
	/* u_int/tptv_window：网络协议栈字段 u_int（类型 u_int）；网络协议栈字段 tptv_window（类型 u_int） */
	u_int tptv_window;
	/* u_int/tptv_size：网络协议栈字段 u_int（类型 u_int）；tptv：对象/缓冲区大小 */
	u_int tptv_size;
};

/* 作用：网络协议栈中使用的 tp_Trace 结构，字段含义见各成员注释 */
struct	tp_Trace {
	/* u_int/tpt_event：网络协议栈字段 u_int（类型 u_int）；网络协议栈字段 tpt_event（类型 u_int） */
	u_int	tpt_event;
	/* u_int/tpt_arg：网络协议栈字段 u_int（类型 u_int）；tpt：参数 */
	u_int	tpt_arg;
	/* u_int/tpt_arg2：网络协议栈字段 u_int（类型 u_int）；tpt：第 3 个参数 */
	u_int 	tpt_arg2;
	/* tpt_tseq：网络协议栈字段 tpt_tseq（类型 int） */
	int	tpt_tseq;
	/* timeval/tpt_time：网络协议栈字段 timeval（类型 struct）；tpt：时间戳 */
	struct timeval	tpt_time;
	union {
		struct inpcb	tpt_Inpcb; /* protocol control block */
		struct tp_ref 	tpt_Ref; /* ref part of pcb */
		struct tpdu 	tpt_Tpdu; /* header*/
		struct tp_refinfo tpt_Param; /* ?? bytes, make sure < 128??*/
		struct tp_timeval tpt_Time;
		/* 作用：匿名结构体，用于把相关字段组合成一个局部数据单位 */
		struct {
			/* u_int/tptm_2：网络协议栈字段 u_int（类型 u_int）；网络协议栈字段 tptm_2（类型 u_int） */
			u_int tptm_2;
			/* u_int/tptm_3：网络协议栈字段 u_int（类型 u_int）；网络协议栈字段 tptm_3（类型 u_int） */
			u_int tptm_3;
			/* u_int/tptm_4：网络协议栈字段 u_int（类型 u_int）；网络协议栈字段 tptm_4（类型 u_int） */
			u_int tptm_4;
			/* u_int/tptm_5：网络协议栈字段 u_int（类型 u_int）；网络协议栈字段 tptm_5（类型 u_int） */
			u_int tptm_5;
			/* tpt_Str/TPTRACE_STRLEN：网络协议栈字段 tpt_Str（类型 char）；网络协议栈字段 TPTRACE_STRLEN（类型 char） */
			char tpt_Str[TPTRACE_STRLEN];
			/* u_int/tptm_1：网络协议栈字段 u_int（类型 u_int）；网络协议栈字段 tptm_1（类型 u_int） */
			u_int tptm_1;
		} tptmisc;
		u_char 			tpt_Ertpdu; /* use rest of structure */
	} tpt_stuff;
};
#define tpt_inpcb tpt_stuff.tpt_Inpcb
#define tpt_pcb tpt_stuff.tpt_Pcb
#define tpt_ref tpt_stuff.tpt_Ref
#define tpt_tpdu tpt_stuff.tpt_Tpdu
#define tpt_param tpt_stuff.tpt_Param
#define tpt_ertpdu tpt_stuff.tpt_Ertpdu
#define tpt_str tpt_stuff.tptmisc.tpt_Str
#define tpt_m1 tpt_stuff.tptmisc.tptm_1
#define tpt_m2 tpt_stuff.tptmisc.tptm_2
#define tpt_m3 tpt_stuff.tptmisc.tptm_3
#define tpt_m4 tpt_stuff.tptmisc.tptm_4
#define tpt_m5 tpt_stuff.tptmisc.tptm_5

#define tpt_seq tpt_stuff.tpt_Time.tptv_seq
#define tpt_kind tpt_stuff.tpt_Time.tptv_kind
#define tpt_window tpt_stuff.tpt_Time.tptv_window
#define tpt_size tpt_stuff.tpt_Time.tptv_size

#endif /* defined(TP_TRACEFILE)||!defined(KERNEL) */


#ifdef TPPT

#define TPTRACEN 300

#define tptrace(A,B,C,D,E,F) \
	tpTrace((struct tp_pcb *)0,\
	(u_int)(A),(u_int)(B),(u_int)(C),(u_int)(D),(u_int)(E),(u_int)(F))

#define tptraceTPCB(A,B,C,D,E,F) \
	tpTrace(tpcb,\
	(u_int)(A),(u_int)(B),(u_int)(C),(u_int)(D),(u_int)(E),(u_int)(F))

extern void tpTrace();
extern struct tp_Trace tp_Trace[];
extern u_char	tp_traceflags[];
int tp_Tracen = 0;

#define IFTRACE(ascii)\
	if(tp_traceflags[ascii]) {
/* 
 * for some reason lint complains about tp_param being undefined no
 * matter where or how many times I define it.
 */
#define ENDTRACE  }


#else  /* TPPT */

/***********************************************
 * NO TPPT TRACE STUFF
 **********************************************/
#define TPTRACEN 1

#define tptrace(A,B,C,D,E,F) 0
#define tptraceTPCB(A,B,C,D,E,F) 0

#define IFTRACE(ascii)	 if (0) {
#define ENDTRACE	 }

#endif /* TPPT */



#endif /* __TP_TRACE__ */
