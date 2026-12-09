/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifndef _SYS_NAMEI_H_
#define	_SYS_NAMEI_H_

#include <sys/queue.h>

/*
 * Encapsulation of namei parameters.
 */
/* 作用：路径名查找（namei）的参数与结果载体 */
struct nameidata {
	/*
	 * Arguments to namei/lookup.
	 */
	/* caddr_t/ni_dirp：系统接口定义字段 caddr_t（类型 caddr_t）；系统接口定义字段 ni_dirp（类型 caddr_t） */
	caddr_t	ni_dirp;		/* pathname pointer */
	/* uio_seg/ni_segflg：系统接口定义字段 uio_seg（类型 enum）；系统接口定义字段 ni_segflg（类型 enum） */
	enum	uio_seg ni_segflg;	/* location of pathname */
     /* u_long	ni_nameiop;		   namei operation */
     /* u_long	ni_flags;		   flags to namei */
     /* struct	process *ni_proc;		   process requesting lookup */
	/*
	 * Arguments to lookup.
	 */
     /* struct	ucred *ni_cred;		   credentials */
	/* vnode/ni_startdir：系统接口定义字段 vnode（类型 struct）；系统接口定义字段 ni_startdir（类型 struct） */
	struct	vnode *ni_startdir;	/* starting directory */
	/* vnode/ni_rootdir：系统接口定义字段 vnode（类型 struct）；系统接口定义字段 ni_rootdir（类型 struct） */
	struct	vnode *ni_rootdir;	/* logical root directory */
	/*
	 * Results: returned from/manipulated by lookup
	 */
	/* vnode/ni_vp：系统接口定义字段 vnode（类型 struct）；ni：vnode 指针 */
	struct	vnode *ni_vp;		/* vnode of result */
	/* vnode/ni_dvp：系统接口定义字段 vnode（类型 struct）；系统接口定义字段 ni_dvp（类型 struct） */
	struct	vnode *ni_dvp;		/* vnode of intermediate directory */
	/*
	 * Shared between namei and lookup/commit routines.
	 */
	/* ni_pathlen：系统接口定义字段 ni_pathlen（类型 long） */
	long	ni_pathlen;		/* remaining chars in path */
	/* ni_next：ni：指向下一个节点 */
	char	*ni_next;		/* next location in pathname */
	/* u_long/ni_loopcnt：u：超长名称计数；系统接口定义字段 ni_loopcnt（类型 u_long） */
	u_long	ni_loopcnt;		/* count of symlinks encountered */
	/*
	 * Lookup parameters: this structure describes the subset of
	 * information from the nameidata structure that is passed
	 * through the VOP interface.
	 */
	/* 作用：路径分量查找参数 */
	struct componentname {
		/*
		 * Arguments to lookup.
		 */
		/* u_long/cn_nameiop：u：超长名称计数；控制台：nameiop */
		u_long	cn_nameiop;	/* namei operation */
		/* u_long/cn_flags：u：超长名称计数；控制台：标志位集合 */
		u_long	cn_flags;	/* flags to namei */
		/* process/cn_proc：系统接口定义字段 process（类型 struct）；控制台：进程指针 */
		struct	process *cn_proc;	/* process requesting lookup */
		/* ucred/cn_cred：系统接口定义字段 ucred（类型 struct）；控制台：cred */
		struct	ucred *cn_cred;	/* credentials */
		/*
		 * Shared between lookup and commit routines.
		 */
		/* cn_pnbuf：控制台：pnbuf */
		char	*cn_pnbuf;	/* pathname buffer */
		/* cn_nameptr：控制台：nameptr */
		char	*cn_nameptr;	/* pointer to looked up name */
		/* cn_namelen：控制台：名称长度 */
		long	cn_namelen;	/* length of looked up component */
		/* u_long/cn_hash：u：超长名称计数；控制台：hash */
		u_long	cn_hash;	/* hash value of looked up name */
		/* cn_consume：控制台：consume */
		long	cn_consume;	/* chars to consume in lookup() */
	} ni_cnd;
};

#ifdef KERNEL
/*
 * namei operations
 */
#define	LOOKUP		0	/* perform name lookup only */
#define	CREATE		1	/* setup for file creation */
#define	DELETE		2	/* setup for file deletion */
#define	RENAME		3	/* setup for file renaming */
#define	OPMASK		3	/* mask for operation */
/*
 * namei operational modifier flags, stored in ni_cnd.flags
 */
#define	LOCKLEAF	0x0004	/* lock inode on return */
#define	LOCKPARENT	0x0008	/* want parent vnode returned locked */
#define	WANTPARENT	0x0010	/* want parent vnode returned unlocked */
#define	NOCACHE		0x0020	/* name must not be left in cache */
#define	FOLLOW		0x0040	/* follow symbolic links */
#define	NOFOLLOW	0x0000	/* do not follow symbolic links (pseudo) */
#define	MODMASK		0x00fc	/* mask of operational modifiers */
/*
 * Namei parameter descriptors.
 *
 * SAVENAME may be set by either the callers of namei or by VOP_LOOKUP.
 * If the caller of namei sets the flag (for example execve wants to
 * know the name of the program that is being executed), then it must
 * free the buffer. If VOP_LOOKUP sets the flag, then the buffer must
 * be freed by either the commit routine or the VOP_ABORT routine.
 * SAVESTART is set only by the callers of namei. It implies SAVENAME
 * plus the addition of saving the parent directory that contains the
 * name in ni_startdir. It allows repeated calls to lookup for the
 * name being sought. The caller is responsible for releasing the
 * buffer and for vrele'ing ni_startdir.
 */
#define	NOCROSSMOUNT	0x00100	/* do not cross mount points */
#define	RDONLY		0x00200	/* lookup with read-only semantics */
#define	HASBUF		0x00400	/* has allocated pathname buffer */
#define	SAVENAME	0x00800	/* save pathanme buffer */
#define	SAVESTART	0x01000	/* save starting directory */
#define ISDOTDOT	0x02000	/* current component name is .. */
#define MAKEENTRY	0x04000	/* entry is to be added to name cache */
#define ISLASTCN	0x08000	/* this is last component of pathname */
#define ISSYMLINK	0x10000	/* symlink needs interpretation */
#define	ISWHITEOUT	0x20000	/* found whiteout */
#define	DOWHITEOUT	0x40000	/* do whiteouts */
#define PARAMASK	0xfff00	/* mask of parameter descriptors */
/*
 * Initialization of an nameidata structure.
 */
#define NDINIT(ndp, op, flags, segflg, namep, p) { \
	(ndp)->ni_cnd.cn_nameiop = op; \
	(ndp)->ni_cnd.cn_flags = flags; \
	(ndp)->ni_segflg = segflg; \
	(ndp)->ni_dirp = namep; \
	(ndp)->ni_cnd.cn_proc = p; \
}
#endif

/*
 * This structure describes the elements in the cache of recent
 * names looked up by namei. NCHNAMLEN is sized to make structure
 * size a power of two to optimize malloc's. Minimum reasonable
 * size is 15.
 */

#define	NCHNAMLEN	31	/* maximum name segment length we bother with */

/* 作用：目录项名称缓存条目 */
struct	namecache {
	/* LIST_ENTRY/namecache/nc_hash：系统接口定义字段 LIST_ENTRY（类型 LIST_ENTRY(namecache)）；系统接口定义字段 namecache（类型 LIST_ENTRY(namecache)）；系统接口定义字段 nc_hash（类型 LIST_ENTRY(namecache)） */
	LIST_ENTRY(namecache) nc_hash;	/* hash chain */
	/* TAILQ_ENTRY/namecache/nc_lru：系统接口定义字段 TAILQ_ENTRY（类型 TAILQ_ENTRY(namecache)）；系统接口定义字段 namecache（类型 TAILQ_ENTRY(namecache)）；系统接口定义字段 nc_lru（类型 TAILQ_ENTRY(namecache)） */
	TAILQ_ENTRY(namecache) nc_lru;	/* LRU chain */
	/* vnode/nc_dvp：系统接口定义字段 vnode（类型 struct）；系统接口定义字段 nc_dvp（类型 struct） */
	struct	vnode *nc_dvp;		/* vnode of parent of name */
	/* u_long/nc_dvpid：u：超长名称计数；系统接口定义字段 nc_dvpid（类型 u_long） */
	u_long	nc_dvpid;		/* capability number of nc_dvp */
	/* vnode/nc_vp：系统接口定义字段 vnode（类型 struct）；nc：vnode 指针 */
	struct	vnode *nc_vp;		/* vnode the name refers to */
	/* u_long/nc_vpid：u：超长名称计数；系统接口定义字段 nc_vpid（类型 u_long） */
	u_long	nc_vpid;		/* capability number of nc_vp */
	/* nc_nlen：nc：名称长度 */
	char	nc_nlen;		/* length of name */
	/* nc_name/NCHNAMLEN：nc：名称字符串；系统接口定义字段 NCHNAMLEN（类型 char） */
	char	nc_name[NCHNAMLEN];	/* segment name */
};

#ifdef KERNEL
u_long	nextvnodeid;
int	namei __P((struct nameidata *ndp));
int	lookup __P((struct nameidata *ndp));
int	relookup __P((struct vnode *dvp, struct vnode **vpp,
	    struct componentname *cnp));
#endif

/*
 * Stats on usefulness of namei caches.
 */
/* 作用：目录项名称缓存的命中/失效统计计数器 */
struct	nchstats {
	/* ncs_goodhits：名称缓存统计：有效命中数 */
	long	ncs_goodhits;		/* hits that we can really use */
	/* ncs_neghits：名称缓存统计：负缓存命中数 */
	long	ncs_neghits;		/* negative hits that we can use */
	/* ncs_badhits：名称缓存统计：失效命中数 */
	long	ncs_badhits;		/* hits we must drop */
	/* ncs_falsehits：名称缓存统计：误命中数 */
	long	ncs_falsehits;		/* hits with id mismatch */
	/* ncs_miss：名称缓存统计：未命中数 */
	long	ncs_miss;		/* misses */
	/* ncs_long：名称缓存统计：超长名称计数 */
	long	ncs_long;		/* long names that ignore cache */
	/* ncs_pass2：名称缓存统计：pass2 */
	long	ncs_pass2;		/* names found with passes == 2 */
	/* ncs_2passes：名称缓存统计：2passes */
	long	ncs_2passes;		/* number of times we attempt it */
};
#endif /* !_SYS_NAMEI_H_ */
