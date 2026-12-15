/*
 * vfs_lookup.c - split out of kernel/sys/usermode.c (S534).
 * 由 usermode.c 按 4.5BSD 模块拆分，逻辑与拆分前逐行等价。
 */
#include <sys/um_private.h>

/* static forward declarations (same file only) */
static struct file * fs_lookup(const char *name);
static int isofile_exists(const char *path);


struct file ramfs[] = {
	{ "/sbin/init",	init_elf,	&init_elf_len },
	{ "/hello",	hello_elf,	&hello_elf_len },
	{ "/etc/profile", 0, 0 },
	{ 0, 0, 0 }
};


/* 中文：在只读 ramfs 表中按名字查找文件，找到返回 struct file 指针，否则 0 */
/* EN: Look up a file by name in the read-only ramfs table, returning its struct file pointer
 * or 0
 */
static struct file *
fs_lookup(const char *name)
{
	struct file *f;

	for (f = ramfs; f->f_name; f++)
		if (!strcmp(f->f_name, name) && f->f_data != 0)
			return (f);
	return (0);
}


/* 中文：判断 ISO9660 上是否存在给定路径的文件：已挂载且 iso_lookup 成功返回 1 */
/* EN: Check whether a path exists on the ISO9660 image: returns 1 if mounted and iso_lookup
 * succeeds
 */
static int
isofile_exists(const char *path)
{
	unsigned lba, size;

	return (iso_mounted() && iso_lookup(path, &lba, &size) == 0);
}


/*
 * §7.2.1 item 7: resolve the path for open(2), with the BKL released when the
 * root backend can be walked concurrently (vfs_namei_bklfree()).
 *
 * This is the last blocking hole in the syscall: a cold path walk reads
 * directory sectors from the ATAPI CD, which takes milliseconds, and it used
 * to hold the BKL for all of them.  Everything the walk touches is locked on
 * its own now -- vnode pool (vfs_lock), name cache (vfs_lock -> nc_lock),
 * buffer cache (bio_lock), tmpfs nodes (tmpfs_lock) -- and vfs_namei() holds
 * a reference on every directory it descends into, so no vnode can be freed
 * under it.  Nothing here needs the process descriptor table, so the BKL is
 * reacquired before returning: the fd slot claim below still runs inside it.
 */
/* 中文：§7.2.1 第 7 条：open(2) 的路径解析，根后端能并发遍历时（vfs_namei_bklfree()）
 * 不持 BKL。这是系统调用里最后一个会长时间阻塞的地方：冷路径要在 ATAPI 光盘上读目录
 * 扇区，耗时毫秒级，过去整段时间都占着 BKL。现在它触及的结构各自有锁——vnode 池
 * vfs_lock、名字缓存 vfs_lock -> nc_lock、缓冲缓存 bio_lock、tmpfs 节点 tmpfs_lock——
 * 且 vfs_namei() 对每一级目录都持有引用，没有 vnode 会在它下面被释放。这里不需要进程
 * 描述符表，所以返回前重新取回 BKL：下面的 fd 槽认领仍在 BKL 内。
 */
int
open_resolve(const char *path, int flags, struct vnode **vpp)
{
	struct vnode *vp = 0;
	int rv, nobkl = vfs_namei_bklfree();
	/*
	 * S452: only drop and re-take what we actually hold.  open(2) is on the
	 * BKL-free path now, so this function can be entered with the BKL never
	 * taken; `smp_bkl_enter()' would then acquire it and nobody would
	 * release - the machine would wedge on the first open.  drop() is
	 * already a no-op when not held, enter() is not.
	 * 中文：只放掉、再取回"确实持有的"那把锁。open(2) 现在走免 BKL 通路，
	 * 本函数可能在从未取过 BKL 的情况下被调用；此时 `smp_bkl_enter()' 会把锁
	 * 取走而没人释放——第一次 open 就会把机器挂死。drop() 在未持有时本来
	 * 就是空操作，enter() 不是。
	 */
	int held = smp_bkl_held();
	int took = 0;

	/*
	 * open(2) is dispatched on the BKL-free path, so `held' can be 0 here.
	 * On a backend with its own locking (ISO9660/tmpfs) the walk runs
	 * unlocked (nobkl).  On JLFS/FFS it must run inside the BKL even when
	 * the caller came in without it: otherwise parallel opens corrupt the
	 * backend's static buffers and see ENOENT for files that exist.  Take
	 * the BKL for the walk and drop it again before returning to the
	 * bkl-free dispatcher (which will not call smp_bkl_exit()).
	 */
	if (!nobkl && !held) {
		smp_bkl_enter();
		took = 1;
	} else if (nobkl && held) {
		smp_bkl_drop();
	}
	rv = vfs_namei(path, &vp);
	if (rv < 0 && (flags & O_CREAT))
		rv = vfs_create(path, 0, &vp);
	if (took)
		smp_bkl_drop();
	else if (nobkl && held)
		smp_bkl_enter();
	if (rv < 0)
		return (rv);
	*vpp = vp;
	return (0);
}
