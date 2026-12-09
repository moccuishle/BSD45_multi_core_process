/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#include <sys/lock.h>
#include <sys/queue.h>

/*
 * The vnode is the focus of all file activity in UNIX.  There is a
 * unique vnode allocated for each active file, each current directory,
 * each mounted-on file, text file, and the root.
 */

/*
 * Vnode types.  VNON means no type.
 */
enum vtype	{ VNON, VREG, VDIR, VBLK, VCHR, VLNK, VSOCK, VFIFO, VBAD };

/*
 * Vnode tag types.
 * These are for the benefit of external programs only (e.g., pstat)
 * and should NEVER be inspected by the kernel.
 */
enum vtagtype	{
	VT_NON, VT_UFS, VT_NFS, VT_MFS, VT_PC, VT_LFS, VT_LOFS, VT_FDESC,
	VT_PORTAL, VT_NULL, VT_UMAP, VT_KERNFS, VT_PROCFS, VT_AFS, VT_ISOFS,
	VT_UNION
};

/*
 * Each underlying filesystem allocates its own private area and hangs
 * it from v_data.  If non-null, this area is freed in getnewvnode().
 */
LIST_HEAD(buflists, buf);

/*
 * Reading or writing any of these items requires holding the appropriate lock.
 * v_freelist is locked by the global vnode_free_list simple lock.
 * v_mntvnodes is locked by the global mntvnodes simple lock.
 * v_flag, v_usecount, v_holdcount and v_writecount are
 *    locked by the v_interlock simple lock.
 */
/* 作用：虚拟文件系统节点，代表一个打开的文件或目录对象 */
struct vnode {
	/* u_long/v_flag：u：超长名称计数；vnode：标志位 */
	u_long	v_flag;				/* vnode flags (see below) */
	/* v_usecount：vnode：使用计数 */
	short	v_usecount;			/* reference count of users */
	/* v_writecount：vnode：writecount */
	short	v_writecount;			/* reference count of writers */
	/* v_holdcnt：vnode：holdcnt */
	long	v_holdcnt;			/* page & buffer references */
	/* daddr_t/v_lastr：系统接口定义字段 daddr_t（类型 daddr_t）；vnode：lastr */
	daddr_t	v_lastr;			/* last read (read-ahead) */
	/* u_long/v_id：u：超长名称计数；vnode：标识符 */
	u_long	v_id;				/* capability identifier */
	/* mount/v_mount：系统接口定义字段 mount（类型 struct）；vnode：mount */
	struct	mount *v_mount;			/* ptr to vfs we are in */
	/* v_op：vnode：操作码 */
	int 	(**v_op)();			/* vnode operations vector */
	/* TAILQ_ENTRY/vnode/v_freelist：系统接口定义字段 TAILQ_ENTRY（类型 TAILQ_ENTRY(vnode)）；系统接口定义字段 vnode（类型 TAILQ_ENTRY(vnode)）；vnode：freelist */
	TAILQ_ENTRY(vnode) v_freelist;		/* vnode freelist */
	/* LIST_ENTRY/vnode/v_mntvnodes：系统接口定义字段 LIST_ENTRY（类型 LIST_ENTRY(vnode)）；系统接口定义字段 vnode（类型 LIST_ENTRY(vnode)）；vnode：mntvnodes */
	LIST_ENTRY(vnode) v_mntvnodes;		/* vnodes for mount point */
	/* buflists/v_cleanblkhd：系统接口定义字段 buflists（类型 struct）；vnode：cleanblkhd */
	struct	buflists v_cleanblkhd;		/* clean blocklist head */
	/* buflists/v_dirtyblkhd：系统接口定义字段 buflists（类型 struct）；vnode：dirtyblkhd */
	struct	buflists v_dirtyblkhd;		/* dirty blocklist head */
	/* v_numoutput：vnode：numoutput */
	long	v_numoutput;			/* num of writes in progress */
	/* vtype/v_type：系统接口定义字段 vtype（类型 enum）；vnode：类型 */
	enum	vtype v_type;			/* vnode type */
	union {
		struct mount	*vu_mountedhere;/* ptr to mounted vfs (VDIR) */
		struct socket	*vu_socket;	/* unix ipc (VSOCK) */
		caddr_t		vu_vmdata;	/* private data for vm (VREG) */
		struct specinfo	*vu_specinfo;	/* device (VCHR, VBLK) */
		struct fifoinfo	*vu_fifoinfo;	/* fifo (VFIFO) */
	} v_un;
	/* nqlease/v_lease：系统接口定义字段 nqlease（类型 struct）；vnode：lease */
	struct	nqlease *v_lease;		/* Soft reference to lease */
	/* daddr_t/v_lastw：系统接口定义字段 daddr_t（类型 daddr_t）；vnode：lastw */
	daddr_t	v_lastw;			/* last write (write cluster) */
	/* daddr_t/v_cstart：系统接口定义字段 daddr_t（类型 daddr_t）；vnode：cstart */
	daddr_t	v_cstart;			/* start block of cluster */
	/* daddr_t/v_lasta：系统接口定义字段 daddr_t（类型 daddr_t）；vnode：lasta */
	daddr_t	v_lasta;			/* last allocation */
	/* v_clen：vnode：长度 */
	int	v_clen;				/* length of current cluster */
	/* v_ralen：vnode：ralen */
	int	v_ralen;			/* Read-ahead length */
	/* daddr_t/v_maxra：系统接口定义字段 daddr_t（类型 daddr_t）；vnode：maxra */
	daddr_t	v_maxra;			/* last readahead block */
	/* simplelock/v_interlock：系统接口定义字段 simplelock（类型 struct）；vnode：interlock */
	struct	simplelock v_interlock;		/* lock on usecount and flag */
	/* lock/v_vnlock：锁；vnode：vnlock */
	struct	lock *v_vnlock;			/* used for non-locking fs's */
	/* v_spare：vnode：spare */
	long	v_spare[5];			/* round to 128 bytes */
	/* vtagtype/v_tag：系统接口定义字段 vtagtype（类型 enum）；vnode：tag */
	enum	vtagtype v_tag;			/* type of underlying data */
	/* v_data：vnode：数据区 */
	void 	*v_data;			/* private data for fs */
};
#define	v_mountedhere	v_un.vu_mountedhere
#define	v_socket	v_un.vu_socket
#define	v_vmdata	v_un.vu_vmdata
#define	v_specinfo	v_un.vu_specinfo
#define	v_fifoinfo	v_un.vu_fifoinfo

/*
 * Vnode flags.
 */
#define	VROOT		0x0001	/* root of its file system */
#define	VTEXT		0x0002	/* vnode is a pure text prototype */
#define	VSYSTEM		0x0004	/* vnode being used by kernel */
#define	VISTTY		0x0008	/* vnode represents a tty */
#define	VXLOCK		0x0100	/* vnode is locked to change underlying type */
#define	VXWANT		0x0200	/* process is waiting for vnode */
#define	VBWAIT		0x0400	/* waiting for output to complete */
#define	VALIASED	0x0800	/* vnode has an alias */
#define	VDIROP		0x1000	/* LFS: vnode is involved in a directory op */

/*
 * Vnode attributes.  A field value of VNOVAL represents a field whose value
 * is unavailable (getattr) or which is not to be changed (setattr).
 */
/* 作用：vnode 属性（类型、模式、大小、时间等） */
struct vattr {
	/* vtype/va_type：系统接口定义字段 vtype（类型 enum）；va：类型 */
	enum vtype	va_type;	/* vnode type (for create) */
	/* u_short/va_mode：系统接口定义字段 u_short（类型 u_short）；va：模式/访问权限 */
	u_short		va_mode;	/* files access mode and type */
	/* va_nlink：va：硬链接数 */
	short		va_nlink;	/* number of references to file */
	/* uid_t/va_uid：用户 ID：t；va：用户 ID */
	uid_t		va_uid;		/* owner user id */
	/* gid_t/va_gid：组 ID：t；va：组 ID */
	gid_t		va_gid;		/* owner group id */
	/* va_fsid：系统接口定义字段 va_fsid（类型 long） */
	long		va_fsid;	/* file system id (dev for now) */
	/* va_fileid：系统接口定义字段 va_fileid（类型 long） */
	long		va_fileid;	/* file id */
	/* u_quad_t/va_size：系统接口定义字段 u_quad_t（类型 u_quad_t）；va：对象/缓冲区大小 */
	u_quad_t	va_size;	/* file size in bytes */
	/* va_blocksize：系统接口定义字段 va_blocksize（类型 long） */
	long		va_blocksize;	/* blocksize preferred for i/o */
	/* timespec/va_atime：系统接口定义字段 timespec（类型 struct）；va：访问时间 */
	struct timespec	va_atime;	/* time of last access */
	/* timespec/va_mtime：系统接口定义字段 timespec（类型 struct）；va：修改时间 */
	struct timespec	va_mtime;	/* time of last modification */
	/* timespec/va_ctime：系统接口定义字段 timespec（类型 struct）；va：状态改变时间 */
	struct timespec	va_ctime;	/* time file changed */
	/* u_long/va_gen：u：超长名称计数；va：文件代际号 */
	u_long		va_gen;		/* generation number of file */
	/* u_long/va_flags：u：超长名称计数；va：标志位集合 */
	u_long		va_flags;	/* flags defined for file */
	/* dev_t/va_rdev：设备号：t；va：设备号（rdev） */
	dev_t		va_rdev;	/* device the special file represents */
	/* u_quad_t/va_bytes：系统接口定义字段 u_quad_t（类型 u_quad_t）；系统接口定义字段 va_bytes（类型 u_quad_t） */
	u_quad_t	va_bytes;	/* bytes of disk space held by file */
	/* u_quad_t/va_filerev：系统接口定义字段 u_quad_t（类型 u_quad_t）；系统接口定义字段 va_filerev（类型 u_quad_t） */
	u_quad_t	va_filerev;	/* file modification number */
	/* u_int/va_vaflags：系统接口定义字段 u_int（类型 u_int）；系统接口定义字段 va_vaflags（类型 u_int） */
	u_int		va_vaflags;	/* operations flags, see below */
	/* va_spare：系统接口定义字段 va_spare（类型 long） */
	long		va_spare;	/* remain quad aligned */
};

/*
 * Flags for va_vaflags.
 */
#define	VA_UTIMES_NULL	0x01		/* utimes argument was NULL */
#define VA_EXCLUSIVE	0x02		/* exclusive create request */

/*
 * Flags for ioflag.
 */
#define	IO_UNIT		0x01		/* do I/O as atomic unit */
#define	IO_APPEND	0x02		/* append write to end */
#define	IO_SYNC		0x04		/* do I/O synchronously */
#define	IO_NODELOCKED	0x08		/* underlying node already locked */
#define	IO_NDELAY	0x10		/* FNDELAY flag set in file table */

/*
 *  Modes.  Some values same as Ixxx entries from inode.h for now.
 */
#define	VSUID	04000		/* set user id on execution */
#define	VSGID	02000		/* set group id on execution */
#define	VSVTX	01000		/* save swapped text even after use */
#define	VREAD	00400		/* read, write, execute permissions */
#define	VWRITE	00200
#define	VEXEC	00100

/*
 * Token indicating no attribute value yet assigned.
 */
#define	VNOVAL	(-1)

#ifdef KERNEL
/*
 * Convert between vnode types and inode formats (since POSIX.1
 * defines mode word of stat structure in terms of inode formats).
 */
extern enum vtype	iftovt_tab[];
extern int		vttoif_tab[];
#define IFTOVT(mode)	(iftovt_tab[((mode) & S_IFMT) >> 12])
#define VTTOIF(indx)	(vttoif_tab[(int)(indx)])
#define MAKEIMODE(indx, mode)	(int)(VTTOIF(indx) | (mode))

/*
 * Flags to various vnode functions.
 */
#define	SKIPSYSTEM	0x0001		/* vflush: skip vnodes marked VSYSTEM */
#define	FORCECLOSE	0x0002		/* vflush: force file closeure */
#define	WRITECLOSE	0x0004		/* vflush: only close writeable files */
#define	DOCLOSE		0x0008		/* vclean: close active files */
#define	V_SAVE		0x0001		/* vinvalbuf: sync file first */
#define	V_SAVEMETA	0x0002		/* vinvalbuf: leave indirect blocks */
#define	REVOKEALL	0x0001		/* vop_revoke: revoke all aliases */

#ifdef DIAGNOSTIC
#define	HOLDRELE(vp)	holdrele(vp)
#define	VATTR_NULL(vap)	vattr_null(vap)
#define	VHOLD(vp)	vhold(vp)
#define	VREF(vp)	vref(vp)

void	holdrele __P((struct vnode *));
void	vattr_null __P((struct vattr *));
void	vhold __P((struct vnode *));
void	vref __P((struct vnode *));
#else
#define	VATTR_NULL(vap)	(*(vap) = va_null)	/* initialize a vattr */
#define	HOLDRELE(vp)	holdrele(vp)		/* decrease buf or page ref */
static __inline holdrele(vp)
	struct vnode *vp;
{
	simple_lock(&vp->v_interlock);
	vp->v_holdcnt--;
	simple_unlock(&vp->v_interlock);
}
#define	VHOLD(vp)	vhold(vp)		/* increase buf or page ref */
static __inline vhold(vp)
	struct vnode *vp;
{
	simple_lock(&vp->v_interlock);
	vp->v_holdcnt++;
	simple_unlock(&vp->v_interlock);
}
#define	VREF(vp)	vref(vp)		/* increase reference */
static __inline vref(vp)
	struct vnode *vp;
{
	simple_lock(&vp->v_interlock);
	vp->v_usecount++;
	simple_unlock(&vp->v_interlock);
}
#endif /* DIAGNOSTIC */

#define	NULLVP	((struct vnode *)NULL)

/*
 * Global vnode data.
 */
extern	struct vnode *rootvnode;	/* root (i.e. "/") vnode */
extern	int desiredvnodes;		/* number of vnodes desired */
extern	struct vattr va_null;		/* predefined null vattr structure */

/*
 * Macro/function to check for client cache inconsistency w.r.t. leasing.
 */
#define	LEASE_READ	0x1		/* Check lease for readers */
#define	LEASE_WRITE	0x2		/* Check lease for modifiers */

#endif /* KERNEL */


/*
 * Mods for exensibility.
 */

/*
 * Flags for vdesc_flags:
 */
#define VDESC_MAX_VPS		16
/* Low order 16 flag bits are reserved for willrele flags for vp arguments. */
#define VDESC_VP0_WILLRELE	0x0001
#define VDESC_VP1_WILLRELE	0x0002
#define VDESC_VP2_WILLRELE	0x0004
#define VDESC_VP3_WILLRELE	0x0008
#define VDESC_NOMAP_VPP		0x0100
#define VDESC_VPP_WILLRELE	0x0200

/*
 * VDESC_NO_OFFSET is used to identify the end of the offset list
 * and in places where no such field exists.
 */
#define VDESC_NO_OFFSET -1

/*
 * This structure describes the vnode operation taking place.
 */
/* 作用：vnode 操作描述符，用于分派和调试 */
struct vnodeop_desc {
	/* vdesc_offset：vdesc：对象内偏移 */
	int	vdesc_offset;		/* offset in vector--first for speed */
	/* vdesc_name：vdesc：名称字符串 */
	char    *vdesc_name;		/* a readable name for debugging */
	/* vdesc_flags：vdesc：标志位集合 */
	int	vdesc_flags;		/* VDESC_* flags */

	/*
	 * These ops are used by bypass routines to map and locate arguments.
	 * Creds and procs are not needed in bypass routines, but sometimes
	 * they are useful to (for example) transport layers.
	 * Nameidata is useful because it has a cred in it.
	 */
	/* vdesc_vp_offsets：vdesc：vnode 指针：offsets */
	int	*vdesc_vp_offsets;	/* list ended by VDESC_NO_OFFSET */
	/* vdesc_vpp_offset：vdesc：vpp：对象内偏移 */
	int	vdesc_vpp_offset;	/* return vpp location */
	/* vdesc_cred_offset：vdesc：cred：对象内偏移 */
	int	vdesc_cred_offset;	/* cred location, if any */
	/* vdesc_proc_offset：vdesc：进程指针：对象内偏移 */
	int	vdesc_proc_offset;	/* proc location, if any */
	/* vdesc_componentname_offset：vdesc：componentname：对象内偏移 */
	int	vdesc_componentname_offset; /* if any */
	/*
	 * Finally, we've got a list of private data (about each operation)
	 * for each transport layer.  (Support to manage this list is not
	 * yet part of BSD.)
	 */
	/* caddr_t/vdesc_transports：系统接口定义字段 caddr_t（类型 caddr_t）；系统接口定义字段 vdesc_transports（类型 caddr_t） */
	caddr_t	*vdesc_transports;
};

#ifdef KERNEL
/*
 * A list of all the operation descs.
 */
extern struct vnodeop_desc *vnodeop_descs[];

/*
 * Interlock for scanning list of vnodes attached to a mountpoint
 */
struct simplelock mntvnode_slock;

/*
 * This macro is very helpful in defining those offsets in the vdesc struct.
 *
 * This is stolen from X11R4.  I ingored all the fancy stuff for
 * Crays, so if you decide to port this to such a serious machine,
 * you might want to consult Intrisics.h's XtOffset{,Of,To}.
 */
#define VOPARG_OFFSET(p_type,field) \
        ((int) (((char *) (&(((p_type)NULL)->field))) - ((char *) NULL)))
#define VOPARG_OFFSETOF(s_type,field) \
	VOPARG_OFFSET(s_type*,field)
#define VOPARG_OFFSETTO(S_TYPE,S_OFFSET,STRUCT_P) \
	((S_TYPE)(((char*)(STRUCT_P))+(S_OFFSET)))


/*
 * This structure is used to configure the new vnodeops vector.
 */
/* 作用：vnode 操作向量中的单项（操作与实现函数） */
struct vnodeopv_entry_desc {
	/* vnodeop_desc/opve_op：系统接口定义字段 vnodeop_desc（类型 struct）；opve：操作码 */
	struct vnodeop_desc *opve_op;   /* which operation this is */
	/* opve_impl：函数指针：opve_impl（系统接口定义回调） */
	int (*opve_impl)();		/* code implementing this operation */
};
/* 作用：vnode 操作向量描述符 */
struct vnodeopv_desc {
			/* ptr to the ptr to the vector where op should go */
	/* opv_desc_vector_p：opv：desc：vector：指针 */
	int (***opv_desc_vector_p)();
	/* vnodeopv_entry_desc/opv_desc_ops：vnodeopv：链表条目：desc；系统接口定义字段 opv_desc_ops（类型 struct） */
	struct vnodeopv_entry_desc *opv_desc_ops;   /* null terminated list */
};

/*
 * A default routine which just returns an error.
 */
int vn_default_error __P((void));

/*
 * A generic structure.
 * This can be used by bypass routines to identify generic arguments.
 */
/* 作用：vnode 操作通用参数头 */
struct vop_generic_args {
	/* vnodeop_desc/a_desc：系统调用参数字段 vnodeop_desc（类型 struct）；a.out 头：desc */
	struct vnodeop_desc *a_desc;
	/* other random data follows, presumably */
};

/*
 * VOCALL calls an op given an ops vector.  We break it out because BSD's
 * vclean changes the ops vector and then wants to call ops with the old
 * vector.
 */
#define VOCALL(OPSV,OFF,AP) (( *((OPSV)[(OFF)])) (AP))

/*
 * This call works for vnodes in the kernel.
 */
#define VCALL(VP,OFF,AP) VOCALL((VP)->v_op,(OFF),(AP))
#define VDESC(OP) (& __CONCAT(OP,_desc))
#define VOFFSET(OP) (VDESC(OP)->vdesc_offset)

/*
 * Finally, include the default set of vnode operations.
 */
#include <vnode_if.h>

/*
 * Public vnode manipulation functions.
 */
struct file;
struct mount;
struct nameidata;
struct ostat;
struct process;
struct stat;
struct ucred;
struct uio;
struct vattr;
struct vnode;
struct vop_bwrite_args;

int 	bdevvp __P((dev_t dev, struct vnode **vpp));
void	cvtstat __P((struct stat *st, struct ostat *ost));
int 	getnewvnode __P((enum vtagtype tag,
	    struct mount *mp, int (**vops)(), struct vnode **vpp));
void	insmntque __P((struct vnode *vp, struct mount *mp));
void 	vattr_null __P((struct vattr *vap));
int 	vcount __P((struct vnode *vp));
int	vflush __P((struct mount *mp, struct vnode *skipvp, int flags));
int 	vget __P((struct vnode *vp, int lockflag, struct process *p));
void 	vgone __P((struct vnode *vp));
int	vinvalbuf __P((struct vnode *vp, int save, struct ucred *cred,
	    struct process *p, int slpflag, int slptimeo));
void	vprint __P((char *label, struct vnode *vp));
int	vrecycle __P((struct vnode *vp, struct simplelock *inter_lkp,
	    struct process *p));
int	vn_bwrite __P((struct vop_bwrite_args *ap));
int 	vn_close __P((struct vnode *vp,
	    int flags, struct ucred *cred, struct process *p));
int 	vn_closefile __P((struct file *fp, struct process *p));
int	vn_ioctl __P((struct file *fp, u_long com, caddr_t data,
	    struct process *p));
int	vn_lock __P((struct vnode *vp, int flags, struct process *p));
int 	vn_open __P((struct nameidata *ndp, int fmode, int cmode));
int 	vn_rdwr __P((enum uio_rw rw, struct vnode *vp, caddr_t base,
	    int len, off_t offset, enum uio_seg segflg, int ioflg,
	    struct ucred *cred, int *aresid, struct process *p));
int	vn_read __P((struct file *fp, struct uio *uio, struct ucred *cred));
int	vn_select __P((struct file *fp, int which, struct process *p));
int	vn_stat __P((struct vnode *vp, struct stat *sb, struct process *p));
int	vn_write __P((struct file *fp, struct uio *uio, struct ucred *cred));
int	vop_noislocked __P((struct vop_islocked_args *));
int	vop_nolock __P((struct vop_lock_args *));
int	vop_nounlock __P((struct vop_unlock_args *));
int	vop_revoke __P((struct vop_revoke_args *));
struct vnode *
	checkalias __P((struct vnode *vp, dev_t nvp_rdev, struct mount *mp));
void 	vput __P((struct vnode *vp));
void 	vref __P((struct vnode *vp));
void 	vrele __P((struct vnode *vp));
#endif /* KERNEL */
