/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */


#ifndef _NFS_NFSRTT_H_
#define _NFS_NFSRTT_H_

/*
 * Definitions for performance monitor.
 * The client and server logging are turned on by setting the global
 * constant "nfsrtton" to 1.
 */
#define	NFSRTTLOGSIZ	128

/*
 * Circular log of client side rpc activity. Each log entry is for one
 * rpc filled in upon completion. (ie. in order of completion)
 * The "pos" is the table index for the "next" entry, therefore the
 * list goes from nfsrtt.rttl[pos] --> nfsrtt.rttl[pos - 1] in
 * chronological order of completion.
 */
/* 作用：NFS 往返时间采样 */
struct nfsrtt {
	/* pos：位置 */
	int pos;			/* Position in array for next entry */
	/* 作用：文件系统中使用的 rttl 结构，字段含义见各成员注释 */
	struct rttl {
		/* proc：进程指针 */
		int	proc;		/* NFS procedure number */
		/* rtt：文件系统字段 rtt（类型 int） */
		int	rtt;		/* Measured round trip time */
		/* rto：文件系统字段 rto（类型 int） */
		int	rto;		/* Round Trip Timeout */
		/* sent：文件系统字段 sent（类型 int） */
		int	sent;		/* # rpcs in progress */
		/* cwnd：文件系统字段 cwnd（类型 int） */
		int	cwnd;		/* Send window */
		/* srtt：文件系统字段 srtt（类型 int） */
		int	srtt;		/* Ave Round Trip Time */
		/* sdrtt：文件系统字段 sdrtt（类型 int） */
		int	sdrtt;		/* Ave mean deviation of RTT */
		/* fsid_t/fsid：文件系统字段 fsid_t（类型 fsid_t）；文件系统字段 fsid（类型 fsid_t） */
		fsid_t	fsid;		/* Fsid for mount point */
		/* timeval/tstamp：文件系统字段 timeval（类型 struct）；文件系统字段 tstamp（类型 struct） */
		struct timeval tstamp;	/* Timestamp of log entry */
	} rttl[NFSRTTLOGSIZ];
};

/*
 * And definitions for server side performance monitor.
 * The log organization is the same as above except it is filled in at the
 * time the server sends the rpc reply.
 */

/*
 * Bits for the flags field.
 */
#define	DRT_NQNFS	0x01	/* Rpc used Nqnfs protocol */
#define	DRT_TCP		0x02	/* Client used TCP transport */
#define	DRT_CACHEREPLY	0x04	/* Reply was from recent request cache */
#define	DRT_CACHEDROP	0x08	/* Rpc request dropped, due to recent reply */
#define DRT_NFSV3	0x10	/* Rpc used NFS Version 3 */

/*
 * Server log structure
 * NB: ipadr == INADDR_ANY indicates a client using a non IP protocol.
 *	(ISO perhaps?)
 */
/* 作用：NFS 相关的 nfsdrt 结构 */
struct nfsdrt {
	/* pos：位置 */
	int pos;			/* Position of next log entry */
	/* 作用：文件系统中使用的 drt 结构，字段含义见各成员注释 */
	struct drt {
		/* flag：标志位 */
		int	flag;		/* Bits as defined above */
		/* proc：进程指针 */
		int	proc;		/* NFS procedure number */
		/* u_long/ipadr：u：超长名称计数；文件系统字段 ipadr（类型 u_long） */
		u_long	ipadr;		/* IP address of client */
		/* resptime：文件系统字段 resptime（类型 int） */
		int	resptime;	/* Response time (usec) */
		/* timeval/tstamp：文件系统字段 timeval（类型 struct）；文件系统字段 tstamp（类型 struct） */
		struct timeval tstamp;	/* Timestamp of log entry */
	} drt[NFSRTTLOGSIZ];
};

#endif
