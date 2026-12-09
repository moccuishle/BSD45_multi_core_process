/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * Internet Group Management Protocol (IGMP),
 * implementation-specific definitions.
 *
 * Written by Steve Deering, Stanford, May 1988.
 *
 * MULTICAST 1.1
 */

/* 作用：IGMP 统计 */
struct igmpstat {
	/* u_long/igps_rcv_total：u：超长名称计数；网络协议栈字段 igps_rcv_total（类型 u_long） */
	u_long	igps_rcv_total;		/* total IGMP messages received */
	/* u_long/igps_rcv_tooshort：u：超长名称计数；网络协议栈字段 igps_rcv_tooshort（类型 u_long） */
	u_long	igps_rcv_tooshort;	/* received with too few bytes */
	/* u_long/igps_rcv_badsum：u：超长名称计数；网络协议栈字段 igps_rcv_badsum（类型 u_long） */
	u_long	igps_rcv_badsum;	/* received with bad checksum */
	/* u_long/igps_rcv_queries：u：超长名称计数；网络协议栈字段 igps_rcv_queries（类型 u_long） */
	u_long	igps_rcv_queries;	/* received membership queries */
	/* u_long/igps_rcv_badqueries：u：超长名称计数；网络协议栈字段 igps_rcv_badqueries（类型 u_long） */
	u_long	igps_rcv_badqueries;	/* received invalid queries */
	/* u_long/igps_rcv_reports：u：超长名称计数；网络协议栈字段 igps_rcv_reports（类型 u_long） */
	u_long	igps_rcv_reports;	/* received membership reports */
	/* u_long/igps_rcv_badreports：u：超长名称计数；网络协议栈字段 igps_rcv_badreports（类型 u_long） */
	u_long	igps_rcv_badreports;	/* received invalid reports */
	/* u_long/igps_rcv_ourreports：u：超长名称计数；网络协议栈字段 igps_rcv_ourreports（类型 u_long） */
	u_long	igps_rcv_ourreports;	/* received reports for our groups */
	/* u_long/igps_snd_reports：u：超长名称计数；网络协议栈字段 igps_snd_reports（类型 u_long） */
	u_long	igps_snd_reports;	/* sent membership reports */
};

#ifdef KERNEL
struct igmpstat igmpstat;

/*
 * Macro to compute a random timer value between 1 and (IGMP_MAX_REPORTING_
 * DELAY * countdown frequency).  We generate a "random" number by adding
 * the total number of IP packets received, our primary IP address, and the
 * multicast address being timed-out.  The 4.3 random() routine really
 * ought to be available in the kernel!
 */
#define IGMP_RANDOM_DELAY(multiaddr) \
	/* struct in_addr multiaddr; */ \
	( (ipstat.ips_total + \
	   ntohl(IA_SIN(in_ifaddr)->sin_addr.s_addr) + \
	   ntohl((multiaddr).s_addr) \
	  ) \
	  % (IGMP_MAX_HOST_REPORT_DELAY * PR_FASTHZ) + 1 \
	)

void	igmp_init __P(());
void	igmp_input __P((struct mbuf *, int));
void	igmp_joingroup __P((struct in_multi *));
void	igmp_leavegroup __P((struct in_multi *));
void	igmp_fasttimo __P(());
#endif
