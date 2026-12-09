/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */
/*
 * Device definitions for the i82586 generally and the 3com ec507
 * ISA bus ethernet controller.
 */
/*
 * Intermediate System Control Block pointer
 */
/* 作用：体系结构相关代码中使用的 ec_iscp 结构，字段含义见各成员注释 */
struct	ec_iscp {
	/* u_short/busy：体系结构相关代码字段 u_short（类型 u_short）；忙标记 */
	u_short	busy;
	/* u_short/scb_off：体系结构相关代码字段 u_short（类型 u_short）；scb：偏移量 */
	u_short	scb_off;
	/* caddr_t/scb_base：体系结构相关代码字段 caddr_t（类型 caddr_t）；scb：基址 */
	caddr_t	scb_base;
};
/*
 * System Control Block
 */
/* 作用：体系结构相关代码中使用的 ec_scb 结构，字段含义见各成员注释 */
struct	ec_scb {
	/* u_short/status：体系结构相关代码字段 u_short（类型 u_short）；状态 */
	u_short status;
#define CX		0x8000
#define FR		0x4000
#define CNA		0x2000
#define RNR		0x1000
#define CU_STATE	0x700
#define	CUS_IDLE	0x000
#define	CUS_SUSPENDED	0x100
#define	CUS_ACTIVE	0x200
#define RU_STATE	0x70
#define	RUS_IDLE	0x00
#define	RUS_SUSPENDED	0x10
#define	RUS_OVERRUN	0x20
#define	RUS_READY	0x40
	u_short command;
#define	CU_NOP		0
#define CU_START	0x100
#define RU_NOP		0
#define	RU_START	0x100
#define	RU_ABORT	0x400
#define	ACK_CX		0x8000
#define	ACK_RX		0x4000
#define ACK_CNA		0x2000
#define ACK_RNR		0x1000
	u_short	cbl_off;
	/* u_short/rfa_off：体系结构相关代码字段 u_short（类型 u_short）；rfa：偏移量 */
	u_short	rfa_off;
	/* 作用：体系结构相关代码中使用的 errors 结构，字段含义见各成员注释 */
	struct	errors {
		/* u_short/crc：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 crc（类型 u_short） */
		u_short crc;
		/* u_short/alignment：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 alignment（类型 u_short） */
		u_short alignment;
		/* u_short/resource：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 resource（类型 u_short） */
		u_short resource;
		/* u_short/overrun：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 overrun（类型 u_short） */
		u_short overrun;
	} scb_errs;
};

/*
 * Individual Address Setup
 */
/* 作用：体系结构相关代码中使用的 ec_iasetup 结构，字段含义见各成员注释 */
struct ec_iasetup {
	/* u_short/com0：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 com0（类型 u_short） */
	u_short	com0;
#define	COM0_A	0x1000
#define	COM0_OK	0x2000
#define	COM0_B	0x4000
#define	COM0_C	0x8000
	u_short	com1;
#define	COM1_IASETUP	0x1
#define	COM1_I	0x2000
#define	COM1_S	0x4000
#define	COM1_EL	0x8000
	u_short	next_off;
	/* u_char/srcaddr：体系结构相关代码字段 u_char（类型 u_char）；源地址 */
	u_char	srcaddr[6];
};
	
/*
 * Load Multicast Addresses
 */

/* 作用：体系结构相关代码中使用的 ec_mcsetup 结构，字段含义见各成员注释 */
struct ec_mcsetup {
	/* u_short/com0：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 com0（类型 u_short） */
	u_short	com0;
	/* u_short/com1：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 com1（类型 u_short） */
	u_short	com1;
#define COM1_MCSETUP	0x3
	u_short	next_off;
	/* u_short/count：体系结构相关代码字段 u_short（类型 u_short）；计数 */
	u_short	count;		/* number of bytes, 14 bits only */
	/* char	mcaddrs[6];	/* white lie, data goes here */
};

/*
 * Transmit Command
 */
/* 作用：体系结构相关代码中使用的 ec_transmit 结构，字段含义见各成员注释 */
struct	ec_transmit {
	/* u_short/com0：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 com0（类型 u_short） */
	u_short com0;
#define COLLISIONS(p) (p->com0 & 0xf)
#define EXCOL		0x10	/* Excessive Collisions, Aborted */
#define HEARTBEAT	0x20	/* CDT signal monitored and OK (good) */
#define TXDEFFERED	0x40	/* ``due to Previous Link Activity'' */
#define	DMALATE		0x80	/* DMA underrun */
#define	NOCTS		0x100	/* Transmission stopped due to ... */
#define	NOCARSENSE	0x200	/* Loss of Carrier sense during TX */
#define	LATECOLL	0x400	/* Late Collision detected */
#define TXERRS		0x7d0	/* Various Bad Things */
	u_short	com1;
#define COM1_TRANSMIT	0x4
	u_short	next_off;
	/* u_short/tbd_off：体系结构相关代码字段 u_short（类型 u_short）；tbd：偏移量 */
	u_short tbd_off;
	/* u_char/dstaddr：体系结构相关代码字段 u_char（类型 u_char）；目的地址 */
	u_char	dstaddr[6];
	/* u_short/proto：体系结构相关代码字段 u_short（类型 u_short）；协议号 */
	u_short	proto;		/* Length for 802.3 */
/*
 * };	 struct	ec_tba {
 *
 * Transmit Buffer Descriptor
 * This really should be a separate structure,
 * but it will be convenient to lump them together.
 */
	/* u_short/count：体系结构相关代码字段 u_short（类型 u_short）；计数 */
	u_short	count;
	/* u_short/next_tbd_off：体系结构相关代码字段 u_short（类型 u_short）；指向下一个节点：tbd：偏移量 */
	u_short next_tbd_off;
	/* caddr_t/buffer：体系结构相关代码字段 caddr_t（类型 caddr_t）；数据缓冲区 */
	caddr_t	buffer;
};

/*
 * Receive Frame Descriptor
 */
/* 作用：体系结构相关代码中使用的 ec_rfd 结构，字段含义见各成员注释 */
struct	ec_rfd {
	/* u_short/rfd0：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 rfd0（类型 u_short） */
	u_short	rfd0;
	/* u_short/rfd1：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 rfd1（类型 u_short） */
	u_short rfd1;
	/* u_short/next_off：体系结构相关代码字段 u_short（类型 u_short）；指向下一个节点：偏移量 */
	u_short	next_off;
	/* u_short/rbd_off：体系结构相关代码字段 u_short（类型 u_short）；rbd：偏移量 */
	u_short rbd_off;
	/* ether_header/eh：体系结构相关代码字段 ether_header（类型 struct）；体系结构相关代码字段 eh（类型 struct） */
	struct	ether_header eh;
	/* u_short/mbz：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 mbz（类型 u_short） */
	u_short	mbz;
/*
 * };	struct	ec_rbd {
 *
 * Receive Buffer Descriptor
 */
	/* u_short/count：体系结构相关代码字段 u_short（类型 u_short）；计数 */
	u_short	count;
#define RBD_EOF	0x8000
#define RBD_F	0x4000
	u_short	next_rbd_off;
	/* caddr_t/buffer：体系结构相关代码字段 caddr_t（类型 caddr_t）；数据缓冲区 */
	caddr_t	buffer;
	/* u_short/size：体系结构相关代码字段 u_short（类型 u_short）；对象/缓冲区大小 */
	u_short	size;
	/* u_short/mbz2：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 mbz2（类型 u_short） */
	u_short	mbz2;
};

/*
 * Set Operating Parameters
 */
/* 作用：体系结构相关代码中使用的 ec_82586params 结构，字段含义见各成员注释 */
struct	ec_82586params {
	/* u_char/count：体系结构相关代码字段 u_char（类型 u_char）；计数 */
	u_char	count;
	/* u_char/fifolimit：体系结构相关代码字段 u_char（类型 u_char）；体系结构相关代码字段 fifolimit（类型 u_char） */
	u_char	fifolimit;
	/* u_char/save_bad_frames：体系结构相关代码字段 u_char（类型 u_char）；体系结构相关代码字段 save_bad_frames（类型 u_char） */
	u_char	save_bad_frames;
	/* u_char/data1：体系结构相关代码字段 u_char（类型 u_char）；体系结构相关代码字段 data1（类型 u_char） */
	u_char	data1;		/* addr len, no src ins, lpbk, prmble */
	/* u_char/priority：体系结构相关代码字段 u_char（类型 u_char）；优先级 */
	u_char	priority;
	/* u_char/ifspacing：体系结构相关代码字段 u_char（类型 u_char）；体系结构相关代码字段 ifspacing（类型 u_char） */
	u_char	ifspacing;
	/* u_char/mbz1：体系结构相关代码字段 u_char（类型 u_char）；体系结构相关代码字段 mbz1（类型 u_char） */
	u_char	mbz1;
	/* u_char/data2：体系结构相关代码字段 u_char（类型 u_char）；体系结构相关代码字段 data2（类型 u_char） */
	u_char	data2;		/* max restries, slot time high */
	/* u_char/promisc：体系结构相关代码字段 u_char（类型 u_char）；体系结构相关代码字段 promisc（类型 u_char） */
	u_char	promisc;	/* brddis, mnch/nrz, tnocr, crc16, bstf, pad */
#define M_PROMISC 1
#define M_TNOCR 8
	u_char	cdf_cds;	/* carrier detect/sense filter(length) & src */
	/* u_char/min_frame_len：体系结构相关代码字段 u_char（类型 u_char）；最小值：frame：数据长度（字节） */
	u_char	min_frame_len;
	/* u_char/mbz2：体系结构相关代码字段 u_char（类型 u_char）；体系结构相关代码字段 mbz2（类型 u_char） */
	u_char	mbz2[3];
};

/* 作用：体系结构相关代码中使用的 ec_configure 结构，字段含义见各成员注释 */
struct	ec_configure {
	/* u_short/com0：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 com0（类型 u_short） */
	u_short	com0;
	/* u_short/com1：体系结构相关代码字段 u_short（类型 u_short）；体系结构相关代码字段 com1（类型 u_short） */
	u_short com1;
#define COM1_CONFIGURE	0x2
	u_short next_off;
	/* ec_82586params/modes：以太网控制器：82586params；体系结构相关代码字段 modes（类型 struct） */
	struct ec_82586params modes;
};
#define ECMTU	1518
#define ECMINSIZE 64
#define NTXBUF	2
#define	NRXBUF	8

/* 作用：体系结构相关代码中使用的 ec_mem 结构，字段含义见各成员注释 */
struct	ec_mem {
	/* ec_iscp/iscp：以太网控制器：iscp；体系结构相关代码字段 iscp（类型 struct） */
	struct	ec_iscp iscp;
	/* ec_scb/scb：以太网控制器：scb；体系结构相关代码字段 scb（类型 struct） */
	struct	ec_scb scb;
	/* ec_transmit/tcom/NTXBUF：以太网控制器：transmit；体系结构相关代码字段 tcom（类型 struct）；体系结构相关代码字段 NTXBUF（类型 struct） */
	struct	ec_transmit tcom[NTXBUF];
	/* ec_rfd/rcom/NRXBUF：以太网控制器：rfd；体系结构相关代码字段 rcom（类型 struct）；体系结构相关代码字段 NRXBUF（类型 struct） */
	struct	ec_rfd rcom[NRXBUF];
	/* ec_configure/config：以太网控制器：configure；体系结构相关代码字段 config（类型 struct） */
	struct	ec_configure config;
	/* ec_iasetup/iasetup：以太网控制器：iasetup；体系结构相关代码字段 iasetup（类型 struct） */
	struct	ec_iasetup iasetup;
	/* ec_mcsetup/mcsetup：以太网控制器：mcsetup；体系结构相关代码字段 mcsetup（类型 struct） */
	struct	ec_mcsetup mcsetup;
	/* txbuf/NTXBUF/ECMTU：体系结构相关代码字段 txbuf（类型 char）；体系结构相关代码字段 NTXBUF（类型 char）；体系结构相关代码字段 ECMTU（类型 char） */
	char	txbuf[NTXBUF][ECMTU];
	/* rxbuf/NRXBUF/ECMTU：体系结构相关代码字段 rxbuf（类型 char）；体系结构相关代码字段 NRXBUF（类型 char）；体系结构相关代码字段 ECMTU（类型 char） */
	char	rxbuf[NRXBUF][ECMTU];
};

/* 作用：体系结构相关代码中使用的 ec_ports 结构，字段含义见各成员注释 */
struct ec_ports {
	/* u_char/data：体系结构相关代码字段 u_char（类型 u_char）；数据区 */
	u_char	data[6];
	/* u_char/creg：体系结构相关代码字段 u_char（类型 u_char）；体系结构相关代码字段 creg（类型 u_char） */
	u_char	creg;
#define R_ECID	0x00
#define R_ETHER	0x01
#define R_REV	0x02
#define R_IEN	0x04
#define R_INT	0x08
#define R_LAD	0x10
#define R_LPB	0x20
#define R_CA	0x40
#define R_NORST	0x80
	u_char	mbz0[3];
	/* u_char/port_ic：体系结构相关代码字段 u_char（类型 u_char）；端口号：ic */
	u_char	port_ic;
	/* u_char/port_ca：体系结构相关代码字段 u_char（类型 u_char）；端口号：ca */
	u_char	port_ca;
	/* u_char/mbz1：体系结构相关代码字段 u_char（类型 u_char）；体系结构相关代码字段 mbz1（类型 u_char） */
	u_char	mbz1;
	/* u_char/rom_conf：体系结构相关代码字段 u_char（类型 u_char）；体系结构相关代码字段 rom_conf（类型 u_char） */
	u_char	rom_conf;
	/* u_char/ram_conf：体系结构相关代码字段 u_char（类型 u_char）；体系结构相关代码字段 ram_conf（类型 u_char） */
	u_char	ram_conf;
	/* u_char/int_conf：体系结构相关代码字段 u_char（类型 u_char）；体系结构相关代码字段 int_conf（类型 u_char） */
	u_char	int_conf;
};
