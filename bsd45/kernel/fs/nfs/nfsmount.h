/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */


#ifndef _NFS_NFSMOUNT_H_
#define _NFS_NFSMOUNT_H_

/*
 * Mount structure.
 * One allocated on every NFS mount.
 * Holds NFS specific information for mount.
 */
/* 作用：NFS 挂载实例状态 */
struct	nfsmount {
	/* nm_flag：nm：标志位 */
	int	nm_flag;		/* Flags for soft/hard... */
	/* mount/nm_mountp：文件系统字段 mount（类型 struct）；文件系统字段 nm_mountp（类型 struct） */
	struct	mount *nm_mountp;	/* Vfs structure for this filesystem */
	/* nm_numgrps：文件系统字段 nm_numgrps（类型 int） */
	int	nm_numgrps;		/* Max. size of groupslist */
	/* u_char/nm_fh/NFSX_V3FHMAX：文件系统字段 u_char（类型 u_char）；文件系统字段 nm_fh（类型 u_char）；文件系统字段 NFSX_V3FHMAX（类型 u_char） */
	u_char	nm_fh[NFSX_V3FHMAX];	/* File handle of root dir */
	/* nm_fhsize：文件系统字段 nm_fhsize（类型 int） */
	int	nm_fhsize;		/* Size of root file handle */
	/* socket/nm_so：文件系统字段 socket（类型 struct）；文件系统字段 nm_so（类型 struct） */
	struct	socket *nm_so;		/* Rpc socket */
	/* nm_sotype：文件系统字段 nm_sotype（类型 int） */
	int	nm_sotype;		/* Type of socket */
	/* nm_soproto：文件系统字段 nm_soproto（类型 int） */
	int	nm_soproto;		/* and protocol */
	/* nm_soflags：文件系统字段 nm_soflags（类型 int） */
	int	nm_soflags;		/* pr_flags for socket protocol */
	/* mbuf/nm_nam：文件系统字段 mbuf（类型 struct）；文件系统字段 nm_nam（类型 struct） */
	struct	mbuf *nm_nam;		/* Addr of server */
	/* nm_timeo：文件系统字段 nm_timeo（类型 int） */
	int	nm_timeo;		/* Init timer for NFSMNT_DUMBTIMR */
	/* nm_retry：文件系统字段 nm_retry（类型 int） */
	int	nm_retry;		/* Max retries */
	/* nm_srtt：文件系统字段 nm_srtt（类型 int） */
	int	nm_srtt[4];		/* Timers for rpcs */
	/* nm_sdrtt：文件系统字段 nm_sdrtt（类型 int） */
	int	nm_sdrtt[4];
	/* nm_sent：文件系统字段 nm_sent（类型 int） */
	int	nm_sent;		/* Request send count */
	/* nm_cwnd：文件系统字段 nm_cwnd（类型 int） */
	int	nm_cwnd;		/* Request send window */
	/* nm_timeouts：文件系统字段 nm_timeouts（类型 int） */
	int	nm_timeouts;		/* Request timeouts */
	/* nm_deadthresh：文件系统字段 nm_deadthresh（类型 int） */
	int	nm_deadthresh;		/* Threshold of timeouts-->dead server*/
	/* nm_rsize：文件系统字段 nm_rsize（类型 int） */
	int	nm_rsize;		/* Max size of read rpc */
	/* nm_wsize：文件系统字段 nm_wsize（类型 int） */
	int	nm_wsize;		/* Max size of write rpc */
	/* nm_readdirsize：文件系统字段 nm_readdirsize（类型 int） */
	int	nm_readdirsize;		/* Size of a readdir rpc */
	/* nm_readahead：文件系统字段 nm_readahead（类型 int） */
	int	nm_readahead;		/* Num. of blocks to readahead */
	/* nm_leaseterm：文件系统字段 nm_leaseterm（类型 int） */
	int	nm_leaseterm;		/* Term (sec) for NQNFS lease */
	/* CIRCLEQ_HEAD/nfsnode/nm_timerhead：文件系统字段 CIRCLEQ_HEAD（类型 CIRCLEQ_HEAD(,）；文件系统字段 nfsnode（类型 CIRCLEQ_HEAD(,）；文件系统字段 nm_timerhead（类型 CIRCLEQ_HEAD(,） */
	CIRCLEQ_HEAD(, nfsnode) nm_timerhead; /* Head of lease timer queue */
	/* vnode/nm_inprog：文件系统字段 vnode（类型 struct）；文件系统字段 nm_inprog（类型 struct） */
	struct vnode *nm_inprog;	/* Vnode in prog by nqnfs_clientd() */
	/* uid_t/nm_authuid：用户 ID：t；文件系统字段 nm_authuid（类型 uid_t） */
	uid_t	nm_authuid;		/* Uid for authenticator */
	/* nm_authtype：文件系统字段 nm_authtype（类型 int） */
	int	nm_authtype;		/* Authenticator type */
	/* nm_authlen：文件系统字段 nm_authlen（类型 int） */
	int	nm_authlen;		/* and length */
	/* nm_authstr：文件系统字段 nm_authstr（类型 char） */
	char	*nm_authstr;		/* Authenticator string */
	/* nm_verfstr：文件系统字段 nm_verfstr（类型 char） */
	char	*nm_verfstr;		/* and the verifier */
	/* nm_verflen：文件系统字段 nm_verflen（类型 int） */
	int	nm_verflen;
	/* u_char/nm_verf/NFSX_V3WRITEVERF：文件系统字段 u_char（类型 u_char）；文件系统字段 nm_verf（类型 u_char）；文件系统字段 NFSX_V3WRITEVERF（类型 u_char） */
	u_char	nm_verf[NFSX_V3WRITEVERF]; /* V3 write verifier */
	/* NFSKERBKEY_T/nm_key：文件系统字段 NFSKERBKEY_T（类型 NFSKERBKEY_T）；文件系统字段 nm_key（类型 NFSKERBKEY_T） */
	NFSKERBKEY_T nm_key;		/* and the session key */
	/* nm_numuids：文件系统字段 nm_numuids（类型 int） */
	int	nm_numuids;		/* Number of nfsuid mappings */
	/* TAILQ_HEAD/nfsuid/nm_uidlruhead：文件系统字段 TAILQ_HEAD（类型 TAILQ_HEAD(,）；文件系统字段 nfsuid（类型 TAILQ_HEAD(,）；文件系统字段 nm_uidlruhead（类型 TAILQ_HEAD(,） */
	TAILQ_HEAD(, nfsuid) nm_uidlruhead; /* Lists of nfsuid mappings */
	/* LIST_HEAD/nfsuid/nm_uidhashtbl/NFS_MUIDHASHSIZ：文件系统字段 LIST_HEAD（类型 LIST_HEAD(,）；文件系统字段 nfsuid（类型 LIST_HEAD(,）；文件系统字段 nm_uidhashtbl（类型 LIST_HEAD(,）；文件系统字段 NFS_MUIDHASHSIZ（类型 LIST_HEAD(,） */
	LIST_HEAD(, nfsuid) nm_uidhashtbl[NFS_MUIDHASHSIZ];
};

#ifdef KERNEL
/*
 * Convert mount ptr to nfsmount ptr.
 */
#define VFSTONFS(mp)	((struct nfsmount *)((mp)->mnt_data))
#endif /* KERNEL */

/*
 * Prototypes for NFS mount operations
 */
int	nfs_mount __P((
		struct mount *mp,
		char *path,
		caddr_t data,
		struct nameidata *ndp,
		struct process *p));
int	nfs_start __P((
		struct mount *mp,
		int flags,
		struct process *p));
int	nfs_unmount __P((
		struct mount *mp,
		int mntflags,
		struct process *p));
int	nfs_root __P((
		struct mount *mp,
		struct vnode **vpp));
int	nfs_quotactl __P((
		struct mount *mp,
		int cmds,
		uid_t uid,
		caddr_t arg,
		struct process *p));
int	nfs_statfs __P((
		struct mount *mp,
		struct statfs *sbp,
		struct process *p));
int	nfs_sync __P((
		struct mount *mp,
		int waitfor,
		struct ucred *cred,
		struct process *p));
int	nfs_fhtovp __P((
		struct mount *mp,
		struct fid *fhp,
		struct mbuf *nam,
		struct vnode **vpp,
		int *exflagsp,
		struct ucred **credanonp));
int	nfs_vptofh __P((
		struct vnode *vp,
		struct fid *fhp));
int	nfs_init __P(());

#endif
