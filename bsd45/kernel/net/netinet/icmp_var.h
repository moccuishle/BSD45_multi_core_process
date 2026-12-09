/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * Variables related to this implementation
 * of the internet control message protocol.
 */
/* 作用：ICMP 统计 */
struct	icmpstat {
/* statistics related to icmp packets generated */
	/* icps_error：u：超长名称计数；icps：错误码 */
	u_long	icps_error;		/* # of calls to icmp_error */
	/* icps_oldshort：u：超长名称计数；网络协议栈字段 icps_oldshort（类型 u_long） */
	u_long	icps_oldshort;		/* no error 'cuz old ip too short */
	/* icps_oldicmp：u：超长名称计数；网络协议栈字段 icps_oldicmp（类型 u_long） */
	u_long	icps_oldicmp;		/* no error 'cuz old was icmp */
	/* u_long/icps_outhist/ICMP_MAXTYPE：u：超长名称计数；网络协议栈字段 icps_outhist（类型
	 * u_long）；网络协议栈字段 ICMP_MAXTYPE（类型 u_long）
	 */
	u_long	icps_outhist[ICMP_MAXTYPE + 1];
/* statistics related to input messages processed */
 	/* icps_badcode：u：超长名称计数；网络协议栈字段 icps_badcode（类型 u_long） */
 	u_long	icps_badcode;		/* icmp_code out of range */
	/* icps_tooshort：u：超长名称计数；网络协议栈字段 icps_tooshort（类型 u_long） */
	u_long	icps_tooshort;		/* packet < ICMP_MINLEN */
	/* icps_checksum：u：超长名称计数；网络协议栈字段 icps_checksum（类型 u_long） */
	u_long	icps_checksum;		/* bad checksum */
	/* icps_badlen：u：超长名称计数；网络协议栈字段 icps_badlen（类型 u_long） */
	u_long	icps_badlen;		/* calculated bound mismatch */
	/* icps_reflect：u：超长名称计数；网络协议栈字段 icps_reflect（类型 u_long） */
	u_long	icps_reflect;		/* number of responses */
	/* u_long/icps_inhist/ICMP_MAXTYPE：u：超长名称计数；网络协议栈字段 icps_inhist（类型
	 * u_long）；网络协议栈字段 ICMP_MAXTYPE（类型 u_long）
	 */
	u_long	icps_inhist[ICMP_MAXTYPE + 1];
};

/*
 * Names for ICMP sysctl objects
 */
#define	ICMPCTL_MASKREPL	1	/* allow replies to netmask requests */
#define ICMPCTL_MAXID		2

#define ICMPCTL_NAMES { \
	{ 0, 0 }, \
	{ "maskrepl", CTLTYPE_INT }, \
}

#ifdef KERNEL
struct	icmpstat icmpstat;
#endif
