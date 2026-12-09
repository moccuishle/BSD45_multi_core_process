/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#define UD_TPDU_type	0x40	/* packet type */

#define CLTPOVAL_SRC	0xc1	/* Source TSAP -- required */
#define CLTPOVAL_DST	0xc2	/* Destination TSAP -- required */
#define CLTPOVAL_CSM	0xc3	/* Checksum parameter -- optional */

/* 作用：网络协议栈中使用的 cltpstat 结构，字段含义见各成员注释 */
struct	cltpstat {
	/* cltps_hdrops：网络协议栈字段 cltps_hdrops（类型 int） */
	int	cltps_hdrops;
	/* cltps_badsum：网络协议栈字段 cltps_badsum（类型 int） */
	int	cltps_badsum;
	/* cltps_badlen：网络协议栈字段 cltps_badlen（类型 int） */
	int	cltps_badlen;
	/* cltps_noport：网络协议栈字段 cltps_noport（类型 int） */
	int	cltps_noport;
	/* cltps_ipackets：网络协议栈字段 cltps_ipackets（类型 int） */
	int	cltps_ipackets;
	/* cltps_opackets：网络协议栈字段 cltps_opackets（类型 int） */
	int	cltps_opackets;
};

#ifdef KERNEL
struct	isopcb cltb;
struct	cltpstat cltpstat;
#endif
