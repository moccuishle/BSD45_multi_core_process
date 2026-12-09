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
 * $Header: tp_stat.h,v 5.4 88/11/18 17:28:38 nhall Exp $
 * $Source: /usr/argo/sys/netiso/RCS/tp_stat.h,v $
 *
 * Here are the data structures in which the global
 * statistics(counters) are gathered.
 */

#ifndef __TP_STAT__
#define __TP_STAT__

/* 作用：tp_stat 的运行统计计数器集合 */
struct tp_stat {
	/* u_long/ts_param_ignored：u：超长名称计数；网络协议栈字段 ts_param_ignored（类型 u_long） */
	u_long ts_param_ignored;
	/* u_long/ts_unused3：u：超长名称计数；网络协议栈字段 ts_unused3（类型 u_long） */
	u_long ts_unused3;
	/* u_long/ts_bad_csum：u：超长名称计数；网络协议栈字段 ts_bad_csum（类型 u_long） */
	u_long ts_bad_csum;

	/* u_long/ts_inv_length：u：超长名称计数；ts：inv：长度 */
	u_long ts_inv_length;
	/* u_long/ts_inv_pcode：u：超长名称计数；网络协议栈字段 ts_inv_pcode（类型 u_long） */
	u_long ts_inv_pcode;
	/* u_long/ts_inv_dutype：u：超长名称计数；网络协议栈字段 ts_inv_dutype（类型 u_long） */
	u_long ts_inv_dutype;
	/* u_long/ts_negotfailed：u：超长名称计数；网络协议栈字段 ts_negotfailed（类型 u_long） */
	u_long ts_negotfailed;
	/* u_long/ts_inv_dref：u：超长名称计数；ts：inv：页目录引用计数 */
	u_long ts_inv_dref;
	/* u_long/ts_inv_pval：u：超长名称计数；网络协议栈字段 ts_inv_pval（类型 u_long） */
	u_long ts_inv_pval;
	/* u_long/ts_inv_sufx：u：超长名称计数；网络协议栈字段 ts_inv_sufx（类型 u_long） */
	u_long ts_inv_sufx;
	/* u_long/ts_inv_aclass：u：超长名称计数；网络协议栈字段 ts_inv_aclass（类型 u_long） */
	u_long ts_inv_aclass;

	/* u_long/ts_xtd_fmt：u：超长名称计数；网络协议栈字段 ts_xtd_fmt（类型 u_long） */
	u_long ts_xtd_fmt;
	/* u_long/ts_use_txpd：u：超长名称计数；网络协议栈字段 ts_use_txpd（类型 u_long） */
	u_long ts_use_txpd;
	/* u_long/ts_csum_off：u：超长名称计数；ts：csum：偏移量 */
	u_long ts_csum_off;
	/* u_long/ts_send_drop：u：超长名称计数；网络协议栈字段 ts_send_drop（类型 u_long） */
	u_long	ts_send_drop;
	/* u_long/ts_recv_drop：u：超长名称计数；网络协议栈字段 ts_recv_drop（类型 u_long） */
	u_long	ts_recv_drop;

	/* u_long/ts_xpd_intheway：u：超长名称计数；网络协议栈字段 ts_xpd_intheway（类型 u_long） */
	u_long ts_xpd_intheway;/* xpd mark caused data flow to stop */
	/* u_long/ts_xpdmark_del：u：超长名称计数；网络协议栈字段 ts_xpdmark_del（类型 u_long） */
	u_long ts_xpdmark_del;	/* xpd markers thrown away */
	/* u_long/ts_dt_ooo：u：超长名称计数；网络协议栈字段 ts_dt_ooo（类型 u_long） */
	u_long ts_dt_ooo;		/* dt tpdus received out of order */
	/* u_long/ts_dt_niw：u：超长名称计数；网络协议栈字段 ts_dt_niw（类型 u_long） */
	u_long ts_dt_niw;		/* dt tpdus received & not in window */
	/* u_long/ts_xpd_niw：u：超长名称计数；网络协议栈字段 ts_xpd_niw（类型 u_long） */
	u_long ts_xpd_niw;		/* xpd tpdus received & not in window */
	/* u_long/ts_xpd_dup：u：超长名称计数；网络协议栈字段 ts_xpd_dup（类型 u_long） */
	u_long ts_xpd_dup;		
	/* u_long/ts_dt_dup：u：超长名称计数；网络协议栈字段 ts_dt_dup（类型 u_long） */
	u_long ts_dt_dup;		/* dt tpdus received & are duplicates */

	/* u_long/ts_zfcdt：u：超长名称计数；网络协议栈字段 ts_zfcdt（类型 u_long） */
	u_long ts_zfcdt;		/* # times f credit went down to 0 */
	/* u_long/ts_lcdt_reduced：u：超长名称计数；网络协议栈字段 ts_lcdt_reduced（类型 u_long） */
	u_long ts_lcdt_reduced; /* 
		# times local cdt reduced on an acknowledgement.
		*/

	/* u_long/ts_pkt_rcvd：u：超长名称计数；网络协议栈字段 ts_pkt_rcvd（类型 u_long） */
	u_long	ts_pkt_rcvd; /* from ip */
	/* u_long/ts_tpdu_rcvd：u：超长名称计数；网络协议栈字段 ts_tpdu_rcvd（类型 u_long） */
	u_long	ts_tpdu_rcvd; /* accepted as a TPDU in tp_input */
	/* u_long/ts_tpdu_sent：u：超长名称计数；网络协议栈字段 ts_tpdu_sent（类型 u_long） */
	u_long	ts_tpdu_sent;
	/* u_long/ts_unused2：u：超长名称计数；网络协议栈字段 ts_unused2（类型 u_long） */
	u_long	ts_unused2;

	/* u_long/ts_retrans_cr：u：超长名称计数；网络协议栈字段 ts_retrans_cr（类型 u_long） */
	u_long	ts_retrans_cr;
	/* u_long/ts_retrans_cc：u：超长名称计数；网络协议栈字段 ts_retrans_cc（类型 u_long） */
	u_long	ts_retrans_cc;
	/* u_long/ts_retrans_dr：u：超长名称计数；网络协议栈字段 ts_retrans_dr（类型 u_long） */
	u_long	ts_retrans_dr;
	/* u_long/ts_retrans_dt：u：超长名称计数；网络协议栈字段 ts_retrans_dt（类型 u_long） */
	u_long	ts_retrans_dt;
	/* u_long/ts_retrans_xpd：u：超长名称计数；网络协议栈字段 ts_retrans_xpd（类型 u_long） */
	u_long	ts_retrans_xpd;
	/* u_long/ts_conn_gaveup：u：超长名称计数；网络协议栈字段 ts_conn_gaveup（类型 u_long） */
	u_long	ts_conn_gaveup;

	/* u_long/ts_ER_sent：u：超长名称计数；网络协议栈字段 ts_ER_sent（类型 u_long） */
	u_long ts_ER_sent;
	/* u_long/ts_DT_sent：u：超长名称计数；网络协议栈字段 ts_DT_sent（类型 u_long） */
	u_long	ts_DT_sent;
	/* u_long/ts_XPD_sent：u：超长名称计数；网络协议栈字段 ts_XPD_sent（类型 u_long） */
	u_long	ts_XPD_sent;
	/* u_long/ts_AK_sent：u：超长名称计数；网络协议栈字段 ts_AK_sent（类型 u_long） */
	u_long	ts_AK_sent;
	/* u_long/ts_XAK_sent：u：超长名称计数；网络协议栈字段 ts_XAK_sent（类型 u_long） */
	u_long	ts_XAK_sent;
	/* u_long/ts_DR_sent：u：超长名称计数；网络协议栈字段 ts_DR_sent（类型 u_long） */
	u_long	ts_DR_sent;
	/* u_long/ts_DC_sent：u：超长名称计数；网络协议栈字段 ts_DC_sent（类型 u_long） */
	u_long	ts_DC_sent;
	/* u_long/ts_CR_sent：u：超长名称计数；网络协议栈字段 ts_CR_sent（类型 u_long） */
	u_long	ts_CR_sent;
	/* u_long/ts_CC_sent：u：超长名称计数；网络协议栈字段 ts_CC_sent（类型 u_long） */
	u_long	ts_CC_sent;

	/* u_long/ts_ER_rcvd：u：超长名称计数；网络协议栈字段 ts_ER_rcvd（类型 u_long） */
	u_long ts_ER_rcvd;
	/* u_long/ts_DT_rcvd：u：超长名称计数；网络协议栈字段 ts_DT_rcvd（类型 u_long） */
	u_long	ts_DT_rcvd;
	/* u_long/ts_XPD_rcvd：u：超长名称计数；网络协议栈字段 ts_XPD_rcvd（类型 u_long） */
	u_long	ts_XPD_rcvd;
	/* u_long/ts_AK_rcvd：u：超长名称计数；网络协议栈字段 ts_AK_rcvd（类型 u_long） */
	u_long	ts_AK_rcvd;
	/* u_long/ts_XAK_rcvd：u：超长名称计数；网络协议栈字段 ts_XAK_rcvd（类型 u_long） */
	u_long	ts_XAK_rcvd;
	/* u_long/ts_DR_rcvd：u：超长名称计数；网络协议栈字段 ts_DR_rcvd（类型 u_long） */
	u_long	ts_DR_rcvd;
	/* u_long/ts_DC_rcvd：u：超长名称计数；网络协议栈字段 ts_DC_rcvd（类型 u_long） */
	u_long	ts_DC_rcvd;
	/* u_long/ts_CR_rcvd：u：超长名称计数；网络协议栈字段 ts_CR_rcvd（类型 u_long） */
	u_long	ts_CR_rcvd;
	/* u_long/ts_CC_rcvd：u：超长名称计数；网络协议栈字段 ts_CC_rcvd（类型 u_long） */
	u_long	ts_CC_rcvd;

	/* u_long/ts_Eticks：u：超长名称计数；网络协议栈字段 ts_Eticks（类型 u_long） */
	u_long	ts_Eticks;
	/* u_long/ts_Eexpired：u：超长名称计数；网络协议栈字段 ts_Eexpired（类型 u_long） */
	u_long	ts_Eexpired;
	/* u_long/ts_Eset：u：超长名称计数；网络协议栈字段 ts_Eset（类型 u_long） */
	u_long	ts_Eset;
	/* u_long/ts_Ecan_act：u：超长名称计数；网络协议栈字段 ts_Ecan_act（类型 u_long） */
	u_long	ts_Ecan_act;
	/* u_long/ts_Cticks：u：超长名称计数；网络协议栈字段 ts_Cticks（类型 u_long） */
	u_long	ts_Cticks;
	/* u_long/ts_Cexpired：u：超长名称计数；网络协议栈字段 ts_Cexpired（类型 u_long） */
	u_long	ts_Cexpired;
	/* u_long/ts_Cset：u：超长名称计数；网络协议栈字段 ts_Cset（类型 u_long） */
	u_long	ts_Cset;
	/* u_long/ts_Ccan_act：u：超长名称计数；网络协议栈字段 ts_Ccan_act（类型 u_long） */
	u_long	ts_Ccan_act;
	/* u_long/ts_Ccan_inact：u：超长名称计数；网络协议栈字段 ts_Ccan_inact（类型 u_long） */
	u_long	ts_Ccan_inact;
	/* u_long/ts_Fdelack：u：超长名称计数；网络协议栈字段 ts_Fdelack（类型 u_long） */
	u_long	ts_Fdelack;
	/* u_long/ts_Fpruned：u：超长名称计数；网络协议栈字段 ts_Fpruned（类型 u_long） */
	u_long	ts_Fpruned;

	/* u_long/ts_concat_rcvd：u：超长名称计数；网络协议栈字段 ts_concat_rcvd（类型 u_long） */
	u_long	ts_concat_rcvd;

	/* u_long/ts_zdebug：u：超长名称计数；网络协议栈字段 ts_zdebug（类型 u_long） */
	u_long	ts_zdebug; /* zero dref to test timeout on conn estab tp_input.c */
	/* u_long/ts_ydebug：u：超长名称计数；网络协议栈字段 ts_ydebug（类型 u_long） */
	u_long ts_ydebug; /* throw away pseudo-random pkts tp_input.c */
	/* u_long/ts_unused5：u：超长名称计数；网络协议栈字段 ts_unused5（类型 u_long） */
	u_long ts_unused5;
	/* u_long/ts_unused：u：超长名称计数；网络协议栈字段 ts_unused（类型 u_long） */
	u_long ts_unused; /* kludged concat to test separation tp_emit.c */
	/* u_long/ts_vdebug：u：超长名称计数；网络协议栈字段 ts_vdebug（类型 u_long） */
	u_long ts_vdebug; /* kludge to test input size checking tp_emit.c */
	/* u_long/ts_unused4：u：超长名称计数；网络协议栈字段 ts_unused4（类型 u_long） */
	u_long ts_unused4;
	/* u_long/ts_ldebug：u：超长名称计数；网络协议栈字段 ts_ldebug（类型 u_long） */
	u_long ts_ldebug; /* faked a renegging of credit */

	/* u_long/ts_mb_small：u：超长名称计数；网络协议栈字段 ts_mb_small（类型 u_long） */
	u_long ts_mb_small;
	/* u_long/ts_mb_cluster：u：超长名称计数；网络协议栈字段 ts_mb_cluster（类型 u_long） */
	u_long ts_mb_cluster;
	/* u_long/ts_mb_len_distr：u：超长名称计数；ts：mb：数据长度（字节）：distr */
	u_long ts_mb_len_distr[17];

	/* u_long/ts_eot_input：u：超长名称计数；ts：eot：输入 */
	u_long ts_eot_input;
	/* u_long/ts_eot_user：u：超长名称计数；网络协议栈字段 ts_eot_user（类型 u_long） */
	u_long ts_eot_user;
	/* u_long/ts_EOT_sent：u：超长名称计数；网络协议栈字段 ts_EOT_sent（类型 u_long） */
	u_long	ts_EOT_sent;
	/* u_long/ts_tp0_conn：u：超长名称计数；网络协议栈字段 ts_tp0_conn（类型 u_long） */
	u_long ts_tp0_conn;
	/* u_long/ts_tp4_conn：u：超长名称计数；网络协议栈字段 ts_tp4_conn（类型 u_long） */
	u_long ts_tp4_conn;
	/* u_long/ts_quench：u：超长名称计数；网络协议栈字段 ts_quench（类型 u_long） */
	u_long ts_quench;
	/* u_long/ts_rcvdecbit：u：超长名称计数；网络协议栈字段 ts_rcvdecbit（类型 u_long） */
	u_long ts_rcvdecbit;

#define NRTT_CATEGORIES 4
	/*  The 4 categories are:
	 * 0 --> tp_flags: ~TPF_PEER_ON_SAMENET |  TPF_NL_PDN
	 * 1 --> tp_flags: ~TPF_PEER_ON_SAMENET | ~TPF_NL_PDN
	 * 2 --> tp_flags:  TPF_PEER_ON_SAMENET | ~TPF_NL_PDN
	 * 3 --> tp_flags:  TPF_PEER_ON_SAMENET |  TPF_NL_PDN
	 */
	int ts_rtt[NRTT_CATEGORIES];
	/* ts_rtv/NRTT_CATEGORIES：网络协议栈字段 ts_rtv（类型 int）；网络协议栈字段 NRTT_CATEGORIES（类型 int） */
	int ts_rtv[NRTT_CATEGORIES];

	/* u_long/ts_ackreason/_ACK_NUM_REASONS_：u：超长名称计数；网络协议栈字段 ts_ackreason（类型 u_long）；网络协议栈字段 _ACK_NUM_REASONS_（类型 u_long） */
	u_long ts_ackreason[_ACK_NUM_REASONS_];
		/*  ACK_DONT 0 / ACK_STRAT_EACH 0x1 / ACK_STRAT_FULLWIN 0x4
	  	 *	ACK_DUP 0x8 / ACK_EOT 0x10  / ACK_REORDER 0x20
	  	 *	ACK_USRRCV **
	  	 *	ACK_FCC **
		 */
} tp_stat ;
#define 	TP_PM_MAX			0xa /* 10 decimal */

#define IncStat(x) tp_stat./**/x/**/++

#ifdef TP_PERF_MEAS

#define PStat(Tpcb, X) (Tpcb)->tp_p_meas->/**/X/**/
#define IncPStat(Tpcb, X) if((Tpcb)->tp_perf_on) (Tpcb)->tp_p_meas->/**/X/**/++

/* BEWARE OF MACROS like this ^^^ must be sure it's surrounded by {} if
 * it's used in an if-else statement. 
 */


/* for perf measurement stuff: maximum window size it can handle */

/* 作用：网络协议栈中使用的 tp_pmeas 结构，字段含义见各成员注释 */
struct tp_pmeas {
		/* the first few are distributions as a fn of window size 
		 * only keep enough space for normal format plus 1 slot for
		 * extended format, in case any windows larger than 15 are used
		 */

		/* 
		 * tps_npdusent: for each call to tp_sbsend, we inc the 
		 * element representing the number of pdus sent in this call
		 */
		/* tps_win_lim_by_cdt/TP_PM_MAX：网络协议栈字段 tps_win_lim_by_cdt（类型 int）；网络协议栈字段 TP_PM_MAX（类型 int） */
		int		tps_win_lim_by_cdt[TP_PM_MAX+1]; 
		/* tps_win_lim_by_data/TP_PM_MAX：tps：win：lim：by：数据区；网络协议栈字段 TP_PM_MAX（类型 int） */
		int		tps_win_lim_by_data[TP_PM_MAX+1]; 
		/* 
		 * tps_sendtime: Each call to tp_sbsend() is timed.  For
		 * Each window size, we keep the running average of the time
		 * taken by tp_sbsend() for each window size.
		 */
		/* tps_sendtime/TP_PM_MAX：网络协议栈字段 tps_sendtime（类型 int）；网络协议栈字段 TP_PM_MAX（类型 int） */
		int	tps_sendtime[TP_PM_MAX+1]; 
		/*
		 * n_TMsendack: # times ack sent because timer went off
		 * n_ack_cuz_eot: # times ack sent due to EOTSDU on incoming packet
		 * n_ack_cuz_dup: # times ack sent for receiving a duplicate pkt.
		 * n_ack_cuz_fullwin: # times ack sent for receiving the full window.
		 * n_ack_cuz_doack: # times ack sent for having just reordered data.
		 */
		/* tps_n_TMsendack：网络协议栈字段 tps_n_TMsendack（类型 int） */
		int		tps_n_TMsendack;
		/* tps_n_ack_cuz_eot：网络协议栈字段 tps_n_ack_cuz_eot（类型 int） */
		int		tps_n_ack_cuz_eot;
		/* tps_n_ack_cuz_fullwin：网络协议栈字段 tps_n_ack_cuz_fullwin（类型 int） */
		int		tps_n_ack_cuz_fullwin;
		/* tps_n_ack_cuz_reorder：网络协议栈字段 tps_n_ack_cuz_reorder（类型 int） */
		int		tps_n_ack_cuz_reorder;
		/* tps_n_ack_cuz_dup：网络协议栈字段 tps_n_ack_cuz_dup（类型 int） */
		int		tps_n_ack_cuz_dup;
		/* tps_n_ack_cuz_strat：网络协议栈字段 tps_n_ack_cuz_strat（类型 int） */
		int		tps_n_ack_cuz_strat;
		/*
		 * when we send an ack: how much less than the "expected" window
		 * did we actually ack.  For example: if we last sent a credit
		 * of 10, and we're acking now for whatever reason, and have
		 * only received 6 since our last credit advertisement, we'll
		 * keep the difference, 4, in this variable.
		 */
		/* tps_ack_early/TP_PM_MAX：网络协议栈字段 tps_ack_early（类型 int）；网络协议栈字段 TP_PM_MAX（类型 int） */
		int		tps_ack_early[TP_PM_MAX+1]; 
		/*
		 * when we ack, for the # pkts we actually acked w/ this ack,
		 * how much cdt are we advertising?
		 * [ size of window acknowledged ] [ cdt we're giving ]
		 */
		/* tps_cdt_acked/TP_PM_MAX/TP_PM_MAX：网络协议栈字段 tps_cdt_acked（类型 int）；网络协议栈字段 TP_PM_MAX（类型 int）；网络协议栈字段 TP_PM_MAX（类型 int） */
		int		tps_cdt_acked[TP_PM_MAX+1][TP_PM_MAX+1]; 

		/* tps_AK_sent：网络协议栈字段 tps_AK_sent（类型 int） */
		int 	tps_AK_sent;
		/* tps_XAK_sent：网络协议栈字段 tps_XAK_sent（类型 int） */
		int 	tps_XAK_sent;
		/* tps_DT_sent：网络协议栈字段 tps_DT_sent（类型 int） */
		int 	tps_DT_sent;
		/* tps_XPD_sent：网络协议栈字段 tps_XPD_sent（类型 int） */
		int 	tps_XPD_sent;
		/* tps_AK_rcvd：网络协议栈字段 tps_AK_rcvd（类型 int） */
		int 	tps_AK_rcvd;
		/* tps_XAK_rcvd：网络协议栈字段 tps_XAK_rcvd（类型 int） */
		int 	tps_XAK_rcvd;
		/* tps_DT_rcvd：网络协议栈字段 tps_DT_rcvd（类型 int） */
		int 	tps_DT_rcvd;
		/* tps_XPD_rcvd：网络协议栈字段 tps_XPD_rcvd（类型 int） */
		int 	tps_XPD_rcvd;

		/* Nb_from_sess：Nb：来源地址：sess */
		int		Nb_from_sess;
		/* Nb_to_sess：Nb：目标地址：sess */
		int		Nb_to_sess;
		/* Nb_to_ll：Nb：目标地址：ll */
		int		Nb_to_ll;
		/* Nb_from_ll：Nb：来源地址：ll */
		int		Nb_from_ll;
};

#define  IFPERF(tpcb)  if (tpcb->tp_perf_on && tpcb->tp_p_meas) {
#define  ENDPERF }

#else

int PStat_Junk;
#define PStat(tpcb, x)  PStat_Junk
#define IncPStat(tpcb, x)  /* no-op */
#define tpmeas(a,b,c,d,e,f) 0

#define IFPERF(x)	if (0) {
#define ENDPERF }

#endif /* TP_PERF_MEAS */

#endif /* __TP_STAT__ */
