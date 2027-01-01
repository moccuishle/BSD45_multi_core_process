/*
 * kern_syscall.c - split out of kernel/sys/usermode.c (S534).
 * 由 usermode.c 按 4.5BSD 模块拆分，逻辑与拆分前逐行等价。
 */
#include <net_hooks.h>
#include <sys/um_private.h>
#include <ata.h>
extern int bsd45_dbg_verbose;

/* static forward declarations (same file only) */
static int path_arg(unsigned uptr, char *buf, unsigned len);
int ptrace_call(int req, int pid, caddr_t addr, int data);

/* S575: runtime KDEBUG switch, default from compile-time DEBUG_KERNEL. */
int	debug_kernel = DEBUG_KERNEL;


/* --------------------------------------------------------------- syscalls */
/* Absolutize a path argument once, here in the syscall layer. */
/* 中文：在系统调用层把用户路径参数 uptr 读入 rel 并用当前 cwd 绝对化到 buf，读取失败返回 -EFAULT */
/* EN: Read a user path argument at uptr into rel and absolutize it against the current cwd
 * into buf; returns -EFAULT on read failure
 */
static int
path_arg(unsigned uptr, char *buf, unsigned len)
{
	char rel[128];

	if (user_str(uptr, rel, sizeof(rel)) < 0)
		return (-EFAULT);
	return (vfs_absolutize(cur->uk_p_cwd, rel, buf, len));
}


/* 中文：原生 4.5BSD 系统调用分发器：按 eax 调用号分派到各系统调用实现，结果写回 r->eax */
/* EN: Native 4.5BSD system-call dispatcher: dispatch on the eax call number to the various
 * syscall implementations, writing the result back to r->eax
 */
int
bsd45_syscall(struct sysregs *r)
{
	unsigned n = tf_sysno(r);

	if (net_syscall_is_net(n)) {
		net_syscall_dispatch(n, r);
		if (cur != 0)
			sig_deliver(cur, r);
		return (0);
	}

	switch (n) {
	case 430:			/* getticks(): PIT ticks since boot */
		tf_ret(r) = clock_get_ticks();
		break;
	case 460:			/* aio_submit(fd, op, buf, len, off) */
		tf_ret(r) = (unsigned)aio_submit_sys((int)tf_arg1(r), (int)tf_arg2(r),
		    tf_arg3(r), tf_arg4(r), tf_arg5(r));
		break;
	case 461:			/* aio_wait(token) */
		tf_ret(r) = (unsigned)aio_wait_sys((int)tf_arg1(r), r);
		break;
	case 462:			/* aio_poll(token) */
		tf_ret(r) = (unsigned)aio_poll_sys((int)tf_arg1(r));
		break;
	case 463:			/* uring_setup(entries) -> user VA */
		tf_ret(r) = (unsigned)uring_setup_sys(tf_arg1(r));
		break;
	case 464:			/* uring_enter(to_submit, wait) */
		tf_ret(r) = (unsigned)uring_enter_sys(tf_arg1(r), (int)tf_arg2(r), r);
		break;
	case 465:			/* uring_teardown() */
		tf_ret(r) = (unsigned)uring_teardown_sys();
		break;
	case 431: {			/* getcow(int *v): shared/faults/copies */
		unsigned v[3];
		int rv;

		v[0] = cow_shared;
		v[1] = cow_faults;
		v[2] = cow_copies;
		rv = ucopyout(v, (void *)tf_arg1(r), sizeof(v));
		tf_ret(r) = (rv < 0) ? (unsigned)rv : 0;
		break;
	}
	case 4: {			/* write(fd, buf, len) */
		unsigned fd = tf_arg1(r), buf = tf_arg2(r), len = tf_arg3(r);

		if (!user_ok(buf, len)) {
			tf_ret(r) = (unsigned)-EFAULT;
			break;
		}
		if (fd >= NFD) {
			tf_ret(r) = (unsigned)-EBADF;
			break;
		}
		if (cur->uk_fds[fd].used &&
		    cur->uk_fds[fd].type == FD_SOCKET) {
			tf_ret(r) = (unsigned)net_socket_rw((int)fd,
			    (void *)buf, (int)len, 1);
			break;
		}
		if (cur->uk_fds[fd].used && cur->uk_fds[fd].vp != 0) {
			struct vnode *vp2;
			unsigned off2;
			int n2, nodrop, had;

			/*
			 * §7.2.1 item 4: write(2) on a tmpfs file drops the BKL.
			 * Same template as read(2) (§6.2.9): validate the
			 * descriptor, vn_ref() the vnode and snapshot the
			 * offset under fd_lock, run the backend unlocked, then
			 * commit the offset only if the descriptor still names
			 * the same vnode.  tmpfs now has its own node lock
			 * (tmpfs_lock), so the lazily allocated data page and
			 * n->size can no longer be mutated under us.
			 *
			 * Only tmpfs is gated in: JLFS writes still go out
			 * through ATA + the journal, which the BKL still
			 * serialises until its own lock audit is done.
			 * 中文：§7.2.1 第 4 条：tmpfs 文件的 write(2) 摘掉 BKL。与 read(2)
			 * （§6.2.9）同一模板：在 fd_lock 内校验 fd、vn_ref 固定 vnode 并取偏移
			 * 快照，后端在放锁后执行，只有 fd 仍指向同一 vnode 时才回写偏移。
			 * tmpfs 现在有节点锁，惰性分配的数据页与 n->size 不会再被并发改写。
			 * 只放行 tmpfs：JLFS 写仍走 ATA + 日志，BKL 继续串行它。
			 */
			qspin_lock(fd_slot_lock(cur, fd));
			vp2 = cur->uk_fds[fd].vp;
			if (vp2 == 0) {
				qspin_unlock(fd_slot_lock(cur, fd));
				tf_ret(r) = (unsigned)-EBADF;
				break;
			}
			off2 = cur->uk_fds[fd].off;
			nodrop = !tmpfs_is_vnode(vp2);
			vn_ref(vp2);
			qspin_unlock(fd_slot_lock(cur, fd));

			if (nodrop)
				n2 = vfs_write_sync(vp2, off2,
				    (const void *)buf, len);
			else {
				had = smp_bkl_try_drop();
				n2 = vfs_write_sync(vp2, off2,
				    (const void *)buf, len);
				if (had)
					smp_bkl_enter();
			}

			qspin_lock(fd_slot_lock(cur, fd));
			if (n2 > 0 && cur->uk_fds[fd].vp == vp2)
				cur->uk_fds[fd].off = off2 + (unsigned)n2;
			qspin_unlock(fd_slot_lock(cur, fd));
			vn_put(vp2);
			tf_ret(r) = (unsigned)n2;
			break;
		}
		if (cur->uk_fds[fd].used && cur->uk_fds[fd].type == FD_PIPE) {
			struct pipe *pp;
			unsigned space, n, first;
			int had;

			/* §7.2.1 item 5: same shape as the read side. */
			/* 中文：§7.2.1 第 5 条：与读端同构。 */
			qspin_lock(fd_slot_lock(cur, fd));
			if (!cur->uk_fds[fd].used ||
			    cur->uk_fds[fd].type != FD_PIPE ||
			    (cur->uk_fds[fd].rw != 2 &&
			     cur->uk_fds[fd].rw != 3)) {
				qspin_unlock(fd_slot_lock(cur, fd));
				tf_ret(r) = (unsigned)-EBADF;
				break;
			}
			pp = &pipes[cur->uk_fds[fd].pipeidx];
			qspin_unlock(fd_slot_lock(cur, fd));

			had = smp_bkl_try_drop();
			qspin_lock(&pipe_lock);
			if (pp->readers <= 0) {
				qspin_unlock(&pipe_lock);
				if (had)
					smp_bkl_enter();
				tf_ret(r) = (unsigned)-EPIPE;
				break;
			}
			space = PIPESZ - pp->count;
			if (space == 0) {
				cur->uk_regs = *r;
				cur->uk_pipeidx = pp - pipes;
				cur->uk_piperw = 2;
				cur->uk_pipeat = buf;
				cur->uk_pipelen = len;
				pp->wpid = cur->uk_pid;		/* hint, S574 */
				pp->wwait++;			/* scan switch */
				kthread_block_tcb(0);
				qspin_unlock(&pipe_lock);
				proc_sched();
				break;		/* resumed by the reader */
			}
			n = len;
			if (n > space)
				n = space;
			first = PIPESZ - pp->wpos;
			if (first > n)
				first = n;
			bcopy((char *)buf, pp->buf + pp->wpos, first);
			if (n > first)
				bcopy((char *)buf + first, pp->buf, n - first);
			pp->wpos = (pp->wpos + n) % PIPESZ;
			pp->count += n;
			if (bsd45_dbg_verbose)
				printf("DBG PIPEWR tid=%d fd=%d pidx=%d n=%u count=%u\n",
				    cur_thread ? cur_thread->t_tid : -1, fd,
				    (int)(pp - pipes), n, pp->count);
			pipe_wake_reader_locked(pp, 0);
			qspin_unlock(&pipe_lock);
			if (had)
				smp_bkl_enter();
			tf_ret(r) = n;
			break;
		}
		if (cur->uk_fds[fd].used && cur->uk_fds[fd].type == FD_WD) {
			/*
			 * S566: raw ATA write for /dev/wd0c.  The offset is a
			 * byte offset into the disk and both it and the length
			 * must be sector multiples; the request is bounded by
			 * the device capacity so a bad size cannot reach the
			 * controller.  ATA is polled PIO, so this runs to
			 * completion inside the syscall (BKL held, like JLFS).
			 */
			unsigned off = cur->uk_fds[fd].off;
			unsigned cap = ata_capacity();

			if (cur->uk_fds[fd].rw != 2) {
				tf_ret(r) = (unsigned)-EBADF;
				break;
			}
			if ((off & 511) || (len & 511) ||
			    off / 512 + len / 512 > cap) {
				tf_ret(r) = (unsigned)-EINVAL;
				break;
			}
			if (ata_write(off >> 9, len >> 9, (const void *)buf) < 0) {
				tf_ret(r) = (unsigned)-EIO;
				break;
			}
			cur->uk_fds[fd].off = off + len;
			tf_ret(r) = len;
			break;
		}
		if (cur->uk_fds[fd].used &&
		    (cur->uk_fds[fd].type == FD_NULL ||
		     cur->uk_fds[fd].type == FD_ZERO)) {
			tf_ret(r) = len;		/* discard */
			break;
		}
		if (!cur->uk_fds[fd].used ||
		    cur->uk_fds[fd].type != FD_CONSOLE) {	/* not writable */
			tf_ret(r) = (unsigned)-EBADF;
			break;
		}
		/* S437: one user write = one atomic console line. */
		console_write((const char *)buf, len);
		tf_ret(r) = len;
		break;
	}
	case 3: {			/* read(fd, buf, len) */
		unsigned fd = tf_arg1(r), buf = tf_arg2(r), len = tf_arg3(r);
		unsigned i = 0;

		if (!user_ok_w(buf, len)) {
			tf_ret(r) = (unsigned)-EFAULT;
			break;
		}
		if (len == 0) {
			tf_ret(r) = 0;
			break;
		}
		if (fd >= NFD || !cur->uk_fds[fd].used) {
			tf_ret(r) = (unsigned)-EBADF;
			break;
		}
		if (cur->uk_fds[fd].type == FD_SOCKET) {
			tf_ret(r) = (unsigned)net_socket_rw((int)fd,
			    (void *)buf, (int)len, 0);
			break;
		}
		if (cur->uk_fds[fd].type == FD_NULL) {
			tf_ret(r) = 0;
			break;
		}
		if (cur->uk_fds[fd].type == FD_ZERO) {
			for (i = 0; i < len; i++)
				((char *)buf)[i] = 0;
			tf_ret(r) = len;
			break;
		}
		if (cur->uk_fds[fd].type == FD_WD) {
			/* S566: raw ATA read for /dev/wd0c (see write). */
			unsigned off = cur->uk_fds[fd].off;
			unsigned cap = ata_capacity();

			if ((off & 511) || (len & 511) ||
			    off / 512 + len / 512 > cap) {
				tf_ret(r) = (unsigned)-EINVAL;
				break;
			}
			if (ata_read(off >> 9, len >> 9, (void *)buf) < 0) {
				tf_ret(r) = (unsigned)-EIO;
				break;
			}
			cur->uk_fds[fd].off = off + len;
			tf_ret(r) = len;
			break;
		}
		if (cur->uk_fds[fd].type == FD_PS) {
			/*
			 * S409: this used to be `static int plen = -1` - rendered on
			 * the very first read after boot and then cached for the
			 * lifetime of the kernel, so `ps` kept printing whatever the
			 * first snapshot contained (typically sh + ps, i.e. two
			 * lines) no matter how many processes existed later.  The
			 * snapshot is now taken at the start of each open (offset 0)
			 * and cached only for the rest of that fd's reads, so the
			 * table cannot shift under a partially consumed read.
			 * 旧代码用 `static int plen = -1` 只渲染一次就永久缓存，之后 `ps`
			 * 永远打印开机后第一次的快照（通常只有 sh 和 ps 两行）。现在每次
			 * 从 offset 0 开始读（即每次 open）重新快照，同一次读取序列内仍复
			 * 用快照，避免进程表在分片读取途中变化导致输出错位。
			 *
			 * 8 KB, not 512: one line is ~22 bytes and NPROC is 256, so a
			 * full table is ~5.6 KB and the old buffer truncated `ps` to
			 * roughly twenty rows without saying so.
			 * 缓冲从 512 字节扩到 8KB：单行约 22 字节，256 个槽全满约 5.6KB，
			 * 旧缓冲会把 `ps` 静默截断到二十行左右。
			 *
			 * 该缓冲是文件作用域静态量（ps_snap_buf）：两个进程同时读
			 * /dev/ps 会共用它，单控制台环境下可接受，注释在此说明。
			 */
			unsigned off = cur->uk_fds[fd].off, n2;

			/*
			 * §7.2.1 item 3: ps_snap_buf/ps_snap_len are file-scope
			 * statics, so serialise them with devbuf_lock.  The BKL is
			 * NOT dropped here on purpose: holding devbuf_lock across
			 * smp_bkl_enter() would invert the BKL -> devbuf_lock
			 * order (a sibling that already holds the BKL may spin on
			 * devbuf_lock), which is the S422 deadlock pattern.
			 * 中文：ps_snap_buf 是文件级静态量，用 devbuf_lock 串行化。此处刻意不摘 BKL——若持锁跨越 smp_bkl_enter()，会反转 BKL -> devbuf_lock 次序（已持 BKL 的兄弟核可能正等 devbuf_lock），正是 S422 的死锁形态。
			 */
			qspin_lock(&devbuf_lock);
			if (off == 0)
				ps_snap_len = proc_list_text(ps_snap_buf,
				    sizeof(ps_snap_buf));
			if (off >= (unsigned)ps_snap_len)
				n2 = 0;
			else {
				n2 = ps_snap_len - off;
				if (n2 > len)
					n2 = len;
				bcopy(ps_snap_buf + off, (char *)buf, n2);
				cur->uk_fds[fd].off = off + n2;
			}
			qspin_unlock(&devbuf_lock);
			tf_ret(r) = n2;
			break;
		}
		if (cur->uk_fds[fd].type == FD_MOUNTS) {
			char mbuf[256];
			static int mlen;
			unsigned off = cur->uk_fds[fd].off, n2;

			/*
			 * Same S409 fix as /dev/ps: the old `static int mlen = -1`
			 * cached the first mount table for the whole boot, so `df`
			 * after a mount(8) still showed the old list.  Re-render at
			 * the start of each read sequence.
			 * 与 /dev/ps 同样的 S409 修复：旧代码 `static int mlen = -1`
			 * 把首次挂载表缓存到关机，mount(8) 之后 df 仍显示旧列表。
			 *
			 * §7.2.1 item 3: mbuf/mlen are statics -> devbuf_lock.
			 * BKL stays held for the same lock-order reason as /dev/ps.
			 * 中文：mbuf/mlen 为静态量，用 devbuf_lock 串行化；与 /dev/ps 同因，BKL 不摘。
			 */
			qspin_lock(&devbuf_lock);
			if (off == 0)
				mlen = vfs_mount_list(mbuf, sizeof(mbuf));
			if (off >= (unsigned)mlen)
				n2 = 0;
			else {
				n2 = mlen - off;
				if (n2 > len)
					n2 = len;
				bcopy(mbuf + off, (char *)buf, n2);
				cur->uk_fds[fd].off = off + n2;
			}
			qspin_unlock(&devbuf_lock);
			tf_ret(r) = n2;
			break;
		}
		if (cur->uk_fds[fd].type == FD_VMSTAT) {
			/*
			 * S17: the counters are live, so re-render on every
			 * read instead of caching a snapshot like /dev/ps.
			 */
			static char vbuf[768];
			int vlen;
			unsigned off = cur->uk_fds[fd].off, n2;

			/*
			 * §7.2.1 item 3: vbuf is a static -> devbuf_lock.
			 * BKL stays held (same lock-order reason as /dev/ps).
			 * 中文：vbuf 为静态量，用 devbuf_lock 串行化；BKL 不摘（同 /dev/ps 的锁序原因）。
			 */
			qspin_lock(&devbuf_lock);
			vlen = vfs_cache_report(vbuf, sizeof(vbuf));
			if (off >= (unsigned)vlen)
				n2 = 0;
			else {
				n2 = vlen - off;
				if (n2 > len)
					n2 = len;
				bcopy(vbuf + off, (char *)buf, n2);
				cur->uk_fds[fd].off = off + n2;
			}
			qspin_unlock(&devbuf_lock);
			tf_ret(r) = n2;
			break;
		}
		if (cur->uk_fds[fd].type == FD_CONSOLE) {
			tf_ret(r) = (unsigned)console_read((char *)buf, len);
			break;
		}
		if (cur->uk_fds[fd].type == FD_DIR) {
			tf_ret(r) = (unsigned)-EISDIR;
			break;
		}
		if (cur->uk_fds[fd].vp != 0) {
			struct vnode *vp2;
			unsigned off2;
			int n2, had;

			/*
			 * §7.2 first BKL-free path: read(2) on a regular file.
			 * Inside fd_lock we validate the descriptor, pin the
			 * vnode (fd_lock -> vfs_lock) and snapshot the offset;
			 * the page-cache read then runs with the BKL released.
			 * Everything it touches is already locked: page cache
			 * (pc_lock), vnode pool and name cache (vfs_lock ->
			 * nc_lock).  The offset is committed back only if the
			 * descriptor still names the same vnode.
			 */
			/* 中文：§7.2 第一条摘掉 BKL 的路径：普通文件 read(2)。锁内校验 fd、固定 vnode（fd_lock ->
			 * vfs_lock）并取偏移快照，页缓存读在放掉 BKL 后执行；它触及的结构都已加锁（pc_lock、vfs_lock
			 * -> nc_lock）。只有在 fd 仍指向同一 vnode 时才回写偏移。
			 */
			qspin_lock(fd_slot_lock(cur, fd));
			vp2 = cur->uk_fds[fd].vp;
			if (vp2 == 0) {
				qspin_unlock(fd_slot_lock(cur, fd));
				tf_ret(r) = (unsigned)-EBADF;
				break;
			}
			if (vp2->type == VDIR) {
				qspin_unlock(fd_slot_lock(cur, fd));
				tf_ret(r) = (unsigned)-EISDIR;
				break;
			}
			off2 = cur->uk_fds[fd].off;
			vn_ref(vp2);
			qspin_unlock(fd_slot_lock(cur, fd));

			had = smp_bkl_try_drop();
			n2 = vfs_read_sync(vp2, off2, (void *)buf, len);
			if (had)
				smp_bkl_enter();

			qspin_lock(fd_slot_lock(cur, fd));
			if (n2 > 0 && cur->uk_fds[fd].vp == vp2)
				cur->uk_fds[fd].off = off2 + (unsigned)n2;
			qspin_unlock(fd_slot_lock(cur, fd));
			vn_put(vp2);
			tf_ret(r) = (unsigned)n2;
			break;
		}
		if (cur->uk_fds[fd].type == FD_PIPE) {
			struct pipe *pp;
			unsigned n, first;
			int had;

			/*
			 * §7.2.1 item 5: pipe read leaves the BKL.
			 * The descriptor is checked under fd_lock and that lock
			 * is released before pipe_lock, so no fd_lock ->
			 * pipe_lock nesting is introduced.  The ring copy then
			 * runs with pipe_lock alone.  The blocking branch drops
			 * the BKL *before* kthread_block_tcb() so a parked CPU
			 * never sits on the BKL (smp_bkl_drop() is nesting-safe,
			 * so proc_sched()'s own drop is a no-op), and publishes
			 * the whole wake-up contract -- uk_regs, uk_pipeidx,
			 * uk_piperw, uk_pipeat, uk_pipelen and pp->rpid --
			 * inside pipe_lock, in the order the waker reads them.
			 * 中文：§7.2.1 第 5 条：pipe 读摘掉 BKL。fd 在 fd_lock 内校验，
			 * 并在取 pipe_lock 之前放开，避免 fd_lock -> pipe_lock 嵌套；
			 * 环形拷贝只持 pipe_lock。阻塞分支在 kthread_block_tcb() 之前就
			 * 放掉 BKL，停机的核不会占着 BKL（smp_bkl_drop 可嵌套，proc_sched
			 * 里的再次释放变成空操作），并按唤醒方读取的顺序在 pipe_lock 内
			 * 一次性发布 uk_regs/uk_pipeidx/uk_piperw/uk_pipeat/uk_pipelen
			 * 与 pp->rpid。
			 */
			qspin_lock(fd_slot_lock(cur, fd));
			if (!cur->uk_fds[fd].used ||
			    cur->uk_fds[fd].type != FD_PIPE ||
			    (cur->uk_fds[fd].rw != 1 &&
			     cur->uk_fds[fd].rw != 3)) {
				qspin_unlock(fd_slot_lock(cur, fd));
				tf_ret(r) = (unsigned)-EBADF;
				break;
			}
			pp = &pipes[cur->uk_fds[fd].pipeidx];
			qspin_unlock(fd_slot_lock(cur, fd));

			had = smp_bkl_try_drop();
			qspin_lock(&pipe_lock);
			if (pp->count == 0) {
				if (pp->writers <= 0) {		/* EOF */
					qspin_unlock(&pipe_lock);
					if (had)
						smp_bkl_enter();
					tf_ret(r) = 0;
					break;
				}
				cur->uk_regs = *r;
				cur->uk_pipeidx = pp - pipes;
				cur->uk_piperw = 1;
				cur->uk_pipeat = buf;
				cur->uk_pipelen = len;
				pp->rpid = cur->uk_pid;		/* hint, S574 */
				pp->rwait++;			/* scan switch */
				kthread_block_tcb(0);
				qspin_unlock(&pipe_lock);
				proc_sched();
				break;		/* resumed by the writer */
			}
			n = pp->count;
			if (n > len)
				n = len;
			first = PIPESZ - pp->rpos;
			if (first > n)
				first = n;
			bcopy(pp->buf + pp->rpos, (char *)buf, first);
			if (n > first)
				bcopy(pp->buf, (char *)buf + first, n - first);
			pp->rpos = (pp->rpos + n) % PIPESZ;
			pp->count -= n;
			pipe_wake_writer_locked(pp, 0);
			qspin_unlock(&pipe_lock);
			if (had)
				smp_bkl_enter();
			tf_ret(r) = n;
			break;
		}
		while (i < len && cur->uk_fds[fd].off < cur->uk_fds[fd].len)
			((char *)buf)[i++] = cur->uk_fds[fd].d[cur->uk_fds[fd].off++];
		tf_ret(r) = i;
		break;
	}
	case 5: {			/* open(path, flags, mode) */
		char path[128];
		struct vnode *vp = 0;
		int fd, flags = (int)tf_arg2(r), rw, rv;
		unsigned mode = 0, size = 0;

		if (path_arg(tf_arg1(r), path, sizeof(path)) < 0) {
			tf_ret(r) = (unsigned)-EFAULT;
			break;
		}
		/*
		 * S577: PAL's per-thread blocking "pipe" is a regular file named
		 * .rotor_pal_threadpipe-<pid>-<tid> because BSD45 has no FIFO.
		 * Give that path a real in-kernel pipe instead: one bidirectional
		 * fd (rw=3) whose read/write ends are the same pipe, so poll()
		 * blocks until WakeUpThread writes a wake word and read() then
		 * consumes it.  The same (pid,tid) reuses the same pipe slot.
		 */
		{
			char *base = path;
			int plen = 0, pid2 = 0, tid2 = 0, i2, pidx2 = -1, fd2 = -1;
			int created = 0;
			const char *s2;
			struct pipe *pp2;

			while (path[plen] != 0) {
				if (path[plen] == '/')
					base = path + plen + 1;
				plen++;
			}
			if (strncmp(base, ".rotor_pal_threadpipe-", 22) == 0) {
				s2 = base + 22;
				while (*s2 >= '0' && *s2 <= '9')
					pid2 = pid2 * 10 + (*s2++ - '0');
				if (*s2 == '-')
					s2++;
				while (*s2 >= '0' && *s2 <= '9')
					tid2 = tid2 * 10 + (*s2++ - '0');
				pp2 = 0;
				qspin_lock(&pipe_lock);
				for (i2 = 0; i2 < NPIPE; i2++)
					if (pipes[i2].used &&
					    pipes[i2].owner_pid == pid2 &&
					    pipes[i2].owner_tid == tid2) {
						pp2 = &pipes[i2];
						pidx2 = i2;
						break;
					}
				qspin_unlock(&pipe_lock);
				if (pp2 == 0) {
					pp2 = pipe_alloc();
					if (pp2 == 0) {
						tf_ret(r) = (unsigned)-EMFILE;
						break;
					}
					pidx2 = pp2 - pipes;
					created = 1;
					qspin_lock(&pipe_lock);
					pp2->readers = 1;
					pp2->writers = 1;
					pp2->owner_pid = pid2;
					pp2->owner_tid = tid2;
					qspin_unlock(&pipe_lock);
				}
				qspin_lock(fd_lock_of(cur));
				for (i2 = 3; i2 < NFD; i2++) {
					qspin_lock(fd_slot_lock(cur, i2));
					if (!cur->uk_fds[i2].used) {
						bzero(&cur->uk_fds[i2],
						    sizeof(cur->uk_fds[i2]));
						cur->uk_fds[i2].used = 1;
						cur->uk_fds[i2].type = FD_PIPE;
						cur->uk_fds[i2].pipeidx = pidx2;
						cur->uk_fds[i2].rw = 3;
						cur->uk_fds[i2].flags =
						    O_RDWR | O_NONBLOCK;
						cur->uk_fds[i2].node = -1;
						cur->uk_fds[i2].vp = 0;
						qspin_unlock(fd_slot_lock(cur, i2));
						fd2 = i2;
						break;
					}
					qspin_unlock(fd_slot_lock(cur, i2));
				}
				qspin_unlock(fd_lock_of(cur));
				if (fd2 < 0) {
					if (created) {
						qspin_lock(&pipe_lock);
						pp2->used = 0;
						qspin_unlock(&pipe_lock);
					}
					tf_ret(r) = (unsigned)-EMFILE;
					break;
				}
				if (bsd45_dbg_verbose)
					printf("DBG PIPEOPEN pid=%d tid=%d pidx=%d fd=%d\n",
					    pid2, tid2, pidx2, fd2);
				tf_ret(r) = (unsigned)fd2;
				break;
			}
		}
		/* S11: the three character devices live outside the VFS */
		if (strcmp(path, "/dev/null") == 0 ||
		    strcmp(path, "/dev/zero") == 0 ||
		    strcmp(path, "/dev/tty") == 0 ||
		    strcmp(path, "/dev/mounts") == 0 ||
		    strcmp(path, "/dev/ps") == 0 ||
		    strcmp(path, "/dev/vmstat") == 0 ||
		    strcmp(path, "/dev/wd0c") == 0) {
			int t;

			t = (strcmp(path, "/dev/null") == 0) ? FD_NULL :
			    (strcmp(path, "/dev/zero") == 0) ? FD_ZERO :
			    (strcmp(path, "/dev/mounts") == 0) ? FD_MOUNTS :
			    (strcmp(path, "/dev/ps") == 0) ? FD_PS :
			    (strcmp(path, "/dev/vmstat") == 0) ? FD_VMSTAT :
			    (strcmp(path, "/dev/wd0c") == 0) ? FD_WD :
			    FD_CONSOLE;
			/* S566: no ATA master means no raw disk. */
			if (t == FD_WD && ata_present() == 0) {
				tf_ret(r) = (unsigned)-ENXIO;
				break;
			}
			/* §7.2.1 item 7: claim under fd_lock (see fd_alloc()). */
			/* 中文：§7.2.1 第 7 条：在 fd_lock 内认领（见 fd_alloc()）。 */
			qspin_lock(fd_lock_of(cur));
			for (fd = 0; fd < NFD; fd++)
				if (!cur->uk_fds[fd].used)
					break;
			if (fd >= NFD) {
				qspin_unlock(fd_lock_of(cur));
				tf_ret(r) = (unsigned)-EMFILE;
				break;
			}
			/*
			 * S470 step 2 of §7.14.24: write the claimed slot under
			 * its own lock, table -> slot, like fd_alloc() and like
			 * close() will once it drops the table lock.  Without
			 * this the bzero could land on a slot that another CPU
			 * is installing into, leaving the caller holding an fd
			 * number whose entry reads used == 0 (a phantom fd).
			 * 中文：§7.14.24 第 2 步：认领的那个槽要在它自己的锁下写，
			 * 顺序仍是 表 → 槽，与 fd_alloc() 及未来的 close() 一致。
			 * 否则 bzero 可能落在另一个核正在安装的槽上，调用者拿到
			 * 一个 used == 0 的 fd 号（幽灵 fd）。
			 */
			qspin_lock(fd_slot_lock(cur, fd));
			bzero(&cur->uk_fds[fd], sizeof(cur->uk_fds[fd]));
			cur->uk_fds[fd].used = 1;
			cur->uk_fds[fd].type = t;
			cur->uk_fds[fd].rw = ((flags & O_ACCMODE) == O_RDONLY) ? 1 : 2;
			cur->uk_fds[fd].flags = flags &
			    (O_ACCMODE | O_APPEND | O_NONBLOCK);
			cur->uk_fds[fd].pipeidx = -1;
			cur->uk_fds[fd].node = -1;
			cur->uk_fds[fd].vp = 0;
			/*
			 * S566: /dev/wd0c is the whole ATA master disk, addressed
			 * by byte offset (the fd offset is a byte offset and must
			 * stay sector aligned).  len carries the device size so
			 * mkfs.jlfs can find it with lseek(fd, 0, SEEK_END).
			 * LBA28 tops out at 128 GiB, far past what a 32-bit byte
			 * offset can express; cap the advertised size at 2 GiB.
			 */
			if (t == FD_WD) {
				unsigned ns = ata_capacity();

				if (ns > 4194304u)
					ns = 4194304u;
				cur->uk_fds[fd].len = ns * 512;
			}
			qspin_unlock(fd_slot_lock(cur, fd));
			qspin_unlock(fd_lock_of(cur));
			tf_ret(r) = (unsigned)fd;
			break;
		}
		/*
		 * §7.2.1 item 7: the walk itself runs without the BKL (see
		 * open_resolve()).  A failed lookup without O_CREAT still
		 * reports ENOENT, exactly as before -- the backend's -EIO or
		 * -ENOMEM was never visible to open(2) here.
		 */
		/* 中文：§7.2.1 第 7 条：遍历本身不持 BKL（见 open_resolve()）。未带 O_CREAT 的查找失败仍报
		 * ENOENT，与旧行为一致——后端的 -EIO/-ENOMEM 从来不会从这里漏给 open(2)。
		 */
		rv = open_resolve(path, flags, &vp);
		if (rv < 0) {
			tf_ret(r) = (flags & O_CREAT) ? (unsigned)rv :
			    (unsigned)-ENOENT;
			break;
		}
		rw = ((flags & O_ACCMODE) == O_RDONLY) ? 1 : 2;
		if (flags & O_TRUNC) {
			if (vp->ops->truncate == 0) {
				vn_put(vp);
				tf_ret(r) = (unsigned)-EROFS;
				break;
			}
			vp->ops->truncate(vp);
		}
		if (flags & O_APPEND) {
			vp->ops->getattr(vp, &mode, &size);
		}
		fd = fd_alloc_vnode(vp, rw, (flags & O_APPEND) ? size : 0, flags);
		if (fd < 0) {
			vn_put(vp);
			tf_ret(r) = (unsigned)-EMFILE;
			break;
		}
		tf_ret(r) = (unsigned)fd;
		break;
	}
	case 6: {			/* close(fd) */
		/* §7.2.1 item 7: the teardown runs without the BKL. */
		/* 中文：§7.2.1 第 7 条：拆除过程不持 BKL。 */
		fd_close_common((int)tf_arg1(r), 1);
		tf_ret(r) = 0;
		break;
	}
	case 59: {			/* execve(path, argv, envp) */
		char path[128];

		if (path_arg(tf_arg1(r), path, sizeof(path)) < 0) {
			tf_ret(r) = (unsigned)-EFAULT;
			break;
		}
		proc_setcomm(cur, path);
		n = (unsigned)exec_image(path, tf_arg2(r), tf_arg3(r), r);
		if ((int)n < 0)
			tf_ret(r) = n;
		break;
	}
	case 1:				/* exit(code) */
		proc_exit((int)tf_arg1(r));
		break;
	case 17: {			/* break(addr) */
		unsigned a = tf_arg1(r);

		if (a < USER_LOAD || a > user_heap_max) {
			tf_ret(r) = (unsigned)-EINVAL;
			break;
		}
		/*
		 * Demand-paged heap: only record the new limit.  The first
		 * touch below brk_mapped takes a page fault and gets a zero
		 * page from demand_page(); no page is allocated here.
		 * 按需分页堆：这里只记录新的堆上限；首次访问 brk_mapped
		 * 以下的地址时由 demand_page() 分配零页，本调用不分配物理页。
		 */
		if (a > cur->uk_brk_mapped)
			cur->uk_brk_mapped = a;
		tf_ret(r) = a;
		break;
	}
	case 20:			/* getpid */
		tf_ret(r) = cur->uk_pid;
		break;
	case 39:			/* getppid */
		tf_ret(r) = cur->uk_ppid;
		break;
	case 24: case 25: case 43: case 47:	/* uid/gid */
		tf_ret(r) = 0;
		break;
	case 81:			/* getpgrp */
		tf_ret(r) = (unsigned)cur->p_pgrp;
		break;
	case 82: {			/* setpgid(pid, pgid) */
		struct process *p = (tf_arg1(r) == 0) ? cur :
		    proc_find((int)tf_arg1(r));

		if (p == 0) {
			tf_ret(r) = (unsigned)-ESRCH;
			break;
		}
		p->p_pgrp = (tf_arg2(r) == 0) ? p->uk_pid : (int)tf_arg2(r);
		tf_ret(r) = 0;
		break;
	}
	case 26:			/* ptrace(req, pid, addr, data) */
		tf_ret(r) = (unsigned)ptrace_call((int)tf_arg1(r),
		    (int)tf_arg2(r), (caddr_t)tf_arg3(r), (int)tf_arg4(r));
		break;
	case 33: {			/* access(path, mode) */
		char path[128];
		struct vnode *vp = 0;

		if (path_arg(tf_arg1(r), path, sizeof(path)) < 0) {
			tf_ret(r) = (unsigned)-EFAULT;
			break;
		}
		tf_ret(r) = (vfs_namei(path, &vp) == 0) ? 0 : (unsigned)-ENOENT;
		if (vp)
			vn_put(vp);
		break;
	}
	case 37: {			/* kill(pid, sig) */
		int pid = (int)tf_arg1(r), sig = (int)tf_arg2(r), i, found = 0;

		if (sig < 0 || sig >= NSIG) {
			tf_ret(r) = (unsigned)-EINVAL;
			break;
		}
		for (i = 0; i < NPROC; i++) {
			struct process *p = &procs[i];
			int hit;

			if (p->uk_state == P_FREE)
				continue;
			if (pid > 0)
				hit = (p->uk_pid == pid);
			else if (pid == 0)
				hit = (p->p_pgrp == cur->p_pgrp);
			else if (pid == -1)
				hit = (p->uk_pid != 1);
			else
				hit = (p->p_pgrp == -pid);
			if (hit) {
				sig_send(p, sig);
				found = 1;
			}
		}
		tf_ret(r) = found ? 0 : (unsigned)-ESRCH;
		break;
	}
	case 46: {			/* sigaction(sig, nsa, osa) */
		/* 作用：匿名结构体，用于把相关字段组合成一个局部数据单位 */
		struct {
			/* handler/mask/flags：系统接口定义字段 handler（类型 unsigned）；位掩码；标志位集合 */
			unsigned handler, mask, flags;
		} sa, old;
		int sig = (int)tf_arg1(r);
		unsigned nsa = tf_arg2(r), osa = tf_arg3(r);

		if (sig <= 0 || sig >= NSIG) {
			tf_ret(r) = (unsigned)-EINVAL;
			break;
		}
		if (osa != 0) {
			if (!user_ok(osa, sizeof(sa))) {
				tf_ret(r) = (unsigned)-EFAULT;
				break;
			}
			old.handler = cur->uk_p_sighand[sig];
			old.mask = cur->uk_p_sigmask;
			old.flags = 0;
			bcopy(&old, (void *)osa, sizeof(sa));
		}
		if (nsa == 0) {
			tf_ret(r) = 0;
			break;
		}
		if (!user_ok(nsa, sizeof(sa))) {
			tf_ret(r) = (unsigned)-EFAULT;
			break;
		}
		bcopy((void *)nsa, &sa, sizeof(sa));
		cur->uk_p_sighand[sig] = sa.handler;
		cur->uk_p_sigcatch &= ~SIG_TO_MASK(sig);
		cur->uk_p_sigignore &= ~SIG_TO_MASK(sig);
		if (sa.handler == SIG_IGN)
			cur->uk_p_sigignore |= SIG_TO_MASK(sig);
		else if (sa.handler != SIG_DFL)
			cur->uk_p_sigcatch |= SIG_TO_MASK(sig);
		tf_ret(r) = 0;
		break;
	}
	case 48: {			/* sigprocmask(how, set, oset) */
		unsigned how = tf_arg1(r), set = tf_arg2(r), oset = tf_arg3(r);
		unsigned m = 0, old;
		unsigned *maskp = &cur->uk_p_sigmask;

		if (cur_thread != 0 && cur_thread->t_proc == cur)
			maskp = &cur_thread->t_sigmask;
		old = *maskp;
		if (set != 0) {
			if (!user_ok(set, 4)) {
				tf_ret(r) = (unsigned)-EFAULT;
				break;
			}
			m = *(unsigned *)set;
		}
		if (oset != 0) {
			if (!user_ok(oset, 4)) {
				tf_ret(r) = (unsigned)-EFAULT;
				break;
			}
			*(unsigned *)oset = old;
		}
		if (set != 0) {
			if (how == 1)
				*maskp |= m;
			else if (how == 2)
				*maskp &= ~m;
			else if (how == 3)
				*maskp = m &
				    ~(SIG_TO_MASK(SIGKILL) |
				      SIG_TO_MASK(SIGSTOP));
			else {
				tf_ret(r) = (unsigned)-EINVAL;
				break;
			}
			if (cur_thread == cur->uk_p_thread)
				cur->uk_p_sigmask = cur_thread->t_sigmask;
		}
		tf_ret(r) = 0;
		break;
	}
	case 103: {			/* sigreturn: restore the saved context */
		struct sigframe *fp = 0;
		unsigned a, i, slot = hal_exec_ptr_size();

		a = (tf_sp(r) + SIGFRAME_SP_OFFSET) & ~(slot - 1);
		if (user_ok(a, SIGFRAME_SIZE) &&
		    ((struct sigframe *)a)->magic == SIGFRAME_MAGIC)
			fp = (struct sigframe *)a;
		else
			for (i = tf_sp(r) & ~(slot - 1);
			    i < tf_sp(r) + 320; i += slot)
				if (user_ok(i, SIGFRAME_SIZE) &&
				    ((struct sigframe *)i)->magic ==
				    SIGFRAME_MAGIC) {
					fp = (struct sigframe *)i;
					break;
				}
		if (fp == 0) {
			tf_ret(r) = (unsigned)-EINVAL;
			break;
		}
		tf_ret(r) = sf_ret(fp); tf_arg1(r) = sf_arg1(fp); tf_arg2(r) = sf_arg2(fp);
		tf_arg3(r) = sf_arg3(fp); tf_arg4(r) = sf_arg4(fp); tf_arg5(r) = sf_arg5(fp);
		hal_sigframe_restore(r, fp);
		tf_pc(r) = sf_pc(fp);
		tf_sp(r) = sf_sp(fp);
		cur->uk_p_sigmask = fp->mask;
		break;
	}
	case 52:			/* sigpending */
		tf_ret(r) = 0;
		break;
	case 54: {			/* ioctl(fd, request, arg) */
		unsigned fd = tf_arg1(r);
		unsigned long req = tf_arg2(r);
		unsigned arg = tf_arg3(r);

		if (fd > 2) {
			tf_ret(r) = (unsigned)-ENOTTY;
			break;
		}
		switch (req) {
		case TIOCGETA:
			tf_ret(r) = (unsigned)console_termios(arg, 1);
			break;
		case TIOCSETA:
		case TIOCSETAW:
		case TIOCSETAF:
			tf_ret(r) = (unsigned)console_termios(arg, 0);
			break;
		case TIOCGWINSZ: {
			struct winsize *w = (struct winsize *)arg;

			if (!user_ok(arg, sizeof(*w))) {
				tf_ret(r) = (unsigned)-EFAULT;
				break;
			}
			w->ws_row = 25;
			w->ws_col = 80;
			w->ws_xpixel = 0;
			w->ws_ypixel = 0;
			tf_ret(r) = 0;
			break;
		}
		case TIOCGPGRP:
			if (!user_ok(arg, 4)) {
				tf_ret(r) = (unsigned)-EFAULT;
				break;
			}
			*(int *)arg = console_fg_pgrp;
			tf_ret(r) = 0;
			break;
		case TIOCSPGRP:
			if (!user_ok(arg, 4)) {
				tf_ret(r) = (unsigned)-EFAULT;
				break;
			}
			console_fg_pgrp = *(int *)arg;
			tf_ret(r) = 0;
			break;
		default:
			tf_ret(r) = (unsigned)-ENOTTY;
			break;
		}
		break;
	}
	case 60: {			/* umask(mask) */
		unsigned old = umask_val;

		umask_val = tf_arg1(r);
		tf_ret(r) = old;
		break;
	}
	case 189: {			/* stat(path, sb) */
		char path[128];
		struct vnode *vp = 0;
		unsigned mode = 0, size = 0;
		int nobkl;

		if (path_arg(tf_arg1(r), path, sizeof(path)) < 0 ||
		    !user_ok(tf_arg2(r), STAT_SIZE)) {
			tf_ret(r) = (unsigned)-EFAULT;
			break;
		}
		/*
		 * §7.2 last path: this is the same vfs_namei() that open(2)
		 * already runs without the BKL - it only touches the name
		 * cache, the vnode pool and the per-fs node table, each of
		 * which has its own lock, and it takes a reference on every
		 * directory it walks through.  The copyout and vn_put stay
		 * under the BKL, exactly like fstat's.
		 * §7.2 最后一条：这里走的就是 open(2) 已经在无 BKL 下跑的那条
		 * vfs_namei()——它只碰名字缓存、vnode 池和每文件系统的节点表，
		 * 三者各有自己的锁，且每级目录都持引用。copyout 与 vn_put 和
		 * fstat 一样留在 BKL 内。
		 */
		nobkl = vfs_namei_bklfree();
		if (nobkl)
			smp_bkl_drop();
		if (vfs_namei(path, &vp) < 0) {
			if (nobkl)
				smp_bkl_enter();
			tf_ret(r) = (unsigned)-ENOENT;
			break;
		}
		vp->ops->getattr(vp, &mode, &size);
		if (nobkl)
			smp_bkl_enter();
		fill_stat(mode, size, (unsigned *)tf_arg2(r));
		vn_put(vp);
		tf_ret(r) = 0;
		break;
	}
	case 188: {			/* fstat(fd, sb) */
		struct vnode *fvp;
		unsigned ftype, flen;

		if (!user_ok(tf_arg2(r), STAT_SIZE)) {
			tf_ret(r) = (unsigned)-EFAULT;
			break;
		}
		if (tf_arg1(r) < 3) {
			fill_stat(0020620, 0, (unsigned *)tf_arg2(r));
			tf_ret(r) = 0;
			break;
		}
		/*
		 * §7.2.1 step 2: fstat is read-only metadata.  Pin the vnode
		 * under fd_lock and run getattr() with the BKL dropped (it may
		 * touch the ISO / buffer cache).  The stat buffer is written
		 * after the BKL is re-acquired, never while holding fd_lock.
		 * Non-vnode fd types only read kernel-side fields, so they stay
		 * under the BKL (tmpfs has no node lock yet).
		 */
		/* 中文：§7.2.1 第 2 条：fstat 只读元数据。锁内固定 vnode，getattr 在放掉 BKL 后调用；stat
		 * 缓冲在重新进入 BKL 后才写，且不在持 fd_lock 时写用户内存。非 vnode 类型仍留在 BKL 内。
		 */
		qspin_lock(fd_slot_lock(cur, (int)tf_arg1(r)));
		if (tf_arg1(r) >= NFD || !cur->uk_fds[tf_arg1(r)].used) {
			qspin_unlock(fd_slot_lock(cur, (int)tf_arg1(r)));
			tf_ret(r) = (unsigned)-EBADF;
			break;
		}
		fvp = cur->uk_fds[tf_arg1(r)].vp;
		if (fvp != 0)
			vn_ref(fvp);
		qspin_unlock(fd_slot_lock(cur, (int)tf_arg1(r)));

		if (fvp != 0) {
			unsigned mode = 0, size = 0;
			int had;

			had = smp_bkl_try_drop();
			fvp->ops->getattr(fvp, &mode, &size);
			if (had)
				smp_bkl_enter();
			fill_stat(mode, size, (unsigned *)tf_arg2(r));
			vn_put(fvp);
			tf_ret(r) = 0;
			break;
		}

		qspin_lock(fd_slot_lock(cur, (int)tf_arg1(r)));
		ftype = cur->uk_fds[tf_arg1(r)].type;
		flen = cur->uk_fds[tf_arg1(r)].len;
		qspin_unlock(fd_slot_lock(cur, (int)tf_arg1(r)));

		fill_stat(ftype == FD_DIR ? 0040755 : 0100755, flen,
		    (unsigned *)tf_arg2(r));
		tf_ret(r) = 0;
		break;
	}
	case 196: {			/* getdirentries(fd, buf, n, basep) */
		unsigned fd = tf_arg1(r), buf = tf_arg2(r), nb = tf_arg3(r), basep = tf_arg4(r);
		struct kfd *fp;
		char name[48];
		unsigned elba, esize, pos;
		int xflags, rv, namlen, reclen;

		if (fd >= NFD || !cur->uk_fds[fd].used ||
		    cur->uk_fds[fd].type != FD_DIR) {
			tf_ret(r) = (unsigned)-EBADF;
			break;
		}
		if (!user_ok(buf, nb) || nb < 16) {
			tf_ret(r) = (unsigned)-EINVAL;
			break;
		}
		fp = &cur->uk_fds[fd];
		if (fp->vp != 0) {
			int rv2, namlen2, reclen2, isd2 = 0;

			rv2 = fp->vp->ops->readdir(fp->vp, &fp->off, name,
			    &isd2);
			if (rv2 < 0) {
				tf_ret(r) = (unsigned)-EIO;
				break;
			}
			if (basep != 0 && user_ok(basep, 4))
				*(unsigned *)basep = 0;
			if (rv2 > 0) {
				tf_ret(r) = 0;
				break;
			}
			namlen2 = strlen(name);
			reclen2 = (8 + namlen2 + 1 + 3) & ~3;
			if ((unsigned)reclen2 > nb) {
				tf_ret(r) = (unsigned)-EINVAL;
				break;
			}
			bzero((char *)buf, reclen2);
			*(unsigned *)(buf + 0) = fp->off;
			*(unsigned short *)(buf + 4) = reclen2;
			((char *)buf)[6] = isd2 ? 4 : 8;
			((char *)buf)[7] = namlen2;
			bcopy(name, (char *)buf + 8, namlen2 + 1);
			tf_ret(r) = reclen2;
			break;
		}
		pos = fp->dpos;
		rv = iso_readdir(fp->lba, fp->dsize, &pos, name, &elba,
		    &esize, &xflags);
		if (rv < 0) {
			tf_ret(r) = (unsigned)-EIO;
			break;
		}
		if (basep != 0 && user_ok(basep, 4))
			*(unsigned *)basep = 0;
		if (rv > 0) {		/* end of directory */
			fp->dpos = pos;
			tf_ret(r) = 0;
			break;
		}
		namlen = strlen(name);
		reclen = (8 + namlen + 1 + 3) & ~3;
		if ((unsigned)reclen > nb) {
			tf_ret(r) = (unsigned)-EINVAL;
			break;
		}
		bzero((char *)buf, reclen);
		*(unsigned *)(buf + 0) = elba;		/* d_fileno */
		*(unsigned short *)(buf + 4) = reclen;	/* d_reclen */
		((char *)buf)[6] = (xflags & 2) ? 4 : 8;	/* d_type */
		((char *)buf)[7] = namlen;		/* d_namlen */
		bcopy(name, (char *)buf + 8, namlen + 1);
		fp->dpos = pos;
		tf_ret(r) = reclen;
		break;
	}
	case 199: {			/* lseek(fd, off, whence) */
		unsigned fd = tf_arg1(r), off = tf_arg2(r), wh = tf_arg3(r);
		struct vnode *lvp;

		/*
		 * §7.2.1 step 1: lseek is a pure fd-table operation, so it
		 * leaves the BKL.  Under fd_lock we validate the descriptor
		 * and pin the vnode; getattr() (only needed for SEEK_END) is
		 * then called with the BKL dropped because it goes to the
		 * backend (ISO / buffer cache).  The offset is committed back
		 * only if the descriptor still names the same vnode.
		 * Non-vnode fd types (tmpfs/dir/dev/...) only read kernel-side
		 * fields and stay under the BKL: tmpfs has no node lock yet
		 * (§7.2.1 item 4), and the BKL still serialises those paths.
		 */
		/* 中文：§7.2.1 第 1 条摘 BKL 的路径：lseek 纯 fd 表操作。锁内校验 fd 并固定 vnode，getattr（仅
		 * SEEK_END 需要）在放掉 BKL 后调用（它会走 ISO/缓冲缓存）；只有 fd 仍指向同一 vnode
		 * 才回写偏移。tmpfs/目录/设备等非 vnode 类型只读内核字段，仍留在 BKL 内（tmpfs 尚无节点锁）。
		 */
		qspin_lock(fd_slot_lock(cur, fd));
		if (fd >= NFD || !cur->uk_fds[fd].used) {
			qspin_unlock(fd_slot_lock(cur, fd));
			tf_ret(r) = (unsigned)-EBADF;
			break;
		}
		lvp = cur->uk_fds[fd].vp;
		if (lvp == 0) {
			/* non-vnode (ramfs/dir/dev): only kernel-side fields */
			if (cur->uk_fds[fd].type == FD_DIR) {
				if (wh == 0)
					cur->uk_fds[fd].dpos = off;
				else if (wh == 1)
					cur->uk_fds[fd].dpos += off;
				else
					cur->uk_fds[fd].dpos = cur->uk_fds[fd].dsize;
				tf_ret(r) = cur->uk_fds[fd].dpos;
			} else {
				if (wh == 0)
					cur->uk_fds[fd].off = off;
				else if (wh == 1)
					cur->uk_fds[fd].off += off;
				else
					cur->uk_fds[fd].off = cur->uk_fds[fd].len;
				tf_ret(r) = cur->uk_fds[fd].off;
			}
			qspin_unlock(fd_slot_lock(cur, fd));
			break;
		}
		/*
		 * S463: SEEK_SET / SEEK_CUR only change this descriptor's own
		 * offset; they never need the vnode or a backend.  Doing the
		 * arithmetic under the slot lock keeps the hot path purely
		 * per-slot - no vn_ref/vn_put (shared vfs_lock) and no getattr
		 * (shared vnode lock), so sibling threads on *different*
		 * descriptors really run in parallel.  fdbench mode 6 used to
		 * call getattr() on the shared /bin/ls vnode on every lseek,
		 * which made six threads on six cores no faster than one, and
		 * with smpbal's migrations slower than one.
		 * 中文：SEEK_SET/SEEK_CUR 只改本描述符自己的偏移，根本不需要
		 * vnode 或后端。在槽锁内做算术，热路径就只碰本槽——不做
		 * vn_ref/vn_put（共享 vfs 锁）、不做 getattr（共享 vnode 锁），
		 * 不同描述符的兄弟线程才能真正并行。fdbench mode 6 以前每次
		 * lseek 都对同一个 /bin/ls vnode 调 getattr，于是六线程六核不比
		 * 单核快，配上 smpbal 迁移后甚至更慢。
		 */
		if (wh != 2) {
			if (wh == 0)
				cur->uk_fds[fd].off = off;
			else
				cur->uk_fds[fd].off += off;
			tf_ret(r) = cur->uk_fds[fd].off;
			qspin_unlock(fd_slot_lock(cur, fd));
			break;
		}
		/* SEEK_END needs the file size: pin, drop the BKL, getattr. */
		{
			unsigned mode = 0, size = 0;
			int had;

			vn_ref(lvp);
			qspin_unlock(fd_slot_lock(cur, fd));
			had = smp_bkl_try_drop();
			lvp->ops->getattr(lvp, &mode, &size);
			if (had)
				smp_bkl_enter();
			qspin_lock(fd_slot_lock(cur, fd));
			if (cur->uk_fds[fd].vp == lvp) {
				cur->uk_fds[fd].off = size;
				tf_ret(r) = cur->uk_fds[fd].off;
			} else
				tf_ret(r) = (unsigned)-EBADF;
			qspin_unlock(fd_slot_lock(cur, fd));
			vn_put(lvp);
			break;
		}
	}
	case 89:			/* getdtablesize */
		tf_ret(r) = NFD;
		break;
	case 197: {			/* mmap(addr, len, prot, flags, fd) */
		int rv = do_mmap(tf_arg1(r), tf_arg2(r), (int)tf_arg3(r), (int)tf_arg4(r),
		    (int)tf_arg5(r));

		tf_ret(r) = (unsigned)rv;
		break;
	}
	case 73:			/* munmap(addr, len) */
		tf_ret(r) = (unsigned)do_munmap(tf_arg1(r), tf_arg2(r));
		break;
	case 74:			/* mprotect(addr, len, prot) */
		tf_ret(r) = 0;		/* pages are mapped eagerly with prot */
		break;
	case 65:			/* msync(addr, len) */
		tf_ret(r) = (unsigned)do_msync(tf_arg1(r), tf_arg2(r));
		break;
	case 7:				/* wait4(pid, status, options, rusage) */
		do_wait4((int)tf_arg1(r), tf_arg2(r), (int)tf_arg3(r), r);
		break;
	case 2:				/* fork */
		tf_ret(r) = (unsigned)do_fork(r);
		break;
	case 66:			/* vfork */
		tf_ret(r) = (unsigned)do_vfork(r);
		break;
	case 92: {			/* fcntl(fd, cmd, arg) */
		int fd = (int)tf_arg1(r), cmd = (int)tf_arg2(r), arg = (int)tf_arg3(r);

		if (fd < 0 || fd >= NFD || !cur->uk_fds[fd].used) {
			tf_ret(r) = (unsigned)-EBADF;
			break;
		}
		if (cmd == 0) {		/* F_DUPFD: lowest free fd >= arg */
			int newfd;

			/*
			 * §7.2.1 item 7: scan, copy and reference bump in one
			 * fd_lock section.  If the source descriptor is
			 * closed on another CPU (close(2) drops the BKL) in
			 * between, its vnode reference could reach zero and
			 * fd_ref() would resurrect a freed vnode.
			 * 中文：扫描、拷贝与引用递增在同一段 fd_lock 内。若源描述符
			 * 被另一个核关掉（close(2) 会放掉 BKL）而夹在中间，它的
			 * vnode 引用会降到 0，fd_ref() 就会复活已释放的 vnode。
			 */
			qspin_lock(fd_lock_of(cur));
			if (!cur->uk_fds[fd].used) {
				qspin_unlock(fd_lock_of(cur));
				tf_ret(r) = (unsigned)-EBADF;
				break;
			}
			for (newfd = arg; newfd < NFD; newfd++)
				if (!cur->uk_fds[newfd].used)
					break;
			if (newfd >= NFD) {
				qspin_unlock(fd_lock_of(cur));
				tf_ret(r) = (unsigned)-EMFILE;
				break;
			}
			/*
			 * S470 step 3 of §7.14.24: hold both slots, always in
			 * ascending index order so this cannot cycle with a
			 * path that takes a single slot (close) or with the
			 * other two-slot sites below.  `fd' is the source and
			 * `newfd' was a free slot, so the two differ.
			 */
			if (fd < newfd) {
				qspin_lock(fd_slot_lock(cur, fd));
				qspin_lock(fd_slot_lock(cur, newfd));
			} else {
				qspin_lock(fd_slot_lock(cur, newfd));
				qspin_lock(fd_slot_lock(cur, fd));
			}
			if (!cur->uk_fds[fd].used) {
				qspin_unlock(fd_slot_lock(cur, newfd));
				qspin_unlock(fd_slot_lock(cur, fd));
				qspin_unlock(fd_lock_of(cur));
				tf_ret(r) = (unsigned)-EBADF;
				break;
			}
			cur->uk_fds[newfd] = cur->uk_fds[fd];
			fd_ref(&cur->uk_fds[newfd]);
			if (cur->uk_fds[newfd].type == FD_PIPE &&
			    cur->uk_fds[newfd].pipeidx >= 0)
				pipe_addref(&pipes[cur->uk_fds[newfd].pipeidx],
				    cur->uk_fds[newfd].rw);
			if (cur->uk_fds[newfd].type == FD_SOCKET &&
			    cur->uk_fds[newfd].sockidx >= 0)
				net_socket_addref(cur->uk_fds[newfd].sockidx);
			qspin_unlock(fd_slot_lock(cur, newfd));
			qspin_unlock(fd_slot_lock(cur, fd));
			qspin_unlock(fd_lock_of(cur));
			tf_ret(r) = newfd;
			break;
		}
		/*
		 * S576: F_GETFL used to answer 0 for every descriptor, which made
		 * fdopen(fd, "r+") fail its access-mode subset check
		 * (F_GETFL & O_ACCMODE == O_RDONLY) and return NULL - ranlib
		 * then crashed in fseek(NULL).  Report the open(2) flags kept in
		 * kfd.flags; F_SETFL updates the settable bits only.
		 */
		if (cmd == 1) {		/* F_GETFD: no FD_CLOEXEC yet */
			tf_ret(r) = 0;
			break;
		}
		if (cmd == 2) {		/* F_SETFD */
			tf_ret(r) = 0;
			break;
		}
		if (cmd == 3) {		/* F_GETFL: file status flags */
			tf_ret(r) = (unsigned)cur->uk_fds[fd].flags;
			break;
		}
		if (cmd == 4) {		/* F_SETFL: O_APPEND / O_NONBLOCK */
			cur->uk_fds[fd].flags =
			    (cur->uk_fds[fd].flags & O_ACCMODE) |
			    (arg & (O_APPEND | O_NONBLOCK));
			tf_ret(r) = 0;
			break;
		}
		tf_ret(r) = (unsigned)-EINVAL;
		break;
	}
	case 41: {			/* dup(fd) */
		int from = (int)tf_arg1(r), to;

		if (from < 0 || from >= NFD || !cur->uk_fds[from].used) {
			tf_ret(r) = (unsigned)-EBADF;
			break;
		}
		/* §7.2.1 item 7: scan, copy and reference bump under fd_lock. */
		/* 中文：§7.2.1 第 7 条：扫描、拷贝与引用递增都在 fd_lock 内。 */
		qspin_lock(fd_lock_of(cur));
		if (!cur->uk_fds[from].used) {
			qspin_unlock(fd_lock_of(cur));
			tf_ret(r) = (unsigned)-EBADF;
			break;
		}
		for (to = 3; to < NFD; to++)
			if (!cur->uk_fds[to].used)
				break;
		if (to >= NFD) {
			qspin_unlock(fd_lock_of(cur));
			tf_ret(r) = (unsigned)-EMFILE;
			break;
		}
		/* S470 step 3 of §7.14.24: both slots, ascending index. */
		if (from < to) {
			qspin_lock(fd_slot_lock(cur, from));
			qspin_lock(fd_slot_lock(cur, to));
		} else {
			qspin_lock(fd_slot_lock(cur, to));
			qspin_lock(fd_slot_lock(cur, from));
		}
		if (!cur->uk_fds[from].used) {
			qspin_unlock(fd_slot_lock(cur, to));
			qspin_unlock(fd_slot_lock(cur, from));
			qspin_unlock(fd_lock_of(cur));
			tf_ret(r) = (unsigned)-EBADF;
			break;
		}
		cur->uk_fds[to] = cur->uk_fds[from];
		fd_ref(&cur->uk_fds[to]);
		if (cur->uk_fds[to].type == FD_PIPE && cur->uk_fds[to].pipeidx >= 0)
			pipe_addref(&pipes[cur->uk_fds[to].pipeidx],
			    cur->uk_fds[to].rw);
		if (cur->uk_fds[to].type == FD_SOCKET &&
		    cur->uk_fds[to].sockidx >= 0)
			net_socket_addref(cur->uk_fds[to].sockidx);
		qspin_unlock(fd_slot_lock(cur, to));
		qspin_unlock(fd_slot_lock(cur, from));
		qspin_unlock(fd_lock_of(cur));
		tf_ret(r) = to;
		break;
	}
	case 42: {			/* pipe(fds) */
		struct pipe *pp;
		unsigned fds[2];
		int i, nfd = 0;

		if (!user_ok(tf_arg1(r), 2 * sizeof(int))) {
			tf_ret(r) = (unsigned)-EFAULT;
			break;
		}
		pp = pipe_alloc();
		if (pp == 0) {
			tf_ret(r) = (unsigned)-EMFILE;
			break;
		}
		qspin_lock(&pipe_lock);
		pp->readers = 1;
		pp->writers = 1;
		qspin_unlock(&pipe_lock);
		/* §7.2.1 item 7: claim under fd_lock (see fd_alloc()). */
		/* 中文：§7.2.1 第 7 条：在 fd_lock 内认领（见 fd_alloc()）。 */
		qspin_lock(fd_lock_of(cur));
		for (i = 3; i < NFD && nfd < 2; i++) {
			qspin_lock(fd_slot_lock(cur, i));
			if (!cur->uk_fds[i].used) {
				fds[nfd++] = i;
				bzero(&cur->uk_fds[i], sizeof(cur->uk_fds[i]));
				cur->uk_fds[i].used = 1;
				cur->uk_fds[i].type = FD_PIPE;
				cur->uk_fds[i].pipeidx = pp - pipes;
				cur->uk_fds[i].d = 0;
				cur->uk_fds[i].len = 0;
				cur->uk_fds[i].off = 0;
				cur->uk_fds[i].lba = 0;
				cur->uk_fds[i].dsize = 0;
				cur->uk_fds[i].dpos = 0;
				cur->uk_fds[i].rw = (nfd == 1) ? 1 : 2;
				/* S576: read end O_RDONLY, write end O_WRONLY */
				cur->uk_fds[i].flags = (nfd == 1) ?
				    O_RDONLY : O_WRONLY;
			}
			qspin_unlock(fd_slot_lock(cur, i));
		}
		qspin_unlock(fd_lock_of(cur));
		if (nfd < 2) {
			qspin_lock(&pipe_lock);
			pp->used = 0;
			qspin_unlock(&pipe_lock);
			tf_ret(r) = (unsigned)-EMFILE;
			break;
		}
		((int *)tf_arg1(r))[0] = fds[0];
		((int *)tf_arg1(r))[1] = fds[1];
		tf_ret(r) = 0;
		break;
	}
	case 90: {			/* dup2(from, to) */
		int from = (int)tf_arg1(r), to = (int)tf_arg2(r);

		if (from < 0 || from >= NFD || to < 0 || to >= NFD ||
		    !cur->uk_fds[from].used) {
			tf_ret(r) = (unsigned)-EBADF;
			break;
		}
		if (from == to) {
			tf_ret(r) = to;
			break;
		}
		fd_close(to);
		/*
		 * §7.2.1 item 7: the descriptor copy and its reference bump are
		 * one fd_lock section, and `from` is revalidated inside it --
		 * another thread of this process may have closed it (close(2)
		 * runs with the BKL dropped) between the check above and here.
		 * Holding the BKL around this pair is not enough any more:
		 * fd_close_common() releases a slot without it.
		 * 中文：描述符拷贝与引用递增在同一段 fd_lock 内，并在锁内重新校验
		 * from——本进程的另一个线程可能在上面那次检查之后把它关掉
		 * （close(2) 在 BKL 外运行）。只在这对操作外面拿 BKL 已经不够：
		 * fd_close_common() 归还槽位时并不持 BKL。
		 */
		qspin_lock(fd_lock_of(cur));
		/*
		 * S470 step 3 of §7.14.24: `from` and `to` are both needed, so
		 * take both slots in ascending index order (from != to -- the
		 * equal case returned above).  `fd_close(to)` already ran, so
		 * `to` is free unless another thread claimed it in between;
		 * overwriting it is the documented dup2 semantic, and the
		 * table lock still serialises every claim path.
		 */
		if (from < to) {
			qspin_lock(fd_slot_lock(cur, from));
			qspin_lock(fd_slot_lock(cur, to));
		} else {
			qspin_lock(fd_slot_lock(cur, to));
			qspin_lock(fd_slot_lock(cur, from));
		}
		if (!cur->uk_fds[from].used) {
			qspin_unlock(fd_slot_lock(cur, to));
			qspin_unlock(fd_slot_lock(cur, from));
			qspin_unlock(fd_lock_of(cur));
			tf_ret(r) = (unsigned)-EBADF;
			break;
		}
		cur->uk_fds[to] = cur->uk_fds[from];
		fd_ref(&cur->uk_fds[to]);
		if (cur->uk_fds[to].type == FD_PIPE && cur->uk_fds[to].pipeidx >= 0)
			pipe_addref(&pipes[cur->uk_fds[to].pipeidx],
			    cur->uk_fds[to].rw);
		if (cur->uk_fds[to].type == FD_SOCKET &&
		    cur->uk_fds[to].sockidx >= 0)
			net_socket_addref(cur->uk_fds[to].sockidx);
		qspin_unlock(fd_slot_lock(cur, to));
		qspin_unlock(fd_slot_lock(cur, from));
		qspin_unlock(fd_lock_of(cur));
		tf_ret(r) = to;
		break;
	}
	case 10: {			/* unlink(path) */
		char path[128];

		if (path_arg(tf_arg1(r), path, sizeof(path)) < 0) {
			tf_ret(r) = (unsigned)-EFAULT;
			break;
		}
		tf_ret(r) = (unsigned)vfs_remove(path, 0);
		break;
	}
	case 128: {			/* rename(old, new) */
		char oldp[128], newp[128];

		if (path_arg(tf_arg1(r), oldp, sizeof(oldp)) < 0 ||
		    path_arg(tf_arg2(r), newp, sizeof(newp)) < 0) {
			tf_ret(r) = (unsigned)-EFAULT;
			break;
		}
		tf_ret(r) = (unsigned)vfs_rename(oldp, newp);
		break;
	}
	case 9:				/* link: no hard links yet */
		tf_ret(r) = (unsigned)-EROFS;
		break;
	case 15:			/* chmod: modes are fixed for now */
		tf_ret(r) = 0;
		break;
	case 136: {			/* mkdir(path, mode) */
		char path[128];
		struct vnode *vp = 0;
		int rv;

		if (path_arg(tf_arg1(r), path, sizeof(path)) < 0) {
			tf_ret(r) = (unsigned)-EFAULT;
			break;
		}
		rv = vfs_create(path, 1, &vp);
		if (vp)
			vn_put(vp);
		tf_ret(r) = (unsigned)rv;
		break;
	}
	case 137: {			/* rmdir(path) */
		char path[128];

		if (path_arg(tf_arg1(r), path, sizeof(path)) < 0) {
			tf_ret(r) = (unsigned)-EFAULT;
			break;
		}
		tf_ret(r) = (unsigned)vfs_remove(path, 1);
		break;
	}
	case 12: {			/* chdir(path) */
		char path[128];
		struct vnode *vp = 0;
		int rv;

		if (path_arg(tf_arg1(r), path, sizeof(path)) < 0) {
			tf_ret(r) = (unsigned)-EFAULT;
			break;
		}
		rv = vfs_namei(path, &vp);
		if (rv < 0) {
			tf_ret(r) = (unsigned)rv;
			break;
		}
		if (vp->type != VDIR) {
			vn_put(vp);
			tf_ret(r) = (unsigned)-ENOTDIR;
			break;
		}
		vn_put(vp);
		bcopy(path, cur->uk_p_cwd, sizeof(cur->uk_p_cwd));
		tf_ret(r) = 0;
		break;
	}
	case 326: {			/* getcwd(buf, len) */
		unsigned buf = tf_arg1(r), len = tf_arg2(r);
		unsigned n = strlen(cur->uk_p_cwd) + 1;

		if (len < n) {
			tf_ret(r) = (unsigned)-ERANGE;
			break;
		}
		if (!user_ok(buf, n)) {
			tf_ret(r) = (unsigned)-EFAULT;
			break;
		}
		bcopy(cur->uk_p_cwd, (void *)buf, n);
		tf_ret(r) = buf;
		break;
	}
	case 116: {			/* gettimeofday(timeval *, timezone *) */
		unsigned tvp = tf_arg1(r), tzp = tf_arg2(r);
		struct timeval tv;

		if (tvp != 0 && !user_ok(tvp, sizeof(tv))) {
			tf_ret(r) = (unsigned)-EFAULT;
			break;
		}
		if (tzp != 0 && !user_ok(tzp, 8)) {
			tf_ret(r) = (unsigned)-EFAULT;
			break;
		}
		tv.tv_sec = rtc_epoch();
		tv.tv_usec = 0;
		if (tvp != 0)
			bcopy(&tv, (void *)tvp, sizeof(tv));
		if (tzp != 0)
			bzero((void *)tzp, 8);
		tf_ret(r) = 0;
		break;
	}
	case 164: {			/* uname(struct utsname *) */
		unsigned buf = tf_arg1(r);
		struct utsname *up = (struct utsname *)buf;

		if (!user_ok(buf, sizeof(*up))) {
			tf_ret(r) = (unsigned)-EFAULT;
			break;
		}
		bzero(up, sizeof(*up));
		bcopy("BSD45", up->sysname, sizeof("BSD45"));
		bcopy("bsd45", up->nodename, sizeof("bsd45"));
		bcopy("1.0", up->release, sizeof("1.0"));
		bcopy("4.4BSD-Lite2 " MACHINE " ELF kernel", up->version,
		    sizeof("4.4BSD-Lite2 " MACHINE " ELF kernel"));
		bcopy(MACHINE, up->machine, sizeof(MACHINE));
		tf_ret(r) = 0;
		break;
	}
	case 440:			/* thread_create(entry,arg,stack) */
		tf_ret(r) = (unsigned)thread_create(r);
		break;
	case 441:			/* thread_exit(code) */
		thread_exit_current((int)tf_arg1(r));
		tf_ret(r) = 0;
		break;
	case 442:			/* thread_join(tid) */
		tf_ret(r) = (unsigned)thread_join((int)tf_arg1(r), r);
		break;
	case 443:			/* thread_self() */
		tf_ret(r) = (unsigned)thread_self();
		break;
	case 444:			/* thread_yield() */
		thread_yield(r);
		tf_ret(r) = 0;
		break;
	case 445:			/* thread_detach(tid) */
		tf_ret(r) = (unsigned)thread_detach((int)tf_arg1(r));
		break;
	case 446:			/* sched_setprio(prio): 0 lowest .. 19 highest */
		if (cur_thread != 0 && (int)tf_arg1(r) >= 0 && (int)tf_arg1(r) < NPRIO) {
			cur_thread->t_prio = (int)tf_arg1(r);
			cur_thread->t_base_prio = (int)tf_arg1(r);
			cur_thread->t_curprio = sched_effective_prio(cur_thread);
			tf_ret(r) = 0;
			need_resched = 1;	/* re-evaluate after priority change */
		} else
			tf_ret(r) = (unsigned)-EINVAL;
		break;
	case 447:			/* sched_getprio() */
		tf_ret(r) = (unsigned)(cur_thread != 0 ?
		    sched_effective_prio(cur_thread) : PRI_NORMAL);
		break;
	case 448: {			/* kdebug(on): toggle KDEBUG prints (arg -1 = query) */
		int mode = (int)tf_arg1(r);
		int old = debug_kernel;

		if (mode == 0 || mode == 1)
			debug_kernel = mode;
		tf_ret(r) = (unsigned)old;
		break;
	}
	case 451: {			/* tgkill(tid, sig) - thread-directed */
		int tid = (int)tf_arg1(r), sig = (int)tf_arg2(r);
		struct kthread *t;

		if (sig <= 0 || sig >= NSIG) {
			tf_ret(r) = (unsigned)-EINVAL;
			break;
		}
		t = kthread_user_find(tid);
		if (t == 0) {
			tf_ret(r) = (unsigned)-ESRCH;
			break;
		}
		t->t_sig |= SIG_TO_MASK(sig);
		if (KT_BASE(t->t_state) == KT_BLOCK)
			sched_runnable(t, t->t_oncpu >= 0 ? t->t_oncpu :
			    cpu_id());
		proc_wake(t->t_proc);
		tf_ret(r) = 0;
		break;
	}
	case 450: {			/* access_w(const u16 *path) - W path */
#if KSTR_UTF16
		unsigned short ubuf[128], kbuf[128];
		struct kstr s;
		struct vnode *vp = 0;
		unsigned i, n = 0;

		for (i = 0; i < 128; i++) {
			if (!user_ok(tf_arg1(r) + i * 2, 2)) {
				tf_ret(r) = (unsigned)-EFAULT;
				break;
			}
			ubuf[i] = *(unsigned short *)(tf_arg1(r) + i * 2);
			if (ubuf[i] == 0)
				break;
			n++;
		}
		if (i >= 128 || n == 0) {
			tf_ret(r) = (unsigned)-EINVAL;
			break;
		}
		kstr_init(&s, kbuf, sizeof(kbuf));
		if (kstr_set_w(&s, ubuf, n * 2) < 0) {
			tf_ret(r) = (unsigned)-EINVAL;
			break;
		}
		i = (unsigned)vfs_namei_k(&s, &vp);
		if (vp != 0)
			vn_put(vp);
		tf_ret(r) = i;
#else
		tf_ret(r) = (unsigned)-ENOSYS;
#endif
		break;
	}

	/* ---- S577: fd readiness poll (select/poll backend) ------------ */
	case 470: {			/* fd_poll(fd, rw, block[, timeout_ticks]) */
		int fd = (int)tf_arg1(r), rw = (int)tf_arg2(r);
		int block = (int)tf_arg3(r), pidx;
		struct kfd *fp;

		if (fd < 0 || fd >= NFD || (rw != 1 && rw != 2)) {
			tf_ret(r) = (unsigned)-EBADF;
			break;
		}
		qspin_lock(fd_slot_lock(cur, fd));
		fp = &cur->uk_fds[fd];
		if (!fp->used) {
			qspin_unlock(fd_slot_lock(cur, fd));
			tf_ret(r) = (unsigned)-EBADF;
			break;
		}
		if (fp->type == FD_SOCKET) {
			int ev = (rw == 1) ? 1 : 2;
			int rr, timeout = 0;

			if (block) {
				timeout = (int)tf_arg4(r);
				if (timeout == 0)
					timeout = -1;
				if (timeout < -1)
					timeout = -1;
			}
			qspin_unlock(fd_slot_lock(cur, fd));
			rr = net_sock_wait_ex(fd, (unsigned)ev, timeout, r, 1);
			if (rr == 0)
				tf_ret(r) = 1;
			else if (rr == -EWOULDBLOCK || rr == -ETIMEDOUT)
				tf_ret(r) = 0;
			else
				tf_ret(r) = (unsigned)rr;
			break;
		}
		if (fp->type != FD_PIPE) {
			qspin_unlock(fd_slot_lock(cur, fd));
			tf_ret(r) = 1;	/* regular files/devices are ready */
			break;
		}
		pidx = fp->pipeidx;
		qspin_unlock(fd_slot_lock(cur, fd));
		if (pidx < 0 || pidx >= NPIPE) {
			tf_ret(r) = (unsigned)-EBADF;
			break;
		}
		tf_ret(r) = (unsigned)pipe_poll(pidx, rw, block, r);
		break;
	}
	case 486: {			/* net_poll_wait(fds_events, n, timeout_ticks) */
		unsigned int fe[64];
		int n = (int)tf_arg2(r), timeout = (int)tf_arg3(r);

		if (n <= 0 || n > 64 || timeout < -1) {
			tf_ret(r) = (unsigned)-EINVAL;
			break;
		}
		if (!user_ok(tf_arg1(r), (unsigned)(n * sizeof(unsigned int))) ||
		    ucopyin((void *)tf_arg1(r), fe,
		    (unsigned)(n * sizeof(unsigned int))) != 0) {
			tf_ret(r) = (unsigned)-EFAULT;
			break;
		}
		tf_ret(r) = (unsigned)net_sock_wait_multi(fe, n, timeout, r);
		break;
	}

	/* ---- S300: KP-4/6/7 IPC and shared-page syscalls -------------- */
	case SYS_IPC_PORT_REGISTER:	/* port_register(port) */
		tf_ret(r) = (unsigned)port_register(tf_arg1(r));
		break;
	case SYS_IPC_PORT_RELEASE:	/* port_release(port) */
		tf_ret(r) = (unsigned)port_release(tf_arg1(r));
		break;
	case SYS_IPC_SEND: {		/* ipc_send(port, struct ipc_msg *) */
		struct ipc_msg m;
		int n;

		if (!user_ok(tf_arg2(r), sizeof(m))) {
			tf_ret(r) = (unsigned)-EFAULT;
			break;
		}
		bcopy((void *)tf_arg2(r), &m, sizeof(m));
		m.from = (unsigned)cur->uk_pid;	/* 内核填发送方 pid */
		/* 中文：会合优先——若有人阻塞在 recv，直接投递并唤醒，不入队。
		 * EN: rendezvous first - if someone is blocked in recv, deliver
		 * directly and wake them, bypassing the queue. */
		if (ipc_deliver_waiter(tf_arg1(r), &m)) {
			tf_ret(r) = 0;
			break;
		}
		n = ipc_send(tf_arg1(r), &m);
		tf_ret(r) = (unsigned)n;
		break;
	}
	case SYS_IPC_RECV: {		/* ipc_recv(port, struct ipc_msg *) */
		struct ipc_msg m;
		int n;

		if (!user_ok(tf_arg2(r), sizeof(m))) {
			tf_ret(r) = (unsigned)-EFAULT;
			break;
		}
		n = ipc_recv(tf_arg1(r), &m);
		if (n == 0) {
			bcopy(&m, (void *)tf_arg2(r), sizeof(m));
			tf_ret(r) = 0;
			break;
		}
		if (n != -EAGAIN) {	/* -EIO（服务退出）等：直接返回 */
			tf_ret(r) = (unsigned)n;
			break;
		}
		/* 中文：队列空且端口有属主——真正阻塞。保存完整 syscall 上下文到
		 * uk_regs，登记等待参数，然后调用 proc_sched 让出 CPU；发送方
		 * 或端口释放路径会写回 uk_regs.eax 并唤醒，恢复后如 syscall 返回。
		 * EN: empty queue with a live owner - block for real.  Save the full
		 * syscall context in uk_regs, record wait args, then proc_sched().
		 * The sender or port-release path writes uk_regs.eax and wakes us;
		 * on resume it looks like the syscall returned. */
		cur->uk_regs = *r;
		cur->uk_ipc_waiting = 1;
		cur->uk_ipc_port = tf_arg1(r);
		cur->uk_ipc_msguser = tf_arg2(r);
		kthread_block_tcb(0);
		proc_sched();
		/* 唤醒后从 uk_regs 恢复用户态，不会执行到这里 */
		break;
	}
	case SYS_IPC_MAP_SHARED:	/* map_shared(pid, va, pa, prot) */
		tf_ret(r) = (unsigned)map_shared(tf_arg1(r), tf_arg2(r), tf_arg3(r), tf_arg4(r));
		break;
	case SYS_IPC_UNMAP_SHARED:	/* unmap_shared(pid, va) */
		tf_ret(r) = (unsigned)unmap_shared(tf_arg1(r), tf_arg2(r));
		break;
	case SYS_IPC_PAGE_ALLOC:	/* ipc page_alloc() -> physical address */
		tf_ret(r) = vfs_page_alloc();
		break;
	case SYS_IPC_PAGE_FREE:		/* ipc page_free(pa) */
		vfs_page_free(tf_arg1(r));
		tf_ret(r) = 0;
		break;
	}

	/* S10.2: deliver one pending signal on the way back to user mode */
	if (cur != 0)
		sig_deliver(cur, r);
	return (0);
}


/*
 * Trap entry point (called from usermode_asm.s).  The old personality
 * subsystem (subsys/) is gone: syscalls dispatch straight to bsd45_syscall().
 */
/* 中文：陷阱入口：personality 子系统已删除，系统调用直接分发到 bsd45_syscall */
/* EN: Trap entry: the personality subsystem is gone, dispatch straight to bsd45_syscall */
void
syscall_dispatch(struct sysregs *r)
{

	/*
	 * S413: kernel entries serialise on the big kernel lock.  It is
	 * released on the way back to user mode and (via smp_bkl_drop) before
	 * any context switch, so a blocking syscall does not stall the other
	 * CPUs; user mode itself always runs unlocked, which is where the
	 * parallelism comes from.
	 * S413：内核入口统一进大内核锁；回用户态时释放，切换线程前由
	 * smp_bkl_drop 释放，所以阻塞系统调用不会拖住别的核；用户态本身始终
	 * 不带锁，并行度就来自这里。
	 */
	SCHED_WHERE(1);			/* S438: kernel entry, no lock yet */
	/* S463 probe: one increment per kernel entry, no printing. */
	{
		int scid = cpu_id();

		if (scid >= 0 && scid < MAXCPU) {
			sched_cpu[scid].sc_syscalls++;
			kern_cur_sysno[scid] = tf_sysno(r);
		}
		if (cur_thread != 0)
			cur_thread->t_syscalls++;
	}
	/*
	 * S441: count the entry first, then decide about the BKL.  The counter
	 * is what turns "内核态真并行" from a claim into a measurement, and the
	 * BKL-free path is the first place two cores can legitimately overlap
	 * inside the kernel.
	 * 中文：先记进入，再决定要不要 BKL。这个计数器把"内核态真并行"从一句
	 * 声明变成一次测量，而免 BKL 路径正是两个核第一次可以合法地在内核里重叠
	 * 的地方。
	 */
	{
		/*
		 * S441a: per-CPU, not a global tally.  kern_enter() marks this
		 * CPU as "inside the kernel"; the scheduler loop clears it when
		 * this entry blocks, so the value cannot drift upwards.
		 * 中文：每核标记而不是全局累加。kern_enter() 把本核标成"在内核里"，
		 * 入口一旦阻塞就由调度循环清掉，所以这个值不会一路漂高。
		 */
		kern_enter();
	}
	if (syscall_bkl_free(tf_sysno(r))) {
		kern_nobkl++;
		(void)bsd45_syscall(r);
		/*
		 * No softirq_dispatch() here: deferred work (AIO completions)
		 * is not audited for "runs while another core is in the
		 * kernel", and a getpid does not need it.  The next syscall
		 * that does take the BKL drains it; nothing is lost.
		 * 中文：这里不调 softirq_dispatch()：延迟工作（AIO 完成）还没有做过
		 * "另一个核也在内核里"的审计，而 getpid 也不需要它。下一个取 BKL 的
		 * 系统调用会排空，不会丢东西。
		 */
		kern_leave();
		kern_cur_sysno[cpu_id()] = 0;
		return;
	}
	/*
	 * S442 third path: the syscall body has its own BKL-free critical
	 * sections.  Skip the entry BKL, but still drain softirq on the way
	 * out (unlike the pure getpid-style whitelist above, these calls can
	 * queue deferred AIO work).
	 * 中文：S442 第三条通路：系统调用体内部已有免 BKL 临界区。入口跳过
	 * BKL，但出口仍排空 softirq（与上面 getpid 类纯白名单不同，这些调用
	 * 可能排队延迟 AIO 工作）。
	 */
	if (syscall_bkl_free_path(tf_sysno(r), r)) {
		kern_nobkl++;
		(void)bsd45_syscall(r);
		softirq_dispatch();
		kern_leave();
		kern_cur_sysno[cpu_id()] = 0;
		return;
	}
	smp_bkl_enter();
	(void)bsd45_syscall(r);		/* writes the result into tf_sysno(r) itself */
	/*
	 * Syscall exit is a safe point: drain deferred work before deciding
	 * whether to switch threads.
	 * 系统调用出口是安全点：先排空延迟工作，再决定是否切换线程。
	 */
	softirq_dispatch();
	/*
	 * S441a: leave before the preemption block below.  proc_sched() never
	 * returns, so this is the last chance to clear the mark on the normal
	 * path; the scheduler loop also clears it, which is what covers every
	 * blocking syscall that never reaches this line.
	 * 中文：在下面的抢占块之前离场。proc_sched() 永不返回，所以正常路径上
	 * 这里是最后一次清标记的机会；调度循环也会清，那才是"永远走不到这一行"
	 * 的阻塞型系统调用的兜底。
	 */
	kern_leave();
	/*
	 * Kernel-mode safe-point preemption: the syscall is complete, so the
	 * current user context can be saved and another thread scheduled.
	 * 内核态安全点抢占：系统调用已完成，可保存当前用户上下文并调度
	 * 其它线程；不在内核执行中途抢占。
	 */
	/* Safe point: returning to user mode.  A kernel critical section
	 * (preempt_cnt > 0) or an opted-out thread defers the switch. */
	if (need_resched && cur != 0 && cur_thread != 0 &&
	    cur_thread->t_preempt_cnt == 0 &&
	    cur_thread->t_base_ipl == 0 && cur_thread->t_preemptable) {
		need_resched = 0;
		if (cur->uk_state == P_STOPPED) {
			/* S577/gdb: park the sibling while the tracee is stopped. */
			if (cur_thread->t_tid == cur->uk_pid)
				cur->uk_regs = *r;
			else
				cur_thread->t_regs = *r;
			cur_thread->t_ptrace_stop = 1;
			cur_thread->t_wchan = 0;
			sched_unrunnable(cur_thread, KT_BLOCK);
			proc_sched();
		}
		if (cur_thread->t_tid == cur->uk_pid) {
			cur->uk_regs = *r;
			cur->uk_state = P_RUN;
		} else {
			cur_thread->t_regs = *r;
			/* S434: still on this CPU; the switch-out flips it. */
			cur_thread->t_state = KT_RUNNING;
		}
		/* proc_sched() drops the BKL itself before resuming a
		 * thread, and never returns. */
		proc_sched();
	}
	smp_bkl_exit();
}


/* 中文：安装系统调用门：委托 HAL 的 hal_syscall_gate_init 完成 IDT 设置 */
/* EN: Install the system-call gate: delegate to the HAL's hal_syscall_gate_init for IDT setup */
void
syscall_gate_init(void)
{

	hal_syscall_gate_init();
}
