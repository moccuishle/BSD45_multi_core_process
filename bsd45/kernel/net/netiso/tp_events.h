/* $Header$ */
/* $Source$ */
/* 作用：网络协议栈中使用的 tp_event 结构，字段含义见各成员注释 */
struct tp_event {
	/* ev_number：网络协议栈字段 ev_number（类型 int） */
	int ev_number;
	 /* timeval/e_time：网络协议栈字段 timeval（类型 struct）；a.out 头：时间戳 */
	 struct timeval e_time; 
#define TM_inact 0x0
#define TM_retrans 0x1
#define TM_sendack 0x2
#define TM_notused 0x3

	union{
/* 作用：匿名结构体，用于把相关字段组合成一个局部数据单位 */
struct { SeqNum e_low; SeqNum e_high; int e_retrans; } EV_TM_reference;

#define TM_reference 0x4
/* 作用：匿名结构体，用于把相关字段组合成一个局部数据单位 */
struct { SeqNum e_low; SeqNum e_high; int e_retrans; } EV_TM_data_retrans;

#define TM_data_retrans 0x5
/* 作用：匿名结构体，用于把相关字段组合成一个局部数据单位 */
struct {
				  /* u_char/e_reason：网络协议栈字段 u_char（类型 u_char）；a.out 头：reason */
				  u_char		e_reason;
				} EV_ER_TPDU;

#define ER_TPDU 0x6
/* 作用：匿名结构体，用于把相关字段组合成一个局部数据单位 */
struct { struct mbuf 	*e_data;	/* first field */
				  /* e_datalen：a.out 头：datalen */
				  int 			e_datalen; /* 2nd field */
				  /* u_int/e_cdt：网络协议栈字段 u_int（类型 u_int）；a.out 头：cdt */
				  u_int			e_cdt;
				} EV_CR_TPDU;

#define CR_TPDU 0x7
/* 作用：匿名结构体，用于把相关字段组合成一个局部数据单位 */
struct { struct mbuf 	*e_data;	/* first field */
				  /* e_datalen：a.out 头：datalen */
				  int 			e_datalen; /* 2nd field */
				  /* u_short/e_sref：网络协议栈字段 u_short（类型 u_short）；a.out 头：sref */
				  u_short		e_sref;
				  /* u_char/e_reason：网络协议栈字段 u_char（类型 u_char）；a.out 头：reason */
				  u_char		e_reason;
				} EV_DR_TPDU;

#define DR_TPDU 0x8
#define DC_TPDU 0x9
/* 作用：匿名结构体，用于把相关字段组合成一个局部数据单位 */
struct { struct mbuf 	*e_data;	/* first field */
				  /* e_datalen：a.out 头：datalen */
				  int 			e_datalen; /* 2nd field */
				  /* u_short/e_sref：网络协议栈字段 u_short（类型 u_short）；a.out 头：sref */
				  u_short		e_sref;
				  /* u_int/e_cdt：网络协议栈字段 u_int（类型 u_int）；a.out 头：cdt */
				  u_int			e_cdt;
				} EV_CC_TPDU;

#define CC_TPDU 0xa
/* 作用：匿名结构体，用于把相关字段组合成一个局部数据单位 */
struct { u_int			e_cdt;	
				  /* SeqNum/e_seq：序号：数量；a.out 头：序号 */
				  SeqNum 	 	e_seq;		
				  /* SeqNum/e_subseq：序号：数量；a.out 头：subseq */
				  SeqNum 	 	e_subseq;		
				  /* u_char/e_fcc_present：网络协议栈字段 u_char（类型 u_char）；a.out 头：fcc：present */
				  u_char 	 	e_fcc_present;		
				} EV_AK_TPDU;

#define AK_TPDU 0xb
/* 作用：匿名结构体，用于把相关字段组合成一个局部数据单位 */
struct { struct mbuf	*e_data; 	/* first field */
				  /* e_datalen：a.out 头：datalen */
				  int 			e_datalen; /* 2nd field */
				  /* u_int/e_eot：网络协议栈字段 u_int（类型 u_int）；a.out 头：eot */
				  u_int 		e_eot;
				  /* SeqNum/e_seq：序号：数量；a.out 头：序号 */
				  SeqNum		e_seq; 
				} EV_DT_TPDU;

#define DT_TPDU 0xc
/* 作用：匿名结构体，用于把相关字段组合成一个局部数据单位 */
struct { struct mbuf 	*e_data;	/* first field */
				  /* e_datalen：a.out 头：datalen */
				  int 			e_datalen; 	/* 2nd field */
				  /* SeqNum/e_seq：序号：数量；a.out 头：序号 */
				  SeqNum 		e_seq;	
				} EV_XPD_TPDU;

#define XPD_TPDU 0xd
/* 作用：匿名结构体，用于把相关字段组合成一个局部数据单位 */
struct { SeqNum 		e_seq;		} EV_XAK_TPDU;

#define XAK_TPDU 0xe
#define T_CONN_req 0xf
/* 作用：匿名结构体，用于把相关字段组合成一个局部数据单位 */
struct { u_char		e_reason; 	} EV_T_DISC_req;

#define T_DISC_req 0x10
#define T_LISTEN_req 0x11
#define T_DATA_req 0x12
#define T_XPD_req 0x13
#define T_USR_rcvd 0x14
#define T_USR_Xrcvd 0x15
#define T_DETACH 0x16
#define T_NETRESET 0x17
#define T_ACPT_req 0x18
	}ev_union;
};/* end struct event */

#define tp_NEVENTS 0x19

#define ATTR(X)ev_union.EV_/**/X/**/
