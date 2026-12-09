/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifndef _NFS_NFS_H_
#define _NFS_NFS_H_

/*
 * Tunable constants for nfs
 */

#define	NFS_MAXIOVEC	34
#define NFS_TICKINTVL	5		/* Desired time for a tick (msec) */
#define NFS_HZ		(hz / nfs_ticks) /* Ticks/sec */
#define	NFS_TIMEO	(1 * NFS_HZ)	/* Default timeout = 1 second */
#define	NFS_MINTIMEO	(1 * NFS_HZ)	/* Min timeout to use */
#define	NFS_MAXTIMEO	(60 * NFS_HZ)	/* Max timeout to backoff to */
#define	NFS_MINIDEMTIMEO (5 * NFS_HZ)	/* Min timeout for non-idempotent ops*/
#define	NFS_MAXREXMIT	100		/* Stop counting after this many */
#define	NFS_MAXWINDOW	1024		/* Max number of outstanding requests */
#define	NFS_RETRANS	10		/* Num of retrans for soft mounts */
#define	NFS_MAXGRPS	16		/* Max. size of groups list */
#ifndef NFS_MINATTRTIMO
#define	NFS_MINATTRTIMO 5		/* Attribute cache timeout in sec */
#endif
#ifndef NFS_MAXATTRTIMO
#define	NFS_MAXATTRTIMO 60
#endif
#define	NFS_WSIZE	8192		/* Def. write data size <= 8192 */
#define	NFS_RSIZE	8192		/* Def. read data size <= 8192 */
#define NFS_READDIRSIZE	8192		/* Def. readdir size */
#define	NFS_DEFRAHEAD	1		/* Def. read ahead # blocks */
#define	NFS_MAXRAHEAD	4		/* Max. read ahead # blocks */
#define	NFS_MAXUIDHASH	64		/* Max. # of hashed uid entries/mp */
#define	NFS_MAXASYNCDAEMON 	20	/* Max. number async_daemons runable */
#define NFS_MAXGATHERDELAY	100	/* Max. write gather delay (msec) */
#ifndef NFS_GATHERDELAY
#define NFS_GATHERDELAY		10	/* Default write gather delay (msec) */
#endif
#define	NFS_DIRBLKSIZ	4096		/* Must be a multiple of DIRBLKSIZ */

/*
 * Oddballs
 */
#define	NMOD(a)		((a) % nfs_asyncdaemons)
#define NFS_CMPFH(n, f, s) \
	((n)->n_fhsize == (s) && !bcmp((caddr_t)(n)->n_fhp, (caddr_t)(f), (s)))
#define NFS_ISV3(v)	(VFSTONFS((v)->v_mount)->nm_flag & NFSMNT_NFSV3)
#define NFS_SRVMAXDATA(n) \
		(((n)->nd_flag & ND_NFSV3) ? (((n)->nd_nam2) ? \
		 NFS_MAXDGRAMDATA : NFS_MAXDATA) : NFS_V2MAXDATA)

/*
 * XXX
 * The B_INVAFTERWRITE flag should be set to whatever is required by the
 * buffer cache code to say "Invalidate the block after it is written back".
 */
#define	B_INVAFTERWRITE	B_INVAL

/*
 * The IO_METASYNC flag should be implemented for local file systems.
 * (Until then, it is nothin at all.)
 */
#ifndef IO_METASYNC
#define IO_METASYNC	0
#endif

/*
 * Set the attribute timeout based on how recently the file has been modified.
 */
#define	NFS_ATTRTIMEO(np) \
	((((np)->n_flag & NMODIFIED) || \
	 (time.tv_sec - (np)->n_mtime) / 10 < NFS_MINATTRTIMO) ? NFS_MINATTRTIMO : \
	 ((time.tv_sec - (np)->n_mtime) / 10 > NFS_MAXATTRTIMO ? NFS_MAXATTRTIMO : \
	  (time.tv_sec - (np)->n_mtime) / 10))

/*
 * Expected allocation sizes for major data structures. If the actual size
 * of the structure exceeds these sizes, then malloc() will be allocating
 * almost twice the memory required. This is used in nfs_init() to warn
 * the sysadmin that the size of a structure should be reduced.
 * (These sizes are always a power of 2. If the kernel malloc() changes
 *  to one that does not allocate space in powers of 2 size, then this all
 *  becomes bunk!)
 */
#define NFS_NODEALLOC	256
#define NFS_MNTALLOC	512
#define NFS_SVCALLOC	256
#define NFS_UIDALLOC	128

/*
 * Arguments to mount NFS
 */
#define NFS_ARGSVERSION	3		/* change when nfs_args changes */
/* 作用：nfs(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct nfs_args {
	/* version：系统调用参数字段 version（类型 int） */
	int		version;	/* args structure version number */
	/* sockaddr/addr：系统调用参数字段 sockaddr（类型 struct）；地址 */
	struct sockaddr	*addr;		/* file server address */
	/* addrlen：系统调用参数字段 addrlen（类型 int） */
	int		addrlen;	/* length of address */
	/* sotype：系统调用参数字段 sotype（类型 int） */
	int		sotype;		/* Socket type */
	/* proto：协议号 */
	int		proto;		/* and Protocol */
	/* u_char/fh：系统调用参数字段 u_char（类型 u_char）；系统调用参数字段 fh（类型 u_char） */
	u_char		*fh;		/* File handle to be mounted */
	/* fhsize：系统调用参数字段 fhsize（类型 int） */
	int		fhsize;		/* Size, in bytes, of fh */
	/* flags：标志位集合 */
	int		flags;		/* flags */
	/* wsize：系统调用参数字段 wsize（类型 int） */
	int		wsize;		/* write size in bytes */
	/* rsize：系统调用参数字段 rsize（类型 int） */
	int		rsize;		/* read size in bytes */
	/* readdirsize：系统调用参数字段 readdirsize（类型 int） */
	int		readdirsize;	/* readdir size in bytes */
	/* timeo：系统调用参数字段 timeo（类型 int） */
	int		timeo;		/* initial timeout in .1 secs */
	/* retrans：系统调用参数字段 retrans（类型 int） */
	int		retrans;	/* times to retry send */
	/* maxgrouplist：系统调用参数字段 maxgrouplist（类型 int） */
	int		maxgrouplist;	/* Max. size of group list */
	/* readahead：系统调用参数字段 readahead（类型 int） */
	int		readahead;	/* # of blocks to readahead */
	/* leaseterm：系统调用参数字段 leaseterm（类型 int） */
	int		leaseterm;	/* Term (sec) of lease */
	/* deadthresh：系统调用参数字段 deadthresh（类型 int） */
	int		deadthresh;	/* Retrans threshold */
	/* hostname：系统调用参数字段 hostname（类型 char） */
	char		*hostname;	/* server's name */
};

/*
 * NFS mount option flags
 */
#define	NFSMNT_SOFT		0x00000001  /* soft mount (hard is default) */
#define	NFSMNT_WSIZE		0x00000002  /* set write size */
#define	NFSMNT_RSIZE		0x00000004  /* set read size */
#define	NFSMNT_TIMEO		0x00000008  /* set initial timeout */
#define	NFSMNT_RETRANS		0x00000010  /* set number of request retries */
#define	NFSMNT_MAXGRPS		0x00000020  /* set maximum grouplist size */
#define	NFSMNT_INT		0x00000040  /* allow interrupts on hard mount */
#define	NFSMNT_NOCONN		0x00000080  /* Don't Connect the socket */
#define	NFSMNT_NQNFS		0x00000100  /* Use Nqnfs protocol */
#define	NFSMNT_NFSV3		0x00000200  /* Use NFS Version 3 protocol */
#define	NFSMNT_KERB		0x00000400  /* Use Kerberos authentication */
#define	NFSMNT_DUMBTIMR		0x00000800  /* Don't estimate rtt dynamically */
#define	NFSMNT_LEASETERM	0x00001000  /* set lease term (nqnfs) */
#define	NFSMNT_READAHEAD	0x00002000  /* set read ahead */
#define	NFSMNT_DEADTHRESH	0x00004000  /* set dead server retry thresh */
#define	NFSMNT_RESVPORT		0x00008000  /* Allocate a reserved port */
#define	NFSMNT_RDIRPLUS		0x00010000  /* Use Readdirplus for V3 */
#define	NFSMNT_READDIRSIZE	0x00020000  /* Set readdir size */
#define	NFSMNT_INTERNAL		0xfffc0000  /* Bits set internally */
#define NFSMNT_HASWRITEVERF	0x00040000  /* Has write verifier for V3 */
#define NFSMNT_GOTPATHCONF	0x00080000  /* Got the V3 pathconf info */
#define NFSMNT_GOTFSINFO	0x00100000  /* Got the V3 fsinfo */
#define	NFSMNT_MNTD		0x00200000  /* Mnt server for mnt point */
#define	NFSMNT_DISMINPROG	0x00400000  /* Dismount in progress */
#define	NFSMNT_DISMNT		0x00800000  /* Dismounted */
#define	NFSMNT_SNDLOCK		0x01000000  /* Send socket lock */
#define	NFSMNT_WANTSND		0x02000000  /* Want above */
#define	NFSMNT_RCVLOCK		0x04000000  /* Rcv socket lock */
#define	NFSMNT_WANTRCV		0x08000000  /* Want above */
#define	NFSMNT_WAITAUTH		0x10000000  /* Wait for authentication */
#define	NFSMNT_HASAUTH		0x20000000  /* Has authenticator */
#define	NFSMNT_WANTAUTH		0x40000000  /* Wants an authenticator */
#define	NFSMNT_AUTHERR		0x80000000  /* Authentication error */

/*
 * Structures for the nfssvc(2) syscall. Not that anyone but nfsd and mount_nfs
 * should ever try and use it.
 */
/* 作用：nfsd(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct nfsd_args {
	/* sock：套接字 */
	int	sock;		/* Socket to serve */
	/* caddr_t/name：系统调用参数字段 caddr_t（类型 caddr_t）；名称字符串 */
	caddr_t	name;		/* Client addr for connection based sockets */
	/* namelen：名称长度 */
	int	namelen;	/* Length of name */
};

/* 作用：NFS 相关的 nfsd_srvargs 结构 */
struct nfsd_srvargs {
	/* nfsd/nsd_nfsd：文件系统字段 nfsd（类型 struct）；文件系统字段 nsd_nfsd（类型 struct） */
	struct nfsd	*nsd_nfsd;	/* Pointer to in kernel nfsd struct */
	/* uid_t/nsd_uid：用户 ID：t；nsd：用户 ID */
	uid_t		nsd_uid;	/* Effective uid mapped to cred */
	/* u_long/nsd_haddr：u：超长名称计数；文件系统字段 nsd_haddr（类型 u_long） */
	u_long		nsd_haddr;	/* Ip address of client */
	/* ucred/nsd_cr：文件系统字段 ucred（类型 struct）；文件系统字段 nsd_cr（类型 struct） */
	struct ucred	nsd_cr;		/* Cred. uid maps to */
	/* nsd_authlen：文件系统字段 nsd_authlen（类型 int） */
	int		nsd_authlen;	/* Length of auth string (ret) */
	/* u_char/nsd_authstr：文件系统字段 u_char（类型 u_char）；文件系统字段 nsd_authstr（类型 u_char） */
	u_char		*nsd_authstr;	/* Auth string (ret) */
	/* nsd_verflen：文件系统字段 nsd_verflen（类型 int） */
	int		nsd_verflen;	/* and the verfier */
	/* u_char/nsd_verfstr：文件系统字段 u_char（类型 u_char）；文件系统字段 nsd_verfstr（类型 u_char） */
	u_char		*nsd_verfstr;
	/* timeval/nsd_timestamp：文件系统字段 timeval（类型 struct）；文件系统字段 nsd_timestamp（类型 struct） */
	struct timeval	nsd_timestamp;	/* timestamp from verifier */
	/* u_long/nsd_ttl：u：超长名称计数；文件系统字段 nsd_ttl（类型 u_long） */
	u_long		nsd_ttl;	/* credential ttl (sec) */
	/* NFSKERBKEY_T/nsd_key：文件系统字段 NFSKERBKEY_T（类型 NFSKERBKEY_T）；文件系统字段 nsd_key（类型 NFSKERBKEY_T） */
	NFSKERBKEY_T	nsd_key;	/* Session key */
};

/* 作用：NFS 相关的 nfsd_cargs 结构 */
struct nfsd_cargs {
	/* ncd_dirp：文件系统字段 ncd_dirp（类型 char） */
	char		*ncd_dirp;	/* Mount dir path */
	/* uid_t/ncd_authuid：用户 ID：t；文件系统字段 ncd_authuid（类型 uid_t） */
	uid_t		ncd_authuid;	/* Effective uid */
	/* ncd_authtype：文件系统字段 ncd_authtype（类型 int） */
	int		ncd_authtype;	/* Type of authenticator */
	/* ncd_authlen：文件系统字段 ncd_authlen（类型 int） */
	int		ncd_authlen;	/* Length of authenticator string */
	/* u_char/ncd_authstr：文件系统字段 u_char（类型 u_char）；文件系统字段 ncd_authstr（类型 u_char） */
	u_char		*ncd_authstr;	/* Authenticator string */
	/* ncd_verflen：文件系统字段 ncd_verflen（类型 int） */
	int		ncd_verflen;	/* and the verifier */
	/* u_char/ncd_verfstr：文件系统字段 u_char（类型 u_char）；文件系统字段 ncd_verfstr（类型 u_char） */
	u_char		*ncd_verfstr;
	/* NFSKERBKEY_T/ncd_key：文件系统字段 NFSKERBKEY_T（类型 NFSKERBKEY_T）；文件系统字段 ncd_key（类型 NFSKERBKEY_T） */
	NFSKERBKEY_T	ncd_key;	/* Session key */
};

/*
 * Stats structure
 */
/* 作用：nfsstats 的运行统计计数器集合 */
struct nfsstats {
	/* attrcache_hits：文件系统字段 attrcache_hits（类型 int） */
	int	attrcache_hits;
	/* attrcache_misses：文件系统字段 attrcache_misses（类型 int） */
	int	attrcache_misses;
	/* lookupcache_hits：文件系统字段 lookupcache_hits（类型 int） */
	int	lookupcache_hits;
	/* lookupcache_misses：文件系统字段 lookupcache_misses（类型 int） */
	int	lookupcache_misses;
	/* direofcache_hits：文件系统字段 direofcache_hits（类型 int） */
	int	direofcache_hits;
	/* direofcache_misses：文件系统字段 direofcache_misses（类型 int） */
	int	direofcache_misses;
	/* biocache_reads：文件系统字段 biocache_reads（类型 int） */
	int	biocache_reads;
	/* read_bios：读：bios */
	int	read_bios;
	/* read_physios：读：physios */
	int	read_physios;
	/* biocache_writes：文件系统字段 biocache_writes（类型 int） */
	int	biocache_writes;
	/* write_bios：写：bios */
	int	write_bios;
	/* write_physios：写：physios */
	int	write_physios;
	/* biocache_readlinks：文件系统字段 biocache_readlinks（类型 int） */
	int	biocache_readlinks;
	/* readlink_bios：文件系统字段 readlink_bios（类型 int） */
	int	readlink_bios;
	/* biocache_readdirs：文件系统字段 biocache_readdirs（类型 int） */
	int	biocache_readdirs;
	/* readdir_bios：文件系统字段 readdir_bios（类型 int） */
	int	readdir_bios;
	/* rpccnt/NFS_NPROCS：文件系统字段 rpccnt（类型 int）；文件系统字段 NFS_NPROCS（类型 int） */
	int	rpccnt[NFS_NPROCS];
	/* rpcretries：文件系统字段 rpcretries（类型 int） */
	int	rpcretries;
	/* srvrpccnt/NFS_NPROCS：文件系统字段 srvrpccnt（类型 int）；文件系统字段 NFS_NPROCS（类型 int） */
	int	srvrpccnt[NFS_NPROCS];
	/* srvrpc_errs：文件系统字段 srvrpc_errs（类型 int） */
	int	srvrpc_errs;
	/* srv_errs：文件系统字段 srv_errs（类型 int） */
	int	srv_errs;
	/* rpcrequests：文件系统字段 rpcrequests（类型 int） */
	int	rpcrequests;
	/* rpctimeouts：文件系统字段 rpctimeouts（类型 int） */
	int	rpctimeouts;
	/* rpcunexpected：文件系统字段 rpcunexpected（类型 int） */
	int	rpcunexpected;
	/* rpcinvalid：文件系统字段 rpcinvalid（类型 int） */
	int	rpcinvalid;
	/* srvcache_inproghits：文件系统字段 srvcache_inproghits（类型 int） */
	int	srvcache_inproghits;
	/* srvcache_idemdonehits：文件系统字段 srvcache_idemdonehits（类型 int） */
	int	srvcache_idemdonehits;
	/* srvcache_nonidemdonehits：文件系统字段 srvcache_nonidemdonehits（类型 int） */
	int	srvcache_nonidemdonehits;
	/* srvcache_misses：文件系统字段 srvcache_misses（类型 int） */
	int	srvcache_misses;
	/* srvnqnfs_leases：文件系统字段 srvnqnfs_leases（类型 int） */
	int	srvnqnfs_leases;
	/* srvnqnfs_maxleases：文件系统字段 srvnqnfs_maxleases（类型 int） */
	int	srvnqnfs_maxleases;
	/* srvnqnfs_getleases：文件系统字段 srvnqnfs_getleases（类型 int） */
	int	srvnqnfs_getleases;
	/* srvvop_writes：文件系统字段 srvvop_writes（类型 int） */
	int	srvvop_writes;
};

/*
 * Flags for nfssvc() system call.
 */
#define	NFSSVC_BIOD	0x002
#define	NFSSVC_NFSD	0x004
#define	NFSSVC_ADDSOCK	0x008
#define	NFSSVC_AUTHIN	0x010
#define	NFSSVC_GOTAUTH	0x040
#define	NFSSVC_AUTHINFAIL 0x080
#define	NFSSVC_MNTD	0x100

/*
 * fs.nfs sysctl(3) identifiers
 */
#define NFS_NFSSTATS	1		/* struct: struct nfsstats */

#define FS_NFS_NAMES { \
		       { 0, 0 }, \
		       { "nfsstats", CTLTYPE_STRUCT }, \
}

/*
 * The set of signals the interrupt an I/O in progress for NFSMNT_INT mounts.
 * What should be in this set is open to debate, but I believe that since
 * I/O system calls on ufs are never interrupted by signals the set should
 * be minimal. My reasoning is that many current programs that use signals
 * such as SIGALRM will not expect file I/O system calls to be interrupted
 * by them and break.
 */
#ifdef KERNEL

struct uio; struct buf; struct vattr; struct nameidata;	/* XXX */

#define	NFSINT_SIGMASK	(sigmask(SIGINT)|sigmask(SIGTERM)|sigmask(SIGKILL)| \
			 sigmask(SIGHUP)|sigmask(SIGQUIT))

/*
 * Socket errors ignored for connectionless sockets??
 * For now, ignore them all
 */
#define	NFSIGNORE_SOERROR(s, e) \
		((e) != EINTR && (e) != ERESTART && (e) != EWOULDBLOCK && \
		((s) & PR_CONNREQUIRED) == 0)

/*
 * Nfs outstanding request list element
 */
/* 作用：NFS 请求描述 */
struct nfsreq {
	/* TAILQ_ENTRY/nfsreq/r_chain：文件系统字段 TAILQ_ENTRY（类型 TAILQ_ENTRY(nfsreq)）；文件系统字段 nfsreq（类型 TAILQ_ENTRY(nfsreq)）；文件系统字段 r_chain（类型 TAILQ_ENTRY(nfsreq)） */
	TAILQ_ENTRY(nfsreq) r_chain;
	/* mbuf/r_mreq：文件系统字段 mbuf（类型 struct）；文件系统字段 r_mreq（类型 struct） */
	struct mbuf	*r_mreq;
	/* mbuf/r_mrep：文件系统字段 mbuf（类型 struct）；文件系统字段 r_mrep（类型 struct） */
	struct mbuf	*r_mrep;
	/* mbuf/r_md：文件系统字段 mbuf（类型 struct）；文件系统字段 r_md（类型 struct） */
	struct mbuf	*r_md;
	/* caddr_t/r_dpos：文件系统字段 caddr_t（类型 caddr_t）；文件系统字段 r_dpos（类型 caddr_t） */
	caddr_t		r_dpos;
	/* nfsmount/r_nmp：文件系统字段 nfsmount（类型 struct）；文件系统字段 r_nmp（类型 struct） */
	struct nfsmount *r_nmp;
	/* vnode/r_vp：文件系统字段 vnode（类型 struct）；r：vnode 指针 */
	struct vnode	*r_vp;
	/* u_long/r_xid：u：超长名称计数；文件系统字段 r_xid（类型 u_long） */
	u_long		r_xid;
	/* r_flags：r：标志位集合 */
	int		r_flags;	/* flags on request, see below */
	/* r_retry：文件系统字段 r_retry（类型 int） */
	int		r_retry;	/* max retransmission count */
	/* r_rexmit：文件系统字段 r_rexmit（类型 int） */
	int		r_rexmit;	/* current retrans count */
	/* r_timer：文件系统字段 r_timer（类型 int） */
	int		r_timer;	/* tick counter on reply */
	/* r_procnum：文件系统字段 r_procnum（类型 int） */
	int		r_procnum;	/* NFS procedure number */
	/* r_rtt：文件系统字段 r_rtt（类型 int） */
	int		r_rtt;		/* RTT for rpc */
	/* process/r_procp：文件系统字段 process（类型 struct）；文件系统字段 r_procp（类型 struct） */
	struct process	*r_procp;	/* Proc that did I/O system call */
};

/*
 * Queue head for nfsreq's
 */
TAILQ_HEAD(, nfsreq) nfs_reqq;

/* Flag values for r_flags */
#define R_TIMING	0x01		/* timing request (in mntp) */
#define R_SENT		0x02		/* request has been sent */
#define	R_SOFTTERM	0x04		/* soft mnt, too many retries */
#define	R_INTR		0x08		/* intr mnt, signal pending */
#define	R_SOCKERR	0x10		/* Fatal error on socket */
#define	R_TPRINTFMSG	0x20		/* Did a tprintf msg. */
#define	R_MUSTRESEND	0x40		/* Must resend request */
#define	R_GETONEREP	0x80		/* Probe for one reply only */

/*
 * A list of nfssvc_sock structures is maintained with all the sockets
 * that require service by the nfsd.
 * The nfsuid structs hang off of the nfssvc_sock structs in both lru
 * and uid hash lists.
 */
#ifndef NFS_UIDHASHSIZ
#define	NFS_UIDHASHSIZ	29	/* Tune the size of nfssvc_sock with this */
#endif
#define	NUIDHASH(sock, uid) \
	(&(sock)->ns_uidhashtbl[(uid) % NFS_UIDHASHSIZ])
#ifndef NFS_WDELAYHASHSIZ
#define	NFS_WDELAYHASHSIZ 16	/* and with this */
#endif
#define	NWDELAYHASH(sock, f) \
	(&(sock)->ns_wdelayhashtbl[(*((u_long *)(f))) % NFS_WDELAYHASHSIZ])
#ifndef NFS_MUIDHASHSIZ
#define NFS_MUIDHASHSIZ	67	/* Tune the size of nfsmount with this */
#endif
#define	NMUIDHASH(nmp, uid) \
	(&(nmp)->nm_uidhashtbl[(uid) % NFS_MUIDHASHSIZ])
#define	NFSNOHASH(fhsum) \
	(&nfsnodehashtbl[(fhsum) & nfsnodehash])

/*
 * Network address hash list element
 */
union nethostaddr {
	u_long had_inetaddr;
	struct mbuf *had_nam;
};

/* 作用：NFS 相关的 nfsuid 结构 */
struct nfsuid {
	/* TAILQ_ENTRY/nfsuid/nu_lru：文件系统字段 TAILQ_ENTRY（类型 TAILQ_ENTRY(nfsuid)）；文件系统字段 nfsuid（类型 TAILQ_ENTRY(nfsuid)）；文件系统字段 nu_lru（类型 TAILQ_ENTRY(nfsuid)） */
	TAILQ_ENTRY(nfsuid) nu_lru;	/* LRU chain */
	/* LIST_ENTRY/nfsuid/nu_hash：文件系统字段 LIST_ENTRY（类型 LIST_ENTRY(nfsuid)）；文件系统字段 nfsuid（类型 LIST_ENTRY(nfsuid)）；文件系统字段 nu_hash（类型 LIST_ENTRY(nfsuid)） */
	LIST_ENTRY(nfsuid) nu_hash;	/* Hash list */
	/* nu_flag：nu：标志位 */
	int		nu_flag;	/* Flags */
	/* nethostaddr/nu_haddr：文件系统字段 nethostaddr（类型 union）；文件系统字段 nu_haddr（类型 union） */
	union nethostaddr nu_haddr;	/* Host addr. for dgram sockets */
	/* ucred/nu_cr：文件系统字段 ucred（类型 struct）；文件系统字段 nu_cr（类型 struct） */
	struct ucred	nu_cr;		/* Cred uid mapped to */
	/* nu_expire：文件系统字段 nu_expire（类型 int） */
	int		nu_expire;	/* Expiry time (sec) */
	/* timeval/nu_timestamp：文件系统字段 timeval（类型 struct）；文件系统字段 nu_timestamp（类型 struct） */
	struct timeval	nu_timestamp;	/* Kerb. timestamp */
	/* u_long/nu_nickname：u：超长名称计数；文件系统字段 nu_nickname（类型 u_long） */
	u_long		nu_nickname;	/* Nickname on server */
	/* NFSKERBKEY_T/nu_key：文件系统字段 NFSKERBKEY_T（类型 NFSKERBKEY_T）；文件系统字段 nu_key（类型 NFSKERBKEY_T） */
	NFSKERBKEY_T	nu_key;		/* and session key */
};

#define	nu_inetaddr	nu_haddr.had_inetaddr
#define	nu_nam		nu_haddr.had_nam
/* Bits for nu_flag */
#define	NU_INETADDR	0x1
#define NU_NAM		0x2
#define NU_NETFAM(u)	(((u)->nu_flag & NU_INETADDR) ? AF_INET : AF_ISO)

/* 作用：NFS 相关的 nfssvc_sock 结构 */
struct nfssvc_sock {
	/* TAILQ_ENTRY/nfssvc_sock/ns_chain：文件系统字段 TAILQ_ENTRY（类型 TAILQ_ENTRY(nfssvc_sock)）；nfssvc：套接字；名称服务：chain */
	TAILQ_ENTRY(nfssvc_sock) ns_chain;	/* List of all nfssvc_sock's */
	/* TAILQ_HEAD/nfsuid/ns_uidlruhead：文件系统字段 TAILQ_HEAD（类型 TAILQ_HEAD(,）；文件系统字段 nfsuid（类型 TAILQ_HEAD(,）；名称服务：uidlruhead */
	TAILQ_HEAD(, nfsuid) ns_uidlruhead;
	/* file/ns_fp：文件指针；名称服务：帧指针/浮点状态 */
	struct file	*ns_fp;
	/* socket/ns_so：文件系统字段 socket（类型 struct）；名称服务：so */
	struct socket	*ns_so;
	/* mbuf/ns_nam：文件系统字段 mbuf（类型 struct）；名称服务：nam */
	struct mbuf	*ns_nam;
	/* mbuf/ns_raw：文件系统字段 mbuf（类型 struct）；名称服务：raw */
	struct mbuf	*ns_raw;
	/* mbuf/ns_rawend：文件系统字段 mbuf（类型 struct）；名称服务：rawend */
	struct mbuf	*ns_rawend;
	/* mbuf/ns_rec：文件系统字段 mbuf（类型 struct）；名称服务：rec */
	struct mbuf	*ns_rec;
	/* mbuf/ns_recend：文件系统字段 mbuf（类型 struct）；名称服务：recend */
	struct mbuf	*ns_recend;
	/* mbuf/ns_frag：文件系统字段 mbuf（类型 struct）；名称服务：frag */
	struct mbuf	*ns_frag;
	/* ns_flag：名称服务：标志位 */
	int		ns_flag;
	/* ns_solock：名称服务：solock */
	int		ns_solock;
	/* ns_cc：名称服务：cc */
	int		ns_cc;
	/* ns_reclen：名称服务：reclen */
	int		ns_reclen;
	/* ns_numuids：名称服务：numuids */
	int		ns_numuids;
	/* u_long/ns_sref：u：超长名称计数；名称服务：sref */
	u_long		ns_sref;
	/* LIST_HEAD/nfsrv_descript/ns_tq：文件系统字段 LIST_HEAD（类型 LIST_HEAD(,）；文件系统字段 nfsrv_descript（类型 LIST_HEAD(,）；名称服务：tq */
	LIST_HEAD(, nfsrv_descript) ns_tq;	/* Write gather lists */
	/* LIST_HEAD/nfsuid/ns_uidhashtbl/NFS_UIDHASHSIZ：文件系统字段 LIST_HEAD（类型 LIST_HEAD(,）；文件系统字段 nfsuid（类型 LIST_HEAD(,）；名称服务：uidhashtbl；文件系统字段 NFS_UIDHASHSIZ（类型 LIST_HEAD(,） */
	LIST_HEAD(, nfsuid) ns_uidhashtbl[NFS_UIDHASHSIZ];
	/* LIST_HEAD/nfsrvw_delayhash/nfsrv_descript/ns_wdelayhashtbl/NFS_WDELAYHASHSIZ：文件系统字段 LIST_HEAD（类型 LIST_HEAD(nfsrvw_delayhash,）；文件系统字段 nfsrvw_delayhash（类型 LIST_HEAD(nfsrvw_delayhash,）；文件系统字段 nfsrv_descript（类型 LIST_HEAD(nfsrvw_delayhash,）；名称服务：wdelayhashtbl；文件系统字段 NFS_WDELAYHASHSIZ（类型 LIST_HEAD(nfsrvw_delayhash,） */
	LIST_HEAD(nfsrvw_delayhash, nfsrv_descript) ns_wdelayhashtbl[NFS_WDELAYHASHSIZ];
};

/* Bits for "ns_flag" */
#define	SLP_VALID	0x01
#define	SLP_DOREC	0x02
#define	SLP_NEEDQ	0x04
#define	SLP_DISCONN	0x08
#define	SLP_GETSTREAM	0x10
#define	SLP_LASTFRAG	0x20
#define SLP_ALLFLAGS	0xff

TAILQ_HEAD(, nfssvc_sock) nfssvc_sockhead;
int nfssvc_sockhead_flag;
#define	SLP_INIT	0x01
#define	SLP_WANTINIT	0x02

/*
 * One of these structures is allocated for each nfsd.
 */
/* 作用：NFS 服务端请求状态 */
struct nfsd {
	/* TAILQ_ENTRY/nfsd/nfsd_chain：文件系统字段 TAILQ_ENTRY（类型 TAILQ_ENTRY(nfsd)）；文件系统字段 nfsd（类型 TAILQ_ENTRY(nfsd)）；文件系统字段 nfsd_chain（类型 TAILQ_ENTRY(nfsd)） */
	TAILQ_ENTRY(nfsd) nfsd_chain;	/* List of all nfsd's */
	/* nfsd_flag：nfsd：标志位 */
	int		nfsd_flag;	/* NFSD_ flags */
	/* nfssvc_sock/nfsd_slp：nfssvc：套接字；文件系统字段 nfsd_slp（类型 struct） */
	struct nfssvc_sock *nfsd_slp;	/* Current socket */
	/* nfsd_authlen：文件系统字段 nfsd_authlen（类型 int） */
	int		nfsd_authlen;	/* Authenticator len */
	/* u_char/nfsd_authstr/RPCAUTH_MAXSIZ：文件系统字段 u_char（类型 u_char）；文件系统字段 nfsd_authstr（类型 u_char）；文件系统字段 RPCAUTH_MAXSIZ（类型 u_char） */
	u_char		nfsd_authstr[RPCAUTH_MAXSIZ]; /* Authenticator data */
	/* nfsd_verflen：文件系统字段 nfsd_verflen（类型 int） */
	int		nfsd_verflen;	/* and the Verifier */
	/* u_char/nfsd_verfstr/RPCVERF_MAXSIZ：文件系统字段 u_char（类型 u_char）；文件系统字段 nfsd_verfstr（类型 u_char）；文件系统字段 RPCVERF_MAXSIZ（类型 u_char） */
	u_char		nfsd_verfstr[RPCVERF_MAXSIZ];
	/* process/nfsd_procp：文件系统字段 process（类型 struct）；文件系统字段 nfsd_procp（类型 struct） */
	struct process	*nfsd_procp;	/* Proc ptr */
	/* nfsrv_descript/nfsd_nd：文件系统字段 nfsrv_descript（类型 struct）；文件系统字段 nfsd_nd（类型 struct） */
	struct nfsrv_descript *nfsd_nd;	/* Associated nfsrv_descript */
};

/* Bits for "nfsd_flag" */
#define	NFSD_WAITING	0x01
#define	NFSD_REQINPROG	0x02
#define	NFSD_NEEDAUTH	0x04
#define	NFSD_AUTHFAIL	0x08

/*
 * This structure is used by the server for describing each request.
 * Some fields are used only when write request gathering is performed.
 */
/* 作用：NFS 服务端 RPC 请求描述 */
struct nfsrv_descript {
	/* u_quad_t/nd_time：文件系统字段 u_quad_t（类型 u_quad_t）；nd：时间戳 */
	u_quad_t		nd_time;	/* Write deadline (usec) */
	/* off_t/nd_off：偏移量：t；nd：偏移量 */
	off_t			nd_off;		/* Start byte offset */
	/* off_t/nd_eoff：偏移量：t；文件系统字段 nd_eoff（类型 off_t） */
	off_t			nd_eoff;	/* and end byte offset */
	/* LIST_ENTRY/nfsrv_descript/nd_hash：文件系统字段 LIST_ENTRY（类型 LIST_ENTRY(nfsrv_descript)）；文件系统字段 nfsrv_descript（类型 LIST_ENTRY(nfsrv_descript)）；文件系统字段 nd_hash（类型 LIST_ENTRY(nfsrv_descript)） */
	LIST_ENTRY(nfsrv_descript) nd_hash;	/* Hash list */
	/* LIST_ENTRY/nfsrv_descript/nd_tq：文件系统字段 LIST_ENTRY（类型 LIST_ENTRY(nfsrv_descript)）；文件系统字段 nfsrv_descript（类型 LIST_ENTRY(nfsrv_descript)）；文件系统字段 nd_tq（类型 LIST_ENTRY(nfsrv_descript)） */
	LIST_ENTRY(nfsrv_descript) nd_tq;		/* and timer list */
	/* LIST_HEAD/nfsrv_descript/nd_coalesce：文件系统字段 LIST_HEAD（类型 LIST_HEAD(,nfsrv_descript)）；文件系统字段 nfsrv_descript（类型 LIST_HEAD(,nfsrv_descript)）；文件系统字段 nd_coalesce（类型 LIST_HEAD(,nfsrv_descript)） */
	LIST_HEAD(,nfsrv_descript) nd_coalesce;	/* coalesced writes */
	/* mbuf/nd_mrep：文件系统字段 mbuf（类型 struct）；文件系统字段 nd_mrep（类型 struct） */
	struct mbuf		*nd_mrep;	/* Request mbuf list */
	/* mbuf/nd_md：文件系统字段 mbuf（类型 struct）；文件系统字段 nd_md（类型 struct） */
	struct mbuf		*nd_md;		/* Current dissect mbuf */
	/* mbuf/nd_mreq：文件系统字段 mbuf（类型 struct）；文件系统字段 nd_mreq（类型 struct） */
	struct mbuf		*nd_mreq;	/* Reply mbuf list */
	/* mbuf/nd_nam：文件系统字段 mbuf（类型 struct）；文件系统字段 nd_nam（类型 struct） */
	struct mbuf		*nd_nam;	/* and socket addr */
	/* mbuf/nd_nam2：文件系统字段 mbuf（类型 struct）；文件系统字段 nd_nam2（类型 struct） */
	struct mbuf		*nd_nam2;	/* return socket addr */
	/* caddr_t/nd_dpos：文件系统字段 caddr_t（类型 caddr_t）；文件系统字段 nd_dpos（类型 caddr_t） */
	caddr_t			nd_dpos;	/* Current dissect pos */
	/* nd_procnum：文件系统字段 nd_procnum（类型 int） */
	int			nd_procnum;	/* RPC # */
	/* nd_stable：文件系统字段 nd_stable（类型 int） */
	int			nd_stable;	/* storage type */
	/* nd_flag：nd：标志位 */
	int			nd_flag;	/* nd_flag */
	/* nd_len：nd：数据长度（字节） */
	int			nd_len;		/* Length of this write */
	/* nd_repstat：文件系统字段 nd_repstat（类型 int） */
	int			nd_repstat;	/* Reply status */
	/* u_long/nd_retxid：u：超长名称计数；文件系统字段 nd_retxid（类型 u_long） */
	u_long			nd_retxid;	/* Reply xid */
	/* u_long/nd_duration：u：超长名称计数；文件系统字段 nd_duration（类型 u_long） */
	u_long			nd_duration;	/* Lease duration */
	/* timeval/nd_starttime：文件系统字段 timeval（类型 struct）；文件系统字段 nd_starttime（类型 struct） */
	struct timeval		nd_starttime;	/* Time RPC initiated */
	/* fhandle_t/nd_fh：文件系统字段 fhandle_t（类型 fhandle_t）；文件系统字段 nd_fh（类型 fhandle_t） */
	fhandle_t		nd_fh;		/* File handle */
	/* ucred/nd_cr：文件系统字段 ucred（类型 struct）；文件系统字段 nd_cr（类型 struct） */
	struct ucred		nd_cr;		/* Credentials */
};

/* Bits for "nd_flag" */
#define	ND_READ		LEASE_READ
#define ND_WRITE	LEASE_WRITE
#define ND_CHECK	0x04
#define ND_LEASE	(ND_READ | ND_WRITE | ND_CHECK)
#define ND_NFSV3	0x08
#define ND_NQNFS	0x10
#define ND_KERBNICK	0x20
#define ND_KERBFULL	0x40
#define ND_KERBAUTH	(ND_KERBNICK | ND_KERBFULL)

TAILQ_HEAD(, nfsd) nfsd_head;
int nfsd_head_flag;
#define	NFSD_CHECKSLP	0x01

/*
 * These macros compare nfsrv_descript structures.
 */
#define NFSW_CONTIG(o, n) \
		((o)->nd_eoff >= (n)->nd_off && \
		 !bcmp((caddr_t)&(o)->nd_fh, (caddr_t)&(n)->nd_fh, NFSX_V3FH))

#define NFSW_SAMECRED(o, n) \
	(((o)->nd_flag & ND_KERBAUTH) == ((n)->nd_flag & ND_KERBAUTH) && \
 	 !bcmp((caddr_t)&(o)->nd_cr, (caddr_t)&(n)->nd_cr, \
		sizeof (struct ucred)))

int	nfs_reply __P((struct nfsreq *));
int	nfs_getreq __P((struct nfsrv_descript *,struct nfsd *,int));
int	nfs_send __P((struct socket *,struct mbuf *,struct mbuf *,struct nfsreq *));
int	nfs_rephead __P((int,struct nfsrv_descript *,struct nfssvc_sock *,int,int,u_quad_t *,struct mbuf **,struct mbuf **,caddr_t *));
int	nfs_sndlock __P((int *,struct nfsreq *));
int	nfs_disct __P((struct mbuf **,caddr_t *,int,int,caddr_t *));
int	nfs_vinvalbuf __P((struct vnode *,int,struct ucred *,struct process *,int));
int	nfs_readrpc __P((struct vnode *,struct uio *,struct ucred *));
int	nfs_writerpc __P((struct vnode *,struct uio *,struct ucred *,int *,int *));
int	nfs_readdirrpc __P((register struct vnode *,struct uio *,struct ucred *));
int	nfs_setattrrpc __P((struct vnode *,struct vattr *,struct ucred *,struct process *));
int	nfs_asyncio __P((struct buf *,struct ucred *));
int	nfs_doio __P((struct buf *,struct ucred *,struct process *));
int	nfs_readlinkrpc __P((struct vnode *,struct uio *,struct ucred *));
int	nfs_sigintr __P((struct nfsmount *,struct nfsreq *r,struct process *));
int	nfs_readdirplusrpc __P((struct vnode *,register struct uio *,struct ucred *));
int	nfsm_disct __P((struct mbuf **,caddr_t *,int,int,caddr_t *));
void	nfsm_srvfattr __P((struct nfsrv_descript *,struct vattr *,struct nfs_fattr *));
void	nfsm_srvwcc __P((struct nfsrv_descript *,int,struct vattr *,int,struct vattr *,struct mbuf **,char **));
void	nfsm_srvpostopattr __P((struct nfsrv_descript *,int,struct vattr *,struct mbuf **,char **));
int	nfsrv_fhtovp __P((fhandle_t *,int,struct vnode **,struct ucred *,struct nfssvc_sock *,struct mbuf *,int *,int));
int	nfsrv_access __P((struct vnode *,int,struct ucred *,int,struct process *));
int	netaddr_match __P((int,union nethostaddr *,struct mbuf *));
int	nfs_request __P((struct vnode *,struct mbuf *,int,struct process *,struct ucred *,struct mbuf **,struct mbuf **,caddr_t *));
int	nfs_loadattrcache __P((struct vnode **,struct mbuf **,caddr_t *,struct vattr *));
int	nfs_namei __P((struct nameidata *,fhandle_t *,int,struct nfssvc_sock *,struct mbuf *,struct mbuf **,caddr_t *,struct vnode **,struct process *,int));
void	nfsm_adj __P((struct mbuf *,int,int));
int	nfsm_mbuftouio __P((struct mbuf **,struct uio *,int,caddr_t *));
void	nfsrv_initcache __P((void));
int	nfs_rcvlock __P((struct nfsreq *));
int	nfs_getauth __P((struct nfsmount *,struct nfsreq *,struct ucred *,char **,int *,char *,int *,NFSKERBKEY_T));
int	nfs_getnickauth __P((struct nfsmount *,struct ucred *,char **,int *,char *,int));
int	nfs_savenickauth __P((struct nfsmount *,struct ucred *,int,NFSKERBKEY_T,struct mbuf **,char **,struct mbuf *));
int	nfs_msg __P((struct process *,char *,char *));
int	nfs_adv __P((struct mbuf **,caddr_t *,int,int));
int	nfsrv_getstream __P((struct nfssvc_sock *,int));
void	nfs_nhinit __P((void));
void	nfs_timer __P((void*));
u_long nfs_hash __P((nfsfh_t *,int));
int	nfssvc_iod __P((struct process *));
int	nfssvc_nfsd __P((struct nfsd_srvargs *,caddr_t,struct process *));
int	nfssvc_addsock __P((struct file *,struct mbuf *));
int	nfsrv_dorec __P((struct nfssvc_sock *,struct nfsd *,struct nfsrv_descript **));
int	nfsrv_getcache __P((struct nfsrv_descript *,struct nfssvc_sock *,struct mbuf **));
void	nfsrv_updatecache __P((struct nfsrv_descript *,int,struct mbuf *));
int	mountnfs __P((struct nfs_args *,struct mount *,struct mbuf *,char *,char *,struct vnode **));
int	nfs_connect __P((struct nfsmount *,struct nfsreq *));
int	nfs_getattrcache __P((struct vnode *,struct vattr *));
int	nfsm_strtmbuf __P((struct mbuf **,char **,char *,long));
int	nfs_bioread __P((struct vnode *,struct uio *,int,struct ucred *));
int	nfsm_uiotombuf __P((struct uio *,struct mbuf **,int,caddr_t *));
void	nfsrv_init __P((int));
void	nfs_clearcommit __P((struct mount *));
int	nfsrv_errmap __P((struct nfsrv_descript *, int));
void	nfsrvw_coalesce __P((struct nfsrv_descript *,struct nfsrv_descript *));
void	nfsrvw_sort __P((gid_t [],int));
void	nfsrv_setcred __P((struct ucred *,struct ucred *));
int	nfs_flush __P((struct vnode *,struct ucred *,int,struct process *,int));
int	nfs_writebp __P((struct buf *,int));
#endif	/* KERNEL */

#endif
