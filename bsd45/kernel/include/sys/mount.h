/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifndef KERNEL
#include <sys/ucred.h>
#endif
#include <sys/queue.h>
#include <sys/lock.h>
#include <net/radix.h>
#include <sys/socket.h>		/* XXX for AF_MAX */

/* 作用：匿名结构体，用于把相关字段组合成一个局部数据单位 */
typedef struct { int32_t val[2]; } fsid_t;	/* file system id type */

/*
 * File identifier.
 * These are unique per filesystem on a single machine.
 */
#define	MAXFIDSZ	16

/* 作用：文件系统私有文件标识（变长字节） */
struct fid {
	/* u_short/fid_len：系统接口定义字段 u_short（类型 u_short）；fid：数据长度（字节） */
	u_short		fid_len;		/* length of data in bytes */
	/* u_short/fid_reserved：系统接口定义字段 u_short（类型 u_short）；系统接口定义字段 fid_reserved（类型 u_short） */
	u_short		fid_reserved;		/* force longword alignment */
	/* fid_data/MAXFIDSZ：fid：数据区；系统接口定义字段 MAXFIDSZ（类型 char） */
	char		fid_data[MAXFIDSZ];	/* data (variable length) */
};

/*
 * file system statistics
 */

#define MFSNAMELEN	16	/* length of fs type name, including null */
#define	MNAMELEN	90	/* length of buffer for returned name */

/* 作用：文件系统统计信息 */
struct statfs {
	/* f_type：f：类型 */
	short	f_type;			/* filesystem type number */
	/* f_flags：f：标志位集合 */
	short	f_flags;		/* copy of mount flags */
	/* f_bsize：系统接口定义字段 f_bsize（类型 long） */
	long	f_bsize;		/* fundamental file system block size */
	/* f_iosize：系统接口定义字段 f_iosize（类型 long） */
	long	f_iosize;		/* optimal transfer block size */
	/* f_blocks：f：占用块数 */
	long	f_blocks;		/* total data blocks in file system */
	/* f_bfree：系统接口定义字段 f_bfree（类型 long） */
	long	f_bfree;		/* free blocks in fs */
	/* f_bavail：系统接口定义字段 f_bavail（类型 long） */
	long	f_bavail;		/* free blocks avail to non-superuser */
	/* f_files：系统接口定义字段 f_files（类型 long） */
	long	f_files;		/* total file nodes in file system */
	/* f_ffree：系统接口定义字段 f_ffree（类型 long） */
	long	f_ffree;		/* free file nodes in fs */
	/* fsid_t/f_fsid：系统接口定义字段 fsid_t（类型 fsid_t）；系统接口定义字段 f_fsid（类型 fsid_t） */
	fsid_t	f_fsid;			/* file system id */
	/* uid_t/f_owner：用户 ID：t；f：所有者 */
	uid_t	f_owner;		/* user that mounted the filesystem */
	/* f_spare：系统接口定义字段 f_spare（类型 long） */
	long	f_spare[4];		/* spare for later */
	/* f_fstypename/MFSNAMELEN：系统接口定义字段 f_fstypename（类型 char）；系统接口定义字段 MFSNAMELEN（类型 char） */
	char	f_fstypename[MFSNAMELEN]; /* fs type name */
	/* f_mntonname/MNAMELEN：系统接口定义字段 f_mntonname（类型 char）；系统接口定义字段 MNAMELEN（类型 char） */
	char	f_mntonname[MNAMELEN];	/* directory on which mounted */
	/* f_mntfromname/MNAMELEN：系统接口定义字段 f_mntfromname（类型 char）；系统接口定义字段 MNAMELEN（类型 char） */
	char	f_mntfromname[MNAMELEN];/* mounted filesystem */
};

/*
 * Structure per mounted file system.  Each mounted file system has an
 * array of operations and an instance record.  The file systems are
 * put on a doubly linked list.
 */
LIST_HEAD(vnodelst, vnode);

/* 作用：文件系统挂载实例 */
struct mount {
	/* CIRCLEQ_ENTRY/mount/mnt_list：系统接口定义字段 CIRCLEQ_ENTRY（类型 CIRCLEQ_ENTRY(mount)）；系统接口定义字段 mount（类型 CIRCLEQ_ENTRY(mount)）；mnt：链表 */
	CIRCLEQ_ENTRY(mount) mnt_list;		/* mount list */
	/* vfsops/mnt_op：系统接口定义字段 vfsops（类型 struct）；mnt：操作码 */
	struct vfsops	*mnt_op;		/* operations on fs */
	/* vfsconf/mnt_vfc：系统接口定义字段 vfsconf（类型 struct）；系统接口定义字段 mnt_vfc（类型 struct） */
	struct vfsconf	*mnt_vfc;		/* configuration info */
	/* vnode/mnt_vnodecovered：系统接口定义字段 vnode（类型 struct）；系统接口定义字段 mnt_vnodecovered（类型 struct） */
	struct vnode	*mnt_vnodecovered;	/* vnode we mounted on */
	/* vnodelst/mnt_vnodelist：系统接口定义字段 vnodelst（类型 struct）；系统接口定义字段 mnt_vnodelist（类型 struct） */
	struct vnodelst	mnt_vnodelist;		/* list of vnodes this mount */
	/* lock/mnt_lock：锁；mnt：锁 */
	struct lock	mnt_lock;		/* mount structure lock */
	/* mnt_flag：mnt：标志位 */
	int		mnt_flag;		/* flags */
	/* mnt_maxsymlinklen：系统接口定义字段 mnt_maxsymlinklen（类型 int） */
	int		mnt_maxsymlinklen;	/* max size of short symlink */
	/* statfs/mnt_stat：系统接口定义字段 statfs（类型 struct）；系统接口定义字段 mnt_stat（类型 struct） */
	struct statfs	mnt_stat;		/* cache of filesystem stats */
	/* qaddr_t/mnt_data：系统接口定义字段 qaddr_t（类型 qaddr_t）；mnt：数据区 */
	qaddr_t		mnt_data;		/* private data */
};

/*
 * Mount flags.
 *
 * Unmount uses MNT_FORCE flag.
 */
#define	MNT_RDONLY	0x00000001	/* read only filesystem */
#define	MNT_SYNCHRONOUS	0x00000002	/* file system written synchronously */
#define	MNT_NOEXEC	0x00000004	/* can't exec from filesystem */
#define	MNT_NOSUID	0x00000008	/* don't honor setuid bits on fs */
#define	MNT_NODEV	0x00000010	/* don't interpret special files */
#define	MNT_UNION	0x00000020	/* union with underlying filesystem */
#define	MNT_ASYNC	0x00000040	/* file system written asynchronously */

/*
 * exported mount flags.
 */
#define	MNT_EXRDONLY	0x00000080	/* exported read only */
#define	MNT_EXPORTED	0x00000100	/* file system is exported */
#define	MNT_DEFEXPORTED	0x00000200	/* exported to the world */
#define	MNT_EXPORTANON	0x00000400	/* use anon uid mapping for everyone */
#define	MNT_EXKERB	0x00000800	/* exported with Kerberos uid mapping */

/*
 * Flags set by internal operations.
 */
#define	MNT_LOCAL	0x00001000	/* filesystem is stored locally */
#define	MNT_QUOTA	0x00002000	/* quotas are enabled on filesystem */
#define	MNT_ROOTFS	0x00004000	/* identifies the root filesystem */

/*
 * Mask of flags that are visible to statfs()
 */
#define	MNT_VISFLAGMASK	0x0000ffff

/*
 * External filesystem control flags.
 */
#define	MNT_UPDATE	0x00010000	/* not a real mount, just an update */
#define	MNT_DELEXPORT	0x00020000	/* delete export host lists */
#define	MNT_RELOAD	0x00040000	/* reload filesystem data */
#define	MNT_FORCE	0x00080000	/* force unmount or readonly change */
/*
 * Internal filesystem control flags.
 *
 * MNT_UNMOUNT locks the mount entry so that name lookup cannot proceed
 * past the mount point.  This keeps the subtree stable during mounts
 * and unmounts.
 */
#define MNT_UNMOUNT	0x01000000	/* unmount in progress */
#define	MNT_MWAIT	0x02000000	/* waiting for unmount to finish */
#define MNT_WANTRDWR	0x04000000	/* upgrade to read/write requested */

/*
 * Sysctl CTL_VFS definitions.
 *
 * Second level identifier specifies which filesystem. Second level
 * identifier VFS_GENERIC returns information about all filesystems.
 */
#define	VFS_GENERIC		0	/* generic filesystem information */
/*
 * Third level identifiers for VFS_GENERIC are given below; third
 * level identifiers for specific filesystems are given in their
 * mount specific header files.
 */
#define VFS_MAXTYPENUM	1	/* int: highest defined filesystem type */
#define VFS_CONF	2	/* struct: vfsconf for filesystem given
				   as next argument */

/*
 * Flags for various system call interfaces.
 *
 * waitfor flags to vfs_sync() and getfsstat()
 */
#define MNT_WAIT	1
#define MNT_NOWAIT	2

/*
 * Generic file handle
 */
/* 作用：NFS 文件句柄，由文件系统ID与文件系统私有ID组成 */
struct fhandle {
	/* fsid_t/fh_fsid：系统接口定义字段 fsid_t（类型 fsid_t）；系统接口定义字段 fh_fsid（类型 fsid_t） */
	fsid_t	fh_fsid;	/* File system id of mount point */
	/* fid/fh_fid：系统接口定义字段 fid（类型 struct）；系统接口定义字段 fh_fid（类型 struct） */
	struct	fid fh_fid;	/* File sys specific id */
};
typedef struct fhandle	fhandle_t;

/*
 * Export arguments for local filesystem mount calls.
 */
/* 作用：export(2) 系统调用的参数结构，供内核从用户态取参并校验 */
struct export_args {
	/* ex_flags：ex：标志位集合 */
	int	ex_flags;		/* export related flags */
	/* uid_t/ex_root：用户 ID：t；系统调用参数字段 ex_root（类型 uid_t） */
	uid_t	ex_root;		/* mapping for root uid */
	/* ucred/ex_anon：系统调用参数字段 ucred（类型 struct）；系统调用参数字段 ex_anon（类型 struct） */
	struct	ucred ex_anon;		/* mapping for anonymous user */
	/* sockaddr/ex_addr：系统调用参数字段 sockaddr（类型 struct）；ex：地址 */
	struct	sockaddr *ex_addr;	/* net address to which exported */
	/* ex_addrlen：系统调用参数字段 ex_addrlen（类型 int） */
	int	ex_addrlen;		/* and the net address length */
	/* sockaddr/ex_mask：系统调用参数字段 sockaddr（类型 struct）；ex：位掩码 */
	struct	sockaddr *ex_mask;	/* mask of valid bits in saddr */
	/* ex_masklen：系统调用参数字段 ex_masklen（类型 int） */
	int	ex_masklen;		/* and the smask length */
};

/*
 * Filesystem configuration information. One of these exists for each
 * type of filesystem supported by the kernel. These are searched at
 * mount time to identify the requested filesystem.
 */
/* 作用：已注册文件系统类型配置 */
struct vfsconf {
	/* vfsops/vfc_vfsops：系统接口定义字段 vfsops（类型 struct）；系统接口定义字段 vfc_vfsops（类型 struct） */
	struct	vfsops *vfc_vfsops;	/* filesystem operations vector */
	/* vfc_name/MFSNAMELEN：vfc：名称字符串；系统接口定义字段 MFSNAMELEN（类型 char） */
	char	vfc_name[MFSNAMELEN];	/* filesystem type name */
	/* vfc_typenum：系统接口定义字段 vfc_typenum（类型 int） */
	int	vfc_typenum;		/* historic filesystem type number */
	/* vfc_refcount：系统接口定义字段 vfc_refcount（类型 int） */
	int	vfc_refcount;		/* number mounted of this type */
	/* vfc_flags：vfc：标志位集合 */
	int	vfc_flags;		/* permanent flags */
	/* vfc_mountroot：函数指针：vfc_mountroot（系统接口定义回调） */
	int	(*vfc_mountroot)(void);	/* if != NULL, routine to mount root */
	/* vfsconf/vfc_next：系统接口定义字段 vfsconf（类型 struct）；vfc：指向下一个节点 */
	struct	vfsconf *vfc_next;	/* next in list */
};

#ifdef KERNEL

extern int maxvfsconf;		/* highest defined filesystem type */
extern struct vfsconf *vfsconf;	/* head of list of filesystem types */

/*
 * Operations supported on mounted file system.
 */
#ifdef __STDC__
struct nameidata;
struct mbuf;
#endif

/* 作用：文件系统操作函数表 */
struct vfsops {
	/* vfs_mount：函数指针：vfs_mount（系统接口定义回调） */
	int	(*vfs_mount)	__P((struct mount *mp, char *path, caddr_t data,
				    struct nameidata *ndp, struct process *p));
	/* vfs_start：函数指针：vfs：起始位置（系统接口定义回调） */
	int	(*vfs_start)	__P((struct mount *mp, int flags,
				    struct process *p));
	/* vfs_unmount：函数指针：vfs_unmount（系统接口定义回调） */
	int	(*vfs_unmount)	__P((struct mount *mp, int mntflags,
				    struct process *p));
	/* vfs_root：函数指针：vfs_root（系统接口定义回调） */
	int	(*vfs_root)	__P((struct mount *mp, struct vnode **vpp));
	/* vfs_quotactl：函数指针：vfs_quotactl（系统接口定义回调） */
	int	(*vfs_quotactl)	__P((struct mount *mp, int cmds, uid_t uid,
				    caddr_t arg, struct process *p));
	/* vfs_statfs：函数指针：vfs_statfs（系统接口定义回调） */
	int	(*vfs_statfs)	__P((struct mount *mp, struct statfs *sbp,
				    struct process *p));
	/* vfs_sync：函数指针：vfs_sync（系统接口定义回调） */
	int	(*vfs_sync)	__P((struct mount *mp, int waitfor,
				    struct ucred *cred, struct process *p));
	/* vfs_vget：函数指针：vfs_vget（系统接口定义回调） */
	int	(*vfs_vget)	__P((struct mount *mp, ino_t ino,
				    struct vnode **vpp));
	/* vfs_fhtovp：函数指针：vfs_fhtovp（系统接口定义回调） */
	int	(*vfs_fhtovp)	__P((struct mount *mp, struct fid *fhp,
				    struct mbuf *nam, struct vnode **vpp,
				    int *exflagsp, struct ucred **credanonp));
	/* vfs_vptofh：函数指针：vfs_vptofh（系统接口定义回调） */
	int	(*vfs_vptofh)	__P((struct vnode *vp, struct fid *fhp));
	/* vfs_init：函数指针：vfs：初始化（系统接口定义回调） */
	int	(*vfs_init)	__P((struct vfsconf *));
	/* vfs_sysctl：函数指针：vfs_sysctl（系统接口定义回调） */
	int	(*vfs_sysctl)	__P((int *, u_int, void *, size_t *, void *,
				    size_t, struct process *));
};

#define VFS_MOUNT(MP, PATH, DATA, NDP, P) \
	(*(MP)->mnt_op->vfs_mount)(MP, PATH, DATA, NDP, P)
#define VFS_START(MP, FLAGS, P)	  (*(MP)->mnt_op->vfs_start)(MP, FLAGS, P)
#define VFS_UNMOUNT(MP, FORCE, P) (*(MP)->mnt_op->vfs_unmount)(MP, FORCE, P)
#define VFS_ROOT(MP, VPP)	  (*(MP)->mnt_op->vfs_root)(MP, VPP)
#define VFS_QUOTACTL(MP,C,U,A,P)  (*(MP)->mnt_op->vfs_quotactl)(MP, C, U, A, P)
#define VFS_STATFS(MP, SBP, P)	  (*(MP)->mnt_op->vfs_statfs)(MP, SBP, P)
#define VFS_SYNC(MP, WAIT, C, P)  (*(MP)->mnt_op->vfs_sync)(MP, WAIT, C, P)
#define VFS_VGET(MP, INO, VPP)	  (*(MP)->mnt_op->vfs_vget)(MP, INO, VPP)
#define VFS_FHTOVP(MP, FIDP, NAM, VPP, EXFLG, CRED) \
	(*(MP)->mnt_op->vfs_fhtovp)(MP, FIDP, NAM, VPP, EXFLG, CRED)
#define	VFS_VPTOFH(VP, FIDP)	  (*(VP)->v_mount->mnt_op->vfs_vptofh)(VP, FIDP)

/*
 * Network address lookup element
 */
/* 作用：系统接口定义中使用的 netcred 结构，字段含义见各成员注释 */
struct netcred {
	/* radix_node/netc_rnodes：系统接口定义字段 radix_node（类型 struct）；系统接口定义字段 netc_rnodes（类型 struct） */
	struct	radix_node netc_rnodes[2];
	/* netc_exflags：系统接口定义字段 netc_exflags（类型 int） */
	int	netc_exflags;
	/* ucred/netc_anon：系统接口定义字段 ucred（类型 struct）；系统接口定义字段 netc_anon（类型 struct） */
	struct	ucred netc_anon;
};

/*
 * Network export information
 */
/* 作用：系统接口定义中使用的 netexport 结构，字段含义见各成员注释 */
struct netexport {
	/* netcred/ne_defexported：系统接口定义字段 netcred（类型 struct）；NE2000 网卡：defexported */
	struct	netcred ne_defexported;		      /* Default export */
	/* radix_node_head/ne_rtable/AF_MAX：radix：node：链表头；NE2000 网卡：rtable；系统接口定义字段 AF_MAX（类型 struct） */
	struct	radix_node_head *ne_rtable[AF_MAX+1]; /* Individual exports */
};

/*
 * exported vnode operations
 */
int	vfs_busy __P((struct mount *, int, struct simplelock *, struct process *));
int	vfs_export __P((struct mount *, struct netexport *,
	    struct export_args *));
struct	netcred *vfs_export_lookup __P((struct mount *, struct netexport *,
	    struct mbuf *));
void	vfs_getnewfsid __P((struct mount *));
struct	mount *vfs_getvfs __P((fsid_t *));
int	vfs_mountedon __P((struct vnode *));
int	vfs_mountroot __P((void));
int	vfs_rootmountalloc __P((char *, char *, struct mount **));
void	vfs_unbusy __P((struct mount *, struct process *));
void	vfs_unmountall __P((void));
extern	CIRCLEQ_HEAD(mntlist, mount) mountlist;
extern	struct simplelock mountlist_slock;

#else /* !KERNEL */

#include <sys/cdefs.h>

__BEGIN_DECLS
int	fstatfs __P((int, struct statfs *));
int	getfh __P((const char *, fhandle_t *));
int	getfsstat __P((struct statfs *, long, int));
int	getmntinfo __P((struct statfs **, int));
int	mount __P((const char *, const char *, int, void *));
int	statfs __P((const char *, struct statfs *));
int	unmount __P((const char *, int));
__END_DECLS

#endif /* KERNEL */
