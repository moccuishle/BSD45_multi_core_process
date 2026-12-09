/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */


/*
 * SGS Thompson MK5205 structures and registers
 */

/* 
 * Device Control Ports (Multiplexed CSR's)
 */
/* 作用：体系结构相关代码中使用的 sgcp 结构，字段含义见各成员注释 */
struct sgcp {
	/* u_short/sgcp_rdp：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 sgcp_rdp（类型 u_short） */
	u_short	sgcp_rdp;
	/* u_short/sgcp_rap：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 sgcp_rap（类型 u_short） */
	u_short	sgcp_rap;
};

/*
 * Operating Parameters for timers etc.
 * (Suitable for reseting by ioctl).
 */ 
/* 作用：体系结构相关代码中使用的 sgop 结构，字段含义见各成员注释 */
struct sgop {
	/* u_short/lsaddr：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 lsaddr（类型 u_short） */
	u_short	lsaddr;
	/* u_short/rsaddr：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 rsaddr（类型 u_short） */
	u_short	rsaddr;
	/* u_short/n1：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 n1（类型 u_short） */
	u_short	n1;
	/* u_short/n2_scale：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 n2_scale（类型 u_short） */
	u_short	n2_scale;
	/* u_short/t1：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 t1（类型 u_short） */
	u_short	t1;
	/* u_short/t3：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 t3（类型 u_short） */
	u_short	t3;
	/* u_short/tp：体系结构相关代码字段 u_short（类型 u_short）；终端指针 */
	u_short	tp;
};

/*
 * Common addressing element rife through chip
 */
/* 作用：体系结构相关代码中使用的 sgae 结构，字段含义见各成员注释 */
struct sgae {
	/* u_short/f_hi：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 f_hi（类型 u_short） */
	u_short	f_hi;
	/* u_short/lo：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 lo（类型 u_short） */
	u_short	lo;
};
/*
 * Common format for tx/rx descriptors
 */

/* 作用：体系结构相关代码中使用的 sgdx 结构，字段含义见各成员注释 */
struct sgdx {
	/* sgae/sgdx_ae：体系结构相关代码字段 sgae（类型 struct）；体系结构相关代码字段 sgdx_ae（类型 struct） */
	struct	sgae sgdx_ae;
#define		sgdx_flags sgdx_ae.f_hi
#define		sgdx_addr sgdx_ae.lo
	short	sgdx_bcnt;
	/* sgdx_mcnt：体系结构相关代码字段 sgdx_mcnt（类型 short） */
	short	sgdx_mcnt;
};

/*
 * Interpretation of reported errors 
 */
/* 作用：体系结构相关代码中使用的 sger 结构，字段含义见各成员注释 */
struct sger {
	/* u_short/sger_bad：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 sger_bad（类型 u_short） */
	u_short	sger_bad;
	/* u_short/sger_t1timo：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 sger_t1timo（类型 u_short） */
	u_short	sger_t1timo;
	/* u_short/sger_frmr：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 sger_frmr（类型 u_short） */
	u_short	sger_frmr;
	/* u_short/sger_txrej：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 sger_txrej（类型 u_short） */
	u_short	sger_txrej;
	/* u_short/sger_rxrej：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 sger_rxrej（类型 u_short） */
	u_short	sger_rxrej;
	/* u_short/sger_short：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 sger_short（类型 u_short） */
	u_short	sger_short;
};

/*
 * Status buffer, paired bytes hi order low order
 */
/* 作用：体系结构相关代码中使用的 sgsb 结构，字段含义见各成员注释 */
struct sgsb {
	/* u_short/sgsb_vrvs：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 sgsb_vrvs（类型 u_short） */
	u_short	sgsb_vrvs;
	/* u_short/sgsb_lsrs：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 sgsb_lsrs（类型 u_short） */
	u_short	sgsb_lsrs;
	/* u_short/sgsb_phzva：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 sgsb_phzva（类型 u_short） */
	u_short	sgsb_phzva;
	/* u_short/sgsb_hirxcnt：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 sgsb_hirxcnt（类型 u_short） */
	u_short	sgsb_hirxcnt;
	/* u_short/sgsb_lorxcnt：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 sgsb_lorxcnt（类型 u_short） */
	u_short	sgsb_lorxcnt;
	/* u_short/sgsb_hitxcnt：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 sgsb_hitxcnt（类型 u_short） */
	u_short	sgsb_hitxcnt;
	/* u_short/sgsb_lotxcnt：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 sgsb_lotxcnt（类型 u_short） */
	u_short	sgsb_lotxcnt;
};

#define SGMTU 1032
#define SGRBUF 16
#define SGRBUF_LOG2 4
#define SG_RLEN (SGRBUF_LOG2 << 12)
#define SGTBUF 8
#define SGTBUF_LOG2 3
#define SG_TLEN (SGTBUF_LOG2 << 12)

/*
 * APC-PCX RAM
 */

/* 作用：体系结构相关代码中使用的 apc_mem 结构，字段含义见各成员注释 */
struct apc_mem {
	/* Initialization Block */
	/* u_short/apc_mode：体系结构相关代码字段 u_short（类型 u_short）；apc：模式/访问权限 */
	u_short	apc_mode;
	/* sgop/apc_sgop：体系结构相关代码字段 sgop（类型 struct）；体系结构相关代码字段 apc_sgop（类型 struct） */
	struct	sgop apc_sgop;
	/* sgae/apc_rxdd：体系结构相关代码字段 sgae（类型 struct）；体系结构相关代码字段 apc_rxdd（类型 struct） */
	struct	sgae apc_rxdd;
	/* sgae/apc_txdd：体系结构相关代码字段 sgae（类型 struct）；体系结构相关代码字段 apc_txdd（类型 struct） */
	struct	sgae apc_txdd;
	/* sgdx/apc_txtid：体系结构相关代码字段 sgdx（类型 struct）；体系结构相关代码字段 apc_txtid（类型 struct） */
	struct	sgdx apc_txtid;
	/* sgdx/apc_rxtid：体系结构相关代码字段 sgdx（类型 struct）；体系结构相关代码字段 apc_rxtid（类型 struct） */
	struct	sgdx apc_rxtid;
	/* sgae/apc_stdd：体系结构相关代码字段 sgae（类型 struct）；体系结构相关代码字段 apc_stdd（类型 struct） */
	struct	sgae apc_stdd;
	/* sger/apc_sger：体系结构相关代码字段 sger（类型 struct）；体系结构相关代码字段 apc_sger（类型 struct） */
	struct	sger apc_sger;
	/* sgsb/apc_sgsb：体系结构相关代码字段 sgsb（类型 struct）；体系结构相关代码字段 apc_sgsb（类型 struct） */
	struct	sgsb apc_sgsb;		/* Status Buffer */
	/* sgdx/apc_rxmd/SGRBUF：体系结构相关代码字段 sgdx（类型 struct）；体系结构相关代码字段 apc_rxmd（类型 struct）；体系结构相关代码字段 SGRBUF（类型 struct） */
	struct	sgdx apc_rxmd[SGRBUF];	/* Receive Message Descriptors */
	/* sgdx/apc_txmd/SGTBUF：体系结构相关代码字段 sgdx（类型 struct）；体系结构相关代码字段 apc_txmd（类型 struct）；体系结构相关代码字段 SGTBUF（类型 struct） */
	struct	sgdx apc_txmd[SGTBUF];	/* Transmit Message Descriptors */
	/* apc_rbuf/SGRBUF/SGMTU：体系结构相关代码字段 apc_rbuf（类型 char）；体系结构相关代码字段 SGRBUF（类型 char）；体系结构相关代码字段 SGMTU（类型 char） */
	char	apc_rbuf[SGRBUF][SGMTU]; /* Receive Message Buffers */
	/* apc_tbuf/SGTBUF/SGMTU：体系结构相关代码字段 apc_tbuf（类型 char）；体系结构相关代码字段 SGTBUF（类型 char）；体系结构相关代码字段 SGMTU（类型 char） */
	char	apc_tbuf[SGTBUF][SGMTU]; /* Transmit Message Buffers */
	/* apc_rxidbuf/SGMTU：体系结构相关代码字段 apc_rxidbuf（类型 char）；体系结构相关代码字段 SGMTU（类型 char） */
	char	apc_rxidbuf[SGMTU];
	/* apc_txidbuf/SGMTU：体系结构相关代码字段 apc_txidbuf（类型 char）；体系结构相关代码字段 SGMTU（类型 char） */
	char	apc_txidbuf[SGMTU];
};
/*
 * APC-PCX registers
 */
/* 作用：体系结构相关代码中使用的 apc_reg 结构，字段含义见各成员注释 */
struct apc_reg {
	/* sgcp/axr_sgcp：体系结构相关代码字段 sgcp（类型 struct）；体系结构相关代码字段 axr_sgcp（类型 struct） */
	struct	sgcp axr_sgcp[2];
	/* u_char/arx_pad0：体系结构相关代码字段 u_char（类型 u_char）；体系结构相关代码字段 arx_pad0（类型 u_char） */
	u_char	arx_pad0[4];
	/* u_char/axr_cnt0：体系结构相关代码字段 u_char（类型 u_char）；体系结构相关代码字段 axr_cnt0（类型 u_char） */
	u_char	axr_cnt0;
	/* u_char/axr_cnt1：体系结构相关代码字段 u_char（类型 u_char）；体系结构相关代码字段 axr_cnt1（类型 u_char） */
	u_char	axr_cnt1;
	/* u_char/axr_cnt2：体系结构相关代码字段 u_char（类型 u_char）；体系结构相关代码字段 axr_cnt2（类型 u_char） */
	u_char	axr_cnt2;
	/* u_char/axr_ccr：体系结构相关代码字段 u_char（类型 u_char）；体系结构相关代码字段 axr_ccr（类型 u_char） */
	u_char	axr_ccr;
	/* u_char/axr_mode：体系结构相关代码字段 u_char（类型 u_char）；axr：模式/访问权限 */
	u_char	axr_mode;
	/* u_char/axr_pad1：体系结构相关代码字段 u_char（类型 u_char）；体系结构相关代码字段 axr_pad1（类型 u_char） */
	u_char	axr_pad1;
	/* u_char/axr_status：体系结构相关代码字段 u_char（类型 u_char）；axr：状态 */
	u_char	axr_status;
	/* u_char/axr_pad2：体系结构相关代码字段 u_char（类型 u_char）；体系结构相关代码字段 axr_pad2（类型 u_char） */
	u_char	axr_pad2;
	/* u_char/axr_altmode：体系结构相关代码字段 u_char（类型 u_char）；体系结构相关代码字段 axr_altmode（类型 u_char） */
	u_char	axr_altmode;
	/* u_char/axr_pad3：体系结构相关代码字段 u_char（类型 u_char）；体系结构相关代码字段 axr_pad3（类型 u_char） */
	u_char	axr_pad3[11];
};

/*
 * Hardware tweaking
 */
/* 作用：体系结构相关代码中使用的 apc_modes 结构，字段含义见各成员注释 */
struct apc_modes {
	/* sgop/apm_sgop：体系结构相关代码字段 sgop（类型 struct）；体系结构相关代码字段 apm_sgop（类型 struct） */
	struct	sgop apm_sgop;	/* tweak timers */
	/* u_char/apm_txwin：体系结构相关代码字段 u_char（类型 u_char）；体系结构相关代码字段 apm_txwin（类型 u_char） */
	u_char	apm_txwin;	/* set parameter for transmit window */
	/* u_char/apm_apxmode：体系结构相关代码字段 u_char（类型 u_char）；体系结构相关代码字段 apm_apxmode（类型 u_char） */
	u_char	apm_apxmode;
	/* u_char/apm_apxaltmode：体系结构相关代码字段 u_char（类型 u_char）；体系结构相关代码字段 apm_apxaltmode（类型 u_char） */
	u_char	apm_apxaltmode;
	/* u_char/apm_iftype：体系结构相关代码字段 u_char（类型 u_char）；体系结构相关代码字段 apm_iftype（类型 u_char） */
	u_char	apm_iftype;	/* someday indicate PPP vs X.25 */
};

#define	SIOCSIFMODE	_IOW('i', 127, struct apc_modes) /* set parameters */

/* TX RX descriptor bits */
#define SG_OWN 0x8000
#define SG_SLF 0x2000
#define SG_ELF 0x1000
#define	SG_TUI 0x800

/* CSR0 quantities */
#define SG_TDMD	0x8000
#define SG_STOPPED 0x4000
#define SG_DTX	0x2000
#define SG_DRX	0x1000
#define SG_TXON 0x800
#define SG_RXON 0x400
#define SG_INEA 0x200
#define SG_INTR 0x100
#define SG_MERR 0x80
#define SG_MISS 0x40
#define SG_ROR	0x20
#define SG_TUR	0x10
#define SG_PINT 0x8
#define SG_TINT 0x4
#define SG_RINT 0x2

/* CSR1 quantities */
#define SG_UAV	0x4000
#define SG_PAV	0x40
#define SG_STOP	0
#define SG_INIT	(2 << 8)
#define SG_TRANS (3 << 8)
#define SG_STAT	(4 << 8)

#define SG_PROM	0x400
#define SG_UIE	0x200
#define SG_BSWAP 0x20
