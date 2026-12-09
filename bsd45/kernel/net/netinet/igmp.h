/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/* Internet Group Management Protocol (IGMP) definitions. */

/*
 * IGMP packet format.
 */
/* 作用：IGMP 报文首部 */
struct igmp {
	/* u_char/igmp_type：网络协议栈字段 u_char（类型 u_char）；igmp：类型 */
	u_char		igmp_type;	/* version & type of IGMP message  */
	/* u_char/igmp_code：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 igmp_code（类型 u_char） */
	u_char		igmp_code;	/* unused, should be zero          */
	/* u_short/igmp_cksum：网络协议栈字段 u_short（类型 u_short）；网络协议栈字段 igmp_cksum（类型 u_short） */
	u_short		igmp_cksum;	/* IP-style checksum               */
	/* in_addr/igmp_group：in：地址；网络协议栈字段 igmp_group（类型 struct） */
	struct in_addr	igmp_group;	/* group address being reported    */
};					/*  (zero for queries)             */

#define IGMP_MINLEN		     8

#define IGMP_HOST_MEMBERSHIP_QUERY   0x11  /* message types, incl. version */
#define IGMP_HOST_MEMBERSHIP_REPORT  0x12
#define IGMP_DVMRP		     0x13  /* for experimental multicast   */
					   /*  routing protocol            */

#define IGMP_MAX_HOST_REPORT_DELAY   10    /* max delay for response to    */
