/*
 * vfs_fd.c - split out of kernel/sys/usermode.c (S534).
 * 由 usermode.c 按 4.5BSD 模块拆分，逻辑与拆分前逐行等价。
 */
#include <net_hooks.h>
#include <sys/um_private.h>

/* static forward declarations (same file only) */
static int fd_alloc_dir(unsigned lba, unsigned size);

unsigned umask_val = 022;


/*
 * P2/§7.2: file descriptor table lock.
 *
 * The fd table lives in struct process (uk_fds[NFD]) and is shared by every
 * thread of that process, so pthreads can open/close/read the same table on
 * different CPUs once the BKL stops covering the whole syscall.  One global
 * lock is enough for this port (16 fds per process, NPROC processes).
 *
 * Rules:
 *   - it is a leaf lock: only fd-array scans, validations and offset
 *     updates happen inside it, never a backend call;
 *   - taking a vnode reference inside it is allowed and is the documented
 *     order fd_lock -> vfs_lock; nothing takes fd_lock while holding
 *     vfs_lock, pipe_lock or the BKL-internal locks;
 *   - §7.2.1 item 7: *every* slot claim and every reference bump that
 *     copies one descriptor into another happens under it.  close(2) hands
 *     its slot back with the BKL dropped (§6.2.16), so the BKL no longer
 *     serialises the table: a plain scan-then-fill in open()/dup() could
 *     race with it and end up pinning a vnode that close() had already
 *     released;
 *   - the read(2) path below is the first user of it, together with the
 *     first BKL-dropped syscall path.
 */
/* 中文：P2 fd 表锁：fd 表在 struct process 内、由同进程所有线程共享；BKL
 * 一旦不再覆盖整条系统调用，pthread 就会在不同核上并发读写它。规则：只做 fd
 * 数组扫描/校验/偏移更新，绝不跨后端调用；锁内可递增 vnode 引用，锁序 fd_lock ->
 * vfs_lock，反向不存在。§7.2.1 第 7
 * 条起，所有槽位认领与"把一个描述符拷成另一个"时的引用递增都必须在本锁内：close(2)
 * 交还槽位时已不持 BKL（§6.2.16），只靠 BKL 不再能串行化这张表。
 */

/*
 * S439: one lock per process slot, not one for the kernel.
 *
 * The table itself is per-process (`uk_fds[]` in struct process); a single
 * global lock made every fd operation on every CPU queue behind every other
 * one - `fdbench 8 20000` spent most of its BKL-free read/lseek/close time
 * here.  Nothing in the fd table is shared between processes, so the lock
 * lives beside the table, indexed by slot.
 *
 * The locks live in their own array rather than in struct process because
 * the process table is allocated as one block at KVA_PROC_TABLE (sized by the
 * loader's low-memory ceiling); growing every slot by a cache line would
 * move that block's size, and the array costs the same memory in .bss
 * without touching a structure that assembly and the loader both look at.
 * 中文：每个进程槽一把锁，而不是全内核一把。fd 表本来就在 struct process 里，
 * 全局锁会让所有核上的所有 fd 操作互相排队——`fdbench 8 20000` 里 BKL 外的
 * read/lseek/close 大部分时间就耗在这把锁上。进程之间不共享 fd 表，所以锁跟着
 * 表走、按槽下标取。锁单独放一个数组而不是塞进 struct process：进程表是按
 * 加载器低端内存上限一次性分配在 KVA_PROC_TABLE 的整块内存，给每个槽加一条
 * cache line 会改变这块内存的大小；放 .bss 花同样的内存，却不动汇编和加载器
 * 都要看的那个结构。
 */
struct qspinlock fd_tab_locks[NPROC];


/* EN: The fd-table lock of process p (slot 0 when p is not from procs[]). */
/* 中文：进程 p 的 fd 表锁（p 不属于 procs[] 时退回 0 号槽）。 */
struct qspinlock *
fd_lock_of(struct process *p)
{
	int i;

	i = (p != 0) ? (int)(p - procs) : 0;
	if (i < 0 || i >= NPROC)
		i = 0;
	return (&fd_tab_locks[i]);
}

/*
 * The shard locks live in a fixed kernel VA window, NOT in .bss.  A
 * struct qspinlock is one cache line (64 B) by design, so NPROC*8 = 8192 of
 * them is 512 KB: in .bss that pushed _end from 0xFE1F1000 to 0xFE271000,
 * which moved atdevbase (the device window base tracks the image end) up and
 * made the 1 MB device window overlap the 0xFE300000 scratch window - the
 * new S462 boot guard caught it as a panic.  kern_table_alloc() maps these at
 * KVA_FD_SLOT instead (the 16 MB gap between the 16 MB kernel-stack window at
 * KVA_KSTACK and the kernel image), exactly like procs[] and
 * the TCB pool, so the image stays small and atdevbase stays low.
 * 中文：槽锁放在固定内核 VA 窗口，**不进 .bss**。qspinlock 按设计占一整条
 * 缓存行（64B），NPROC*8=8192 把就是 512KB：放 .bss 会把 _end 从 0xFE1F1000
 * 顶到 0xFE271000，进而把 atdevbase（设备窗口基址随镜像末尾走）抬高、让 1MB
 * 设备窗口压到 0xFE300000 的 scratch 上——新加的 S462 启动护栏当场 panic。
 * 改为用 kern_table_alloc() 映射到 KVA_FD_SLOT（KVA_KSTACK 的 16MB 内核栈窗口
 * 与内核镜像之间的空闲处），与 procs[]/TCB 池同法，镜像不变大，
 * atdevbase 也就留在低位。S524 地址常量移入 <machine/kva.h>。
 */
struct qspinlock *fd_slot_locks;


struct qspinlock *
fd_slot_lock(struct process *p, int fd)
{
	int i;

	i = (p != 0) ? (int)(p - procs) : 0;
	if (i < 0 || i >= NPROC)
		i = 0;
	if (fd < 0 || fd >= NFD)
		fd = 0;
	return (&fd_slot_locks[i * FD_SLOT_LANES + (fd & (FD_SLOT_LANES - 1))]);
}


/* 中文：为 ramfs 文件 f 在当前进程分配一个 FD_FILE 描述符并初始化其数据/长度/偏移，返回 fd 号或 -1 */
/* EN: Allocate an FD_FILE descriptor for ramfs file f in the current process and init its
 * data/len/offset, returning the fd or -1
 */
int
fd_alloc(struct file *f)
{
	int i;

	/*
	 * §7.2.1 item 7: the slot scan claims are serialised by fd_lock.
	 * close(2) releases slots with the BKL dropped (§6.2.16), so the BKL
	 * alone no longer keeps a scanner from taking a slot another thread
	 * is in the middle of releasing.
	 * 中文：槽位扫描与认领由 fd_lock 串行化。close(2) 在放掉 BKL 的情况下
	 * 归还槽位（§6.2.16），只靠 BKL 已不能阻止扫描者拿到另一个线程正在释放
	 * 的槽。
	 */
	/*
	 * S466: claim each slot under its own lock.  The old per-process
	 * table lock serialised all six threads of one process on every
	 * open, even though they take different descriptors; the probe
	 * measured 145 519 contentions on _fd_tab_locks.  A scanner that
	 * loses slot i simply moves on - nobody can take the same slot
	 * because the claim and the used flag are under the same lock.
	 */
	for (i = 3; i < NFD; i++) {
		struct qspinlock *lk = fd_slot_lock(cur, i);

		qspin_lock(lk);
		if (!cur->uk_fds[i].used) {
			cur->uk_fds[i].used = 1;
			cur->uk_fds[i].type = FD_FILE;
			cur->uk_fds[i].d = f->f_data;
			cur->uk_fds[i].len = *f->f_len;
			cur->uk_fds[i].off = 0;
			cur->uk_fds[i].lba = 0;
			cur->uk_fds[i].dsize = 0;
			cur->uk_fds[i].dpos = 0;
			cur->uk_fds[i].pipeidx = -1;
			cur->uk_fds[i].rw = 0;
			cur->uk_fds[i].flags = 0;
			cur->uk_fds[i].node = -1;
			qspin_unlock(lk);
			return (i);
		}
		qspin_unlock(lk);
	}
	return (-1);
}


/* 中文：为 vnode vp 分配一个文件描述符（FD_FILE 或 FD_DIR），设置 rw、打开标志与偏移并增加引用，返回 fd 号或 -1 */
/* EN: Allocate a file descriptor for vnode vp (FD_FILE or FD_DIR), set rw, open flags and offset and take
 * a reference, returning the fd or -1
 */
int
fd_alloc_vnode(struct vnode *vp, int rw, unsigned off, int flags)
{
	int i;

	/* §7.2.1 item 7: claim under fd_lock (see fd_alloc()). */
	/* 中文：§7.2.1 第 7 条：在 fd_lock 内认领（见 fd_alloc()）。 */
	for (i = 3; i < NFD; i++) {
		struct qspinlock *lk = fd_slot_lock(cur, i);

		qspin_lock(lk);
		if (!cur->uk_fds[i].used) {
			bzero(&cur->uk_fds[i], sizeof(cur->uk_fds[i]));
			cur->uk_fds[i].used = 1;
			cur->uk_fds[i].type = (vp->type == VDIR) ? FD_DIR :
			    FD_FILE;
			cur->uk_fds[i].vp = vp;
			cur->uk_fds[i].rw = rw;
			/* S576: fcntl(F_GETFL) reports these; O_ACCMODE kept
			 * present so fdopen()/fdopen's access check works. */
			cur->uk_fds[i].flags = flags &
			    (O_ACCMODE | O_APPEND | O_NONBLOCK);
			cur->uk_fds[i].off = off;
			cur->uk_fds[i].pipeidx = -1;
			cur->uk_fds[i].node = -1;
			qspin_unlock(lk);
			return (i);
		}
		qspin_unlock(lk);
	}
	return (-1);
}


/* 中文：为 ISO9660 目录分配 FD_DIR 描述符，记录其起始 lba 与大小，返回 fd 号或 -1 */
/* EN: Allocate an FD_DIR descriptor for an ISO9660 directory, recording its start lba and
 * size, returning the fd or -1
 */
static int
fd_alloc_dir(unsigned lba, unsigned size)
{
	int i;

	/* §7.2.1 item 7: claim under fd_lock (see fd_alloc()). */
	/* 中文：§7.2.1 第 7 条：在 fd_lock 内认领（见 fd_alloc()）。 */
	for (i = 3; i < NFD; i++) {
		struct qspinlock *lk = fd_slot_lock(cur, i);

		qspin_lock(lk);
		if (!cur->uk_fds[i].used) {
			cur->uk_fds[i].used = 1;
			cur->uk_fds[i].type = FD_DIR;
			cur->uk_fds[i].d = 0;
			cur->uk_fds[i].len = size;
			cur->uk_fds[i].off = 0;
			cur->uk_fds[i].lba = lba;
			cur->uk_fds[i].dsize = size;
			cur->uk_fds[i].dpos = 0;
			cur->uk_fds[i].pipeidx = -1;
			cur->uk_fds[i].rw = 0;
			cur->uk_fds[i].flags = 0;
			cur->uk_fds[i].node = -1;
			qspin_unlock(lk);
			return (i);
		}
		qspin_unlock(lk);
	}
	return (-1);
}


/*
 * Shared body of fd teardown.  The descriptor is claimed under fd_lock
 * first -- the fields it needs afterwards (pipe index, direction, vnode)
 * are copied into locals, so the slot can be recycled the moment the lock
 * is dropped.  The pipe accounting and the vnode release both only need
 * their own locks (pipe_lock, vfs_lock -> pc/nc_lock), so syscall context
 * can run them with the BKL released.
 * 中文：fd 拆除的公共体。先在 fd_lock 内认领描述符，把它后面需要的字段
 * （管道下标、方向、vnode）拷进局部变量，这样一放开锁槽位就可以被复用。
 * 管道计账与 vnode 释放都只依赖各自的锁（pipe_lock、vfs_lock -> pc/nc_lock），
 * 因此系统调用上下文可以在放掉 BKL 的情况下执行它们。
 */
void
fd_close_common(int fd, int bklfree)
{
	struct kfd *fp;
	struct pipe *pp;
	struct vnode *vp;
	int pidx, prw, held, sidx = -1;

	if (fd < 0 || fd >= NFD)
		return;
	/*
	 * S470 step 4 of §7.14.24: only this fd's slot lock - the table lock is
	 * gone from the teardown path.
	 *
	 * What the slot lock still has to do is unchanged: it excludes an
	 * in-flight read/lseek/fstat that already snapshotted this descriptor,
	 * so close cannot clear vp/used (and drop the last reference) while
	 * that path still holds one.
	 *
	 * Why the table lock is no longer needed: every site that *claims* a
	 * slot now holds that slot's lock as well (fd_alloc*, the /dev and
	 * pipe claims, dup/dup2/fcntl - steps 1..3), and fork's fd copy reads
	 * each slot under its own lock with vn_ref() inside the same section.
	 * So a single slot is fully protected by its own lock, and the table
	 * lock was only adding a shared cache line to every close().
	 *
	 * No caller holds the table lock while calling this: proc_exit() walks
	 * the table and closes without it, dup2() closes `to` before taking its
	 * pair, and close(2) itself never did.
	 *
	 * 中文：S470 第 4 步——拆卸路径只取本 fd 的槽锁，表锁已移除。槽锁的职责
	 * 不变：挡住那些已快照本描述符、正在飞的 read/lseek/fstat，避免 close 在
	 * 它们仍持引用时清掉 vp/used 并把引用降到 0。表锁不再需要，是因为所有
	 * "认领槽位"的站点（fd_alloc*、/dev 与 pipe 认领、dup/dup2/fcntl，即第
	 * 1~3 步）现在都同时持该槽锁，fork 的拷贝也是逐槽持锁并在同一段内
	 * vn_ref()。单槽已由自己的锁完全保护，表锁只是给每次 close 多加一条
	 * 共享 cache line。且没有任何调用者在持表锁时进入这里：proc_exit() 遍历
	 * 表时并不持表锁，dup2() 在取双槽之前就已 close(to)，close(2) 本身也从未持。
	 */
	qspin_lock(fd_slot_lock(cur, fd));
	fp = &cur->uk_fds[fd];
	if (!fp->used) {
		qspin_unlock(fd_slot_lock(cur, fd));
		return;
	}
	pidx = (fp->type == FD_PIPE && fp->pipeidx >= 0 &&
	    fp->pipeidx < NPIPE) ? fp->pipeidx : -1;
	prw = fp->rw;
	vp = fp->vp;
	fp->vp = 0;
	fp->pipeidx = -1;
	if (fp->type == FD_SOCKET && fp->sockidx >= 0)
		sidx = fp->sockidx;
	fp->sockidx = -1;
	fp->used = 0;
	qspin_unlock(fd_slot_lock(cur, fd));

	/*
	 * §7.2.1 item 7: close(2)/dup2(2) tear the descriptor down with the
	 * BKL released.  vn_put() may free the vnode (name cache + page
	 * cache purge), and closing the last writer wakes a blocked reader
	 * -- both are lock-driven and must not stall the other CPUs for the
	 * whole teardown.  exec's own fd sweep still passes bklfree == 0:
	 * there the process image is being replaced and the BKL is doing
	 * useful work.
	 * 中文：§7.2.1 第 7 条：close(2)/dup2(2) 在放掉 BKL 的情况下拆除描述符。
	 * vn_put() 可能释放 vnode（名字缓存 + 页缓存 purge），关掉最后一个写端
	 * 还会唤醒阻塞的读者——这些都只靠各自的锁，不该为整个拆除过程把其它核
	 * 卡住。exec 自己的 fd 清扫仍传 bklfree == 0：那里正在替换进程映像，
	 * BKL 在做有用的事。
	 */
	held = smp_bkl_held();	/* S452: see open_resolve() */

	if (bklfree && held)
		smp_bkl_drop();
	if (pidx >= 0) {
		pp = &pipes[pidx];
		qspin_lock(&pipe_lock);
		if (prw == 1)
			pp->readers--;
		else if (prw == 2)
			pp->writers--;
		else if (prw == 3) {
			/* S577: one-fd bidirectional PAL thread pipe. */
			pp->readers = 0;
			pp->writers = 0;
			pp->owner_pid = 0;
			pp->owner_tid = 0;
		}
		if (pp->readers <= 0)
			pipe_wake_writer_locked(pp, 1);
		if (pp->writers <= 0)
			pipe_wake_reader_locked(pp, 1);
		if (pp->readers <= 0 && pp->writers <= 0 &&
		    pp->wpid == 0 && pp->rpid == 0 &&
		    pp->rwait <= 0 && pp->wwait <= 0)
			pp->used = 0;
		qspin_unlock(&pipe_lock);
	}
	if (vp != 0)
		vn_put(vp);
	if (sidx >= 0)
		net_socket_close_ref(sidx);
	if (bklfree && held)
		smp_bkl_enter();
}


/* 中文：关闭文件描述符：管道端减少读/写者计数并按需唤醒对端，释放 vnode 引用，最后标记 fd 空闲 */
/* EN: Close a file descriptor: decrement pipe reader/writer counts and wake peers as needed,
 * drop the vnode reference and mark the fd free
 */
void
fd_close(int fd)
{

	fd_close_common(fd, 0);
}


/* 中文：为 fd 结构持有的 vnode 增加一次引用计数 */
/* EN: Increment the reference count of the vnode held by an fd structure */
void
fd_ref(struct kfd *fp)
{

	if (fp->vp != 0)
		vn_ref(fp->vp);
}
