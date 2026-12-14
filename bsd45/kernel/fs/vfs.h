/*
 * vfs.h - a small vnode/VFS layer.
 *
 * Everything that used to be special-cased in the syscall switch (ramfs,
 * ISO9660, tmpfs) now goes through a vnode with an ops vector, so the
 * syscall code no longer knows which file system it is talking to.
 */
#ifndef _VFS_H_
#define _VFS_H_

#include "lib/kstr.h"

#define	VREG	1
#define	VDIR	2

struct vnode;

/* 作用：vnode 操作函数表 */
struct vnodeops {
	/* lookup：函数指针：lookup（文件系统回调） */
	int	(*lookup)(struct vnode *dv, const char *name,
		    struct vnode **vpp);
	/* getattr：函数指针：getattr（文件系统回调） */
	int	(*getattr)(struct vnode *vp, unsigned *mode, unsigned *size);
	/* read：函数指针：读（文件系统回调） */
	int	(*read)(struct vnode *vp, unsigned off, void *buf,
		    unsigned len);
	/* write：函数指针：写（文件系统回调） */
	int	(*write)(struct vnode *vp, unsigned off, const void *buf,
		    unsigned len);
	/* readdir：函数指针：readdir（文件系统回调） */
	int	(*readdir)(struct vnode *vp, unsigned *cookie, char *name,
		    int *isdir);
	/* create：函数指针：create（文件系统回调） */
	int	(*create)(struct vnode *dv, const char *name,
		    struct vnode **vpp);
	/* remove：函数指针：remove（文件系统回调） */
	int	(*remove)(struct vnode *dv, const char *name);
	/* mkdir：函数指针：mkdir（文件系统回调） */
	int	(*mkdir)(struct vnode *dv, const char *name);
	/* rmdir：函数指针：rmdir（文件系统回调） */
	int	(*rmdir)(struct vnode *dv, const char *name);
	/* truncate：函数指针：truncate（文件系统回调） */
	int	(*truncate)(struct vnode *vp);
	/* rename：函数指针：rename（文件系统回调） */
	int	(*rename)(struct vnode *dv, const char *old,
		    const char *new);
	/*
	 * S17: uncached read, used by the page cache to fill a page.  The
	 * backend must go straight to its storage; read() itself is layered
	 * on top of the page cache and must not call this directly.
	 */
	/* readraw：函数指针：readraw（文件系统回调） */
	int	(*readraw)(struct vnode *vp, unsigned off, void *buf,
		    unsigned len);
	/*
	 * Optional: called from vn_free_locked() just before this vnode slot
	 * is recycled.  A backend that pins a resource to the vnode (tmpfs
	 * pins its table slot so unlink/create cannot reuse it under an open
	 * descriptor) drops that pin here.  vfs_lock is held.
	 * 可选：vn_free_locked() 回收本 vnode 槽之前调用。把资源钉在 vnode 上的
	 * 后端（tmpfs 钉住节点槽，避免 unlink/create 在已打开的描述符下复用槽）
	 * 在这里解钉。调用时持有 vfs_lock。
	 */
	/* reclaim：函数指针：reclaim（文件系统回调） */
	void	(*reclaim)(struct vnode *vp);
};

/* 作用：虚拟文件系统节点，代表一个打开的文件或目录对象 */
struct vnode {
	/* ref：引用计数 */
	int			ref;
	/* type：类型 */
	int			type;		/* VREG or VDIR */
	/* vnodeops/ops：文件系统字段 vnodeops（类型 struct）；文件系统字段 ops（类型 struct） */
	struct vnodeops		*ops;
	/* lba：文件系统字段 lba（类型 unsigned） */
	unsigned		lba;		/* ISO: start sector */
	/* size：对象/缓冲区大小 */
	unsigned		size;		/* ISO: byte size */
	/* node：文件系统字段 node（类型 int） */
	int			node;		/* tmpfs: table slot */
	/*
	 * S17: unique id for the name cache and the page cache.  A vnode slot
	 * is recycled from a LIFO pool, so pointer identity is not stable;
	 * caches key on v_id and vn_put() clears it on free.
	 */
	/* v_id：vnode：标识符 */
	unsigned		v_id;
	/*
	 * S17: stable page-cache key for read-only backends.  ISO9660 files
	 * are immutable and are identified by LBA, so their pages survive a
	 * close/reopen; 0 means "key on v_id" (tmpfs, which is mutable).
	 */
	/* v_key：vnode：key */
	unsigned		v_key;
};

extern struct vnode *rootvnode;

/* ---------------------------------------------------------------- VFS I/O
 *
 * os.md mechanism 5: sync and async I/O share one VFS interface.  A kiocb
 * carries the vnode, offset, buffer and a completion callback.  Sync calls
 * execute in the caller; async calls return -EIOCBQUEUED and must call
 * ki_complete exactly once.
 * os.md 机制 5：同步/异步 I/O 共用一套 VFS 接口。kiocb 携带 vnode、偏移、
 * 缓冲区和完成回调；同步调用在调用者上下文执行，异步调用返回
 * -EIOCBQUEUED，并且 ki_complete 必须恰好调用一次。
 */
#define	KI_READ		1
#define	KI_WRITE	2
#define	KI_SYNC		0
#define	KI_ASYNC	1
#define	KI_FREE		0
#define	KI_QUEUED	1
#define	KI_ACTIVE	2
#define	KI_DONE		3
#define	EIOCBQUEUED	(-85)

/* 作用：内核I/O控制块，描述一次异步读写请求 */
struct kiocb {
	/* vnode/ki_vp：文件系统字段 vnode（类型 struct）；ki：vnode 指针 */
	struct vnode	*ki_vp;
	/* ki_op：ki：操作码 */
	int		 ki_op;		/* KI_READ / KI_WRITE */
	/* ki_flags：ki：标志位集合 */
	int		 ki_flags;	/* KI_SYNC / KI_ASYNC */
	/* ki_off：ki：偏移量 */
	unsigned	 ki_off;
	/* ki_buf：ki：数据缓冲区 */
	void		*ki_buf;	/* kernel buffer */
	/* ki_len：ki：数据长度（字节） */
	unsigned	 ki_len;
	/* ki_result：ki：结果 */
	int		 ki_result;
	/* ki_state：ki：状态 */
	int		 ki_state;
	/* ki_complete：函数指针：ki_complete（文件系统回调） */
	void		(*ki_complete)(struct kiocb *, int);
	/* ki_private：ki：私有数据指针 */
	void		*ki_private;
	/* kiocb/ki_next：文件系统字段 kiocb（类型 struct）；ki：指向下一个节点 */
	struct kiocb	*ki_next;
};

/* Synchronous VFS interface: executes in the caller, returns bytes/-errno. */
int	vfs_read_sync(struct vnode *vp, unsigned off, void *buf, unsigned len);
int	vfs_write_sync(struct vnode *vp, unsigned off, const void *buf,
	    unsigned len);
/* Asynchronous VFS interface: queues the kiocb, returns -EIOCBQUEUED. */
int	vfs_read_async(struct kiocb *ki);
int	vfs_write_async(struct kiocb *ki);
/* Queue an async request; returns -EIOCBQUEUED. */
int	vfs_submit_async(struct kiocb *ki);
void	vfs_aio_init(void);
void	vfs_aio_stats(unsigned *queued, unsigned *done, unsigned *pending);
int	vfs_aio_selftest(void);

/*
 * VFS core services available to backends (S100.2a): a backend may allocate
 * a vnode for a lookup result, but must not reach into the pool itself.
 */
struct vnode *vn_alloc(void);
void	vn_ref(struct vnode *vp);

/*
 * P2: the name cache has to bump a reference while holding its own lock,
 * because it validates vp->v_id against the cache entry and the slot must
 * not be recycled in between.  vn_free() purges the name cache from inside
 * the pool lock, so the fixed order is vfs_lock -> nc_lock: the cache takes
 * the pool lock first and then calls the _locked form.
 */
/* 中文：名字缓存需在自己的锁内递增引用，因为要用 vp->v_id
 * 与表项比对，中间不能让槽被回收；vn_free() 在池锁内清理名字缓存，故锁序固定为 vfs_lock ->
 * nc_lock。
 */
void	vfs_pool_lock(void);
void	vfs_pool_unlock(void);
void	vn_ref_locked(struct vnode *vp);

/*
 * Backends (S100.2a: tmpfs lives in tmpfs.c behind these, so vfs.c stays a
 * forwarding layer and the microkernel variant can replace the backend with
 * an IPC client without touching namei()/the mount table).
 */
void	tmpfs_init(void);
struct vnode *tmpfs_root(void);
int	tmpfs_is_root(struct vnode *vp);
int	tmpfs_is_vnode(struct vnode *vp);

/*
 * Root filesystem source (S-install): the ISO live CD mounts the ISO9660
 * root; a machine booted from the installed virtual disk mounts the FFS
 * root.  glue.c sets this before vfs_init().
 */
#define	VFS_ROOT_ISO	0
#define	VFS_ROOT_FFS	1
#define	VFS_ROOT_TMPFS	2
#define	VFS_ROOT_JLFS	3

/*
 * One path component, NUL included.  The name cache and the per-component
 * buffers in vfs_namei()/vfs_lookup_parent() used 48 bytes, which is enough
 * for 8.3 DOS names and for the kernel sources, but SSCLI 2.0 ships file
 * names up to 52 characters ("codeparameterdeclarationexpressioncollection.cs"),
 * so those files simply could not be opened.  Total path length is still
 * bounded by the 256-byte kstr buffer, and no filesystem limit shrinks:
 * JLFS/FFS store d_namlen as u16, ISO9660 level 1 only ever yields 8.3.
 */
/* 中文：单个路径组件（含 NUL）。名字缓存与 vfs_namei()/vfs_lookup_parent() 的每段缓冲
 * 原为 48 字节，够 8.3 短名与内核源码，但 SSCLI 2.0 有 52 字符的文件名，那些文件根本
 * 打不开。整条路径长度仍受 256 字节 kstr 缓冲约束，文件系统侧不受影响：JLFS/FFS 的
 * d_namlen 是 u16，ISO9660 level 1 只可能给出 8.3 名。 */
#define	VFS_NAMELEN	96
void	vfs_set_root_source(int);
int	vfs_root_source(void);

void	vfs_init(void);
int	vfs_namei(const char *path, struct vnode **vpp);
/*
 * §7.2.1 item 7: non-zero when this boot's root backend can be walked with
 * the BKL released (ISO9660, tmpfs).  open(2) uses it as the gate; JLFS/FFS
 * have no node lock yet and stay inside the BKL.
 */
/* 中文：§7.2.1 第 7 条：本次启动的根后端能否在不持 BKL 的情况下遍历（ISO9660、tmpfs）。open(2)
 * 用它作门控；JLFS/FFS 还没有节点锁，仍留在 BKL 内。
 */
int	vfs_namei_bklfree(void);
/*
 * S29: kstr path entry points.  The A callers above stay for the historical
 * syscall ABI; the W syscall path and future file-system code use these so
 * path traversal is expressed in the kernel's native string type.
 */
int	vfs_namei_k(const struct kstr *path, struct vnode **vpp);
int	vfs_create_k(const struct kstr *path, int isdir, struct vnode **vpp);
int	vfs_remove_k(const struct kstr *path, int isdir);
int	vfs_lookup_parent(const char *path, struct vnode **dvp, char *name);
int	vfs_create(const char *path, int isdir, struct vnode **vpp);
int	vfs_remove(const char *path, int isdir);
int	vfs_mount_list(char *buf, unsigned len);
int	vfs_absolutize(const char *cwd, const char *in, char *out,
	    unsigned outlen);
int	vfs_rename(const char *oldpath, const char *newpath);
void	vn_put(struct vnode *vp);
unsigned vn_newid(void);
void	vfs_stats(unsigned *vtotal, unsigned *vused, unsigned *vfree,
	    unsigned *pnalloc, unsigned *pnfree, unsigned *pninuse);

/* ---------------------------------------------------------------- S17 caches */

/*
 * Buffer cache (vfs_bio.c): 2048-byte blocks, hash + LRU, hit/miss
 * accounting.  The only block device today is the ATAPI CD, write returns
 * EROFS; bdwrite/bwrite stay here so an ATA disk can plug in unchanged.
 */
struct buf;

#define	BDEV_CD		0
#define	BDEV_WD		1		/* ATA hard disk (the VMware virtual disk) */

void	bio_init(void);
struct buf *bread(unsigned dev, unsigned blkno);
void	breada(unsigned dev, unsigned blkno, unsigned n);
void	brelse(struct buf *bp);
int	bwrite(struct buf *bp);
void	bdwrite(struct buf *bp);
unsigned char *buf_data(struct buf *bp);
void	bio_stats(unsigned *total, unsigned *used, unsigned *hits,
	    unsigned *misses, unsigned *reads, unsigned *readahead,
	    unsigned *dirty);

/* Name cache (vfs_cache.c). */
void	namecache_init(void);
struct vnode *namecache_lookup(struct vnode *dv, const char *name);
/*
 * Three-state lookup in one critical section: returns the referenced vnode,
 * or 0 with *negp set to 1 when a negative entry says the name is absent,
 * or 0 with *negp 0 when nothing is known.  Answering both zero cases under
 * the same lock is what keeps namei() from racing a concurrent create.
 */
/* 中文：同一临界区内的三态查询：返回已加引用的 vnode；返回 0 且 *negp=1
 * 表示负表项已确认该名字不存在；返回 0 且 *negp=0
 * 表示无任何信息。两种"零结果"在同一把锁内区分，namei() 才不会与并发 create 竞态。
 */
struct vnode *namecache_lookup_ex(struct vnode *dv, const char *name,
	    int *negp);
void	namecache_enter_negative(struct vnode *dv, const char *name);
/*
 * Find-or-insert in one critical section, so only one vnode can own a
 * (directory, name) pair.  Returns a referenced vnode; when that is not vp
 * the caller must vn_put(vp).  This is what lets namei() run without the
 * BKL: publishing the lookup result and taking the reference are one step.
 */
/* 中文：同一临界区内"查到就复用、查不到就插入"，使一个 (目录, 名字) 只可能对应一个
 * vnode。返回已加引用的 vnode；不等于 vp 时调用者须 vn_put(vp)。namei 能摘掉 BKL
 * 靠的就是"发布结果 + 取引用"是同一个动作。
 */
struct vnode *namecache_enter_unique(struct vnode *dv, const char *name,
	    struct vnode *vp);
void	namecache_purge(struct vnode *dv, const char *name);
void	namecache_purge_vp(struct vnode *vp);
void	namecache_stats(unsigned *total, unsigned *used, unsigned *hits,
	    unsigned *misses);

/* File page cache (pagecache.c), the vnode_pager of this port. */
void	pagecache_init(void);
unsigned pagecache_key(struct vnode *vp);
int	pagecache_read(struct vnode *vp, unsigned off, void *buf,
	    unsigned len);
unsigned pagecache_get(struct vnode *vp, unsigned pindex,
	    unsigned char **vap);
unsigned pagecache_unref(struct vnode *vp, unsigned pindex);
unsigned pagecache_unref_key(unsigned key, unsigned pindex);
void	pagecache_purge_vp(struct vnode *vp);
void	pagecache_stats(unsigned *total, unsigned *used, unsigned *hits,
	    unsigned *misses, unsigned *fills, unsigned *evicts);

/* Render the whole cache state for /dev/vmstat. */
int	vfs_cache_report(char *buf, unsigned len);

/* Kernel primitives the backends use (KP-3 in docs/kernel-boundary.md). */
unsigned vfs_page_alloc(void);
void	vfs_page_free(unsigned pa);
void	vfs_page_unmap(unsigned va);
void	vfs_page_stats(unsigned *nalloc, unsigned *nfreed, unsigned *ninuse);

#endif
