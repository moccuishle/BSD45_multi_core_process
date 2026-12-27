/*
 * kern_proc.c - split out of kernel/sys/usermode.c (S534).
 * 由 usermode.c 按 4.5BSD 模块拆分，逻辑与拆分前逐行等价。
 */
#include <sys/um_private.h>

/* static forward declarations (same file only) */
static unsigned ps_str(char *buf, unsigned o, unsigned len, const char *s);
static unsigned ps_num(char *buf, unsigned o, unsigned len, unsigned v);


/*
 * S409: /dev/ps snapshot.  File scope (not function-static) so the read path
 * can re-render it at the start of every open; see the FD_PS branch.
 * S410: 32 KB, not 8 KB - NPROC is 1024 now and a row is ~24 bytes, so a
 * full table is ~24.6 KB and 8 KB would have truncated `ps` at ~340 rows.
 * /dev/ps 快照：放在文件作用域，读取路径才能在每次 open 时重新渲染。
 * S410：NPROC 已到 1024，单行约 24 字节，全表约 24.6KB，8KB 会在 340 行处
 * 截断，所以扩到 32KB。
 */
char	ps_snap_buf[32768];

int	ps_snap_len;


/* 中文：P2 /dev 伪文件读缓冲锁：ps_snap_buf / mbuf / vbuf 都是文件作用域静态量，两个进程同时读
 * /dev/ps、/dev/mounts 或 /dev/vmstat 会互相踩。只保护这些缓冲和渲染/拷贝，不跨后端、不等
 * BKL。
 */
/* EN: P2 /dev pseudo-file buffer lock: ps_snap_buf / mbuf / vbuf are file-scope statics, so
 * two processes reading /dev/ps, /dev/mounts or /dev/vmstat at once would stomp each other.
 * Guards only these buffers + render/copy, never a backend, never the BKL.
 */
struct qspinlock devbuf_lock;


/* struct process (sys/kprocess.h) is the authoritative kernel process object;
 * its tail carries the process runtime state (uk_ prefix). */

/*
 * Process table lives in a kernel VA window, not in .bss (that is what frees
 * NPROC from the loader's 0x90000 ceiling).  procs[i] / &procs[i] keep their
 * meaning: kern_table_alloc() hands back one contiguous block.
 *
 * The address matters twice over:
 *   - it must not sit inside CD_IMAGE_VA (0xFE400000 + up to 4 MB), which
 *     cd_map() re-maps on every exec.  Parking the table at 0xFE400000 made
 *     execve read argc 0, which is why S408 moved it to 0xFE340000;
 *   - 1024 slots need 1.77 MB, which does not fit the 768 KB gap between the
 *     zcomp pool and the CD window any more (S410).
 * So the table now lives at KVA_PROC_TABLE, below the kernel image, in a kernel
 * window whose page table is shared into every user page directory (see
 * user_pd_create).  S411 moved it down from 0xFED00000 to make room for the
 * 2 MB COW table that covers 4 GB of RAM; S524 moved the constant into
 * <machine/kva.h> so all four ports own their own value:
 *
 *   KVA_PROC_TABLE  1.77M  this process table (1024 x 1808)
 *   KVA_KSTACK      16 MB  kernel stacks, 1024 x 16 KB (kthread.h)
 *   KVA_KTHREAD_TABLE 1 MB TCB pool (kernel/thread/kthread.h)
 *   KVA_PAGE_REF    2 MB   COW refcount table (16-bit entries, 4 GB of RAM)
 *
 * None of these can collide with a CD image, a page-cache page or a user
 * mapping, and they sit above the 12 MB identity window locore builds.
 * 进程表放在内核 VA 窗口而不是 .bss，正是这一点让 NPROC 摆脱了引导器 0x90000
 * 的天花板；kern_table_alloc() 返回一段连续内存，procs[i] 语义不变。
 * S411 把表从 0xFED00000 下移到 0xFB000000，腾出空间给覆盖 4GB 的 2MB COW 表；
 * S524 把地址常量移入 <machine/kva.h>，四个端口各用自己的窗口。
 */
struct process	*procs;
/* S577: per-process fd table (NPROC x NFD kfds) in the KVA_FD_TABLE window. */
struct kfd	*fd_table;

/* S413: serialises slot allocation in the shared process table. */
static struct qspinlock	proc_table_lock;

int		next_pid = 2;


/* ---------------------------------------------------------------- pipes */

struct process *proc_find(int pid);


/* S471: cow_print() now also reports the fault-type profile (moved up next to
 * the counters it prints, so the two cannot drift apart). */

/* 中文：为进程 p 生成用户态内核执行载体线程（主线程），初始化线程与线程链表指针 */
/* EN: Spawn the main user-mode kernel thread for process p and initialize its thread list
 * pointers
 */
struct kthread *
proc_add_thread(struct process *p, int tid)
{
	struct kthread *t;

	t = kthread_user_spawn(p, tid);
	if (t == 0)
		return (0);
	/* kthread_user_spawn already linked t into p->uk_p_threads and
	 * bumped uk_p_nthreads; just record it as the running thread. */
	p->uk_p_thread = t;
	return (t);
}


/* 中文：进程表初始化：清零静态进程表（保留此入口以便引导顺序不变） */
/* EN: Process table init: zero the static table (kept as an entry point so the boot order is
 * unchanged).
 */
void
proc_table_init(void)
{

	user_layout_init();
	qspin_init(&proc_table_lock);
	qspin_init(&page_lock);
	qspin_init(&pipe_lock);
	/*
	 * S439: one fd-table lock per process slot (see fd_lock_of()).
	 * 中文：每个进程槽一把 fd 表锁（见 fd_lock_of()）。
	 */
	{
		int i;

		for (i = 0; i < NPROC; i++)
			qspin_init(&fd_tab_locks[i]);
	}
	qspin_init(&devbuf_lock);
	procs = (struct process *)kern_table_alloc(KVA_PROC_TABLE,
	    (unsigned)NPROC * (unsigned)sizeof(struct process));
	printf("usermode: %d proc slots at %x (%d KB)\n", NPROC,
	    (unsigned)KVA_PROC_TABLE, (NPROC * sizeof(struct process)) / 1024);
	/*
	 * S577: fd table lives outside struct process so NFD can be 64
	 * without growing the 1024-slot process table (see KVA_FD_TABLE).
	 */
	fd_table = (struct kfd *)kern_table_alloc(KVA_FD_TABLE,
	    (unsigned)NPROC * (unsigned)NFD * (unsigned)sizeof(struct kfd));
	printf("usermode: fd table at %x (%d fds/slot, %d KB)\n",
	    (unsigned)KVA_FD_TABLE, NFD,
	    (NPROC * NFD * (int)sizeof(struct kfd)) / 1024);
	/*
	 * S454/S463: the per-slot shard locks.  Allocated here (not .bss) so
	 * the image and atdevbase stay small; see KVA_FD_SLOT above.
	 */
	fd_slot_locks = (struct qspinlock *)kern_table_alloc(
	    KVA_FD_SLOT,
	    (unsigned)NPROC * FD_SLOT_LANES * (unsigned)sizeof(struct qspinlock));
	{
		int i, s;

		for (i = 0; i < NPROC; i++)
			for (s = 0; s < FD_SLOT_LANES; s++)
				qspin_init(&fd_slot_locks[i * FD_SLOT_LANES + s]);
	}
	printf("usermode: fd slot locks at %x (%d KB)\n", (unsigned)KVA_FD_SLOT,
	    (NPROC * FD_SLOT_LANES * (int)sizeof(struct qspinlock)) / 1024);
	page_runtime_ready = 1;
}


struct process *
proc_alloc(void)
{
	int i;

	/*
	 * S413: the process table is shared by every CPU, and two forks can
	 * run at the same time (fork itself serialises on the BKL, but a
	 * future fine-grained split would not).  The lock makes the scan +
	 * bzero + claim one step.  It is held only for the initialisation,
	 * never across a page allocation inside the caller.
	 */
	qspin_lock(&proc_table_lock);
	for (i = 0; i < NPROC; i++)
		if (procs[i].uk_state == P_FREE) {
			int fd;

			bzero(&procs[i], sizeof(procs[i]));
			procs[i].uk_fds = &fd_table[(unsigned)i * NFD];
			bzero(procs[i].uk_fds,
			    (unsigned)NFD * (unsigned)sizeof(struct kfd));
			procs[i].uk_p_cwd[0] = '/';
			procs[i].uk_p_cwd[1] = 0;
			procs[i].uk_p_mmap_base = mmap_base;
			for (fd = 0; fd < 3; fd++) {
				procs[i].uk_fds[fd].used = 1;
				procs[i].uk_fds[fd].type = FD_CONSOLE;
				procs[i].uk_fds[fd].rw = (fd == 0) ? 1 : 2;
				/* S576: fcntl(F_GETFL) = O_RDONLY/O_WRONLY */
				procs[i].uk_fds[fd].flags = (fd == 0) ? 0 : 1;
				procs[i].uk_fds[fd].pipeidx = -1;
				procs[i].uk_fds[fd].node = -1;
			}
			/* still P_FREE until the caller sets P_RUN: a second
			 * allocator must not see this slot as free, so mark
			 * it with a private state here. */
			procs[i].uk_state = P_ALLOC;
			qspin_unlock(&proc_table_lock);
			return (&procs[i]);
		}
	qspin_unlock(&proc_table_lock);
	return (0);
}


/*
 * S15: remember a short process name for /dev/ps ("comm").  The kernel does
 * not keep argv around, so the executable's basename is the best we have.
 */
/* 中文：记录进程的可执行文件基名到 p_comm（用于 /dev/ps），内核不保留 argv */
/* EN: Record the executable basename of a path into p_comm for /dev/ps; the kernel does not
 * keep argv
 */
void
proc_setcomm(struct process *p, const char *path)
{
	const char *base, *s;
	int i;

	base = path;
	for (s = path; *s; s++)
		if (*s == '/')
			base = s + 1;
	bzero(p->uk_p_comm, sizeof(p->uk_p_comm));
	for (i = 0; i < (int)sizeof(p->uk_p_comm) - 1 && base[i] != 0; i++)
		p->uk_p_comm[i] = base[i];
}


/* 中文：按 pid 查找进程：找到返回进程指针，否则 0 */
/* EN: Find a process by pid, returning its pointer or 0 */
struct process *
proc_find(int pid)
{
	int i;

	for (i = 0; i < NPROC; i++)
		if (procs[i].uk_state != P_FREE && procs[i].uk_pid == pid)
			return (&procs[i]);
	return (0);
}


/*
 * 中文：S300 KP-7 桥接——返回进程 pid 的页目录物理地址（找不到返回 0）。
 * EN: S300 KP-7 bridge: return the page-directory physical address of process
 * pid (0 if not found).
 */
unsigned
proc_pd_by_pid(unsigned pid)
{
	struct process *p = proc_find((int)pid);

	return (p != 0 ? p->uk_pd : 0);
}


/* 中文：S300——当前进程的 pid（无用户进程上下文时返回 0） */
/* EN: S300: pid of the current process (0 if no user process context). */
unsigned
proc_cur_pid(void)
{

	return (cur != 0 ? (unsigned)cur->uk_pid : 0);
}


/* 中文：统计指定 pid 的子进程数量 */
/* EN: Count the number of child processes of a given pid */
int
proc_children(int pid)
{
	int i, n = 0;

	for (i = 0; i < NPROC; i++)
		if (procs[i].uk_state != P_FREE && procs[i].uk_ppid == pid)
			n++;
	return (n);
}


/* ---- S13: render the process table for the /dev/ps pseudo file ---- */

/* 中文：把字符串 s 追加到缓冲区 buf 的偏移 o 处（留一字节余量），返回新偏移 */
/* EN: Append string s to buffer buf at offset o (leaving one byte of slack), returning the new
 * offset
 */
static unsigned
ps_str(char *buf, unsigned o, unsigned len, const char *s)
{

	while (*s && o + 1 < len)
		buf[o++] = *s++;
	return (o);
}


/* 中文：把无符号数 v 以十进制追加到缓冲区 buf 的偏移 o 处，返回新偏移 */
/* EN: Append unsigned value v in decimal to buffer buf at offset o, returning the new offset */
static unsigned
ps_num(char *buf, unsigned o, unsigned len, unsigned v)
{
	char num[12];
	int n = 0;

	if (v == 0)
		num[n++] = '0';
	while (v > 0) {
		num[n++] = '0' + (v % 10);
		v /= 10;
	}
	while (n > 0 && o + 1 < len)
		buf[o++] = num[--n];
	return (o);
}


/* 中文：为 /dev/ps 生成进程表文本：逐进程列出 pid、ppid、pgrp、状态与 comm，NUL 结尾并返回长度 */
/* EN: Render the process table text for /dev/ps: list pid, ppid, pgrp, state and comm per
 * process, NUL-terminate and return the length
 */
int
proc_list_text(char *buf, unsigned len)
{
	unsigned o = 0;
	int i;

	for (i = 0; i < NPROC; i++) {
		const char *st;

		if (procs[i].uk_state == P_FREE)
			continue;
		switch (procs[i].uk_state) {
		case P_RUN:	st = "RUN"; break;
		case P_BLOCKED:	st = "BLOCK"; break;
		case P_ZOMBIE:	st = "ZOMB"; break;
		case P_STOPPED:	st = "STOP"; break;
		default:	st = "?"; break;
		}
		o = ps_num(buf, o, len, (unsigned)procs[i].uk_pid);
		o = ps_str(buf, o, len, " ");
		o = ps_num(buf, o, len, (unsigned)procs[i].uk_ppid);
		o = ps_str(buf, o, len, " ");
		o = ps_num(buf, o, len, (unsigned)procs[i].p_pgrp);
		o = ps_str(buf, o, len, " ");
		o = ps_str(buf, o, len, st);
		o = ps_str(buf, o, len, " ");
		o = ps_str(buf, o, len, procs[i].uk_p_comm);
		o = ps_str(buf, o, len, "\n");
	}
	if (o < len)
		buf[o] = 0;
	return ((int)o);
}
