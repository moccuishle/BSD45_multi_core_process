/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */


#ifndef _NFS_NQNFS_H_
#define _NFS_NQNFS_H_

/*
 * Definitions for NQNFS (Not Quite NFS) cache consistency protocol.
 */

/* Tunable constants */
#define	NQ_CLOCKSKEW	3	/* Clock skew factor (sec) */
#define	NQ_WRITESLACK	5	/* Delay for write cache flushing */
#define	NQ_MAXLEASE	60	/* Max lease duration (sec) */
#define	NQ_MINLEASE	5	/* Min lease duration (sec) */
#define	NQ_DEFLEASE	30	/* Default lease duration (sec) */
#define	NQ_RENEWAL	3	/* Time before expiry (sec) to renew */
#define	NQ_TRYLATERDEL	15	/* Initial try later delay (sec) */
#define	NQ_MAXNUMLEASE	2048	/* Upper bound on number of server leases */
#define	NQ_DEADTHRESH	NQ_NEVERDEAD	/* Default nm_deadthresh */
#define	NQ_NEVERDEAD	9	/* Greater than max. nm_timeouts */
#define	NQLCHSZ		256	/* Server hash table size */

#define	NQNFS_PROG	300105	/* As assigned by Sun */
#define	NQNFS_VER3	3
#define	NQNFS_EVICTSIZ	156	/* Size of eviction request in bytes */

/*
 * Definitions used for saving the "last lease expires" time in Non-volatile
 * RAM on the server. The default definitions below assume that NOVRAM is not
 * available.
 */
#ifdef HASNVRAM
#  undef HASNVRAM
#endif
#define	NQSTORENOVRAM(t)
#define	NQLOADNOVRAM(t)

/*
 * Defn and structs used on the server to maintain state for current leases.
 * The list of host(s) that hold the lease are kept as nqhost structures.
 * The first one lives in nqlease and any others are held in a linked
 * list of nqm structures hanging off of nqlease.
 *
 * Each nqlease structure is chained into two lists. The first is a list
 * ordered by increasing expiry time for nqsrv_timer() and the second is a chain
 * hashed on lc_fh.
 */
#define	LC_MOREHOSTSIZ	10

/* 作用：文件系统中使用的 nqhost 结构，字段含义见各成员注释 */
struct nqhost {
	union {
		/* 作用：匿名结构体，用于把相关字段组合成一个局部数据单位 */
		struct {
			/* u_short/udp_flag：文件系统字段 u_short（类型 u_short）；UDP 协议：标志位 */
			u_short udp_flag;
			/* u_short/udp_port：文件系统字段 u_short（类型 u_short）；UDP 协议：端口号 */
			u_short	udp_port;
			/* nethostaddr/udp_haddr：文件系统字段 nethostaddr（类型 union）；UDP 协议：haddr */
			union nethostaddr udp_haddr;
		} un_udp;
		/* 作用：匿名结构体，用于把相关字段组合成一个局部数据单位 */
		struct {
			/* u_short/connless_flag：文件系统字段 u_short（类型 u_short）；connless：标志位 */
			u_short connless_flag;
			/* u_short/connless_spare：文件系统字段 u_short（类型 u_short）；文件系统字段 connless_spare（类型 u_short） */
			u_short connless_spare;
			/* nethostaddr/connless_haddr：文件系统字段 nethostaddr（类型 union）；文件系统字段 connless_haddr（类型 union） */
			union nethostaddr connless_haddr;
		} un_connless;
		/* 作用：匿名结构体，用于把相关字段组合成一个局部数据单位 */
		struct {
			/* u_short/conn_flag：文件系统字段 u_short（类型 u_short）；conn：标志位 */
			u_short conn_flag;
			/* u_short/conn_spare：文件系统字段 u_short（类型 u_short）；文件系统字段 conn_spare（类型 u_short） */
			u_short conn_spare;
			/* nfssvc_sock/conn_slp：nfssvc：套接字；文件系统字段 conn_slp（类型 struct） */
			struct nfssvc_sock *conn_slp;
		} un_conn;
	} lph_un;
};
#define	lph_flag	lph_un.un_udp.udp_flag
#define	lph_port	lph_un.un_udp.udp_port
#define	lph_haddr	lph_un.un_udp.udp_haddr
#define	lph_inetaddr	lph_un.un_udp.udp_haddr.had_inetaddr
#define	lph_claddr	lph_un.un_connless.connless_haddr
#define	lph_nam		lph_un.un_connless.connless_haddr.had_nam
#define	lph_slp		lph_un.un_conn.conn_slp

/* 作用：NFS 客户端租约状态 */
struct nqlease {
	/* LIST_ENTRY/nqlease/lc_hash：文件系统字段 LIST_ENTRY（类型 LIST_ENTRY(nqlease)）；文件系统字段 nqlease（类型 LIST_ENTRY(nqlease)）；文件系统字段 lc_hash（类型 LIST_ENTRY(nqlease)） */
	LIST_ENTRY(nqlease) lc_hash;	/* Fhandle hash list */
	/* CIRCLEQ_ENTRY/nqlease/lc_timer：文件系统字段 CIRCLEQ_ENTRY（类型 CIRCLEQ_ENTRY(nqlease)）；文件系统字段 nqlease（类型 CIRCLEQ_ENTRY(nqlease)）；文件系统字段 lc_timer（类型 CIRCLEQ_ENTRY(nqlease)） */
	CIRCLEQ_ENTRY(nqlease) lc_timer; /* Timer queue list */
	/* time_t/lc_expiry：时间戳：t；文件系统字段 lc_expiry（类型 time_t） */
	time_t		lc_expiry;	/* Expiry time (sec) */
	/* nqhost/lc_host：文件系统字段 nqhost（类型 struct）；文件系统字段 lc_host（类型 struct） */
	struct nqhost	lc_host;	/* Host that got lease */
	/* nqm/lc_morehosts：文件系统字段 nqm（类型 struct）；文件系统字段 lc_morehosts（类型 struct） */
	struct nqm	*lc_morehosts;	/* Other hosts that share read lease */
	/* fsid_t/lc_fsid：文件系统字段 fsid_t（类型 fsid_t）；文件系统字段 lc_fsid（类型 fsid_t） */
	fsid_t		lc_fsid;	/* Fhandle */
	/* lc_fiddata/MAXFIDSZ：文件系统字段 lc_fiddata（类型 char）；文件系统字段 MAXFIDSZ（类型 char） */
	char		lc_fiddata[MAXFIDSZ];
	/* vnode/lc_vp：文件系统字段 vnode（类型 struct）；lc：vnode 指针 */
	struct vnode	*lc_vp;		/* Soft reference to associated vnode */
};
#define	lc_flag		lc_host.lph_un.un_udp.udp_flag

/* lc_flag bits */
#define	LC_VALID	0x0001	/* Host address valid */
#define	LC_WRITE	0x0002	/* Write cache */
#define	LC_NONCACHABLE	0x0004	/* Non-cachable lease */
#define	LC_LOCKED	0x0008	/* Locked */
#define	LC_WANTED	0x0010	/* Lock wanted */
#define	LC_EXPIREDWANTED 0x0020	/* Want lease when expired */
#define	LC_UDP		0x0040	/* Host address for udp socket */
#define	LC_CLTP		0x0080	/* Host address for other connectionless */
#define	LC_LOCAL	0x0100	/* Host is server */
#define	LC_VACATED	0x0200	/* Host has vacated lease */
#define	LC_WRITTEN	0x0400	/* Recently wrote to the leased file */
#define	LC_SREF		0x0800	/* Holds a nfssvc_sock reference */

/* 作用：NFS 客户端挂载点状态 */
struct nqm {
	/* nqm/lpm_next：文件系统字段 nqm（类型 struct）；lpm：指向下一个节点 */
	struct nqm	*lpm_next;
	/* nqhost/lpm_hosts/LC_MOREHOSTSIZ：文件系统字段 nqhost（类型 struct）；文件系统字段 lpm_hosts（类型 struct）；文件系统字段 LC_MOREHOSTSIZ（类型 struct） */
	struct nqhost	lpm_hosts[LC_MOREHOSTSIZ];
};

/*
 * Special value for slp for local server calls.
 */
#define	NQLOCALSLP	((struct nfssvc_sock *) -1)

/*
 * Server side macros.
 */
#define	nqsrv_getl(v, l) \
		(void) nqsrv_getlease((v), &nfsd->nd_duration, \
		 ((nfsd->nd_flag & ND_LEASE) ? (nfsd->nd_flag & ND_LEASE) : \
		 ((l) | ND_CHECK)), \
		 slp, procp, nfsd->nd_nam, &cache, &frev, cred)

/*
 * Client side macros that check for a valid lease.
 */
#define	NQNFS_CKINVALID(v, n, f) \
 ((time.tv_sec > (n)->n_expiry && \
 VFSTONFS((v)->v_mount)->nm_timeouts < VFSTONFS((v)->v_mount)->nm_deadthresh) \
  || ((f) == ND_WRITE && ((n)->n_flag & NQNFSWRITE) == 0))

#define	NQNFS_CKCACHABLE(v, f) \
 ((time.tv_sec <= VTONFS(v)->n_expiry || \
  VFSTONFS((v)->v_mount)->nm_timeouts >= VFSTONFS((v)->v_mount)->nm_deadthresh) \
   && (VTONFS(v)->n_flag & NQNFSNONCACHE) == 0 && \
   ((f) == ND_READ || (VTONFS(v)->n_flag & NQNFSWRITE)))

#define	NQNFS_NEEDLEASE(v, p) \
		(time.tv_sec > VTONFS(v)->n_expiry ? \
		 ((VTONFS(v)->n_flag & NQNFSEVICTED) ? 0 : nqnfs_piggy[p]) : \
		 (((time.tv_sec + NQ_RENEWAL) > VTONFS(v)->n_expiry && \
		   nqnfs_piggy[p]) ? \
		   ((VTONFS(v)->n_flag & NQNFSWRITE) ? \
		    ND_WRITE : nqnfs_piggy[p]) : 0))

/*
 * List head for timer queue.
 */
CIRCLEQ_HEAD(, nqlease) nqtimerhead;

/*
 * List head for the file handle hash table.
 */
#define	NQFHHASH(f) \
	(&nqfhhashtbl[(*((u_long *)(f))) & nqfhhash])
LIST_HEAD(nqfhhashhead, nqlease) *nqfhhashtbl;
u_long nqfhhash;

/*
 * Nqnfs return status numbers.
 */
#define	NQNFS_EXPIRED	500
#define	NQNFS_TRYLATER	501

#ifdef KERNEL
void	nqnfs_lease_updatetime __P((int));
int	nqsrv_cmpnam __P((struct nfssvc_sock *,struct mbuf *,struct nqhost *));
int	nqsrv_getlease __P((struct vnode *, u_long *, int,
		struct nfssvc_sock *, struct process *, struct mbuf *, int *,
		u_quad_t *, struct ucred *));
int	nqnfs_getlease __P((struct vnode *, int, struct ucred *,struct process *));
int	nqnfs_callback __P((struct nfsmount *, struct mbuf *, struct mbuf *,
		caddr_t));
int	nqnfs_clientd __P((struct nfsmount *, struct ucred *,
		struct nfsd_cargs *, int, caddr_t, struct process *));
#endif

#endif
