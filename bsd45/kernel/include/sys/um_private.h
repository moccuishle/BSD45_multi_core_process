/*
 * um_private.h - private interface shared by the files split out of
 * kernel/sys/usermode.c (S534).  Not a public header: it carries the
 * macros, private types and cross-module state that used to be file-scope
 * in usermode.c.
 */
#ifndef _SYS_UM_PRIVATE_H_
#define _SYS_UM_PRIVATE_H_

/*
 * usermode.c - S3: ramfs + ELF exec with argv/envp + int 0x80 syscalls.
 *
 * A deliberately small VFS: a read-only ramfs table built from the
 * userland images embedded in the kernel.  execve() builds a fresh page
 * directory for the new image, copies argv/envp onto the new user stack
 * and switches CR3 from the syscall path.  This is the bridge to the
 * real 4.4BSD VFS/vm_map work later.
 *
 * Syscall convention (matches 4.4BSD i386 numbers):
 *	%eax	number
 *	%ebx %ecx %edx %esi %edi	arguments
 *	int	$0x80
 * On error %eax holds -errno; the libc stubs translate that to -1/errno.
 */

#include <sys/param.h>
#include <sys/systm.h>
#include <sys/kdebug.h>
#include <sys/types.h>
#include <sys/kprocess.h>
#include <sys/user.h>
#include <sys/termios.h>
#include <sys/ttycom.h>
#include <sys/utsname.h>
#include <sys/time.h>

#include <vm/vm.h>
#include <vm/vm_page.h>
#include <vm/vm_kern.h>
#include <vm/mem_plan.h>

#include <machine/kva.h>	/* S488: kernel VA windows */
#include "sys/pmap_as.h"	/* P3: user page tables are the port's business */
#include "sys/phy_page.h"	/* P3: page allocator exported to the pmap layer */
#include <machine/sigframe.h>	/* S491: signal frame + sigreturn trampoline */
#include "arch/io.h"		/* cpu_relax/cpu_halt, resolved per port */

#include "atapi.h"
#include "isofs.h"
#include "vfs.h"
#include "sys/platform.h"
#include "thread/kthread.h"
#include "sys/smp.h"		/* S413: cpu_id(), per-CPU state, BKL */
#include "sys/kipc.h"		/* S300: IPC / shared-page syscalls */
/* context-switch hooks are declared in sys/platform.h */
#include "sys/platform.h"
#include "sys/platform.h"
#include "sys/platform.h"
#include "vm/zcomp.h"
#include "fs/uring.h"

#define	USER_LOAD	0x08048000

/* ---- constants and macros from usermode.c ---- */
#define	USER_STACK_TOP	0xBFC00000
#define	USER_STACK_SIZE	0x200000	/* S411: fixed 2 MB user stack */
#define	USER_ARG_PAGE	(USER_STACK_TOP - PAGE_SIZE)
#define	USER_ARGS_MAX	4096

#define	USER_HEAP_START	0x09000000
/*
 * S411: per-thread user stacks are 2 MB each and live in a dedicated 32 MB
 * window (16 tid slots, matching TID_STRIDE).  Stack pages are demand-paged.
 * S411：每线程 2MB 用户栈，放在 32MB 专用窗口（16 个 tid 槽，对应
 * TID_STRIDE），页面按需分配。
 */
#define	UTHREAD_STACK_BASE	0xB0000000
#define	UTHREAD_STACK_SIZE	0x200000
#define	UTHREAD_STACKS		16
/*
 * The user address space ends at 0xC0000000 (see PMAP_AS_USER_LIMIT in
 * <sys/pmap_as.h>); everything above is a kernel window shared into every
 * user directory, so fork/exit neither copy nor free it.  S411 moved the
 * process table and the stack pool below the old 0x3f6 boundary, which made
 * this distinction load-bearing.
 * 用户地址空间到 0xC0000000 为止（见 <sys/pmap_as.h> 的 PMAP_AS_USER_LIMIT）；
 * 以上全是共享给每个用户页目录的内核窗口，fork/exit 都不复制、不释放。
 */

/*
 * The per-CPU scratch windows (PD / PT / data page, and the alternate group)
 * moved to the port's pmap_as.c with the rest of the page-table manager.  All
 * layout hazards documented there still apply: the windows must stay clear of
 * the device window and every other fixed kernel object in the same 4 MB
 * system page table.
 * 每 CPU 暂存窗口（页目录/页表/数据页，以及另一组）随页表管理器一起移到了
 * the port's pmap_as.c；那里记录的全部布局禁忌仍然有效。
 */

#define	NFD		64	/* S577: PAL holds ~13 fds at CLR startup (was 16) */
#define	WNOHANG		1
#define	WUNTRACED	2
#define	MAXARG		128
#define	MAXENV		64
/*
 * Longest single argv/envp string execve() accepts, and the kernel buffer
 * the strings are copied into.  The old limit was a flat 128 bytes per
 * string, which rejected any exec whose command line carried a long path:
 * the in-guest gcc 2.3.3 builds its linker line from -L/usr/lib/gcc-lib/
 * i386-.../2.3.3, so `gcc foo.c -o foo` died with "cannot exec /usr/bin/ld:
 * Bad address" (EFAULT) before ld ever ran.  S574/port: 128 -> 512 per
 * string, 8 KB -> 16 KB of argument buffer.  S575-B: 512 -> 4096, because a
 * build recipe runs through `sh -c "..."` as ONE argument and `ar -rc
 * librotor_pal.a obj/... 62 objects` is a ~1.8 KB string; at 512 the child
 * shell could not even exec (make reported "Error 127").
 * 中文：单条 argv/envp 字符串上限与参数缓冲。原实现硬限 128 字节/串，
 * 带长路径的命令行（客机 gcc 2.3.3 的 -L.../gcc-lib/... 链接行）会被判
 * EFAULT，表现为 "cannot exec /usr/bin/ld: Bad address"。S575-B 再把单串
 * 上限从 512 提到 4096：构建配方是整条交给 `sh -c "..."` 的一个参数，
 * `ar -rc librotor_pal.a obj/...` 带 62 个目标约 1.8 KB，512 时子 shell
 * 根本 exec 不了，make 只报 "Error 127"。
 */
#define	EXEC_STRMAX	4096
#define	EXEC_ARGBUF	16384

/* 4.4BSD errno values we return */
#define	EPERM		1
#define	ENOENT		2
#define	ESRCH		3
#define	EINTR		4
#define	EIO		5
#define	ENXIO		6
#define	ENOEXEC		8
#define	EBADF		9
#define	ECHILD		10
#define	ENOMEM		12
#define	ERANGE		34
#define	EACCES		13
#define	EFAULT		14
#define	ENOTDIR		20
#define	EISDIR		21
#define	EINVAL		22
#define	EMFILE		24
#define	ENOTTY		25
#define	EROFS		30
#define	EAGAIN		35
#define	ENOSYS		78
#define	SCHED_WHERE(n)	(sched_where[cpu_id()] = (n))

#ifndef	O_RDONLY
#define	O_RDONLY	0x0000
#define	O_WRONLY	0x0001
#define	O_RDWR		0x0002
#define	O_ACCMODE	0x0003
#define	O_NONBLOCK	0x0004
#define	O_APPEND	0x0008
#define	O_CREAT		0x0200
#define	O_TRUNC		0x0400
#define	O_EXCL		0x0800
#endif

#define	FD_FILE	0
#define	FD_DIR	1
#define	FD_PIPE	2
#define	FD_CONSOLE	5
#define	FD_NULL		6	/* /dev/null */
#define	FD_ZERO		7	/* /dev/zero */
#define	FD_MOUNTS	8	/* /dev/mounts */
#define	FD_PS		9	/* /dev/ps */
#define	FD_VMSTAT	10	/* /dev/vmstat: S17 cache counters */
#define	FD_WD		11	/* /dev/wd0c: raw ATA sectors (mkfs.jlfs) */
#define	FD_SOCKET	12	/* BSD45 network socket */


/*
 * S17: mmap(2).  This port has no demand paging (a page fault stops the
 * machine), so mappings are populated eagerly:
 *	MAP_ANON            - fresh zeroed pages
 *	MAP_PRIVATE + file  - copy of each page cache page (writes are private)
 *	MAP_SHARED + file   - the page cache page itself; msync() writes back
 * The 4.5BSD argument list is (addr,len,prot,flags,fd,pad,pos); this port
 * takes the first five in registers and only supports pos == 0.
 */
#define	MAP_SHARED	0x0001
#define	MAP_PRIVATE	0x0002
#define	MAP_FIXED	0x0010
#define	MAP_ANON	0x1000
#define	PROT_READ	0x01
#define	PROT_WRITE	0x02
#define	PROT_EXEC	0x04
#define	MMAP_MAXLEN	0x20000000	/* 512 MB per mapping (S577: 64 MB for CLR GC heap) */
#define	NMAP		KPROC_NMAP

/* struct kvma / struct kfd are defined in sys/kproc.h (via sys/kprocess.h). */

/* saved user context (struct sysregs) is declared in sys/platform.h */

/*
 * Process table capacity (S407).  The old limit of 24 was a *loader* limit:
 * .bss had to end below stage 2 at 0x90000 (INT 13h itself refuses to write
 * from 0xA0000 up, so the staged image is capped at 576 KB), and 24 x
 * sizeof(struct process) fitted exactly.  Both constraints are gone:
 *
 *   - procs[] is no longer part of .bss: it lives in the KVA_PROC_TABLE
 *     window, backed by pages taken from the bump allocator, so the table
 *     costs zero bytes in the image the BIOS has to stage;
 *   - stage 2's ELF-header snapshot moved above 1 MB (0x8F000 -> 0x600000)
 *     and the kernel itself is linked at physical 0x101000 (S408), so .bss
 *     is no longer confined to the 0x10000..0x90000 hole at all;
 *   - zero-initialised statics really do land in .bss now (build_kernel.ps1
 *     used to silently skip tools/pe_bss_fix.py because `Get-Command python`
 *     resolved to the Microsoft Store stub, inflating the image to 618 KB -
 *     more than the 576 KB the BIOS can stage).
 *
 * NPROC x sizeof(struct process) = 1024 x 1808 = 1.77 MB of kernel VA (not image).
 * Two ceilings remain: the slot table (fork returns -EAGAIN when it is full)
 * and physical memory (page_alloc() panics - there is no swapper to page
 * out to, so running out of RAM is a kernel bug, not a per-process error;
 * with S408's BIOS/E801 detection a 512 MB guest really does hand out
 * 511 MB, which proctest's 75 MB phase exercises).
 * S410: 256 -> 1024 slots.  1024 x 1808 = 1.77 MB does not fit in the
 * 0xFE340000..0xFE3FFFFF gap any more, so the table moved up to 0xFED00000,
 * above every existing kernel window (see the VA map in the header comment
 * of this file).  A thousand live processes also needs a 16-bit COW
 * refcount - a byte saturates at 255 and page_put() would then free a page
 * that 745 children still map.
 * 进程表容量（S407）。旧的 24 是**引导器**上限：.bss 必须在 0x90000 的 stage2
 * 之下（INT 13h 也不写 0xA0000 以上，暂存镜像上限 576KB），24 x 1808 刚好塞满。
 * 现在两个约束都没了：procs[] 不再属于 .bss，而在 KVA_PROC_TABLE 窗口里（物理页
 * 由 bump 分配器预留，镜像里零字节）；stage2 的 ELF 头快照搬到 1MB 以上
 * （0x8F000 → 0x600000），内核本身也链接在物理 0x101000（S408），.bss 完全不
 * 再受 0x10000..0x90000 那块空洞限制；而且零初始化静态量现在真的进 .bss
 * （过去 `Get-Command python` 命中应用商店桩，pe_bss_fix.py 被静默跳过，镜像
 * 涨到 618KB，超过 BIOS 能暂存的 576KB）。
 * 仍有两个上限：槽位表满时 fork 返回 -EAGAIN；物理内存耗尽时 page_alloc 会
 * panic——本端口没有 swap，内存耗尽是内核缺陷而不是单进程错误。S408 的
 * BIOS/E801 探测让 512MB guest 真的能发放 511MB，proctest 的 75MB 阶段就是
 * 在验证这一点。
 * S410 把 256 提到 1024：1.77MB 已塞不进 0xFE340000..0xFE3FFFFF 那 768KB 空档，
 * 表搬到 0xFED00000（见本文件头部 VA 图）；同时 COW 引用计数必须改成 16 位，
 * 单字节在 255 饱和，1000 个子进程共享一页时 page_put 会释放别人还映射的页。
 */
#define	NPROC		1024		/* process slots (was 24: loader layout) */
/* TID namespace constants (TID_USER_BASE/STRIDE/KERN_BASE) live in kthread.h. */
#define	P_FREE		0
#define	P_RUN		1
#define	P_BLOCKED	2
#define	P_ZOMBIE	3
#define	P_STOPPED	4
/*
 * S413: a slot claimed by proc_alloc() but not yet published by its caller.
 * It must not look free to a second allocator on another CPU, and it has no
 * TCB yet, so no scheduler scan can reach it.
 * S413：被 proc_alloc() 预留、但调用者还没发布出去的槽位。它在另一个核看来
 * 不能是空闲的；此时它还没有 TCB，所以任何调度扫描都碰不到它。
 */
#define	P_ALLOC		5
/*
 * S425: the process is tearing itself down.  It must not be scheduled, not
 * be reaped by wait4() and not be picked up by a second proc_exit() while
 * the address space is being quiesced - proc_exit() has to drop the BKL for
 * that wait (a sibling can be spinning in smp_bkl_enter() with our CR3
 * loaded), so other CPUs really do run in the middle of it.
 * S425：进程正在拆除。此时不能被调度、不能被 wait4 回收、也不能被第二个
 * proc_exit 重入——拆除期间要放掉 BKL 等其它核离开本地址空间。
 */
#define	P_EXITING	6

/*
 * Signal numbers / defaults.  These are the 4.5BSD values; only the ones we
 * actually deliver are listed.
 */
#define	NSIG		32
#define	SIGHUP		1
#define	SIGINT		2
#define	SIGQUIT		3
#define	SIGKILL		9
#define	SIGALRM		14
#define	SIGTERM		15
#define	SIGSTOP		17
#define	SIGTSTP		18
#define	SIGCONT		19
#define	SIGCHLD		20
#define	SIGTTIN		21
#define	SIGTTOU		22
#define	SIGUSR1		30
#define	SIGUSR2		31
/* fault-generated signals (os.md mechanism 1: a bad app must not wedge us) */
#define	SIGILL		4
#define	SIGTRAP		5
#define	SIGFPE		8
#define	SIGBUS		10
#define	SIGSEGV		11

#define	SIG_DFL		0
#define	SIG_IGN		1

#define	SIG_TO_MASK(s)	(1u << (s))

#define	cur		(sched_cpu[cpu_id()].sc_cur)
#define	cur_thread	(sched_cpu[cpu_id()].sc_curthread)
#define	cur_pd		(sched_cpu[cpu_id()].sc_cur_pd)
#define	need_resched	(sched_cpu[cpu_id()].sc_need_resched)

/*
 * Per-CPU run queues.  Every user TCB that is KT_RUNNABLE (and whose process
 * run) sits on exactly one CPU's queue; t_runq_cpu names it, -1 means "not
 * queued".  Kernel threads keep their own global queue (rq_head in
 * kthread.c) because they are runnable regardless of any process state.
 *
 * The invariants are enforced by three call sites rather than by every writer:
 * sched_rq_put() on a transition to KT_RUNNABLE, sched_rq_del() on a transition
 * away from it, and sched_rq_sweep() as the repair pass.  Queue mutation is
 * serialised by the BKL (all state transitions hold it); the spinlock only
 * keeps the scheduler's pick/steal from tearing a list another CPU is
 * walking.  Nobody takes the BKL while holding a queue lock, so the order
 * BKL -> sc_rqlock is acyclic.
 */
#define	RQ_SCAN		32	/* candidates examined per pick (bounded cost) */

/*
 * The user page-table lock moved with the page tables to
 * arch/<port>/pmap_as.c (pmap_as_lock / pmap_as_unlock).  It is one global
 * lock, recursive on the owning CPU, because the mapping helpers allocate
 * page-table pages in the middle of an edit and page_alloc() can re-enter
 * reclaim, which walks the tables being edited.  Lock order: pmap -> page,
 * pmap -> zcomp; nothing takes either of those and then asks for pmap.
 * 用户页表锁随页表一起移到了 arch/<port>/pmap_as.c（pmap_as_lock/unlock）。
 * 一把全局锁，对持有 CPU 可递归：映射辅助函数在编辑中途分配页表页，而
 * page_alloc 可能重入回收并遍历正在改的页表。锁序：pmap -> page、pmap -> zcomp，
 * 反向没有路径。
 */

/*
 * COW reference counts (os.md mechanism 2/3).  One 16-bit count per physical
 * page (S410; it was a byte, which could not describe 1000 sharers).
 *
 * The table used to be a .bss array covering only the first 64 MB
 * (1 << 14 entries): with the kernel staged below 1 MB, .bss had to end
 * below stage 2 at 0x90000, so a bigger table would not have fitted.  That
 * silently broke COW on a 512 MB guest once allocations crossed 64 MB -
 * page_index() returned 0, page_ref_inc() became a no-op and page_put()
 * freed a page another process still mapped.
 *
 * Now the kernel is linked at physical 0x101000 (see boot/i386/kernel.ld),
 * so .bss no longer constrains the table; but a fixed 4 GB table would cost
 * 2 MB of RAM in every guest.  Instead page_ref_init() sizes it from the
 * BIOS-reported physmem and maps it into PAGE_REF_VA, so the table grows
 * with the machine (512 MB guest -> 256 KB).
 * Calls made before page_ref_init() runs (bootstrap tables) see page_ref ==
 * 0 and are simply not refcounted; nothing is COW-shared that early.
 * COW 引用计数表，每物理页一个 16 位计数（S410；原来是字节，描述不了 1000 个
 * 共享者）。过去是 .bss 里只覆盖前 64MB 的数组（内核暂存在 1MB 以下，.bss 必须
 * 在 0x90000 的 stage2 之前结束，更大的表放不下），512MB guest 一旦分配超过
 * 64MB，page_index() 返回 0，page_ref_inc() 变成空操作，page_put() 就会释放别的
 * 进程还在映射的页。现在内核链接在物理 0x101000，.bss 不再限制表的大小；但固定
 * 4GB 表会在每个 guest 里白占 2MB，所以改由 page_ref_init() 按 BIOS 探测到的
 * physmem 定容并映射到 PAGE_REF_VA：表随机器大小增长（512MB guest 256KB）。
 * 在它之前发生的分配（引导期表）看到 page_ref == 0，不做引用计数——那个阶段还
 * 没有任何 COW 共享。
 */
/*
 * S410: 16-bit entries, and a window of their own.
 *
 * Two independent bugs forced this:
 *   - the counts were bytes.  page_ref_inc() saturated at 255, so with 1000
 *     children sharing the parent's pages the count stopped rising, and once
 *     745 of them had exited page_put() saw 1 and freed a page the remaining
 *     254 still mapped.  1024 slots therefore need a 16-bit counter.
 *   - PAGE_REF_VA was 0xFE900000, the same address as the page cache's
 *     PCACHE_VA.  Reading a file through tmpfs/ffs/jlfs would map cache pages
 *     straight over the refcount table, so page_ref_get() returned file data.
 *     The table moved to 0xFEC00000, which nothing else uses.
 *
 * The window is 1 MB, so 1 MB / 2 bytes = 524288 pages = 2 GB of RAM.  A
 * larger guest would need a 2 MB window (see the VA map at KVA_PROC_TABLE -
 * there is no room left above 0xFEC00000 for one).
 * COW 引用计数表。16 位 + 独占窗口，两个独立缺陷逼出来的：
 *   - 原来是字节计数，page_ref_inc() 在 255 饱和；1000 个子进程共享父进程的页
 *     时计数不再增长，等到 745 个退出后 page_put 看到 1，就把剩下 254 个还在
 *     映射的页释放掉了。1024 槽必须用 16 位。
 *   - PAGE_REF_VA 原来是 0xFE900000，与页缓存的 PCACHE_VA 同址：经
 *     tmpfs/ffs/jlfs 读文件会把缓存页直接映射到引用计数表上，page_ref_get()
 *     读回的就是文件内容。现在搬到没人用的 0xFEC00000。
 * 窗口 1MB，即 1MB/2 = 524288 页 = 2GB 内存；更大的 guest 需要 2MB 窗口，而
 * 0xFEC00000 以上已经没有空间（见 KVA_PROC_TABLE 处的表的 VA 图）。
 */
#define	PAGE_REF_VA	KVA_PAGE_REF	/* S411: 2 MB window: 2 B/page -> 4 GB */
#define	PAGE_REF_MAX	(2u * 1024 * 1024 / 2)	/* entries, not bytes */
/* S574 item 9: 1 bit/page free bitmap.  Ports without a dedicated window
 * leave KVA_FREE_BITMAP undefined; the init then maps nothing and the
 * accessors treat every frame as allocated (no false double-free). */
#ifndef KVA_FREE_BITMAP
#define	KVA_FREE_BITMAP	0u
#endif
#define	PAGE_BITMAP_VA	KVA_FREE_BITMAP

#define	CD_IMAGE_VA	KVA_CD_IMAGE	/* kernel window for a file read from CD */
#define	in_fault	(in_fault_cpu[cpu_id()])

/*
 * Reclaim watermark, in pages.
 *
 * It used to be a flat `page_ninuse > 4096`, i.e. 16 MB.  On a 512 MB guest
 * that made *every* allocation past 16 MB attempt to compress 8 pages, which
 * turned ordinary fork churn into a compression storm (each fork allocates a
 * page directory, page tables and a kernel stack).  Reclaim is meant for
 * genuine pressure, so the trigger is now three quarters of physical memory,
 * with the old 4096-page floor kept for tiny machines.
 * 回收水位（页）。原来是固定的 `page_ninuse > 4096`（16MB）：512MB guest 一旦用到
 * 16MB，之后每次分配都要压缩 8 页，普通的 fork 抖动就变成压缩风暴（每次 fork
 * 都要分配页目录、页表和内核栈）。回收本该只在真正吃紧时发生，因此改成物理内存
 * 的 3/4，小机器仍保留 4096 页的下限。
 */
#define	RECLAIM_FLOOR	4096u

/*
 * Compress up to n private anonymous pages of the current process.  Only
 * present, writable, user, non-COW pages outside a VMA are candidates;
 * file-backed and shared pages are left alone (they can be re-read).
 * 压缩当前进程最多 n 个私有匿名页。候选必须 present、可写、用户态、
 * 非 COW，且不在 VMA 内；文件页与共享页不压缩（可以重新读取）。
 */
/*
 * User-space asynchronous I/O ABI (os.md mechanism 5).
 *
 * submit returns a token immediately; the VFS aio worker runs the shared
 * read_iter/write_iter backend and completes through a deferred softirq callback.
 * A read completes into the per-slot kernel page and is copied out before
 * the waiting process is woken; a write copies the user buffer in at submit.
 * 用户态异步 I/O ABI：submit 立即返回 token；VFS aio worker 执行共享的
 * read_iter/write_iter 后端，并通过延迟软中断回调完成。读先落到每槽内核
 * 页，在唤醒等待进程前拷回用户；写在提交时先把用户缓冲拷入。
 */
#define	NAIO		8
#define	AIO_VA		KVA_AIO

#define	NURING		2
#define	URING_KVA	KVA_URING
#define	URING_UVA	0x31000000

/*
 * S454/S463: shard the fd table by slot.  The per-process fd_tab_locks[] made
 * every read/lseek/fstat of one process queue behind every other thread of
 * that process even when they used *different* descriptors (fdbench mode 6
 * stayed at 1x with 6 threads).  A hot path touches exactly one descriptor,
 * so one lock per (process, fd & 7) is enough; structure changes (alloc,
 * close, dup, dup2, pipe, open, fork's table copy) keep the table lock and,
 * where they invalidate a slot a hot path may hold, take the slot lock too,
 * always in the order table -> slot (a hot path takes only the slot lock, so
 * there is no cycle).
 * 8 lanes (fd & 7) per process: NFD is 64 (S577), so eight descriptors share
 * a lane; fdbench mode 6's six threads take fds 3..8, whose lanes
 * 3,4,5,6,7,0 are all distinct, so the six run in parallel.
 * 中文：按槽分片。每进程一把表锁会让同进程所有线程的 read/lseek/fstat 即使
 * 用的是**不同**描述符也互相排队（fdbench mode 6 六线程仍是 1×）。热路径只
 * 碰一个描述符，所以每 (进程, fd&7) 一把就够；结构变更（alloc/close/dup/
 * dup2/pipe/open/fork 拷表）继续用表锁，需要让某槽的在飞热路径失效时再取
 * 该槽锁，顺序恒为 表→槽（热路径只取槽锁，不成环）。每进程 8 条道：
 * NFD=64（S577），八个描述符共用一条道；mode 6 的六个线程取 fd 3..8，道号
 * 3,4,5,6,7,0 互不相同，因此可并行。
 */
#define	FD_SLOT_LANES	8

/* S577: PAL opens one blocking pipe per thread; 8 slots was far too few. */
#define	NPIPE	64
#define	PIPESZ	4096

/*
 * S413/S434: the old sched_kick_other() lived here.
 *
 * It kicked one AP in round-robin order unconditionally (whether or not that
 * AP was asleep, whether or not it could take the thread) because a fresh
 * fork still ended up on the BSP's own queue - where every other CPU skips it
 * via kthread_owned_by_other().  §7.8.0 replaced it with placement:
 * sched_place_cpu() puts the new thread on a rotating CPU's queue and
 * sched_wake_cpu() interrupts that CPU only when it is parked.
 * S413/S434：这里原来的 sched_kick_other() 是无条件按轮转踢一个 AP——不管它
 * 在不在睡、也不管它能不能领。因为新 fork 的线程仍然排在 BSP 自己的队列上，
 * 别的核会按属主规则跳过它。§7.8.0 改成"投放"：sched_place_cpu() 把新线程
 * 排到轮转核的队列，sched_wake_cpu() 只在该核 parked 时才打断它。
 */

/* ------------------------------------------------------------------ */
/* ------------------------------------------------------------------ */
/* S441: how much of the kernel is really running in parallel           */
/* ------------------------------------------------------------------ */

/*
 * The point of splitting the BKL is not "remove a lock", it is "let two cores
 * be inside the kernel at the same time".  Without a counter that statement
 * cannot be checked: `userticks` proves user code runs in parallel, and says
 * nothing about kernel code.  These three numbers are the evidence:
 *
 *   kern_depth[cpu]  this CPU is inside a kernel entry (syscall or fault)
 *   kern_overlap     entries that began while another CPU was inside too
 *   kern_peak        high-water mark of the number of CPUs inside at once
 *   kern_nobkl       entries that did not take the BKL at all
 *
 * They also make the *risk* visible: every unit of kern_peak above 1 is a pair
 * of kernel bodies that must not share unlocked state.
 * 中文：拆 BKL 的目的不是"去掉一把锁"，而是"让两个核同时在内核里"。没有计数器
 * 这句话就无法验证：userticks 只能证明用户态并行，对内核态一无所知。三个数字
 * 就是证据：当前在核内的 CPU 数、历史峰值、以及完全不取 BKL 的进入次数。
 * 它们同时把风险量化：峰值每多 1，就多一对"不能共享无锁状态"的内核执行体。
 */
/*
 * S441a: the first version of this counter was a single global in-flight
 * integer, incremented on entry and decremented on the syscall return path.
 * It read "in-flight 20023 peak 20023" after one run - it never went down.
 *
 * The reason is structural, not a missed branch: proc_sched() never returns.
 * A blocking syscall (sleep, wait, read on an empty pipe, exit) calls
 * proc_sched(), which loops forever and returns to user mode by iret from
 * resume_user().  The abandoned syscall frame - and the code that was going to
 * decrement - is dead.  The resumed thread does not climb back up the old
 * stack either; it is resumed through its own saved trapframe.  So *every*
 * voluntary context switch leaked one unit, and the number that was supposed
 * to prove parallelism would have grown monotonically until it read
 * "everything runs in parallel" - the most misleading possible failure mode
 * for this particular measurement.
 *
 * The fix is to make the state per-CPU and idempotent instead of a tally:
 *
 *   kern_depth[cpu]  non-zero while this CPU is running kernel code on behalf
 *                    of an entry that has not blocked yet.  Written only by
 *                    its own CPU, so there is nothing to race on.
 *
 *   kern_enter()     at every kernel entry (syscall, user fault)
 *   kern_leave()     at every return to user mode, and at the top of the
 *                    scheduler loop - which is *precisely* the point where a
 *                    thread stops being "running in the kernel" and becomes
 *                    "parked", so a blocked entry can never leave a bit set.
 *
 * Leaving twice is harmless (it just clears an already-clear slot); entering
 * while already non-zero is the nested case and is not counted twice.  That
 * makes the counter impossible to leak, which is what makes it usable as
 * evidence: `overlap` (entries that started while another CPU was already
 * inside the kernel) and `peak` can only be observed, never accumulated by
 * accident.
 * 中文：第一版是"全局在飞计数"，进入加一、系统调用返回路径减一，一轮跑完读出
 * in-flight 20023 peak 20023——它从来没减下去。原因是结构性的，不是漏了一个分支：
 * proc_sched() 永不返回。阻塞型系统调用（sleep/wait/读空管道/exit）都会调它，
 * 它自己死循环、最后从 resume_user() iret 回用户态，那个被丢下的系统调用栈帧
 * 连同"减一"的代码一起作废；被恢复的线程也不是沿旧栈返回，而是走自己保存的
 * trapframe。于是每次自愿切换都漏一个单位，"证明并行"的数字会一路涨到"所有
 * 东西都在并行"——对这个测量来说是最误导的失效方式。
 *
 * 修法是把它从"全局计数"改成"每核状态 + 幂等"：
 *   kern_depth[cpu]  非零 = 本核正在替一个"尚未阻塞"的入口执行内核代码；
 *                    只有本核会写，没有竞争。
 *   kern_enter()     每个内核入口（系统调用、用户态异常）
 *   kern_leave()     每次回用户态，以及调度循环顶部——后者正是线程从"在内核里
 *                    跑"变成"停住"的那一刻，所以阻塞的入口不可能留下置位。
 * 重复 leave 无害（只清一个已经清的槽），嵌套 enter 只算一次。这让计数不可能
 * 泄漏，也才使它成为证据：`overlap`（进入时另一个核已经在内核里）和 `peak`
 * 只能是观测出来的，不可能被意外累加。
 */
#define	KERN_CPU_MAX	8

/*
 * S466: attribute those acquisitions to the syscall that caused them.
 * `kern_cur_sysno[cpu]` is set at syscall entry and cleared on exit, so a
 * BKL taken from a user page fault is counted under 0 rather than blamed on
 * the previous syscall.  Counter-only, no behaviour change.
 */
#define	BKL_SYSNO_MAX	512

/*
 * Process-level fairness (BSD estcpu style).  CPU usage is charged to the
 * PROCESS, not the thread, so one process with 100 runnable threads cannot
 * take 100 shares.  pick_next first chooses the least-charged runnable
 * process, then round-robins a thread within it (affinity: last me's proc
 * wins ties, preserving cache locality).
 */
/*
 * 4.4BSD estcpu model (McKusick).  estcpu is charged +1 each tick a process
 * runs, and decayed ONCE PER SECOND by:
 *     estcpu = (2*loadavg * estcpu) / (2*loadavg + 1) + nice
 * so decay = 2L/(2L+1): a busy system decays slowly (L large -> decay~1),
 * an idle one decays fast (L=1 -> 2/3).  This is what makes interactive
 * (mostly-sleeping) processes keep a low estcpu and wake up at high priority.
 * The old code decayed by >>2 EVERY tick, which drove estcpu to 0 (bug).
 */
#define	ESTCPU_HZ	100		/* PIT Hz: one decay per 100 ticks */
#define	ESTCPU_MAX	255

#define	QUIESCE_TICKS	100	/* S425: max 1s wait for sibling CPUs */

/*
 * S491: struct sigframe, SIGFRAME_MAGIC/SIZE and the eight-byte sigreturn
 * trampoline moved to <machine/sigframe.h> - the struct layout follows this
 * port's saved-register order and the trampoline is instruction encodings.
 * The generic code below only knows SIGTRAMP_LEN and SIGTRAMP_BYTES.
 */
#define	SIGTRAMP		SIGTRAMP_LEN

/*
 * Fill a 4.4BSD i386 `struct stat` (96 bytes):
 *	0 dev, 4 ino, 8 mode(16), 10 nlink(16), 12 uid, 16 gid, 20 rdev,
 *	24 atimespec, 32 mtimespec, 40 ctimespec,
 *	48 size(64), 56 blocks(64), 64 blksize, 68 flags, 72 gen,
 *	76 lspare, 80 qspare[2]
 */
#define	STAT_SIZE	96

/* ---- private types formerly defined in usermode.c ---- */

/* 作用：打开文件描述，记录文件类型、操作函数与私有数据 */
struct file {
	/* f_name：f：名称字符串 */
	const char		*f_name;
	/* f_data：f：数据区 */
	const unsigned char	*f_data;
	/* f_len：f：数据长度（字节） */
	const unsigned int	*f_len;
};

/*
 * S413: the scheduler used to keep "who is running" in four globals.  That
 * cannot survive SMP: each CPU is simultaneously running a different thread
 * from a different address space.  All of it now lives in one struct per
 * CPU, indexed by cpu_id() (decoded from that CPU's TSS selector), so the
 * code below still reads `cur`, `cur_thread`, `cur_pd` and `need_resched`
 * but each CPU sees its own copy.
 *
 * sc_idle is the carrier an AP runs the scheduler loop on; it is not in the
 * TCB pool, so no other CPU can ever pick it.
 * S413：调度器原来用四个全局变量记录"谁在跑"，这在 SMP 下不成立——每个核同时
 * 跑的是不同线程、不同地址空间。现在这些状态按 CPU 分开放，用 cpu_id() 索引；
 * 下面代码仍然写 cur / cur_thread / cur_pd / need_resched，但每个核看到的是
 * 自己那份。sc_idle 是 AP 跑调度循环用的载体，不在 TCB 池里，别的核选不中。
 */
/* 作用：调度器每CPU状态 */
struct sched_cpu {
	/* process/sc_cur：系统接口定义字段 process（类型 struct）；信号上下文：当前值 */
	struct process	*sc_cur;	/* current process on this CPU */
	/* kthread/sc_curthread：系统接口定义字段 kthread（类型 struct）；信号上下文：curthread */
	struct kthread	*sc_curthread;	/* current execution flow */
	/* sc_cur_pd：信号上下文：当前值：pd */
	unsigned	sc_cur_pd;	/* current page directory identity */
	/* sc_need_resched：信号上下文：need：resched */
	int		sc_need_resched;/* safe-point reschedule request */
	/* kthread/sc_idle：系统接口定义字段 kthread（类型 struct）；信号上下文：idle */
	struct kthread	*sc_idle;	/* this CPU's scheduler carrier */
	/*
	 * S424: the TCB this CPU switched away from and must release once it
	 * is certain it is no longer executing on that kernel stack.  t_oncpu
	 * is a stack mutex, not affinity: holding it after the switch pins
	 * the thread to this CPU for its whole life, so an idle CPU cannot
	 * pick up work that this (busy) CPU has queued behind a running
	 * thread.  The release happens on the next scheduler entry, by which
	 * time this CPU runs on a different stack.
	 */
	/* kthread/sc_prev：系统接口定义字段 kthread（类型 struct）；信号上下文：指向前一个节点 */
	struct kthread	*sc_prev;
	/* sc_tick：信号上下文：tick */
	unsigned	sc_tick;	/* S424: per-CPU tick counter (aging cadence) */
	/*
	 * S7.9: ticks that interrupted *user* mode on this CPU.
	 *
	 * "User threads run in parallel" needs a criterion that cannot be
	 * faked by a single CPU round-robining them.  A tick whose frame
	 * came from CPL3 is the one event that proves this CPU was executing
	 * user code at that instant, so N CPUs with a growing sc_userticks in
	 * the same window is direct evidence of N user flows running at once.
	 * 本核在*用户态*被打断的 tick 数。"用户线程真的并行"需要一个不能靠单核
	 * 轮流跑伪装出来的判据：来自 CPL3 的 tick 才能证明这一刻本核在跑用户代码，
	 * 因此同一时间窗口里 N 个核的 sc_userticks 都在增长，就是 N 条用户执行流
	 * 同时在跑的直接证据。
	 */
	/* sc_userticks：信号上下文：userticks */
	unsigned	sc_userticks;
	/* sc_parked：信号上下文：parked */
	int		sc_parked;	/* S424: parked in hlt with nothing to run */
	/*
	 * S428: this CPU's own run queue.
	 *
	 * The scheduler used to pick work by walking all nkthread TCB slots on
	 * every context switch and every tick, arbitrated only by the claim
	 * (t_oncpu).  With 1024 slots that is 1024 loads per decision per CPU,
	 * all of them on cache lines other CPUs are writing, and it gets worse
	 * with more CPUs - the exact opposite of what SMP is for.
	 *
	 * Now every runnable user thread sits on exactly one CPU's queue
	 * (t_runq_cpu), the local pick is O(1) amortised, and an idle CPU
	 * *steals* from a busy one instead of scanning the whole table.  The
	 * table scan survives only as sched_rq_sweep(), the repair pass for a
	 * state transition that forgot to enqueue - it runs on the idle path,
	 * where the cost is free and a lost thread would otherwise hang
	 * forever.
	 *
	 * Locking: mutations (put/del) happen on state transitions, which all
	 * run under the BKL, so they never race each other; the lock exists
	 * because the *consumer* side (pick/steal) runs from the scheduler and
	 * from the timer interrupt without the BKL.
	 */
	/* kthread/sc_rqhead：系统接口定义字段 kthread（类型 struct）；信号上下文：rqhead */
	struct kthread	*sc_rqhead;	/* runnable user threads, best-effort */
	/* kthread/sc_rqtail：系统接口定义字段 kthread（类型 struct）；信号上下文：rqtail */
	struct kthread	*sc_rqtail;
	/* spinlock/sc_rqlock：系统接口定义字段 spinlock（类型 struct）；信号上下文：rqlock */
	struct spinlock	sc_rqlock;
	/* sc_nrun：信号上下文：nrun */
	int		sc_nrun;	/* queue length: steal hint */
	/* sc_online：信号上下文：online */
	int		sc_online;
	/* sc_switches：信号上下文：switches */
	unsigned	sc_switches;	/* context switches done here */
	/*
	 * S463 probe: how much work actually landed on this CPU.  `switches`
	 * alone cannot answer "did the threads spread?", because a syscall
	 * that returns without preemption does not bump it.  Counting the
	 * kernel entries per CPU is the direct measure: if 300 000 lseeks are
	 * spread over five CPUs the counters move together; if they pile on
	 * one CPU it shows up immediately, without a per-event printf.
	 * S463 探针：真正落到本核的工作量。switches 单独回答不了"线程摊开了
	 * 吗"——不抢占的系统调用返回不会增加它。每核内核入口计数才是直接度量：
	 * 30 万次 lseek 摊在五个核上时计数一起涨，全挤在一个核上则立刻现形，
	 * 且不需要每个事件打一行。
	 */
	/* sc_syscalls：信号上下文：syscalls */
	unsigned	sc_syscalls;
};

/* 作用：异步I/O请求槽 */
struct aio_slot {
	/* a_used：a.out 头：已使用标记/数量 */
	int		 a_used;
	/* a_token：a.out 头：token */
	int		 a_token;
	/* a_op：a.out 头：操作码 */
	int		 a_op;
	/* a_pid：a.out 头：进程 ID */
	int		 a_pid;
	/* a_pd：a.out 头：pd */
	unsigned	 a_pd;		/* address space a_ubuf belongs to */
	/* a_cancel：a.out 头：cancel */
	int		 a_cancel;	/* owner exited: never touch a_ubuf */
	/* a_done：a.out 头：done */
	int		 a_done;
	/* a_woken：a.out 头：woken */
	int		 a_woken;
	/* a_result：a.out 头：结果 */
	int		 a_result;
	/* a_ubuf：a.out 头：ubuf */
	unsigned	 a_ubuf;
	/* a_len：a.out 头：数据长度（字节） */
	unsigned	 a_len;
	/* a_off：a.out 头：偏移量 */
	unsigned	 a_off;
	/* a_user_data：a.out 头：user：数据区 */
	unsigned a_user_data;	/* ring CQE payload */
	/* a_ring：a.out 头：ring */
	void		*a_ring;	/* struct uring_ring * when from a ring */
	/* a_kbuf：a.out 头：kbuf */
	unsigned char	*a_kbuf;
	/* process/a_proc：系统接口定义字段 process（类型 struct）；a.out 头：进程指针 */
	struct process	*a_proc;
	/* kiocb/a_ki：系统接口定义字段 kiocb（类型 struct）；a.out 头：ki */
	struct kiocb	 a_ki;
	/* a_probe_fp：a.out 头：探测回调：帧指针/浮点状态 */
	unsigned	 a_probe_fp;	/* S7.8.5 probe: fingerprint at submit */
};

/* 作用：内核侧 io_uring 实例状态 */
struct uring_ring {
	/* r_used：r：已使用标记/数量 */
	int		 r_used;
	/* process/r_proc：系统接口定义字段 process（类型 struct）；r：进程指针 */
	struct process	*r_proc;
	/* r_pd：系统接口定义字段 r_pd（类型 unsigned） */
	unsigned	 r_pd;
	/* r_uva：系统接口定义字段 r_uva（类型 unsigned） */
	unsigned	 r_uva;
	/* r_pa：系统接口定义字段 r_pa（类型 unsigned） */
	unsigned	 r_pa;
	/* r_entries：系统接口定义字段 r_entries（类型 unsigned） */
	unsigned	 r_entries;
	/* r_wait_pid：r：wait：进程 ID */
	int		 r_wait_pid;
	/* r_wait_result：r：wait：结果 */
	int		 r_wait_result;
	/* r_expected：系统接口定义字段 r_expected（类型 int） */
	int		 r_expected;	/* completions this batch must produce */
	/* r_done：系统接口定义字段 r_done（类型 int） */
	int		 r_done;	/* completions seen for this batch */
	/* uring_header/r_hdr：系统接口定义字段 uring_header（类型 struct）；系统接口定义字段 r_hdr（类型 struct） */
	struct uring_header *r_hdr;
	/* uring_sqe/r_sq：系统接口定义字段 uring_sqe（类型 struct）；系统接口定义字段 r_sq（类型 struct） */
	struct uring_sqe *r_sq;
	/* uring_cqe/r_cq：系统接口定义字段 uring_cqe（类型 struct）；系统接口定义字段 r_cq（类型 struct） */
	struct uring_cqe *r_cq;
};

/*
 * S533/A3: the 64-bit program header (Elf64_Phdr).  Field widths are what
 * makes this a separate parser; the mapping itself is map_segment().
 * 中文：64 位程序头（Elf64_Phdr）。字段宽度是独立解析器的原因；映射本身仍走
 * map_segment()。
 */
/* 作用：系统接口定义中使用的 elf64_phdr 结构，字段含义见各成员注释 */
struct elf64_phdr {
	/* p_type：指针：类型 */
	unsigned	p_type;
	/* p_flags：指针：标志位集合 */
	unsigned	p_flags;
	/* p_offset：指针：对象内偏移 */
	unsigned long	p_offset;
	/* p_vaddr：指针：虚拟地址 */
	unsigned long	p_vaddr;
	/* p_paddr：指针：物理地址 */
	unsigned long	p_paddr;
	/* p_filesz：指针：filesz */
	unsigned long	p_filesz;
	/* p_memsz：指针：memsz */
	unsigned long	p_memsz;
	/* p_align：指针：align */
	unsigned long	p_align;
};

/* 作用：管道对象状态 */
struct pipe {
	/* used：已使用标记/数量 */
	int		used;
	/* readers：系统接口定义字段 readers（类型 int） */
	int		readers;
	/* writers：系统接口定义字段 writers（类型 int） */
	int		writers;
	/* rpos/wpos/count：系统接口定义字段 rpos（类型 unsigned）；系统接口定义字段 wpos（类型 unsigned）；计数 */
	unsigned	rpos, wpos, count;
	/* rpid：系统接口定义字段 rpid（类型 int） */
	int		rpid;		/* pid blocked in read (hint only, S574) */
	/* wpid：系统接口定义字段 wpid（类型 int） */
	int		wpid;		/* pid blocked in write (hint only, S574) */
	/*
	 * rwait/wwait：有多少进程正阻塞在本管道的读/写端（S574）。
	 * rpid/wpid 只能记一个等待者，12 个读者挤一条管道时另外 11 个永远睡着；
	 * 计数是"要不要扫描进程表"的开关，真正的权威是每个进程自己的
	 * uk_pipeidx + uk_piperw（见 docs/block-wake-protocol.md 的 R1）。
	 * 中文：rpid/wpid 只记一个等待者，多读者会睡死；计数只用来决定要不
	 * 要扫描，权威信息在等待者自己的 uk_pipeidx/uk_piperw 上。
	 */
	int		rwait;
	int		wwait;
	/* S577: PAL per-thread blocking-pipe emulation (owner pid/tid). */
	int		owner_pid;
	int		owner_tid;
	/* buf/PIPESZ：数据缓冲区；系统接口定义字段 PIPESZ（类型 unsigned） */
	unsigned char	buf[PIPESZ];
};

/* ---- cross-module state formerly file-scope in usermode.c ---- */

extern const unsigned char hello_elf[], init_elf[];
extern const unsigned int hello_elf_len, init_elf_len;
extern int _ucodesel, _udatasel;
extern void enter_user(unsigned pd, unsigned entry, unsigned esp);
extern void syscall_entry(void);
extern int cngetc(void);
extern void cnputc(int c);
extern void console_write(const char *buf, unsigned len);
/* S438: per-CPU kernel breadcrumb, defined with the scheduler globals below. */
extern int sched_where[MAXCPU];
/* Dynamic physical-memory ceiling: physmem is the page count reported by the
 * BIOS multiboot path (machdep.c: physmem = btoc(...)).  Deriving the bump
 * allocator's limit from it lets a VMware VM with more RAM host more
 * processes, instead of being pinned to the old hard-coded 0x3f000000.
 * 动态物理内存上界：physmem 是 BIOS 探测到的物理页数。据此推导 bump 分配器
 * 上界，使 VMware 中加大内存后可创建更多进程，不再被写死的 0x3f000000 限制。 */
extern int physmem;

/* Defined with the scheduler runtime switches further down. */
extern int	smp_user_dispatch;

/*
 * S7.8.5.6: the console must always write physical 0xB8000.
 *
 * The wild-jump crash ends with a user *stack* page full of console text -
 * one byte of text followed by the 0x07 attribute byte (0x07200720 repeated,
 * and the crash dump's own text).  The stack's PTE was a perfectly normal
 * frame (0x700000, ref 1), so the page was not stolen: the console was
 * writing into it, i.e. the kernel PTE behind Crtat (VA 0xFE0B8000) had been
 * pointed somewhere else.  Watching that PTE is the only way to catch the
 * moment it changes together with whatever ran just before it, instead of
 * reasoning backwards from a corpse.
 * 中文：控制台必须永远写物理 0xB8000。野跳崩溃的现场是用户*栈*页里全是控制台
 * 文本（一个正文字节 + 0x07 属性字节，即重复的 0x07200720 和转储自身的文本）。
 * 栈的 PTE 是一个完全正常的帧（0x700000，ref 1），所以不是页被抢走，而是**控制台
 * 在往这块页里写**——即 Crtat（VA 0xFE0B8000）背后的内核 PTE 被改指了别处。
 * 盯住这条 PTE 才能在它变化的当口连同前因一起抓到，而不是对着尸体倒推。
 */
extern u_short *Crtat;
extern void resume_user(unsigned pd, struct sysregs *r);
extern int vfs_absolutize(const char *, const char *, char *, unsigned);

/*
 * S7.9.2: console watchdog.  Called from the BSP tick once per second.
 *
 * Everything that explains a wedge normally goes through printf(), and
 * printf() goes through the console lock.  A CPU that dies or spins in the
 * middle of a print therefore holds the lock forever, and the machine goes
 * silent while its timers keep running - the exact shape of S7.9.1's hang:
 * output stops at an arbitrary byte, interrupts are still being taken.
 *
 * So the watchdog prints only when it has something to report - one CPU has
 * been inside pccnputc for more than 2 seconds - and it prints through the
 * lock-free serial path, so it can report on a console that is already dead.
 * 中文：控制台看门狗，由 BSP 的时钟每 100 tick（1 秒）调用一次。正常情况下不
 * 输出；只有某个核在 pccnputc 里停留超过 2 秒时才打印，而且走不取锁的串口通路，
 * 因此控制台已经死了它也能说话。
 */
extern void	con_raw_puts(const char *);
extern void	con_raw_num(unsigned, int);
extern int	console_holder(void);

/*
 * S16: wall clock.  The kernel has no clock interrupt handler wired up, so
 * read the CMOS RTC directly instead: registers are indexed through port
 * 0x70 and read from 0x71 by rtcin() in locore.s.  The RTC holds local time
 * (the host's time zone); we hand it out as UTC until a timezone table
 * exists.  Sub-second resolution is not available, hence tv_usec = 0.
 */
extern unsigned char rtcin(int);

extern int console_fg_pgrp;
extern unsigned cow_copies;
extern unsigned cow_faults;
extern unsigned cow_shared;
extern struct qspinlock devbuf_lock;
extern struct qspinlock *fd_slot_locks;
extern struct qspinlock fd_tab_locks[NPROC];
extern int in_fault_cpu[MAXCPU];
extern int in_zcomp;
extern unsigned join_calls;
extern unsigned join_spurious;
extern unsigned kern_cur_sysno[MAXCPU];
extern volatile unsigned kern_depth[KERN_CPU_MAX];
extern unsigned kern_nobkl;
extern unsigned kern_overlap;
extern volatile int kern_peak;
extern unsigned mmap_base;
extern unsigned mmap_limit;
extern unsigned next_pa;
extern int next_pid;
extern struct qspinlock page_lock;
extern int page_low_warn;
extern unsigned page_nalloc, page_nfree, page_ninuse;
/*
 * S557 诊断计数：用户地址空间这条路径上"分配了多少页 / 退出时收回多少页"。
 * 交替执行两个不同可执行文件时 page_ninuse 线性增长（约 0.5 页/次 exec），
 * 页缓存/缓冲缓存计数完全冻结，所以必须把分配与回收分开量，才能判断是
 * "多分配"还是"少回收"，而不是靠猜。
 * 中文：page_diag_exec = ELF 段与参数页，page_diag_fault = 缺页，
 * page_diag_pt = 页目录/页表，page_diag_release = free_address_space 收回的页。
 */
extern unsigned page_diag_exec, page_diag_fault, page_diag_pt;
extern unsigned page_diag_release;
extern unsigned page_diag_exec_free, page_diag_exec_skip;
extern unsigned page_diag_pt_free;
/*
 * S557：其余"没人对账"的池子各自的在用页数。交替执行两个尺寸不同的用户态
 * 程序时 inuse 线性增长，而用户页/页表已经逐页对账，所以缺口只能在这几个
 * 池里；每个池只在自身路径上分配、在自身路径上回收，成对计数即可指认。
 * 中文：kstack/cd/kern 永不归还（应恒定），aio 有释放点。
 */
extern unsigned page_diag_kstack, page_diag_cd, page_diag_kern, page_diag_aio;
extern unsigned page_diag_bad_ref, page_diag_bad_free;
extern unsigned page_diag_tlb_pin, as_diag_deferred, as_diag_reclaimed;
extern unsigned as_diag_leak, as_diag_qfull, page_diag_oom, page_runtime_ready;
extern unsigned short *page_ref;
extern unsigned page_ref_pages;
/* S574 item 9: free bitmap (1 bit/page) and rejected double-free counter. */
extern unsigned char *page_free_bm;
extern unsigned page_bm_pages;
extern unsigned page_diag_df;
extern struct qspinlock pipe_lock;
extern struct pipe *pipes;
extern struct process *procs;
/* S577: per-process fd table (NPROC x NFD kfds) in its own VA window. */
extern struct kfd *fd_table;
extern char ps_snap_buf[32768];
extern int ps_snap_len;
extern struct file ramfs[];
extern struct sched_cpu sched_cpu[MAXCPU];
extern unsigned sched_switches;
extern int sched_trace_on;
extern int sched_idle_dump;
extern int smp_bal;
extern unsigned umask_val;
extern unsigned user_heap_max;

/* ---- module interfaces ---- */
#include <vm/vm_init.h>
#include <vm/vm_page.h>
#include <vm/vm_map.h>
#include <vm/vm_fault.h>
#include <vm/vm_mmap.h>
#include <vm/vm_glue.h>
#include <vm/vm_meter.h>
#include <vm/vm_kern.h>
#include <vm/vm_pageout.h>
#include <sys/kern_exec.h>
#include <sys/kern_fork.h>
#include <sys/kern_exit.h>
#include <sys/kern_sig.h>
#include <sys/kern_proc.h>
#include <sys/kern_lock.h>
#include <sys/kern_clock.h>
#include <sys/kern_syscall.h>
#include <sys/kern_tty.h>
#include <thread/thread_sched.h>
#include <thread/thread_life.h>
#include <fs/vfs_fd.h>
#include <fs/vfs_pipe.h>
#include <fs/vfs_aio.h>
#include <fs/vfs_lookup.h>
#include <fs/vfs_page.h>
#include <fs/vfs_stat.h>

#endif /* _SYS_UM_PRIVATE_H_ */
