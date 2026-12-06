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

#include <machine/cpu.h>
#include <machine/pmap.h>
#include <machine/kva.h>	/* S488: kernel VA windows */
#include <machine/sigframe.h>	/* S491: signal frame + sigreturn trampoline */
#include "arch/io.h"		/* cpu_relax/cpu_halt, resolved per port */

#include "atapi.h"
#include "isofs.h"
#include "vfs.h"
#include "sys/platform.h"
#include "thread/kthread.h"
#include "sys/smp.h"		/* S413: cpu_id(), per-CPU TSS, BKL */
#include "sys/kipc.h"		/* S300: IPC / shared-page syscalls */
/* context-switch hooks are declared in sys/platform.h */
#include "sys/platform.h"
#include "sys/platform.h"
#include "sys/platform.h"
#include "vm/zcomp.h"
#include "fs/uring.h"

#define	USER_LOAD	0x08048000
#define	USER_STACK_TOP	0xBFC00000
#define	USER_STACK_SIZE	0x200000	/* S411: fixed 2 MB user stack */
#define	PG_COW		0x00000200	/* software COW marker (PG_FOD bit) */
#define	PG_ZCOMP	0x00000400	/* not-present compressed-page entry */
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
 * User address space ends at 0xC0000000 (PDE 0x300).  Everything at or
 * above 0x300 is a kernel window shared into every user PD, so fork/exit
 * must neither copy nor free those PDEs.  S411 moved the process table and
 * the stack pool below the old 0x3f6 boundary, which made this distinction
 * load-bearing.
 * 用户地址空间到 0xC0000000（PDE 0x300）为止；0x300 以上全是内核共享窗口，
 * fork/exit 都不能复制或释放。S411 把进程表/栈池移到旧 0x3f6 边界以下，
 * 这条边界因此变得关键。
 */
#define	USER_PDE_LIMIT		0x300

/*
 * Scratch mapping window.  These three pages are rewritten by map_page() on
 * every physical-page access, so they must stay above the kernel image and
 * clear of every other fixed kernel object in the same 4 MB SYSTEM page
 * table (PDE 0x3F8): the process table at 0xFE340000 and the TCB pool at
 * 0xFE3C0000 live higher up in that very page table.  An overlap corrupts
 * kernel state silently instead of faulting (next_pa was zeroed that way
 * once), so main() checks it and panics.
 * 临时映射窗口：这三页每次访问物理页都会被重写，必须在内核镜像之上，且避开
 * 同一 4MB 系统页表（PDE 0x3F8）里的其他固定对象——进程表 0xFE340000、
 * TCB 池 0xFE3C0000 都在同一张页表里更高处。重叠只会静默踩坏内核状态
 * （next_pa 曾被清零），所以 main() 里带显式检查。
 */
/*
 * S420: scratch windows are PER-CPU.  They are fixed VAs rewritten by
 * map_page() on every physical-page access; with one shared set, an AP's
 * map_page() silently repointed the BSP's window mid-use (467 BKL-free
 * maps out of 54k in a proctest run), scribbling page tables and TCBs.
 * Each CPU now gets its own group of 6 pages (16 CPUs x 6 pages = 384 KB,
 * 0xFE300000..0xFE360000).  The PTEs are installed on demand by pmap_map().
 * See S7.9.3 below for why the base is not 0xFE200000: that region belongs to
 * the device window, and cpu1's page landed exactly on the VGA text page.
 */
/*
 * S7.9.3: the base moved from 0xFE200000 to 0xFEC00000, and that is a
 * correctness fix, not cosmetics.
 *
 * The device window does not start where this macro assumed.  locore places
 * atdevbase at 0xFE1F0000 and the window is 1 MB wide, so it covers
 * 0xFE1F0000..0xFE2F0000; the VGA text page is at atdevbase+0x18000, i.e.
 * 0xFE208000 - exactly SCRATCH_PAGE of cpu 1 (0xFE200000 + 6*1*0x1000).
 * Every map_page() on an AP therefore pointed the console's page at some
 * arbitrary frame, and the console's own characters were written into that
 * frame instead.  The recorded symptoms are that one mechanism:
 *
 *   console: VGA PTE clobbered pte 06f3063 frame 6f3000 crt 0xfe208000
 *            (0x6f3000 = the page directory of /bin/spin)
 *   user fault: pid 3 tid 3 sig 11 eip 7200720 va 7200720
 *            (0x07200720 = two VGA cells: character 0x20 + attribute 0x07)
 *
 * I.e. the console painted text into a user stack, and the process returned
 * into it.
 *
 * The new base is 0xFE300000: just past the device window
 * (0xFE1F0000..0xFE2F0000) and safely below the CD image window at
 * 0xFE400000, which is the next thing in the layout.  96 pages (16 CPUs x 6)
 * end at 0xFE360000, so the range 0xFE300000..0xFE3FFFFF is left untouched by
 * every other window (COW table 0xFEC00000, TCB pool 0xFEF00000, tmpfs
 * 0xFE600000, buf 0xFE800000, page cache 0xFE900000, LAPIC 0xFEA00000, AP
 * trampoline 0xFEB00000).
 * 中文：基址从 0xFE200000 移到 0xFEC00000 是修正确性，不是美化。设备窗口
 * 实际从 atdevbase=0xFE1F0000 开始、宽 1MB，覆盖 0xFE1F0000..0xFE2F0000；
 * VGA 文本页在 atdevbase+0x18000 = 0xFE208000，正好是 cpu1 的 SCRATCH_PAGE
 * （0xFE200000 + 6*1*0x1000）。于是 AP 上每次 map_page() 都把控制台那一页
 * 指向别的帧，控制台的字反而写进那张帧。日志里两个症状都是这一个机理：
 * VGA PTE 被改成 0x6f3063（/bin/spin 的页目录），以及用户进程跳进 0x07200720
 * （两个 VGA 单元：字符 0x20 + 属性 0x07）。
 *
 * 新基址 0xFE300000：紧接设备窗口（0xFE1F0000..0xFE2F0000）之后，且安全地低于
 * 下一个窗口 CD 镜像（0xFE400000）。16 核 x 6 页 = 96 页，止于 0xFE360000，
 * 所以 0xFE300000..0xFE3FFFFF 与其它窗口（COW 表 0xFEC00000、TCB 池
 * 0xFEF00000、tmpfs 0xFE600000、buf 0xFE800000、页缓存 0xFE900000、
 * LAPIC 0xFEA00000、AP 跳板 0xFEB00000）都不相交。
 */
#define	SCRATCH_GRP	(6 * cpu_id())
#define	SCRATCH_PD	(KVA_SCRATCH_BASE + SCRATCH_GRP * 0x1000u)
#define	SCRATCH_PT	(KVA_SCRATCH_BASE + 0x1000u + SCRATCH_GRP * 0x1000u)
#define	SCRATCH_PAGE	(KVA_SCRATCH_BASE + 0x2000u + SCRATCH_GRP * 0x1000u)

#define	NFD		16
#define	WNOHANG		1
#define	WUNTRACED	2
#define	MAXARG		16
#define	MAXENV		8

/* 4.4BSD errno values we return */
#define	EPERM		1
#define	ENOENT		2
#define	ESRCH		3
#define	EINTR		4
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

extern const unsigned char hello_elf[], init_elf[];
extern const unsigned int hello_elf_len, init_elf_len;
extern int _ucodesel, _udatasel;
extern void enter_user(unsigned pd, unsigned entry, unsigned esp);
extern void syscall_entry(void);
extern int IdlePTD;		/* physical address of the kernel page dir */
extern int cngetc(void);
extern void cnputc(int c);
extern void console_write(const char *buf, unsigned len);
/* S438: per-CPU kernel breadcrumb, defined with the scheduler globals below. */
extern int sched_where[MAXCPU];
#define	SCHED_WHERE(n)	(sched_where[cpu_id()] = (n))
/* Dynamic physical-memory ceiling: physmem is the page count reported by the
 * BIOS multiboot path (machdep.c: physmem = btoc(...)).  Deriving the bump
 * allocator's limit from it lets a VMware VM with more RAM host more
 * processes, instead of being pinned to the old hard-coded 0x3f000000.
 * 动态物理内存上界：physmem 是 BIOS 探测到的物理页数。据此推导 bump 分配器
 * 上界，使 VMware 中加大内存后可创建更多进程，不再被写死的 0x3f000000 限制。 */
extern int physmem;

#ifndef	O_RDONLY
#define	O_RDONLY	0x0000
#define	O_WRONLY	0x0001
#define	O_RDWR		0x0002
#define	O_ACCMODE	0x0003
#define	O_APPEND	0x0008
#define	O_CREAT		0x0200
#define	O_TRUNC		0x0400
#define	O_EXCL		0x0800
#endif

struct file {
	const char		*f_name;
	const unsigned char	*f_data;
	const unsigned int	*f_len;
};

static struct file ramfs[] = {
	{ "/sbin/init",	init_elf,	&init_elf_len },
	{ "/hello",	hello_elf,	&hello_elf_len },
	{ "/etc/profile", 0, 0 },
	{ 0, 0, 0 }
};

#define	FD_FILE	0
#define	FD_DIR	1
#define	FD_PIPE	2
#define	FD_CONSOLE	5
#define	FD_NULL		6	/* /dev/null */
#define	FD_ZERO		7	/* /dev/zero */
#define	FD_MOUNTS	8	/* /dev/mounts */
#define	FD_PS		9	/* /dev/ps */
#define	FD_VMSTAT	10	/* /dev/vmstat: S17 cache counters */

/*
 * S409: /dev/ps snapshot.  File scope (not function-static) so the read path
 * can re-render it at the start of every open; see the FD_PS branch.
 * S410: 32 KB, not 8 KB - NPROC is 1024 now and a row is ~24 bytes, so a
 * full table is ~24.6 KB and 8 KB would have truncated `ps` at ~340 rows.
 * /dev/ps 快照：放在文件作用域，读取路径才能在每次 open 时重新渲染。
 * S410：NPROC 已到 1024，单行约 24 字节，全表约 24.6KB，8KB 会在 340 行处
 * 截断，所以扩到 32KB。
 */
static char	ps_snap_buf[32768];
static int	ps_snap_len;

/* 中文：P2 /dev 伪文件读缓冲锁：ps_snap_buf / mbuf / vbuf 都是文件作用域静态量，两个进程同时读 /dev/ps、/dev/mounts 或 /dev/vmstat 会互相踩。只保护这些缓冲和渲染/拷贝，不跨后端、不等 BKL。 */
/* EN: P2 /dev pseudo-file buffer lock: ps_snap_buf / mbuf / vbuf are file-scope statics, so two processes reading /dev/ps, /dev/mounts or /dev/vmstat at once would stomp each other. Guards only these buffers + render/copy, never a backend, never the BKL. */
static struct qspinlock devbuf_lock;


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
#define	MMAP_MAXLEN	0x400000	/* 4 MB per mapping */
#define	NMAP		KPROC_NMAP

/* struct kvma / struct kfd are defined in sys/kproc.h (via sys/kprocess.h). */

/* saved user context (struct sysregs) is declared in sys/platform.h */

/*
 * Process table capacity (S407).  The old limit of 24 was a *loader* limit:
 * .bss had to end below stage 2 at 0x90000 (INT 13h itself refuses to write
 * from 0xA0000 up, so the staged image is capped at 576 KB), and 24 x
 * sizeof(struct process) fitted exactly.  Both constraints are gone:
 *
 *   - procs[] is no longer part of .bss: it lives in the PROC_TABLE_VA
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
 * 现在两个约束都没了：procs[] 不再属于 .bss，而在 PROC_TABLE_VA 窗口里（物理页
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
 * So the table now lives at 0xFB000000, below the kernel image, in a kernel
 * window whose page table is shared into every user page directory (see
 * user_pd_create).  S411 moved it down from 0xFED00000 to make room for the
 * 2 MB COW table that covers 4 GB of RAM:
 *
 *   0xFB000000  1.77M  this process table (1024 x 1808)
 *   0xFC000000  16 MB  kernel stacks, 1024 x 16 KB (kthread.h)
 *   0xFEF00000  1 MB   TCB pool (kernel/thread/kthread.h)
 *   0xFEC00000  2 MB   COW refcount table (16-bit entries, 4 GB of RAM)
 *
 * None of these can collide with a CD image, a page-cache page or a user
 * mapping, and they sit above the 12 MB identity window locore builds.
 * 进程表放在内核 VA 窗口而不是 .bss，正是这一点让 NPROC 摆脱了引导器 0x90000
 * 的天花板；kern_table_alloc() 返回一段连续内存，procs[i] 语义不变。
 * S411 把表从 0xFED00000 下移到 0xFB000000，腾出空间给覆盖 4GB 的 2MB COW 表；
 * 这些窗口的页表都会拷进每个用户页目录（见 user_pd_create）。
 */
#define	PROC_TABLE_VA	0xFB000000
static struct process	*procs;
/* S413: serialises slot allocation in the shared process table. */
static struct qspinlock	proc_table_lock;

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
struct sched_cpu {
	struct process	*sc_cur;	/* current process on this CPU */
	struct kthread	*sc_curthread;	/* current execution flow */
	unsigned	sc_cur_pd;	/* page directory currently in CR3 */
	int		sc_need_resched;/* safe-point reschedule request */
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
	struct kthread	*sc_prev;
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
	unsigned	sc_userticks;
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
	struct kthread	*sc_rqhead;	/* runnable user threads, best-effort */
	struct kthread	*sc_rqtail;
	struct spinlock	sc_rqlock;
	int		sc_nrun;	/* queue length: steal hint */
	int		sc_online;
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
	unsigned	sc_syscalls;
};
static struct sched_cpu	sched_cpu[MAXCPU];
static struct kthread	per_cpu_idle[MAXCPU];	/* AP carriers, not pooled */
/* S417: caller TCB of each proc_sched(), kept off the (clobberable) stack. */
static struct kthread	*ps_mt[MAXCPU];
/* S413: print one per-CPU summary each time the machine goes idle again. */
static int		idle_reported;
/* PROBE (temporary): idle-loop counter for the invisible-thread scan. */
static unsigned	idle_checks;
static unsigned	idle_tick_start;
static int	idle_dumped;

#define	cur		(sched_cpu[cpu_id()].sc_cur)
#define	cur_thread	(sched_cpu[cpu_id()].sc_curthread)
#define	cur_pd		(sched_cpu[cpu_id()].sc_cur_pd)
#define	need_resched	(sched_cpu[cpu_id()].sc_need_resched)

/*
 * S424: give up the TCB this CPU switched away from.
 *
 * t_oncpu started as "this CPU may still be executing on that TCB's kernel
 * stack", which is what keeps two CPUs out of one stack.  It was never
 * released on a plain context switch, so it silently became a hard affinity:
 * a thread that once ran on CPU 3 could only ever be resumed by CPU 3, and
 * the other CPUs skipped it in fair_pick_next() and went back to hlt even
 * while it sat runnable.  Releasing it here keeps the mutex semantics (we
 * only do it once this CPU is demonstrably on a different stack) and lets an
 * idle CPU pick the thread up.
 */
static void	sched_wake_idle(void);

static void
sched_release_prev(void)
{
	int id = cpu_id();
	struct kthread *prev = sched_cpu[id].sc_prev;

	if (prev == 0)
		return;
	/*
	 * S439d: a freed TCB is not "the stack we are back on" even when
	 * cur_thread still names it - proc_exit() frees cur_thread while this
	 * CPU keeps running on its stack until the next dispatch.  Taking the
	 * short-circuit there left the last claim pinned forever (ghost:
	 * state 0 / pid -1 / oncpu N), and addrspace_quiesce() kept treating
	 * the dead thread as a live occupant.  Only a *live* current thread
	 * may claim to be back on its own stack.
	 */
	if (prev == cur_thread && KT_BASE(prev->t_state) != KT_FREE)
		return;			/* we are back on that very stack */
	sched_cpu[id].sc_prev = 0;
	/*
	 * S434: only drop the claim if it is still ours.  Between the switch
	 * away and this point the TCB sits on a run queue unowned, so another
	 * CPU may have claimed and started it - an unconditional store here
	 * would then erase *that* CPU's claim and let a third CPU resume the
	 * same thread on the same kernel stack (observed as "tid 1 RUN oncpu 2
	 * rq 2" plus CPUs 'running' freed TCBs, then a wedged shell).
	 * S434：只清自己的属主。切走之后该 TCB 无主地停在队列上，别的核完全可能
	 * 已经领走并开始跑它；这里无条件写 -1 会抹掉那个核的属主，第三个核就能
	 * 再次 resume 同一个线程、同一个内核栈——现象正是 "tid 1 RUN oncpu 2
	 * rq 2" 和我们看到的"核在跑已释放的 TCB"。
	 */
	(void)atomic_cmpxchg(&prev->t_oncpu, id, -1);
	/*
	 * S434: no IPI here.  This path runs at every scheduler entry, and
	 * waking a parked CPU from it creates a self-sustaining ping-pong: the
	 * woken CPU enters the scheduler, releases its own previous thread and
	 * wakes the next parked CPU, forever (44M IPIs in a 10-minute soak, all
	 * CPUs stuck in the scheduler loop, pthread wedged).  A release does not
	 * *publish* work - the thread is already on a queue - so an idle CPU
	 * picks it up on its next tick, and a real publication is covered by
	 * sched_rq_put().
	 */
}

/*
 * S424/S434: wake one CPU that is parked in the idle loop, so it can claim a
 * runnable thread instead of waiting up to a full tick.  Only a CPU sitting
 * in hlt actually needs the interrupt: a busy one re-runs its scheduler at
 * every safe point anyway.
 */
static void
sched_wake_idle(void)
{
	int i, id = cpu_id();

	if (!smp_enabled || ncpu <= 1)
		return;
	for (i = 0; i < MAXCPU; i++) {
		if (i == id || !sched_cpu[i].sc_online || !sched_cpu[i].sc_parked)
			continue;
		smp_resched_cpu(i);
		return;
	}
}

/*
 * S434: pick the CPU a *freshly published* thread should start on.
 *
 * §7.8.0 "N CPUs online" never became "N CPUs working" because every new
 * thread (fork/vfork/clone) was enqueued on the CPU that created it: the BSP
 * put the child on its own queue and re-claimed it at the next scheduler
 * entry, so the seven APs stayed in hlt for the whole run (baseline soak:
 * cpu0 switches 400392, cpu1..7 switches 0).
 *
 * Waking an AP cannot fix that by itself: sched_rq_pick() skips a TCB whose
 * owner is another CPU, and waking one AP for *every* enqueue turned into a
 * 40M-IPI ping-pong in which every CPU lived inside the scheduler loop.
 * Placing the new thread on a rotating CPU's queue is deterministic instead -
 * that CPU owns its own queue, so it picks the thread up on its next tick, or
 * immediately if it is parked and we kick it.  No hand-off race involved.
 *
 * OFF by default: with placement on, a 10-round soak still wedges (the shell
 * of a fork lands on an AP, that AP's CPU ends up parked with the TCB on its
 * own queue, and one CPU burns 20k switches on a process that never returns
 * to user mode).  The remaining work is in the TCB lifetime / ownership rules
 * - see §7.8.0 in RESUME-TASK.md - not in the placement decision itself, so
 * the switch stays available (monitor `smpbal`) without putting the
 * validated single-dispatch path at risk.
 *
 * The same switch also marks the BSP online in the scheduler's view.  Doing
 * that alone (without placement) is enough to wedge a 20-round soak: the APs
 * then steal every TCB the BSP releases on its way out of a tick, which is
 * the same lifetime hazard with a different trigger.  So both halves of
 * "spread user threads over the APs" live behind the one flag.
 */
/*
 * S469: on by default.
 *
 * S434 shipped this off because the TCB lifetime rules were not ready.  The
 * evidence that changed: S462 fixed the cow_fault/clone window, S464/S465
 * removed the page-cache and per-CPU-pin convoys, S466 made open/close
 * BKL-free and gave every fd claim its own slot lock, and S467 removed the
 * vfs_lock convoy from namei().  On top of that, two independent 120-round
 * 6-CPU soaks with the *balancing* path on (SOAK_AFFINITY=0x0FFF) finished
 * clean today: pthread PASS == aiotest PASS == 120, TRAP/user fault/triple
 * fault/STACK OVERFLOW/no prompt/serial gaps all 0 on both rounds, and the
 * 6-vCPU smoke showed cpu0..cpu5 each running ~120k syscalls (kern peak 6,
 * overlap 714 600), so the APs really did take the work.
 *
 * What this does NOT claim: that the TCB lifetime hazard is gone for every
 * interleaving.  It says the validated path is now the default and the
 * baseline path is still one monitor command away (`smpbal`), so a suspect
 * boot can be bisected without a rebuild.
 *
 * 中文：S469 起默认打开。S434 关掉它的理由是 TCB 生命周期规则没就绪；改变结论的
 * 证据是 S462 的 cow_fault/clone 窗口、S464/S465 的页缓存与每 CPU 钉引用、
 * S466 的 open/close 免 BKL 与 fd 逐槽锁、S467 的 namei 免池锁，以及今天两轮
 * 独立的 120 轮 6 核 soak（负载均衡路径打开）全绿 + 6 核冒烟每核约 12 万次
 * 系统调用。这不等于"TCB 生命周期隐患在所有交错下都已消失"，而是"已验证的路径
 * 现在是默认值，基线路径仍只需一条 `smpbal` 就能退回，不必重编译"。
 */
int	smp_bal = 1;		/* S469: 1 = round-robin placement + AP dispatch */

static int	sched_place_next;

/* Defined with the scheduler runtime switches further down. */
extern int	smp_user_dispatch;

static int
sched_place_cpu(void)
{
	int i, c, me = cpu_id();

	if (!smp_bal || !smp_enabled || ncpu <= 1 || !smp_user_dispatch)
		return (me);
	for (i = 0; i < ncpu && i < MAXCPU; i++) {
		c = (sched_place_next + i) % ncpu;
		if (!sched_cpu[c].sc_online)
			continue;
		sched_place_next = (c + 1) % ncpu;
		return (c);
	}
	return (me);
}

/* S434: interrupt `c` only if it is parked in hlt with nothing to run. */
static void
sched_wake_cpu(int c)
{
	if (c < 0 || c >= MAXCPU || c == cpu_id())
		return;
	if (!smp_enabled || !sched_cpu[c].sc_online || !sched_cpu[c].sc_parked)
		return;
	smp_resched_cpu(c);
}

/* ------------------------------------------------------------ S428 queues */
/* Defined further down with the scheduler; the queue code below needs them. */
static int tcb_runnable(struct kthread *t);
static int smt_affinity_score(struct kthread *t, int cid);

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
 * S434 trace: the TCB state now has an invariant ("on a queue <=> runnable"),
 * so a ghost is a bug in one specific transition.  Printing each transition of
 * a user TCB costs a handful of lines per boot and names the culprit instead
 * of leaving "state 1, rq -1, oncpu -1" to be guessed at.  Only low tids (real
 * processes, not TID_KERN_BASE threads) are traced.
 * S434 轨迹：状态现在有不变式（"在队列上 ⟺ 可运行"），幽灵一定是某一次迁移写
 * 错了。把用户 TCB 的每次迁移打出来，代价是每次启动几行，换来的是直接点名，
 * 而不是对着 "state 1, rq -1, oncpu -1" 猜。只跟踪低 tid（真实进程）。
 */
int sched_trace_on = 0;		/* monitor `schedtrace` turns it on */

/*
 * S439: remember the last transition of a TCB, always, whether or not the
 * verbose trace is on.  The idle-path probe prints it, so a stuck thread
 * names the transition that left it runnable with no queue instead of
 * leaving "state 1, rq -1, oncpu 0" to be guessed at.  Called *after* the
 * state change so the snapshot is what the transition produced.
 * 中文：永远记住一个 TCB 的最后一次迁移，与是否打开详细轨迹无关。空闲路径的
 * 探针会把它打出来，于是卡住的线程自己说出"是哪次迁移把它留成可运行却不在
 * 队列上"，而不是留一句 "state 1, rq -1, oncpu 0" 让人猜。调用点在状态
 * 改动*之后*，快照即该迁移的结果。
 */
static void
sched_note(struct kthread *t, int ev, int cpu)
{

	if (t == 0)
		return;
	t->t_last_ev = (unsigned char)ev;
	t->t_last_cpu = (signed char)((cpu > 120 || cpu < -120) ? -1 : cpu);
	t->t_last_st = (signed char)KT_BASE(t->t_state);
	t->t_last_oncpu = (short)t->t_oncpu;
	t->t_last_rq = (short)t->t_runq_cpu;
}

/*
 * S439: the trace used to stop at tid 100, which is exactly where user
 * threads live (pthread ids start at TID_USER_BASE = 1024 and each process
 * strides by that much).  Every `tid 1032 is RUN but on no queue` dump had
 * no history behind it - the transitions that produced it were the ones
 * being filtered out.  Trace every tid now; the volume is bounded by
 * sched_trace_on and by the operator turning it on deliberately.
 * 中文：原来的轨迹在 tid 100 就截止，而用户线程正好从这里开始（pthread 的 tid
 * 从 TID_USER_BASE = 1024 起，每个进程按这个步长走）。所有
 * `tid 1032 is RUN but on no queue` 现场都没有历史可查——产生它的那些迁移
 * 正是被过滤掉的那些。现在全量跟踪；量由 sched_trace_on 和"操作者主动打开"
 * 控制。
 */
static void
sched_trace(const char *what, struct kthread *t, int cpu)
{

	if (!sched_trace_on || t == 0)
		return;
	printf("sched: %-9s tid %d cpu %d state %d cs %d rq %d oncpu %d\n",
	    what, t->t_tid, cpu, KT_BASE(t->t_state), t->t_preempt_cnt,
	    t->t_runq_cpu, t->t_oncpu);
}

/*
 * S434: Floyd cycle detection for a per-CPU run queue.
 *
 * The queue is a singly linked list threaded through t_runq, and every
 * traversal in this file is now bounded - but a bound only stops the
 * symptom (the CPU gives up with a half-scanned list); the ring itself is a
 * real corruption and keeps every later traversal incomplete.  This finds
 * it and cuts it.
 *
 * Two pointers one at double speed: if they meet, a ring exists.  Moving one
 * pointer back to the head and advancing both at the same speed lands both
 * on the entry node; the node whose forward link points back to the entry is
 * the ring's predecessor, and cutting *its* link restores a normal list.
 * 环形检测与拆解：队列通过 t_runq 串成单链表，一处写坏就会让所有遍历转不出去。
 * 有界只挡住症状（半截扫描），环本身要拆掉。
 */
static struct kthread *
sched_rq_cycle(struct kthread *head)
{
	struct kthread *slow = head, *fast = head;

	while (fast != 0 && fast->t_runq != 0) {
		slow = slow->t_runq;		/* one step */
		fast = fast->t_runq->t_runq;	/* two steps */
		if (slow == fast) {		/* met: there is a ring */
			struct kthread *p = head;

			while (p != slow) {	/* same speed from head */
				p = p->t_runq;
				slow = slow->t_runq;
			}
			return (p);		/* entry node of the ring */
		}
	}
	return (0);			/* fast reached the end: acyclic */
}

/* Cut the ring at its entry; returns 1 when one was found and broken. */
static int
sched_rq_break_cycle(struct sched_cpu *sc, int cpu)
{
	struct kthread *entry = sched_rq_cycle(sc->sc_rqhead), *p;
	int n;

	if (entry == 0)
		return (0);
	p = entry;
	for (n = 0; p->t_runq != entry && n <= nkthread; n++)
		p = p->t_runq;
	if (p->t_runq != entry)		/* could not locate the predecessor */
		return (0);
	p->t_runq = 0;			/* break the ring */
	sc->sc_rqtail = p;
	printf("sched: cpu%d run queue had a cycle at tid %d, broken "
	    "(nrun %d)\n", cpu, entry->t_tid, sc->sc_nrun);
	return (1);
}

static void
sched_rq_put(struct kthread *t, int cpu)
{
	struct sched_cpu *sc;

	if (t == 0 || t->t_proc == 0)	/* kernel threads use rq_head */
		return;
	if (cpu < 0 || cpu >= MAXCPU || !sched_cpu[cpu].sc_online)
		cpu = cpu_id();
	if (cpu < 0 || cpu >= MAXCPU)
		cpu = 0;
	sc = &sched_cpu[cpu];
	/*
	 * S432: claim the single "this TCB is being queued" right with an atomic
	 * exchange on t_runq_cpu instead of testing it under this CPU's queue
	 * lock.  Two CPUs queueing the same TCB hold two *different* locks, so a
	 * plain "if (t_runq_cpu < 0)" let both in: the second one overwrote
	 * t->t_runq - the forward link of the first list - and cut that queue in
	 * half.  Only the CPU that moves t_runq_cpu from -1 to `cpu` links.
	 * S432：入队权用 t_runq_cpu 上的原子交换来抢，而不是在本核队列锁里判。
	 * 两个核给同一个 TCB 入队时拿的是两把不同的锁，原先的 "if (<0)" 会放两
	 * 个都进去，后一个覆盖 t->t_runq（前一条链表的前向指针），把那条队列拦腰
	 * 截断。只有把 t_runq_cpu 从 -1 改成 cpu 的那个核才真正挂链。
	 */
	if (atomic_cmpxchg(&t->t_runq_cpu, -1, cpu) != -1) {
		sched_trace("put-dup", t, cpu);
		sched_note(t, SCEV_PUTDUP, cpu);
		return;			/* already queued somewhere */
	}
	sched_trace("put", t, cpu);
	spin_lock(&sc->sc_rqlock);
	/*
	 * S437: re-check under the queue lock.  A picker takes the same lock,
	 * claims the TCB, sets KT_RUNNING and unlinks it in one critical
	 * section; a wake that raced with that must not re-link the TCB.
	 * Same for an owner on another CPU: that CPU's stack is live, and the
	 * TCB is not ours to publish.
	 * 中文：在队列锁内复核。取线程的人在同一个临界区里 claim、置
	 * KT_RUNNING、摘链；与它竞争的唤醒不能把 TCB 再挂回去。属主在别的核
	 * 上同理：那张栈是活的，轮不到这里发布。
	 */
	if (KT_BASE(t->t_state) != KT_RUNNABLE ||
	    (t->t_oncpu >= 0 && t->t_oncpu != cpu)) {
		t->t_runq_cpu = -1;	/* withdraw the enqueue right */
		spin_unlock(&sc->sc_rqlock);
		sched_trace("put-refuse", t, cpu);
		sched_note(t, SCEV_REFUSE, cpu);
		return;
	}
	/*
	 * S432: a truncated list leaves sc_rqhead == 0 with a stale tail.  New
	 * TCBs would chain onto that unreachable tail forever, so nrun grows
	 * while the head stays empty ("cpu5 nrun 14 head -1").  Forget a tail
	 * that has no head: the entries it names are already lost, and keeping
	 * them would make the loss permanent.
	 * S432：链表被截断后会出现 head 为 0、tail 仍指向旧节点。新 TCB 会一直
	 * 挂在那个不可达的尾巴上，于是 nrun 增长而 head 恒空（"cpu5 nrun 14
	 * head -1"）。没有头的尾巴直接丢掉：它指向的节点已经丢了，留着只会让
	 * 丢失永久化。
	 */
	if (sc->sc_rqhead == 0)
		sc->sc_rqtail = 0;
	t->t_runq = 0;
	if (sc->sc_rqtail != 0)
		sc->sc_rqtail->t_runq = t;
	else
		sc->sc_rqhead = t;
	sc->sc_rqtail = t;
	sc->sc_nrun++;
	sched_note(t, SCEV_PUT, cpu);	/* inside the lock: snapshot == link state */
	spin_unlock(&sc->sc_rqlock);
	/*
	 * S434: publish the work first, then wake a parked CPU - but only if
	 * the TCB is actually *stealable*.  Until now the only wakeups came
	 * from sched_release_prev(), so a fork that made a thread runnable
	 * never left the BSP and 7 APs sat in hlt for the whole run (baseline
	 * soak: cpu0 switches 400392, cpu1..7 switches 0).
	 *
	 * The `t_oncpu < 0` test is what keeps this from becoming an IPI
	 * storm: a TCB that still names a running owner (the preempted `me` in
	 * sched_tick(), a re-queued caller in proc_sched()) can only be resumed
	 * by that owner, so waking an AP for it would just make the AP scan,
	 * find nothing it may take, and park again - once per enqueue.
	 * sched_wake_idle() itself only interrupts CPUs that are parked.
	 *
	 * Gated on smp_bal as well: with balancing off no AP may take a TCB off
	 * the BSP's queue (sched_rq_steal() skips an offline CPU), so the nudge
	 * would be an IPI that cannot lead anywhere.  Default-path behaviour
	 * stays identical to S433.
	 */
	if (smp_bal && t->t_oncpu < 0)
		sched_wake_idle();
}

/*
 * sched_rq_put_home - requeue a TCB on the queue of the CPU that owns it.
 *
 * sched_rq_pick() refuses a TCB owned by another CPU, so a TCB put back on the
 * *caller's* queue after a lost claim is on a queue nobody will ever scan for
 * it: its owner does not have it and every other picker skips it.  Every
 * requeue of a TCB that may already be owned must therefore go home.
 * 中文：sched_rq_pick() 会跳过属主为别核的 TCB，所以"领失败后塞回调用者自己
 * 的队列"等于把它放进一个永远不会被扫描的队列：属主队列里没有它，其他核又
 * 跳过它。凡是将可能已有属主的 TCB 重新入队，都必须放回属主队列。
 */
static void
sched_rq_put_home(struct kthread *t, int fallback)
{
	int cpu = fallback;

	if (t != 0 && t->t_oncpu >= 0 && t->t_oncpu < MAXCPU &&
	    sched_cpu[t->t_oncpu].sc_online)
		cpu = t->t_oncpu;
	sched_rq_put(t, cpu);
}

static void
sched_rq_del(struct kthread *t)
{
	struct sched_cpu *sc;
	struct kthread *p, *prev;
	int cpu, tries, n;

	if (t == 0)
		return;
	/*
	 * S432: t_runq_cpu is read before the queue lock is taken, so the
	 * value may be stale by the time we hold the lock: another CPU can
	 * have dequeued the TCB (setting it to -1) or re-queued it on a
	 * different CPU in that window.  Unlinking "by the number we read
	 * earlier" then walks the wrong list, finds nothing, and still
	 * clears t_runq_cpu - the TCB stays chained in the real list while
	 * claiming to be nowhere, or vice versa.  Re-read the owner under
	 * the lock and retry if it moved.
	 * S432：t_runq_cpu 是在拿队列锁之前读的，等真正拿到锁时它可能已经过时——
	 * 另一个核可能刚把它摘掉（置 -1）或改排到别的核。按"旧号码"摘除会走错
	 * 链表、找不到、却仍然把 t_runq_cpu 清零，于是 TCB 实际仍挂在原链表里，
	 * 却对外宣称不在任何队列上。这里在锁内复核归属，变了就重来。
	 */
	for (tries = 0; tries < 8; tries++) {
		cpu = t->t_runq_cpu;
		if (cpu < 0)
			return;
		if (cpu >= MAXCPU)
			cpu = 0;
		sc = &sched_cpu[cpu];
		spin_lock(&sc->sc_rqlock);
		if (t->t_runq_cpu != cpu) {	/* moved: re-read and retry */
			spin_unlock(&sc->sc_rqlock);
			continue;
		}
		/*
		 * S434: bounded walk.  pick() and the dump already cap their
		 * scans; this one did not, so a corrupted forward link (a
		 * ring, or a link into a reclaimed TCB) spun here forever with
		 * the queue lock held - every other CPU then parked silently.
		 * A list longer than nkthread is corrupt by definition: break
		 * the ring and retry.
		 */
		for (p = sc->sc_rqhead, prev = 0, n = 0;
		     p != 0 && n <= nkthread;
		     prev = p, p = p->t_runq, n++) {
			if (p == t)
				break;
		}
		if (p == 0 && n > nkthread) {
			sc->sc_rqtail = prev;
			(void)sched_rq_break_cycle(sc, cpu);
		}
		if (p == 0) {
			/*
			 * Not in the list it claims.  Either a put has already
			 * claimed the slot and is waiting for this very lock
			 * (retry), or the claim is simply wrong.  Never clear
			 * t_runq here: t->t_runq is the forward link of the
			 * list the TCB really is in, and zeroing it cuts that
			 * list in half - every TCB behind it becomes
			 * unreachable while sc_nrun keeps saying non-empty.
			 * S432：它并不在自称的那条链表里。要么某个 put 已经抢到
			 * 入队权、正在等这把锁（重试即可），要么这个归属本身是错的。
			 * 这里绝不能清 t_runq——它正是该 TCB 真正所在链表的前向指针，
			 * 清零就把那条链拦腰截断，其后的 TCB 全部不可达，而 sc_nrun
			 * 仍宣称非空。
			 */
			spin_unlock(&sc->sc_rqlock);
			continue;
		}
		if (prev != 0)
			prev->t_runq = t->t_runq;
		else
			sc->sc_rqhead = t->t_runq;
		if (sc->sc_rqtail == t)
			sc->sc_rqtail = prev;
		if (sc->sc_nrun > 0)
			sc->sc_nrun--;
		t->t_runq = 0;
		t->t_runq_cpu = -1;
		spin_unlock(&sc->sc_rqlock);
		sched_trace("del", t, cpu);
		sched_note(t, SCEV_DEL, cpu);
		return;
	}
}

/* EN: Queue-detach entry point for the TCB free path (see kthread.h). */
void
kthread_rq_detach(struct kthread *t)
{

	sched_rq_del(t);
}

/*
 * PROBE (temporary): print what each CPU's run queue actually contains, and
 * compare it with sc_nrun.  A TCB whose t_runq_cpu names a CPU but which is
 * not reachable from that CPU's head is invisible to the picker even though
 * every state field says "runnable" - this makes that difference visible
 * instead of inferred.
 * 探针：打印每个核运行队列的真实内容，并与 sc_nrun 对照。若某 TCB 的
 * t_runq_cpu 指向某核、却不在该核的链表里，那么所有状态字段都说"可运行"，
 * 调度器却永远取不到它——这里把"以为在队列里"和"真在队列里"的差别打出来。
 */
static void
sched_dump_queues(void)
{
	int c, n;
	struct kthread *p;

	extern int smp_bkl_owner_dbg(void);
	extern int smp_bkl_depth_dbg(void);

	for (c = 0; c < MAXCPU; c++) {
		struct sched_cpu *sc = &sched_cpu[c];

		if (!sc->sc_online)
			continue;
		/* S434: report (and cut) a ring before printing the list. */
		(void)sched_rq_break_cycle(sc, c);
		printf("  cpu%d nrun %d head %d:", c, sc->sc_nrun,
		    sc->sc_rqhead != 0 ? sc->sc_rqhead->t_tid : -1);
		n = 0;
		for (p = sc->sc_rqhead; p != 0 && n < 16; p = p->t_runq, n++)
			printf(" %d", p->t_tid);
		if (p != 0)
			printf(" ...");
		/*
		 * S434 probe: parked/cur/need_resched next to the queue.  A CPU
		 * that holds a claimed TCB but never dispatches it is either
		 * parked (lost wakeup) or spinning inside the kernel (BKL); the
		 * three numbers tell the two apart without another rebuild.
		 */
		printf(" | parked %d cur %d currun %d need %d where %d\n",
		    sc->sc_parked,
		    sc->sc_curthread != 0 ? sc->sc_curthread->t_tid : -1,
		    sc->sc_curthread != 0 ? sc->sc_curthread->t_state : -1,
		    sc->sc_need_resched, sched_where[c]);
	}
	printf("  bkl owner %d depth %d\n", smp_bkl_owner_dbg(),
	    smp_bkl_depth_dbg());
	n = 0;
	for (c = 0; c < MAXCPU; c++)
		if (sched_cpu[c].sc_online)
			n++;
	printf("  online %d smp_user_dispatch %d\n", n, smp_user_dispatch);
	for (c = 0; c < nkthread; c++) {
		p = &kthreads[c];
		if (p->t_used && KT_BASE(p->t_state) == KT_RUNNABLE && p->t_runq_cpu >= 0)
			printf("  runs-on cpu%d claim: tid %d\n",
			    p->t_runq_cpu, p->t_tid);
	}
}

/*
 * Take the best candidate off one CPU's queue.  Scans at most RQ_SCAN entries
 * so the cost stays bounded even when everything sits at the same priority;
 * threads owned by another CPU stay queued (their owner will resume them),
 * and threads whose process may no longer run are left for sched_rq_del().
 */
static struct kthread *
sched_rq_pick(int cpu)
{
	struct sched_cpu *sc = &sched_cpu[cpu];
	struct kthread *p, *best = 0, *bestprev = 0, *prev = 0;
	int n, best_prio = -1, best_aff = -1;

	spin_lock(&sc->sc_rqlock);
	for (p = sc->sc_rqhead, n = 0; p != 0 && n < RQ_SCAN;
	     prev = p, p = p->t_runq, n++) {
		int prio, aff;

		if (!tcb_runnable(p))
			continue;
		if (kthread_owned_by_other(p, cpu))
			continue;
		prio = sched_effective_prio(p);
		aff = smt_affinity_score(p, cpu);
		if (best == 0 || prio > best_prio ||
		    (prio == best_prio && aff > best_aff)) {
			best = p;
			bestprev = prev;
			best_prio = prio;
			best_aff = aff;
		}
	}
	if (best != 0 && !kthread_claim_cpu(best, cpu_id())) {
		/*
		 * S437: somebody else claimed it between the scan and here.
		 * That owner will take it off this queue itself (sched_running
		 * calls sched_rq_del), so leave the link alone and report
		 * nothing this round.  The caller must NOT put it back: it is
		 * no longer ours, and enqueueing a TCB that is already running
		 * on another CPU is what produced "running tid 7 rq 6" and the
		 * vfs_lock/qspin corruption (a lock holder that was also on a
		 * run queue could be resumed twice).
		 * 中文：扫描到这里之间被别的核领走了。属主会自己把它从队列摘掉
		 * （sched_running 会调 sched_rq_del），所以不要动链、本轮返回空。
		 * 调用方也绝不能"放回去"：它已经不属于本核，把正在另一个核上跑的
		 * TCB 重新入队，正是 "running tid 7 rq 6" 和 vfs_lock/qspin 损坏
		 * 的来源（持锁线程同时还在队列上，可能被恢复两次）。
		 */
		best = 0;
	} else if (best != 0) {
		/*
		 * S437: claim and state change happen under the queue lock,
		 * together with the unlink.  A concurrent sched_rq_put() (wake)
		 * takes the same lock and refuses to link anything that is no
		 * longer KT_RUNNABLE, so "on a queue" and "runnable" can no
		 * longer disagree.
		 * 中文：领取与状态变更和摘链一起放在队列锁内。并发的唤醒
		 * sched_rq_put() 拿同一把锁，并拒绝把已不是 KT_RUNNABLE 的 TCB
		 * 挂链，于是"在队列上"与"可运行"不会再各说各话。
		 */
		best->t_state = KT_RUNNING;
		if (bestprev != 0)
			bestprev->t_runq = best->t_runq;
		else
			sc->sc_rqhead = best->t_runq;
		if (sc->sc_rqtail == best)
			sc->sc_rqtail = bestprev;
		if (sc->sc_nrun > 0)
			sc->sc_nrun--;
		best->t_runq = 0;
		best->t_runq_cpu = -1;
		best->t_want_cpu = cpu_id();
	}
	spin_unlock(&sc->sc_rqlock);
	sched_trace("pick", best, cpu);
	sched_note(best, SCEV_PICK, cpu);
	return (best);
}

/* Work stealing: one pass over the other CPUs, stopping at the first hit. */
static struct kthread *
sched_rq_steal(int cid)
{
	struct kthread *t;
	int i;

	for (i = 0; i < MAXCPU; i++) {
		if (i == cid || !sched_cpu[i].sc_online)
			continue;
		/*
		 * S436: with balancing off the BSP is online (so its TCBs are
		 * queued/owned consistently) but its queue is not a stealing
		 * target - that was S434's "BSP online without placement"
		 * wedge, where every TCB the BSP released was grabbed by an
		 * AP.  Default-path distribution must stay BSP-only.
		 * 中文：负载均衡关闭时 BSP 是"在线"的（这样它的 TCB 队列与属主
		 * 一致），但它的队列不是窃取目标——那正是 S434 说过的"只把 BSP
		 * 标在线、不开投放"会卡死的情形：BSP 每次释放的 TCB 都被 AP 抢走。
		 * 默认路径的分布必须仍然只在 BSP 上。
		 */
		if (i == 0 && !smp_bal)
			continue;
		if (sched_cpu[i].sc_nrun <= 0)
			continue;	/* unlocked hint only */
		if ((t = sched_rq_pick(i)) != 0)
			return (t);
	}
	return (0);
}

/*
 * S434: symmetric half of the "publish then wake" handshake, restricted to
 * *this* CPU's own queue.
 *
 * sched_rq_put() wakes a parked CPU after linking the TCB, but the idle CPU
 * has a window between its "nothing to run" decision and setting sc_parked:
 * an enqueue that lands inside it sees sc_parked == 0, sends no IPI, and the
 * CPU then halts with the TCB sitting on its own queue (observed exactly
 * that: "cpu7 nrun 1 head 3 ... | parked 1...").  Re-checking after
 * publishing sc_parked closes the window.
 *
 * Only the local queue is checked on purpose.  A remote queue can be
 * non-empty with nothing this CPU may take (every entry owned by its own
 * CPU), and treating that as "work pending" made all parked APs spin in the
 * scheduler loop instead of halting, which under TCG stretched pthread to
 * 90 s.  The local queue is different: everything on it is either unowned or
 * owned by this very CPU, i.e. takeable.
 */
static int
sched_local_work(int cid)
{
	struct sched_cpu *sc = &sched_cpu[cid];
	struct kthread *p;
	int n, found = 0;

	if (sc->sc_nrun <= 0)
		return (0);
	spin_lock(&sc->sc_rqlock);
	for (p = sc->sc_rqhead, n = 0; p != 0 && n < RQ_SCAN;
	     p = p->t_runq, n++) {
		if (!tcb_runnable(p)) {
			if (smp_bal)
			    printf("s434: cpu%d queued tid %d not runnable "
				    "(state %d used %d oncpu %d pstate %d)\n",
				    cid, p->t_tid, p->t_state, p->t_used,
				    p->t_oncpu, p->t_proc != 0 ?
				    p->t_proc->uk_state : -1);
			continue;
		}
		if (kthread_owned_by_other(p, cid)) {
			if (smp_bal)
			    printf("s434: cpu%d queued tid %d owned by "
				    "cpu%d\n", cid, p->t_tid, p->t_oncpu);
			continue;
		}
		found = 1;
		break;
	}
	spin_unlock(&sc->sc_rqlock);
	return (found);
}

/*
 * Repair pass.  A transition that returned a thread to KT_RUNNABLE without
 * enqueueing it (or one that left it queued after it stopped being runnable)
 * would otherwise make it invisible: the thread would never be picked again.
 * Only the idle path calls this, so the O(nkthread) walk costs nothing.
 */
static void
sched_rq_sweep(int cid)
{
	int i;

	for (i = 0; i < nkthread; i++) {
		struct kthread *t = &kthreads[i];

		if (!t->t_used)
			continue;
		/*
		 * S434: the invariant is "on a run queue <=> KT_RUNNABLE".
		 * Anything else still chained into a queue is stale and has to
		 * come off, or a picker will take it and resume a context that
		 * is blocked or dead.  This is the other half of the repair: a
		 * transition that forgot to dequeue can no longer hide.
		 * S434：不变式是"在运行队列上 ⟺ KT_RUNNABLE"。其它状态却仍挂在
		 * 链上，就是过期的——不摘掉的话，取线程的人会把它领走并恢复一个已经
		 * 阻塞或死掉的上下文。这是修复的另一半：忘记摘牌的迁移再也藏不住。
		 */
		if (KT_BASE(t->t_state) != KT_RUNNABLE) {
			if (t->t_runq_cpu >= 0)
				sched_rq_del(t);
			continue;
		}
		if (t->t_proc == 0)	/* kernel thread: global queue, not ours */
			continue;
		{
			/*
			 * S432: a KT_RUNNABLE TCB must sit on the queue of the CPU
			 * that owns it - sched_rq_pick() refuses a TCB owned by
			 * another CPU.  A TCB left on the wrong queue is
			 * therefore invisible to everyone: its owner's queue
			 * does not have it and every other picker skips it.
			 * That is exactly how the aio child wedged: picked from
			 * cpu0's queue, claim lost to cpu4, requeued on cpu0.
			 * Move it home and wake the owner.
			 * S432：KT_RUNNABLE 的 TCB 必须待在属主核的队列上——
			 * sched_rq_pick() 会跳过属主为别核的 TCB。排错队列就等于
			 * 对所有人隐身：属主队列里没有它，其他核又跳过它。aio 子
			 * 进程正是这样卡死的：从 cpu0 队列取走、领给 cpu4 失败、
			 * 又塞回 cpu0。这里把它搬回属主并唤醒属主。
			 */
			if (t->t_runq_cpu >= 0 && t->t_oncpu >= 0 &&
			    t->t_runq_cpu != t->t_oncpu &&
			    t->t_oncpu < MAXCPU &&
			    sched_cpu[t->t_oncpu].sc_online) {
				int own = t->t_oncpu;

				sched_rq_del(t);
				sched_rq_put(t, own);
				if (own != cid)
					smp_resched_cpu(own);
				continue;
			}
			/*
			 * S439e: repair a RUNNABLE TCB that is off every queue,
			 * owned or not.  The old "only unowned" rule protected a
			 * real dispatch window - but that window is KT_RUNNING,
			 * not KT_RUNNABLE: sched_rq_pick()/sched_running() set
			 * KT_RUNNING in the same critical section as the claim and
			 * the unlink.  A TCB that is still KT_RUNNABLE with a claim
			 * is therefore NOT mid-dispatch; it is the ghost this pass
			 * exists to fix ("tid 12120 ... last del ... oncpu 0 rq -1"
			 * while A/B output stops).  It happens when a queue move
			 * (del here, put on the owner) loses the race and put-refuse
			 * drops it, and the owner then never sweeps its own queue.
			 *
			 * Always go *home*: putting it on the scanning CPU's queue
			 * was the original invisibility (owner skips an owned TCB,
			 * scanner never picks it).  A running thread is untouched
			 * because its state is KT_RUNNING and the earlier
			 * "state != RUNNABLE" branch already skipped it.
			 */
			if (t->t_runq_cpu < 0 && tcb_runnable(t)) {
				sched_rq_put_home(t, cid);
			}
		}
	}
}

/* Transition helpers: the only places that flip runnability of a user TCB. */
static void
sched_runnable(struct kthread *t, int cpu)
{

	if (t == 0)
		return;
	/*
	 * S437: a TCB owned by another CPU is that CPU's live stack, not a
	 * wake candidate.  Bail out before touching the state, or we would
	 * publish a running thread as runnable.
	 * 中文：属主是别的核，说明那张栈还活着，不是唤醒对象。动状态之前就
	 * 退出，否则会把正在跑的线程标成可运行。
	 */
	if (t->t_oncpu >= 0 && t->t_oncpu != cpu)
		return;
	t->t_state = KT_RUNNABLE;
	sched_note(t, SCEV_RUNNABLE, cpu);
	sched_trace("runnable", t, cpu);
	sched_rq_put(t, cpu);
}

static void
sched_unrunnable(struct kthread *t, int state)
{

	if (t == 0)
		return;
	sched_rq_del(t);
	t->t_state = state;
	sched_note(t, SCEV_UNRUN, cpu_id());
	sched_trace("unrunnable", t, cpu_id());
}

/*
 * S434: a TCB that is about to execute on this CPU.  Three facts always
 * change together - the CPU claim, "off every run queue", and KT_RUNNING -
 * which is what makes the state usable as an invariant instead of a label.
 * 中文：一个即将在本核执行的 TCB。取属主、离开所有运行队列、置 KT_RUNNING，
 * 三件事必须一起变；状态能当不变式用，靠的就是这一点。
 */
static int
sched_running(struct kthread *t, int cpu)
{

	if (t == 0)
		return (0);
	/*
	 * S437: the claim can fail when the TCB is still owned by the CPU it
	 * was last on.  In that case it must NOT be marked running here -
	 * that CPU's stack is live and resuming it from this one is two CPUs
	 * on one kernel stack.  Report the failure so the caller can leave
	 * the thread queued for its owner instead.
	 * 中文：TCB 仍属于它上一次所在的核时 claim 会失败。此时绝不能在这里
	 * 置 RUNNING——那张栈是活的，从这个核 resume 就是两核同栈。返回失败，
	 * 让调用方把它留给属主核。
	 */
	if (!kthread_claim_cpu(t, cpu))
		return (0);
	sched_rq_del(t);
	t->t_state = KT_RUNNING;
	sched_note(t, SCEV_RUNNING, cpu);
	sched_trace("running", t, cpu);
	return (1);
}

/*
 * S434: this CPU is switching away from t.  If t is still fit to run it must
 * go back on a run queue *before* the CPU leaves its stack - another CPU may
 * pick it up immediately - and it must stop claiming to be KT_RUNNING.
 *
 * Only a KT_RUNNING TCB is eligible: block/zombie transitions already took it
 * off the queue and set their own state, and the idle carrier (t_proc == 0)
 * is never queued at all.
 * 中文：本核正从 t 切走。若它仍可运行，必须在离开它的内核栈之前回到运行队列
 * （别的核可能立刻取走），同时不再自称 KT_RUNNING。只处理 KT_RUNNING：阻塞/
 * 僵尸迁移已经摘牌并设好了自己的状态，idle 载体（t_proc == 0）从不入队。
 */
static void
sched_leave(struct kthread *t, int cpu)
{

	if (t == 0 || t->t_proc == 0)
		return;
	if (!KT_IS_ONCPU(t->t_state))
		return;			/* blocked, zombie: not runnable */
	/*
	 * S434: a thread must never leave a CPU while holding a spin lock -
	 * the next thread on this CPU would spin on a lock its holder is not
	 * running to release.  The bit exists so this can be stated instead of
	 * assumed; say it loudly if it ever happens.
	 */
	if (KT_IN_CS(t->t_state))
		printf("sched: cpu%d tid %d switched out in a critical section "
		    "(preempt_cnt %d)\n", cpu, t->t_tid, t->t_preempt_cnt);
	t->t_state = KT_RUNNABLE;
	sched_note(t, SCEV_LEAVE, cpu);
	sched_trace("leave", t, cpu);
	sched_rq_put_home(t, cpu);
}

/*
 * S434: non-static bridge used by the sync primitives (see kthread.h).  A
 * woken kernel thread goes back on the global queue; a woken user thread on a
 * per-CPU one.  Both must be linked, not merely marked.
 */
void
sched_make_runnable(struct kthread *t)
{

	if (t == 0)
		return;
	if (t->t_proc == 0) {
		kthread_wake(t);
		return;
	}
	sched_runnable(t, t->t_oncpu >= 0 ? t->t_oncpu : cpu_id());
}

/*
 * S411: user VA layout, derived from the boot memory plan instead of the
 * old fixed 48 MB heap / 512 MB mmap constants.  Defaults match a 128 MB
 * machine so the values are sane before proc_table_init() runs.
 * S411：用户地址空间布局由启动内存规划推导，默认值对应 128MB。
 */
static unsigned	user_heap_max = USER_HEAP_START + (64u * 1024u * 1024u);
static unsigned	mmap_base = USER_HEAP_START + (64u * 1024u * 1024u);
static unsigned	mmap_limit = USER_HEAP_START + (80u * 1024u * 1024u);
static void	user_layout_init(void);

/* EN: Accessor for the current user thread's TCB (used by preemption core). */
struct kthread *
cur_proc_kthread(void)
{

	return (cur_thread);
}
static int		next_pid = 2;

/*
 * KLT blocking primitives.  A block affects only the calling TCB, never the
 * whole process: sibling threads sharing the address space stay runnable.
 * proc->uk_state is kept in sync as a coarse "any thread blocked/waiting"
 * marker so the existing wait/wake code paths keep working, but runnability
 * is decided per TCB (t_state) by the scheduler.
 */

/* EN: Block the calling TCB with reason wchan; its process stays alive for siblings. */
static void
kthread_block_tcb(void *wchan)
{
	struct kthread *t = cur_thread;

	/*
	 * Rule: a single-threaded process blocks as a whole (classic BSD
	 * wait/pipe semantics, all waiters/wakers key off proc state).  Only
	 * a process with >1 live threads blocks just the calling TCB, leaving
	 * its siblings runnable -- the KLT advantage over ULT.
	 */
	if (cur != 0 && cur->uk_p_nthreads <= 1) {
		cur->uk_state = P_BLOCKED;
		/*
		 * Also block the main TCB.  If t_state stays KT_RUNNING,
		 * proc_sched()'s fall-back-to-self branch (mt->t_state==KT_RUNNING)
		 * fires and immediately resumes the just-blocked process, so a
		 * blocking syscall would "return" with a stale eax instead of
		 * waiting for its waker.  proc_wake() restores KT_RUNNABLE.
		 * 中文：同时阻塞主 TCB。若 t_state 仍为 KT_RUNNING，proc_sched()
		 * 末尾的"回落自己"分支会立即恢复刚阻塞的进程，使阻塞中的系统调用
		 * 不等唤醒就带着旧 eax 返回。proc_wake() 会恢复 KT_RUNNABLE。
		 */
		if (t != 0)
			sched_unrunnable(t, KT_BLOCK);
		return;
	}
	if (t != 0) {
		sched_unrunnable(t, KT_BLOCK);
		t->t_wchan = wchan;
	}
	/* multi-threaded: keep the process P_RUN so siblings keep running */
}

/* EN: Wake a process and restore its blocked TCB(s) to runnable. */
static void
proc_wake(struct process *p)
{
	struct kthread *t;
	int i;

	if (p == 0)
		return;
	/*
	 * S425: never resurrect a process that is in the middle of proc_exit()
	 * (the teardown drops the BKL while it waits for other CPUs, so a
	 * concurrent wakeup really can land here) or one that is already gone.
	 */
	if (p->uk_state == P_FREE || p->uk_state == P_EXITING)
		return;
	p->uk_state = P_RUN;
	for (i = 0; i < nkthread; i++) {
		t = &kthreads[i];
		if (t->t_used && t->t_proc == p && KT_BASE(t->t_state) == KT_BLOCK) {
			t->t_sleep_ticks++;	/* account wake from sleep/I/O */
			sched_on_wake(t);	/* boost interactivity, pick quantum */
			/*
			 * S428: queue it where it last ran when that CPU still
			 * owns the TCB, otherwise locally and let stealing move
			 * it.  sched_runnable() is the only place that makes a
			 * user thread visible to the scheduler again.
			 */
			sched_runnable(t, t->t_oncpu >= 0 ? t->t_oncpu : cpu_id());
			t->t_wchan = 0;
			/*
			 * S413: the woken thread keeps running on the CPU that
			 * owns it.  Nudge that CPU so it re-runs its scheduler
			 * now instead of at the next tick.
			 */
			if (t->t_oncpu >= 0)
				smp_resched_cpu(t->t_oncpu);
		}
	}
}

/*
 * KLT address-space switch: only reload CR3 when the selected thread belongs
 * to a different process.  Threads of one process share the page directory,
 * so a same-process switch updates only the TCB (kernel stack / registers).
 * resume_user() treats a pd of 0 as "keep current CR3".
 */
static unsigned
switch_pd_for(struct process *p)
{
	unsigned live_pd = hal_address_space_current();

	/*
	 * S421: compare against the LIVE CR3, not the cached cur_pd.
	 * proc_exit() switches to IdlePTD with a direct
	 * hal_address_space_activate() that does not touch cur_pd, so the
	 * cache can claim "already on p's PD" while CR3 actually points at
	 * the kernel directory.  Returning 0 then makes resume_user keep the
	 * wrong CR3 and the first user instruction faults #SS (seen only on
	 * APs running fork children under proctest).
	 */
	if (p->uk_pd != live_pd) {
		cur_pd = p->uk_pd;
		return (cur_pd);
	}
	cur_pd = live_pd;		/* resync cache with reality */
	return (0);			/* same address space: do not touch CR3 */
}

static unsigned next_pa;	/* first free physical page, set by main() */
static unsigned page_alloc(void);
static void *map_page(unsigned va, unsigned pa);
static void page_free(unsigned pa);
static int ucopyin(void *udaddr, void *kaddr, unsigned len);
static int ucopyout(void *kaddr, void *udaddr, unsigned len);

/* 中文：由 main() 在启动时调用，把 bump 分配器的起点定在内核镜像末尾之后 */
/* EN: Called by main() at boot: start the bump allocator after the kernel image */
void
page_alloc_set_floor(unsigned pa)
{

	pa = (pa + PAGE_SIZE - 1) & ~(PAGE_SIZE - 1);
	if (pa < 0x200000)
		pa = 0x200000;		/* keep the old floor for a small kernel */
	if (pa > next_pa)
		next_pa = pa;
}

/*
 * Reserve `size` bytes of contiguous physical memory from the bump allocator
 * and map it at `va` in the kernel's SYSTEM window (VA = KERNBASE + PA is an
 * identity map, but these tables need a *fixed* VA, so each page is mapped
 * explicitly).  The process table and the TCB pool are allocated this way so
 * their capacity is a memory question, not an image-layout question.
 * 从 bump 分配器预留一段连续物理内存并映射到固定内核 VA。进程表与 TCB 池
 * 都这样分配，容量只受内存限制，不再受镜像布局限制。
 */
/*
 * S410: install the page table for one 4 MB kernel window.
 *
 * locore only identity-maps 12 MB above KERNBASE (PDEs 0x3f8..0x3fa), and
 * pmap_enter() does *not* build page tables on demand - it calls pmap_pte(),
 * which returns 0 for a missing PDE, and then dereferences that 0 (reported
 * as TRAP 12 with cr2=0, which is exactly how the first attempt at this
 * layout died).  Every kernel window above 0xFEC00000 therefore has to be
 * opened explicitly before anything is mapped into it.
 * 为一个 4MB 内核窗口建页表。locore 只恒等映射 KERNBASE 以上 12MB
 * （PDE 0x3f8..0x3fa），而 pmap_enter() 不会按需建页表——它调 pmap_pte()，
 * 缺 PDE 时返回 0，随后解引用 0（表现为 TRAP 12 + cr2=0，S410 第一次尝试就是
 * 这么死的）。因此 0xFEC00000 以上的每个窗口都必须先显式打开。
 */
static int
kern_window_install(unsigned va)
{
	unsigned pdi = va >> 22;
	unsigned *pd = (unsigned *)kernel_pmap->pm_pdir;
	unsigned ptpa, *pt;
	int i;

	if (pdi >= 1024)
		return (-1);
	if (pd[pdi] & PG_V)
		return (0);		/* already installed */
	ptpa = page_alloc();
	pt = map_page(SCRATCH_PT, ptpa);
	for (i = 0; i < PAGE_SIZE / 4; i++)
		pt[i] = 0;
	/* supervisor-only: user page directories copy this PDE but the PTEs
	 * pmap_map() installs are supervisor as well. */
	pd[pdi] = ptpa | PG_V | PG_RW;
	return (0);
}

void *
kern_table_alloc(unsigned va, unsigned size)
{
	unsigned n = (size + PAGE_SIZE - 1) / PAGE_SIZE;
	unsigned pa0, pa;
	unsigned i;

	if (n == 0)
		return ((void *)va);
	pa0 = page_alloc();
	for (i = 1; i < n; i++) {
		pa = page_alloc();
		if (pa != pa0 + i * PAGE_SIZE)
			panic("kern_table_alloc: non-contiguous pages at %x", pa);
	}
	for (i = 0; i < n; i++) {
		/* open a new 4 MB kernel window when the range starts one */
		if (((va + i * PAGE_SIZE) & ((4u * 1024 * 1024) - 1)) == 0)
			(void)kern_window_install(va + i * PAGE_SIZE);
		pmap_map((vm_offset_t)(va + i * PAGE_SIZE),
		    (vm_offset_t)(pa0 + i * PAGE_SIZE),
		    (vm_offset_t)(pa0 + (i + 1) * PAGE_SIZE),
		    VM_PROT_READ | VM_PROT_WRITE);
	}
	bzero((void *)va, n * PAGE_SIZE);
	return ((void *)va);
}

static void sig_deliver(struct process *, struct sysregs *);
/* S424: the single thread-selection policy (defined with sched_tick below). */
static struct kthread *fair_pick_next(struct kthread *me);
static int console_fg_pgrp;

/*
 * S430: guard for the page allocator.  The free list, the bump pointer and
 * the counters are global, and user_page_fault() now has a branch that runs
 * *without* the big kernel lock, so they can no longer rely on it.  This is
 * the first piece of the BKL split (#10): a subsystem lock that is correct on
 * its own, so the BKL can be dropped path by path instead of all at once.
 */
static struct qspinlock	page_lock;
static unsigned page_free_list;
static unsigned page_nalloc, page_nfree, page_ninuse;

/*
 * S431: guard for the user page tables (step 1 of the S430 roadmap: a lock
 * that is correct on its own, so the BKL can be dropped path by path).
 *
 * Scope: every write to a user page directory, a user page table or a user
 * PTE, plus the page-table page allocation that goes with it.  It is one
 * global lock rather than one per address space: page tables are walked from
 * more than one address space at a time (fork copies the parent while the
 * child's CR3 is live) and the hot path is a single PTE store, so per-space
 * locking would buy nothing but a lookup.
 *
 * It is deliberately *recursive on the owning CPU*.  user_map() has to
 * allocate a page-table page in the middle of an edit, page_alloc() may call
 * zcomp_reclaim(), and that walks the very page tables the caller is
 * editing.  Forbidding that re-entry would mean restructuring every helper
 * into "allocate first, edit second", and the reclaim would still be free to
 * compress the PTE we are about to overwrite.  Recursion makes the re-entry
 * harmless: same CPU, same edit sequence, no second lock.
 *
 * Ordering: pmap_lock -> page_lock (user_map allocates a table page while
 * holding it) and pmap_lock -> zcomp lock (free_address_space/zcomp_reclaim).
 * Nothing takes either of those and then asks for pmap_lock.
 *
 * 用户页表锁（S430 路线图第 1 步）。范围：用户页目录/页表/PTE 的任何写入，
 * 以及随之而来的页表页分配。用一把全局锁而不是每个地址空间一把：fork 会一边
 * 拷父进程一边让子进程的 CR3 生效，热点又只是一条 PTE 存储，按地址空间分锁
 * 只多一次查找。这把锁**对持有它的 CPU 可递归**：user_map 在编辑中途要分配
 * 页表页，page_alloc 可能进入 zcomp_reclaim，而后者恰好会遍历调用方正改的
 * 页表。禁止重入就得把每个辅助函数改成“先分配后编辑”，而且回收依然可以压缩
 * 我们即将覆盖的那个 PTE。递归让重入无害：同一个 CPU、同一段编辑、不取第二
 * 把锁。锁序：pmap_lock -> page_lock、pmap_lock -> zcomp 锁，反向没有路径。
 */
static struct qspinlock	pmap_lock;
static volatile int	pmap_owner = -1;	/* cpu_id() of the holder */
static int		pmap_depth;		/* recursion depth (owner only) */

static void
pmap_lock_enter(void)
{
	int me = cpu_id();

	/*
	 * S433: the wrapper *is* the reentrancy gate.  A queued lock cannot be
	 * reentered - the node is per-CPU and the holder is spinning on it -
	 * so the owner check has to absorb the re-entry before qspin_lock()
	 * is ever reached.  It does: the inner call returns here with one
	 * more depth, never touching the lock.  That is why this lock could
	 * be converted while page_lock (no owner wrapper) only can be after
	 * its own recursion is restructured.
	 * S433：这层包装就是重入闸门。排队锁不能重入（节点是每核的、持有者
	 * 正在其上自旋），所以必须在到达 qspin_lock() 之前由属主判定吸收掉重
	 * 入——内层调用在这里加一层深度就返回，完全不碰锁。正因如此 pmap_lock
	 * 可以直接换，而 page_lock（没有属主包装）得先改造它自己的递归。
	 */
	if (pmap_owner == me) {
		pmap_depth++;
		return;
	}
	qspin_lock(&pmap_lock);
	pmap_owner = me;
	pmap_depth = 1;
}

static void
pmap_lock_exit(void)
{

	if (--pmap_depth > 0)
		return;
	pmap_owner = -1;
	qspin_unlock(&pmap_lock);
}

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
 * larger guest would need a 2 MB window (see the VA map at PROC_TABLE_VA -
 * there is no room left above 0xFEC00000 for one).
 * COW 引用计数表。16 位 + 独占窗口，两个独立缺陷逼出来的：
 *   - 原来是字节计数，page_ref_inc() 在 255 饱和；1000 个子进程共享父进程的页
 *     时计数不再增长，等到 745 个退出后 page_put 看到 1，就把剩下 254 个还在
 *     映射的页释放掉了。1024 槽必须用 16 位。
 *   - PAGE_REF_VA 原来是 0xFE900000，与页缓存的 PCACHE_VA 同址：经
 *     tmpfs/ffs/jlfs 读文件会把缓存页直接映射到引用计数表上，page_ref_get()
 *     读回的就是文件内容。现在搬到没人用的 0xFEC00000。
 * 窗口 1MB，即 1MB/2 = 524288 页 = 2GB 内存；更大的 guest 需要 2MB 窗口，而
 * 0xFEC00000 以上已经没有空间（见 PROC_TABLE_VA 处的表的 VA 图）。
 */
#define	PAGE_REF_VA	KVA_PAGE_REF	/* S411: 2 MB window: 2 B/page -> 4 GB */
#define	PAGE_REF_MAX	(2u * 1024 * 1024 / 2)	/* entries, not bytes */
static unsigned short	*page_ref;	/* one refcount per physical page */
static unsigned	page_ref_pages;		/* entries actually mapped */
unsigned	cow_faults;
unsigned	cow_copies;
unsigned	cow_shared;

/* 中文：把物理地址换算为 COW 引用计数表索引，超出表覆盖范围返回 0 */
/* EN: Convert a physical address into an index in the COW reference-count table, returning 0 when out of range */
static unsigned
page_index(unsigned pa)
{
	unsigned i = pa >> 12;

	if (page_ref == 0 || i >= page_ref_pages)
		return (0);
	return (i);
}

/* 中文：设置物理页的 COW 引用计数值，超出表范围则忽略 */
/* EN: Set the COW reference count for a physical page, ignoring pages outside the table */
static void
page_ref_set(unsigned pa, unsigned v)
{
	unsigned i = page_index(pa);

	if (i != 0)
		page_ref[i] = (unsigned short)v;
}

/* 中文：读取物理页的 COW 引用计数，超出表范围的页视作独占返回 1 */
/* EN: Get the COW reference count of a physical page, returning 1 (treated as unshared) for pages outside the table */
static unsigned
page_ref_get(unsigned pa)
{
	unsigned i = page_index(pa);

	return (i != 0 ? page_ref[i] : 1);
}

/*
 * S431: atomic 16-bit add.  The refcounts are read and written from more
 * than one CPU now (a fork on CPU A bumps the count while the other process
 * on CPU B drops it in exit), and a plain ++ compiles to load/add/store, so
 * two CPUs could lose an increment and page_put() would then free a page
 * that is still mapped.
 * S432: the `lock xaddw` that used to be inlined here moved to
 * arch/i386/atomic.c (atomic_xadd16) - asmble.md keeps all assembly under
 * arch/.  Same instruction, same "returns the old value" contract, which is
 * what the "am I the last user" decision below needs.
 * 16 位原子加。引用计数现在会被多个 CPU 触碰（A 核 fork 时加，B 核 exit 时减），
 * 普通 ++ 会编译成 load/add/store，两个 CPU 可能丢掉一次自增，page_put() 就会
 * 释放仍在映射的页。S432：原先内联在这里的 `lock xaddw` 移到
 * arch/i386/atomic.c（atomic_xadd16），语义不变——仍返回旧值。
 */
static unsigned
page_ref_add(unsigned pa, int delta)
{
	unsigned i = page_index(pa);

	if (i == 0)
		return (0);
	return ((unsigned)atomic_xadd16(&page_ref[i], delta));
}

/* 中文：递增物理页的 COW 引用计数（原子），超出表范围则忽略 */
/* EN: Atomically increment a physical page's COW reference count, ignoring pages outside the table */
static void
page_ref_inc(unsigned pa)
{

	(void)page_ref_add(pa, 1);
}

/* 中文：释放对物理页的一次引用（原子）：旧值大于 1 只递减，否则清零并放回空闲链表 */
/* EN: Release one reference to a physical page (atomically): decrement when the old value was above 1, otherwise clear it and return the page to the free list */
static void
page_put(unsigned pa)
{
	unsigned old = page_ref_add(pa, -1);

	if (old > 1)
		return;			/* another mapping still uses it */
	page_ref_set(pa, 0);
	page_free(pa);
}

/*
 * Size and map the COW refcount table for this machine.  Called once from
 * main() right after page_alloc_set_floor(), i.e. before the first user
 * page can be shared.  The window is 1 MB (4 GB of RAM, the 32-bit limit);
 * the table costs one byte per page, so a 512 MB guest maps 128 KB and a
 * 4 GB guest maps the full 1 MB.  Pages allocated while the table is being
 * set up are not refcounted (page_ref is still 0), which is exactly right:
 * they are permanent kernel tables and are never COW-shared.
 * 按本机内存为 COW 引用计数表定容并映射。由 main() 在 page_alloc_set_floor()
 * 之后调用一次，早于任何用户页被共享。窗口 1MB（覆盖 4GB，即 32 位上限），
 * 表每页 1 字节：512MB guest 映射 128KB，4GB guest 恰好用满 1MB。建表期间分配
 * 的页不做引用计数（此时 page_ref 仍为 0），这正是期望行为——它们是永不共享
 * 的内核表。
 */
void
page_ref_init(void)
{
	unsigned pages, bytes;

	pages = (physmem > 0) ? (unsigned)physmem : (0x4000000u >> 12);
	if (pages > PAGE_REF_MAX)
		pages = PAGE_REF_MAX;
	bytes = pages * (unsigned)sizeof(unsigned short);
	bytes = (bytes + PAGE_SIZE - 1) & ~(PAGE_SIZE - 1);
	(void)kern_table_alloc((unsigned)PAGE_REF_VA, bytes);
	page_ref_pages = pages;
	page_ref = (unsigned short *)(unsigned)PAGE_REF_VA;
	printf("usermode: COW refcount %d pages (%d KB, 16-bit) at %x\n",
	    pages, bytes / 1024, PAGE_REF_VA);
}

#define	CD_IMAGE_VA	KVA_CD_IMAGE	/* kernel window for a file read from CD */
static unsigned cd_mapped;		/* bytes mapped at CD_IMAGE_VA */

/*
 * Map (lazily) a kernel window big enough for one image read from the
 * ISO9660 root.  Physical pages come from the bump allocator, so they are
 * contiguous, but we map them one page at a time.
 */
/* 中文：惰性映射一块内核窗口，用于容纳从 ISO9660 根读取的单个映像；超限返回 0，否则返回窗口虚拟地址 */
/* EN: Lazily map a kernel window large enough for one image read from the ISO9660 root; returns 0 if too large, else the window VA */
static unsigned char *
cd_map(unsigned size)
{
	unsigned need = (size + PAGE_SIZE - 1) & ~(PAGE_SIZE - 1);
	unsigned i;

	if (need == 0 || need > 4 * 1024 * 1024)
		return (0);
	for (i = cd_mapped; i < need; i += PAGE_SIZE) {
		unsigned pa = page_alloc();

		pmap_map((vm_offset_t)(CD_IMAGE_VA + i), (vm_offset_t)pa,
		    (vm_offset_t)pa + PAGE_SIZE,
		    VM_PROT_READ | VM_PROT_WRITE);
	}
	cd_mapped = need;
	return ((unsigned char *)CD_IMAGE_VA);
}
static unsigned umask_val = 022;

/* 中文：VFS 物理页分配包装：分配一页并返回其物理地址 */
/* EN: VFS physical page allocation wrapper: allocate one page and return its physical address */
unsigned
vfs_page_alloc(void)
{

	return (page_alloc());
}

/* 中文：VFS 物理页释放包装：归还一页物理内存 */
/* EN: VFS physical page free wrapper: return one physical page to the allocator */
void
vfs_page_free(unsigned pa)
{

	page_free(pa);
}

/*
 * Drop a kernel-window mapping (TMPFS_VA style).
 *
 * S7.8.5 NOTE: this clears the PTE directly, which leaves the pv_table entry
 * that pmap_map() registered for (kernel_pmap, va) in place.  The next
 * pmap_map() at the same VA then sees opa == 0 (no pmap_remove()) and adds a
 * second entry for that VA, so every tmpfs truncate/rewrite cycle leaks one
 * entry that still claims the VA maps the old page.  Routing this through
 * pmap_remove() fixes the accounting, and it was tried: the aiotest failure
 * rate in a 200-round soak went from ~17-30% to ~69%, so it is reverted
 * until the underlying corruption is understood (see RESUME-TASK.md 7.8.5).
 * Do not "fix" this silently again - measure first.
 * 中文：这里直接清 PTE，会把 pmap_map() 为 (kernel_pmap, va) 登记的 pv 项留下。
 * 下次在同一 VA 上 pmap_map() 看到 opa == 0（不会调 pmap_remove），于是又插一条
 * 同 VA 的项，因此每次 tmpfs truncate/重写都会漏一条"该 VA 仍映射旧页"的项。
 * 改走 pmap_remove() 能修正记账，也确实试过：200 轮 soak 里 aiotest 的失败率
 * 从约 17–30% 变成约 69%，所以在搞清底层损坏原因之前先撤回（见 RESUME-TASK.md
 * §7.8.5）。不要再悄悄"顺手修"这里——先测。
 */
void
vfs_page_unmap(unsigned va)
{
	struct pte *pte;

	pte = pmap_pte(kernel_pmap, (vm_offset_t)va);
	if (pte != 0)
		*(int *)pte = 0;
	tlbflush();
}

/* 中文：返回页分配器的统计：已分配、已释放与当前在用页数 */
/* EN: Return page allocator statistics: pages allocated, freed and currently in use */
void
vfs_page_stats(unsigned *nalloc, unsigned *nfreed, unsigned *ninuse)
{

	*nalloc = page_nalloc;
	*nfreed = page_nfree;
	*ninuse = page_ninuse;
}

static int zcomp_reclaim(int n);
static int in_zcomp;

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
static unsigned con_pte_checks;
static int con_pte_warn;

void
console_pte_check(void)
{
	struct pte *pte;
	unsigned v, pde;

	if ((++con_pte_checks & 0x3ff) != 0)
		return;
	pte = pmap_pte(kernel_pmap, (vm_offset_t)Crtat);
	if (pte == 0)
		return;
	v = *(unsigned *)pte;
	if ((v & PG_FRAME) == 0xb8000)
		return;
	if (con_pte_warn++ >= 8)
		return;
	pde = ((unsigned *)kernel_pmap->pm_pdir)[(unsigned)Crtat >> 22];
	printf("\nconsole: VGA PTE clobbered pte %08x frame %x crt %p "
	    "pde %08x pid %d tid %d cpu %d\n", v, v & PG_FRAME, Crtat, pde,
	    cur != 0 ? cur->uk_pid : -1,
	    cur_thread != 0 ? cur_thread->t_tid : -1, cpu_id());
}

/*
 * S410: set while a user page fault is being handled.
 *
 * page_alloc() reclaims by compressing private anonymous pages of the current
 * process.  Doing that inside the fault path livelocks: the fault allocates a
 * page (triggering reclaim), reclaim compresses the page the handler is about
 * to write or the page the retried instruction is about to touch, the
 * instruction faults again, and the two chase each other.  With 1000 children
 * this wedged the machine at child 417 with CR2 pinned on one stack page.
 * 用户缺页处理期间置位。page_alloc() 的回收会压缩当前进程的私有匿名页，若在
 * 缺页路径里做，就会自锁：缺页分配一页（触发回收），回收又压缩了处理程序即将
 * 写入的页或重试指令要访问的页，指令再次缺页，两者互相追逐。1000 个子进程时
 * 机器就卡在第 417 个，CR2 固定在某一个栈页上。
 */
/*
 * S431: per CPU.  It used to be one global flag, which meant a fault on CPU
 * A also silenced reclaim for a faulting CPU B - and, worse, CPU B clearing
 * the flag when it finished re-enabled reclaim inside CPU A's handler, which
 * is exactly the livelock described above.  Only the CPU that is actually
 * inside its own fault handler may suppress its own reclaim.
 * 改为每 CPU 一份。原来是全局标志：A 核缺页会让 B 核的缺页也失去保护；更糟的是
 * B 核退出处理时把标志清掉，A 核的处理程序里回收又被放开，正是上面那种活锁。
 * 只有真正处在自己缺页处理中的 CPU 才能抑制自己的回收。
 */
static int in_fault_cpu[MAXCPU];
#define	in_fault	(in_fault_cpu[cpu_id()])
static int user_ok(unsigned p, unsigned len);
static int user_ok_w(unsigned p, unsigned len);
static void proc_sched(void);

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
static int
reclaim_watermark(void)
{
	unsigned hi = (physmem > 0) ? ((unsigned)physmem / 4u * 3u) : 0;

	return ((int)(hi > RECLAIM_FLOOR ? hi : RECLAIM_FLOOR));
}

/* 中文：分配一页物理内存：内存紧张时先尝试压缩回收私有匿名页，否则从空闲链表取或推进 bump 指针 */
/* EN: Allocate a physical page: under memory pressure first try to reclaim private anonymous pages via compression, then pop the free list or bump the pointer */
/*
 * S7.8.5.5: the VGA text buffer is physical 0xB8000 and this kernel writes
 * every console character into it as (ATTR << 8) | c, i.e. one byte of text
 * followed by an 0x07 attribute byte.  The wild-jump crash dumps show exactly
 * that byte pattern *inside a user stack* (0x07200720 repeated, and the text
 * of the crash dump itself), so a user page was mapped onto the VGA frame -
 * the console then scribbles over the process's return addresses and the next
 * `ret` jumps to 0x07200720.
 *
 * Nothing below 1 MB may ever be handed out: the bump allocator starts at
 * >= 0x200000 and BIOS/VGA hold 0xA0000-0xFFFFF.  So a low page can only get
 * into the free list through a bogus page_free().  Refuse it, loudly, so the
 * culprit shows up in the log instead of turning into a heap page.
 * 中文：VGA 文本缓冲是物理 0xB8000，内核把每个字符按 (ATTR << 8) | c 写进去，
 * 也就是"一个正文字节 + 0x07 属性字节"。野跳崩溃的转储里正好出现这种字节图形
 * （重复的 0x07200720、以及崩溃转储自身的文本），说明有用户页被映射到了 VGA
 * 帧上——控制台随后把进程的返回地址写过，下一次 ret 就跳到 0x07200720。
 * 1MB 以下的页永远不该发出去：bump 指针起于 >= 0x200000，0xA0000-0xFFFFF 是
 * BIOS/VGA。所以低页只能是通过一次错误的 page_free() 进入空闲链表的。这里拒绝
 * 并大声报出来，让下一个故障现场直接指出凶手，而不是把它变成堆页。
 */
static int page_low_warn;

/*
 * S7.8.5.7: is this frame somebody's page table?
 *
 * The kernel windows (console atdevbase+0x18000, scratch 0xFEC00000, tmpfs
 * 0xFE600000, page cache 0xFE900000) all live above PPDROFF, so their page
 * tables are shared by every address space and are supposed to live until
 * reboot.  Both surviving symptoms are explained by one of them being
 * recycled:
 *   - the console's PTE read back as a *user stack* PTE (0x0700067), so the
 *     console wrote its text into a process's stack -> wild jump to 0x07200720;
 *   - a page-cache fill whose readraw() returned 11 bytes, yet the very same
 *     window read back zeros microseconds later.
 * Naming the frame at free time turns that from inference into a log line.
 * 中文：这块帧是不是某人的页表？内核窗口（控制台 0xFE0B8000、scratch
 * 0xFEC00000、tmpfs 0xFE600000、页缓存 0xFE900000）都在 PPDROFF 之上，页表由
 * 所有地址空间共享，本该活到重启。现存两个症状都能由"其中一个被回收"解释：
 * 控制台 PTE 读回来是*用户栈*的 PTE（0x0700067），于是控制台把文本写进进程栈，
 * 下一次 ret 就跳到 0x07200720；页缓存填充 readraw() 明确返回 11 字节，微秒后
 * 同一窗口读回却是零。在释放点报出帧号，就不必再靠推断。
 */
static int page_pt_warn;

static void
page_pt_report(const char *what, unsigned pa, void *ret)
{
	unsigned *pd = (unsigned *)kernel_pmap->pm_pdir;
	int i, n = 0;

	for (i = USER_PDE_LIMIT; i < 1024; i++) {
		if ((pd[i] & PG_V) == 0 || (pd[i] & PG_FRAME) != pa)
			continue;
		if (page_pt_warn++ < 16)
			printf("page: %s KERNEL PT %x (pde[%x] %08x) pid %d "
			    "tid %d cpu %d ret %p\n", what, pa, i, pd[i],
			    cur != 0 ? cur->uk_pid : -1,
			    cur_thread != 0 ? cur_thread->t_tid : -1,
			    cpu_id(), ret);
		n++;
	}
	if (n == 0)
		return;
}

static void
page_low_report(const char *what, unsigned pa, void *ret)
{
	unsigned *p;

	if (pa >= 0x100000)
		return;
	if (page_low_warn++ >= 16)
		return;
	p = 0;
	if (pa != 0 && (pa & (PAGE_SIZE - 1)) == 0 &&
	    pmap_kmap_fast((vm_offset_t)SCRATCH_PAGE, (vm_offset_t)pa) == 0)
		p = (unsigned *)SCRATCH_PAGE;
	printf("page: %s LOW pa %x pid %d tid %d cpu %d ret %p first %08x\n",
	    what, pa, cur != 0 ? cur->uk_pid : -1,
	    cur_thread != 0 ? cur_thread->t_tid : -1, cpu_id(), ret,
	    p != 0 ? p[0] : 0);
}

static unsigned
page_alloc(void)
{
	unsigned pa;
	void *ret = __builtin_return_address(0);

	/*
	 * S430: pop under page_lock.  The reclaim hook stays *outside* it -
	 * zcomp_reclaim() frees pages through page_free(), and taking the lock
	 * there would self-deadlock on a non-recursive spinlock.
	 */
	qspin_lock(&page_lock);
	while (page_free_list != 0) {
		unsigned *p = map_page(SCRATCH_PAGE, page_free_list);

		pa = page_free_list;
		page_free_list = *p;
		if (pa < 0x100000) {		/* S7.8.5.5: never */
			qspin_unlock(&page_lock);
			page_low_report("alloc", pa, ret);
			page_low_warn--;
			qspin_lock(&page_lock);
			continue;
		}
		page_nalloc++;
		page_ninuse++;
		page_ref_set(pa, 1);
		qspin_unlock(&page_lock);
		return (pa);
	}
	qspin_unlock(&page_lock);

	/*
	 * Memory-pressure hook: before bumping into more RAM, try to compress
	 * a few private anonymous pages.  The compressed pages stay in RAM,
	 * so this trades CPU for headroom instead of going to swap (there is
	 * no swap device in this port).
	 * 内存压力钩子：在继续向物理内存推进之前，先压缩少量进程私有匿名页。
	 * 压缩后的页仍在 RAM 中，用 CPU 换空间，而不是写 swap（本端口没有
	 * swap 设备）。
	 */
	if (page_ninuse > (unsigned)reclaim_watermark() &&
	    !in_zcomp && !in_fault && cur != 0)
		(void)zcomp_reclaim(8);

	qspin_lock(&page_lock);
	while (page_free_list != 0) {
		unsigned *p = map_page(SCRATCH_PAGE, page_free_list);

		pa = page_free_list;
		page_free_list = *p;
		if (pa < 0x100000) {		/* S7.8.5.5: never */
			qspin_unlock(&page_lock);
			page_low_report("alloc", pa, ret);
			page_low_warn--;
			qspin_lock(&page_lock);
			continue;
		}
		page_nalloc++;
		page_ninuse++;
		page_ref_set(pa, 1);
		qspin_unlock(&page_lock);
		return (pa);
	}
	pa = next_pa;
	if (pa == 0)
		panic("usermode: page_alloc before page_alloc_set_floor");
	next_pa += PAGE_SIZE;
	/*
	 * Ceiling comes from the boot memory plan (S411), which uses 64-bit
	 * arithmetic on the BIOS/E801 page count.  The old `physmem << 12`
	 * expression wrapped to 0 on a 4 GB guest and disabled the check.
	 * 上界来自启动内存规划（S411），用 64 位运算处理 BIOS/E801 页数；
	 * 旧的 `physmem << 12` 在 4GB guest 上会回绕成 0，等于取消检查。
	 */
	if ((unsigned long long)next_pa >= (unsigned long long)mem_phys_limit)
		panic("usermode: out of physical memory");
	page_nalloc++;
	page_ninuse++;
	page_ref_set(pa, 1);
	qspin_unlock(&page_lock);
	return (pa);
}

/* 中文：释放一页物理内存：忽略非法地址，把页压入 LIFO 空闲链表并更新引用计数与统计 */
/* EN: Free a physical page: ignore invalid addresses, push it on the LIFO free list and update refcount and statistics */
static void
page_free(unsigned pa)
{
	unsigned *p;

	if (pa == 0 || (pa & (PAGE_SIZE - 1)) != 0)
		return;
	/*
	 * S7.8.5.5: a page below 1 MB is never ours to give away - refuse it
	 * and name the caller.  See page_low_report() for why this is the
	 * 0x07200720 wild jump (VGA text buffer in a user stack).
	 * 中文：1MB 以下的页从来不属于可分配范围——拒绝，并报出调用者。原因见
	 * page_low_report()：这正是 0x07200720 野跳（用户栈里出现 VGA 文本缓冲）。
	 */
	if (pa < 0x100000) {
		page_low_report("free", pa, __builtin_return_address(0));
		return;
	}
	/* S7.8.5.7: never give a kernel page table back to the pool */
	page_pt_report("free", pa & PG_FRAME, __builtin_return_address(0));
	/*
	 * S439: a page that reaches the free list with a live reference count
	 * is the source of every "the process's own text page vanished" crash
	 * on this port.  Whoever still maps it keeps using memory that the
	 * next allocation hands to somebody else - and once that somebody is
	 * a page table, the victim reads physical addresses (0x7200720 in the
	 * last soak was a page directory) and dies with SIGSEGV several
	 * rounds later, far from the free.
	 *
	 * A legitimate free always sees ref == 1 (a page we just allocated)
	 * or 0 (page_put() decremented it to zero first), so ref > 1 here is
	 * never right: say so, with the process that did it.
	 * 中文：带着活引用计数回到空闲链表的页，是本端所有"进程自己的代码页消失"
	 * 崩溃的来源：还映射着它的那一方会继续用一块下一轮就发给别人的内存——一旦
	 * 拿到它的是页表，受害者就会读到物理地址（上次 soak 里的 0x7200720 是一个
	 * 页目录）并在若干轮之后死掉，离真正释放它的地方很远。
	 * 合法的释放看到的计数一定是 1（刚分配的页）或 0（page_put 已经减到 0），
	 * 所以这里 > 1 从来不对：打出来，并带上做这件事的进程。
	 */
	if (page_ref_get(pa) > 1)
		printf("page: free %x ref %u pid %d tid %d cpu %d\n", pa,
		    page_ref_get(pa), cur != 0 ? cur->uk_pid : -1,
		    cur_thread != 0 ? cur_thread->t_tid : -1, cpu_id());
	/*
	 * S7.8.5 probe: a page directory has no extra reference of its own -
	 * page_alloc() hands it out with ref 1 and the owner keeps it until
	 * free_address_space() - so the "ref > 1" test above can never catch a
	 * directory that is freed while another process still runs on it.
	 * That is exactly the shell crash: its PD frame ended up holding three
	 * kernel PDEs and nothing else.  Ask the process table instead: is this
	 * frame the live PD of a process other than the one doing the free?
	 * 中文：页目录帧自己不带额外引用——page_alloc() 给它 ref 1，属主一直用到
	 * free_address_space()——所以上面的 "ref > 1" 抓不到"别的进程还在用的页目录
	 * 被释放"。shell 崩溃正是如此：它的页目录帧里只剩 3 个内核 PDE。改成问进程
	 * 表：这一帧是不是"除施放者之外某个活进程"的页目录？
	 */
	{
		int k;

		for (k = 0; k < NPROC; k++) {
			struct process *q = &procs[k];

			if (q == cur || q->uk_state == P_FREE ||
			    q->uk_pd == 0 || q->uk_pd != pa)
				continue;
			printf("page: free LIVE PD %x of pid %d by pid %d "
			    "tid %d cpu %d\n", pa, q->uk_pid,
			    cur != 0 ? cur->uk_pid : -1,
			    cur_thread != 0 ? cur_thread->t_tid : -1,
			    cpu_id());
			break;
		}
	}
	qspin_lock(&page_lock);
	p = map_page(SCRATCH_PAGE, pa);
	*p = page_free_list;
	page_free_list = pa;
	page_ref_set(pa, 0);
	page_nfree++;
	if (page_ninuse > 0)
		page_ninuse--;
	qspin_unlock(&page_lock);
}

/*
 * Physical-page accounting snapshot, printed when the kernel goes idle.
 * The interesting number is page_ninuse: it must stay flat across repeated
 * fork/exit churn (kernel stacks, page tables and TCBs are all recycled),
 * and `next free' only moves when the bump allocator really had to grow.
 * 内核转入空闲时打印的物理页账目。关键是 page_ninuse：反复 fork/exit 之后它
 * 必须保持平稳（内核栈、页表、TCB 都会被回收），只有 bump 分配器真正扩张时
 * “next free” 才会前进。
 */
static void
mem_report(void)
{

	printf("mem: %d pages in use, %d allocated, next free %x\n",
	    page_ninuse, page_nalloc, next_pa);
}

/*
 * Release a whole user address space: every user page, every page table and
 * the page directory itself.  The caller must have switched CR3 away from
 * this directory first.  Entries at/above PPDROFF are kernel mappings and
 * are never touched.
 */
/* 中文：释放整个用户地址空间：逐个释放用户页、压缩页槽、页表与页目录，内核映射区不碰；调用前须已切换 CR3 */
/* EN: Release a whole user address space: free every user page, compressed-page slot, page table and the directory; kernel mappings untouched; caller must have switched CR3 away first */
/*
 * S7.8.5 probe helper: read one PDE of a page directory without keeping the
 * window pointer.  Used to watch the directory that execve() has just built.
 * 中文：探针辅助函数：读某个页目录的一项 PDE，不保留窗口指针。用于盯 execve()
 * 刚建好的那个页目录。
 */
static unsigned
pd_peek(unsigned pdpa, unsigned idx, unsigned *presentp)
{
	unsigned *pd;
	unsigned val = 0, present = 0;
	int i;

	preempt_disable();
	pd = map_page(SCRATCH_PD, pdpa);
	for (i = 0; i < USER_PDE_LIMIT; i++)
		if ((pd[i] & PG_V) != 0)
			present++;
	val = pd[idx & (USER_PDE_LIMIT - 1)];
	preempt_enable();
	*presentp = present;
	return (val);
}

static void
free_address_space(unsigned pdpa, const char *tag)
{
	unsigned *pd = map_page(SCRATCH_PD, pdpa);
	int i, j;

	/*
	 * S7.8.5 probe: the shell (pid 1) once died with its own page
	 * directory reduced to the 3 kernel PDEs - i.e. its address space was
	 * freed while it was still running.  Name the caller and the victim so
	 * the next soak says who did it instead of leaving it to inference.
	 * 中文：探针：shell（pid 1）曾带着"只剩 3 个内核 PDE"的页目录死去，
	 * 也就是它还在跑时地址空间就被释放了。这里打印调用者与受害者，
	 * 下次 soak 直接给出凶手，不必再靠推断。
	 */
	printf("free_address_space %x tag %s cur pd %x pid %d\n",
	    pdpa, tag, cur != 0 ? cur->uk_pd : 0,
	    cur != 0 ? cur->uk_pid : -1);

	pmap_lock_enter();
	for (i = 0; i < USER_PDE_LIMIT; i++) {
		unsigned *pt;

		if ((pd[i] & PG_V) == 0)
			continue;
		pt = map_page(SCRATCH_PT, pd[i] & PG_FRAME);
		for (j = 0; j < PAGE_SIZE / 4; j++) {
			if (pt[j] & PG_ZCOMP) {
				/* compressed page: release its pool slot */
				zcomp_free_slot((pt[j] & PG_FRAME) >> 12);
				pt[j] = 0;
			} else if (pt[j] & PG_V)
				page_put(pt[j] & PG_FRAME);
		}
		page_free(pd[i] & PG_FRAME);
		pd[i] = 0;
	}
	page_free(pdpa);
	pmap_lock_exit();
}

/* 中文：把物理页 pa 映射可读写到内核临时虚拟地址 va，并返回该虚拟地址 */
/* EN: Map physical page pa read-write at the kernel scratch virtual address va and return that address */
static void *
map_page(unsigned va, unsigned pa)
{

	/*
	 * S7.8.2.1: rewrite the window PTE in place and invalidate that one
	 * page.  The window belongs to this CPU alone, so this needs no pv
	 * entry, no malloc, no statistics and no cross-CPU shootdown; above
	 * all it needs no pmap_enter(), whose splimp()/splx() bracket writes
	 * the global 8259A mask and would unbalance a caller's critical
	 * section (that is what broke proc_exit in 7.8.2).
	 */
	if (pmap_kmap_fast((vm_offset_t)va, (vm_offset_t)pa) == 0)
		return ((void *)va);

	/*
	 * S7.8.1: the covering page table was never installed (only possible
	 * before the boot-time window setup).  Fall back to the no-pv entry
	 * path, which reports the missing page table instead of faulting at
	 * address 0 (S410).
	 */
	pmap_map_nopv((vm_offset_t)va, (vm_offset_t)pa,
	    (vm_offset_t)pa + PAGE_SIZE, VM_PROT_READ | VM_PROT_WRITE);
	return ((void *)va);
}

/* 中文：把物理页 pa 映射到临时窗口并整页清零 */
/* EN: Map physical page pa into the scratch window and zero the entire page */
static void
zero_page(unsigned pa)
{
	char *p = map_page(SCRATCH_PAGE, pa);
	int i;

	for (i = 0; i < PAGE_SIZE; i++)
		p[i] = 0;
}

/* 中文：创建用户页目录：分配一页并清零，仅共享内核高端与 proc0 内核栈映射，返回其物理地址 */
/* EN: Create a user page directory: allocate and zero a page, share only the kernel high-half and proc0 stack mappings, return its physical address */
static unsigned
user_pd_create(void)
{
	unsigned pdpa;
	unsigned *pd;
	int i;

	pmap_lock_enter();
	pdpa = page_alloc();
	pd = map_page(SCRATCH_PD, pdpa);

	for (i = 0; i < PAGE_SIZE / 4; i++)
		pd[i] = 0;
	/*
	 * Share the kernel windows: 0x3f6 was the original recursive-PTD
	 * window, S410's tables live in 0x3fb, and S411 adds 0x3ec (process
	 * table at 0xfb000000) and 0x3f0..0x3f3 (16 MB kernel stack pool at
	 * 0xfc000000).  A user page directory that did not get those PDEs
	 * would fault on its first user thread or process.
	 * 共享内核窗口：0x3f6 是原有递归 PTD 窗口，0x3fb 是 S410 的表；
	 * S411 增加 0x3ec（0xfb000000 进程表）与 0x3f0..0x3f3（0xfc000000 起的
	 * 16MB 内核栈池）。用户页目录漏拷任何一个，第一次创建用户线程就会缺页。
	 */
	for (i = 0x3ec; i <= 0x3fd; i++)
		pd[i] = ((unsigned *)kernel_pmap->pm_pdir)[i];
	pmap_lock_exit();
	return (pdpa);
}

/*
 * Map one user page in a *specific* page directory.  The caller passes the
 * directory because after a fork/exec SCRATCH_PD no longer points at the
 * process we are editing (that bug silently unmapped the parent's heap).
 */
/* 中文：在指定页目录中把用户虚拟地址 va 映射到物理页 pa（始终可写、用户态可访问），必要时分配页表 */
/* EN: Map user virtual address va to physical page pa in a specific page directory (always writable, user accessible), allocating a page table if needed */
static void
user_map(unsigned pdpa, unsigned va, unsigned pa)
{
	unsigned pdi = va >> 22, pti = (va >> 12) & 0x3ff;
	unsigned *pd, *pt;
	unsigned ptpa;
	int i;

	pmap_lock_enter();
	pd = map_page(SCRATCH_PD, pdpa);
	if ((pd[pdi] & PG_V) == 0) {
		ptpa = page_alloc();
		pt = map_page(SCRATCH_PT, ptpa);
		for (i = 0; i < PAGE_SIZE / 4; i++)
			pt[i] = 0;
		pd[pdi] = ptpa | PG_V | PG_RW | PG_u;
	} else {
		ptpa = pd[pdi] & PG_FRAME;
		pt = map_page(SCRATCH_PT, ptpa);
	}
	pt[pti] = pa | PG_V | PG_RW | PG_u;
	pmap_lock_exit();
}

/*
 * S17: map/unmap a single user page with explicit write permission and
 * inspect an existing PTE.  These are used by mmap()/munmap(); user_map()
 * above stays the "always writable" helper used by exec/brk/stack.
 */
/* S7.8.5: the _pa variant is defined below and used by user_pte_ptr(), so it
 * needs a prototype here.  GCC 14+ rejects the implicit 'int()' declaration
 * that gnu89 used to invent, which is why the kernel stopped building. */
/* 中文：_pa 版本定义在下面、却被上面的 user_pte_ptr() 调用，必须在此前置声明；
 * GCC 14+ 不再接受 gnu89 的隐式 int() 声明，否则内核直接编译失败。 */
static unsigned user_pte_ptr_pa(unsigned pdpa, unsigned va, unsigned **ptp,
    unsigned *ptpa_out);

/* 中文：查出用户地址 va 对应页表项指针，通过 ptp 回传；无有效页表返回 0 并把 *ptp 置空 */
/* EN: Look up the page-table entry pointer for user address va via ptp; returns 0 and sets *ptp to NULL when no page table exists */
static unsigned
user_pte_ptr(unsigned pdpa, unsigned va, unsigned **ptp)
{
	unsigned ptpa;

	return (user_pte_ptr_pa(pdpa, va, ptp, &ptpa));
}

static unsigned
user_pte_ptr_pa(unsigned pdpa, unsigned va, unsigned **ptp, unsigned *ptpa_out)
{
	unsigned pdi = va >> 22, pti = (va >> 12) & 0x3ff;
	unsigned *pd = map_page(SCRATCH_PD, pdpa);
	unsigned *pt;

	if ((pd[pdi] & PG_V) == 0) {
		*ptp = 0;
		return (0);
	}
	*ptpa_out = pd[pdi] & PG_FRAME;
	pt = map_page(SCRATCH_PT, *ptpa_out);
	*ptp = pt;
	return (pti);
}

/*
 * S7.8.5 probe (temporary).  soak #2 killed aiotest with a corrupted user
 * stack (eip 0, then the shell at eip 7200720 - a page_free-list pointer,
 * per the S439 note) while none of the aio/tmpfs/pagecache data probes
 * fired, so the corruption is NOT on the aio data chain.  The remaining
 * suspects all walk user page tables through the per-CPU SCRATCH windows
 * with *no* preemption protection (user_ok / user_ok_w / user_pte_ptr
 * callers); a clock tick that preempts the walker lets the next thread
 * remap the window, and the suspended walker keeps going through a stale
 * pointer.  This probe re-reads the live SCRATCH_PT PTE right before the
 * window is used and complains when the frame no longer matches what
 * user_pte_ptr_pa() just mapped - catching the culprit no matter whether
 * it was a thread switch, an interrupt or a nested remap.  Silent when
 * everything holds.
 * 探针（临时）：soak #2 把 aiotest 打死（eip 0，随后 shell 死在
 * eip 7200720——按 S439 的注释这是页空闲链表指针），而 aio/tmpfs/pagecache
 * 数据探针全部沉默，所以坏的不在 aio 数据链上。剩下的嫌疑人都在无抢占
 * 保护的情况下经每 CPU SCRATCH 窗口遍历用户页表（user_ok / user_ok_w /
 * user_pte_ptr 的各调用点）：时钟中断抢先切走遍历者后，下一个线程重映射
 * 窗口，被挂起的遍历者醒来继续用悬空指针。本探针在窗口每次使用前重读
 * SCRATCH_PT 的活 PTE，页帧与 user_pte_ptr_pa() 刚映射的不符就喊出来——
 * 无论凶手是线程切换、中断还是嵌套重映射都能抓到。一切正常时完全静默。
 */
static int	scratch_probe_hits;

static void
scratch_probe(unsigned want_pa, const char *who)
{
	struct pte *pte;
	unsigned got;

	if (scratch_probe_hits >= 8)
		return;
	pte = pmap_pte(kernel_pmap, (vm_offset_t)SCRATCH_PT);
	if (pte == 0)
		return;
	got = *(unsigned *)pte & PG_FRAME;
	if (got == want_pa)
		return;
	scratch_probe_hits++;
	printf("scratch: %s window repointed want %x got %x cpu %d pid %d tid %d pcnt %d\n",
	    who, want_pa, got, cpu_id(),
	    cur != 0 ? cur->uk_pid : -1,
	    cur_thread != 0 ? cur_thread->t_tid : -1,
	    cur_thread != 0 ? cur_thread->t_preempt_cnt : -1);
}

/*
 * S7.8.2: copy to/from another address space's user memory WITHOUT
 * switching CR3.  fork/exec/exit used to load the target page directory --
 * a per-CPU register -- just to touch a few bytes, which is why those paths
 * had to stay under the BKL: a second CPU still cached the old mapping
 * while we edited PTEs in someone else's space.
 *
 * The walk reuses the SCRATCH windows user_pte_ptr() already uses, and maps
 * the data page into SCRATCH_PAGE for the copy, so this CPU never leaves
 * its own address space and cur_pd never changes.
 *
 * Returns 0 on success; -EFAULT when a page in the range is missing; -EAGAIN
 * when a page carries PG_COW.  A COW page has to be privatised for the
 * *owner* process, and user_page_fault() only does that for cur, so the
 * caller must fall back to the CR3-switching path rather than write a page
 * that other processes still share.
 */
/* 中文：S7.8.2：不切 CR3 读写另一个地址空间的用户内存。fork/exec/exit 原来只为碰几个字节就加载目标页目录（每核寄存器），这正是那些路径必须留在 BKL 下的原因：另一个核的 TLB 还缓存着旧映射，而我们正在改别人地址空间的 PTE。
 * 遍历复用 user_pte_ptr() 已用的 SCRATCH 窗口，数据页映射进 SCRATCH_PAGE 后拷贝，本核始终不离开自己的地址空间，cur_pd 也不变。
 * 成功返回 0；范围内有页未映射返回 -EFAULT；页带 PG_COW 返回 -EAGAIN——COW 页必须为属主进程私有化，而 user_page_fault() 只对 cur 做这件事，所以调用方应回退到切 CR3 的老路径，而不是去写一个还被别的进程共享的页。 */
static int
user_copy_noswitch(unsigned pdpa, unsigned va, void *kbuf, unsigned n,
    int touser)
{
	unsigned off, chunk, pti, *pt;
	char *kv = (char *)kbuf;
	int rv = 0;

	/*
	 * Never walk a bogus page directory.  uk_pd is cleared to 0 when a
	 * process gives its address space back (proc_exit), and the old CR3
	 * path at least faulted loudly on that; a PTE walk would instead read
	 * the real-mode IVT at physical 0 and "find" a plausible garbage
	 * mapping, then scribble on whatever page it points at.
	 */
	if (pdpa == 0 || (pdpa & (PAGE_SIZE - 1)) != 0)
		return (-EFAULT);
	if (va < USER_LOAD || va >= 0xC0000000u || n > 0xC0000000u - va)
		return (-EFAULT);

	/*
	 * Same address space already loaded on this CPU: the VA is directly
	 * addressable.  Compare against the live CR3, not cur->uk_pd: a
	 * caller may have pointed cur at the owner without switching (see
	 * aio_complete_kiocb), and demand_page() may have switched behind
	 * its back.  I386_CR3PAT is 0, so the raw register is comparable.
	 */
	if (pdpa == hal_address_space_current()) {
		if (touser)
			bcopy(kv, (void *)va, n);
		else
			bcopy((const void *)va, kv, n);
		return (0);
	}

	/*
	 * S7.8.2.1: the SCRATCH windows are per-CPU scratch space, not
	 * per-thread.  If another thread on this CPU ran between the
	 * map_page() and the bcopy below, it would repoint the window and
	 * this copy would land in whatever page that thread had mapped -
	 * silent corruption of an unrelated page.  Shrink that window to a
	 * single copy (each iteration maps and copies immediately) and hold
	 * the preemption count across the whole loop so no thread switch can
	 * happen inside it.  This is the local, per-CPU count that
	 * qspin_lock() also uses; it does not touch the PIC, so unlike
	 * splhigh() it cannot stop the clock on other CPUs.
	 */
	preempt_disable();
	while (n > 0) {
		unsigned ptpa;

		pti = user_pte_ptr_pa(pdpa, va, &pt, &ptpa);
		if (pt != 0)
			scratch_probe(ptpa, "copy");
		if (pt == 0 || (pt[pti] & PG_V) == 0) {
			rv = -EFAULT;
			break;
		}
		if ((pt[pti] & PG_COW) != 0) {
			rv = -EAGAIN;
			break;
		}
		off = va & (PAGE_SIZE - 1);
		chunk = PAGE_SIZE - off;
		if (chunk > n)
			chunk = n;
		{
			char *w = (char *)map_page(SCRATCH_PAGE,
			    pt[pti] & PG_FRAME) + off;

			if (touser)
				bcopy(kv, w, chunk);
			else
				bcopy(w, kv, chunk);
		}
		va += chunk;
		kv += chunk;
		n -= chunk;
	}
	preempt_enable();
	return (rv);
}

/* 中文：在指定页目录中把 va 映射到 pa 并按 prot 设置写权限，供 mmap 使用（区别于始终可写的 user_map） */
/* EN: Map va to pa in a specific page directory with write permission per prot, used by mmap (unlike the always-writable user_map) */
static void
user_map_prot(unsigned pdpa, unsigned va, unsigned pa, int prot)
{
	unsigned pdi = va >> 22, pti = (va >> 12) & 0x3ff;
	unsigned *pd, *pt;
	unsigned ptpa;
	int i;

	pmap_lock_enter();
	pd = map_page(SCRATCH_PD, pdpa);
	if ((pd[pdi] & PG_V) == 0) {
		ptpa = page_alloc();
		pt = map_page(SCRATCH_PT, ptpa);
		for (i = 0; i < PAGE_SIZE / 4; i++)
			pt[i] = 0;
		pd[pdi] = ptpa | PG_V | PG_RW | PG_u;
	} else {
		ptpa = pd[pdi] & PG_FRAME;
		pt = map_page(SCRATCH_PT, ptpa);
	}
	pt[pti] = pa | PG_V | PG_u |
	    ((prot & PROT_WRITE) ? PG_RW : 0);
	pmap_lock_exit();
}

/*
 * S431: install pa at va only when the PTE is still absent.  Two threads of
 * one process can take a fault on the same not-present page at the same
 * time (the per-thread stacks are per thread, but the heap is shared); with
 * a plain user_map() the second writer overwrote the first PTE and leaked a
 * page on every such race.  Returns 1 when the mapping was installed; 0
 * means somebody else got there first and the caller must free pa.
 * 仅在 PTE 仍为 absent 时安装 pa。同一进程的两个线程可能同时对同一个未映射页
 * 缺页（线程栈各一份，但堆是共享的）；用普通 user_map() 时后写者覆盖先写者的
 * PTE，每次竞争都泄漏一页。安装成功返回 1；返回 0 表示别人先到，调用方须
 * 释放 pa。
 */
static int
user_map_if_absent(unsigned pdpa, unsigned va, unsigned pa, int prot)
{
	unsigned pdi = va >> 22, pti = (va >> 12) & 0x3ff;
	unsigned *pd, *pt;
	unsigned ptpa;
	int i, installed = 0;

	pmap_lock_enter();
	pd = map_page(SCRATCH_PD, pdpa);
	if ((pd[pdi] & PG_V) == 0) {
		ptpa = page_alloc();
		pt = map_page(SCRATCH_PT, ptpa);
		for (i = 0; i < PAGE_SIZE / 4; i++)
			pt[i] = 0;
		pd[pdi] = ptpa | PG_V | PG_RW | PG_u;
	} else {
		pt = map_page(SCRATCH_PT, pd[pdi] & PG_FRAME);
	}
	if ((pt[pti] & PG_V) == 0) {
		pt[pti] = pa | PG_V | PG_u |
		    ((prot & PROT_WRITE) ? PG_RW : 0);
		installed = 1;
	}
	pmap_lock_exit();
	return (installed);
}

/* 中文：解除用户地址 va 的映射：清对应页表项并刷新 TLB，供 munmap 使用 */
/* EN: Unmap user address va: clear its page-table entry and flush the TLB, used by munmap */
static void
user_unmap(unsigned pdpa, unsigned va)
{
	unsigned *pt;
	unsigned pti;

	pmap_lock_enter();
	pti = user_pte_ptr(pdpa, va, &pt);
	if (pt != 0) {
		pt[pti] = 0;
		tlbflush();
	}
	pmap_lock_exit();
}

/*
 * 中文：S300 KP-7 桥接——把物理页映射/解除映射到任意进程地址空间。
 * kipc.c 调用它们；包装静态 mmap 帮助函数，使共享页逻辑无需复制页表代码。
 * EN: S300 KP-7 bridge: map/unmap a physical page into an arbitrary process
 * address space.  kipc.c calls these; they wrap the static mmap helpers so
 * the shared-page logic can live outside usermode.c without duplicating
 * page-table code.
 */
void
user_map_shared(unsigned pdpa, unsigned va, unsigned pa, int prot)
{

	user_map_prot(pdpa, va & ~(PAGE_SIZE - 1), pa, prot);
	/* 中文：若映射进的是当前进程地址空间，重载 CR3 刷新 TLB，使新映射立即生效；
	 * 这与 mmap/uring 路径一致。映射到别的进程时不刷（对方切换时会自然加载新页表）。
	 * EN: If the mapping targets the current process, reload CR3 so the new mapping
	 * takes effect immediately (same as the mmap/uring paths).  For a different
	 * process we do not flush here; it will pick up the new page table on switch. */
	if (cur != 0 && cur->uk_pd == pdpa)
		hal_address_space_activate(cur->uk_pd);
}

/* 中文：解除由 user_map_shared 建立的映射 */
/* EN: Undo a mapping created by user_map_shared. */
void
user_unmap_shared(unsigned pdpa, unsigned va)
{

	user_unmap(pdpa, va & ~(PAGE_SIZE - 1));
	/* 中文：同样在映射属于当前进程时刷新 TLB（user_unmap 的 tlbflush 之外再保险）。
	 * EN: Likewise reload CR3 when the mapping belongs to the current process. */
	if (cur != 0 && cur->uk_pd == pdpa)
		hal_address_space_activate(cur->uk_pd);
}

/* 中文：S300 KP-7 桥接——把物理页暂映射到内核 scratch 窗口，返回可访问的内核虚址；
 * 供生产者在发送前填充共享页内容。调用方须先使用再让窗口被下一次调用覆盖。
 * EN: S300 KP-7 bridge: temporarily map a physical page into the kernel scratch
 * window and return an accessible kernel VA, so the producer can fill a shared
 * page before sending.  The caller must use it before the next call overwrites
 * the window.
 */
void *
user_scratch_window(unsigned pa)
{

	if (pa == 0)
		return (0);
	return (map_page(SCRATCH_PAGE, pa));
}

/* 中文：查出用户地址 va 当前映射的物理页，未映射或不存在返回 0 */
/* EN: Return the physical page currently mapped at user address va, or 0 if unmapped/absent */
static unsigned
user_getpa(unsigned pdpa, unsigned va)
{
	unsigned *pt;
	unsigned pti = user_pte_ptr(pdpa, va, &pt);

	if (pt == 0 || (pt[pti] & PG_V) == 0)
		return (0);
	return (pt[pti] & PG_FRAME);
}

/* ---------------------------------------------------------------- mmap */

/* 中文：为进程 p 分配一个空闲的 VMA 槽位，用完返回 0 */
/* EN: Allocate a free VMA slot for process p, returning 0 when none is available */
static struct kvma *
vma_alloc(struct process *p)
{
	int i;

	for (i = 0; i < NMAP; i++)
		if (!p->uk_p_vma[i].used)
			return (&p->uk_p_vma[i]);
	return (0);
}

/* 中文：查找包含地址 addr 的 VMA 槽位，找到返回指针，否则返回 0 */
/* EN: Find the VMA slot containing address addr, returning its pointer or 0 if none */
static struct kvma *
vma_find(struct process *p, unsigned addr)
{
	int i;

	for (i = 0; i < NMAP; i++)
		if (p->uk_p_vma[i].used && addr >= p->uk_p_vma[i].start &&
		    addr < p->uk_p_vma[i].start + p->uk_p_vma[i].len)
			return (&p->uk_p_vma[i]);
	return (0);
}

/* 中文：检查 [start, start+len) 是否与进程 p 的任何已有 VMA 区间重叠 */
/* EN: Check whether [start, start+len) overlaps any existing VMA of process p */
static int
vma_overlaps(struct process *p, unsigned start, unsigned len)
{
	int i;

	for (i = 0; i < NMAP; i++) {
		struct kvma *v = &p->uk_p_vma[i];

		if (!v->used)
			continue;
		if (start < v->start + v->len && v->start < start + len)
			return (1);
	}
	return (0);
}

/*
 * mmap(addr, len, prot, flags, fd): returns the user address or -errno.
 */
/* 中文：mmap 核心实现：校验参数与文件描述符，确定映射起始地址并登记一个 VMA；页面在首次访问时才分配 */
/* EN: mmap core: validate arguments and fd, choose the mapping start address and register a VMA; pages are allocated lazily on first touch */
static int
do_mmap(unsigned addr, unsigned len, int prot, int flags, int fd)
{
	struct kvma *v;
	struct vnode *vp = 0;
	unsigned vid = 0, start;
	int share = flags & (MAP_SHARED | MAP_PRIVATE);
	int file = (flags & MAP_ANON) == 0;

	if (len == 0 || len > MMAP_MAXLEN)
		return (-EINVAL);
	len = (len + PAGE_SIZE - 1) & ~(PAGE_SIZE - 1);
	if (share == 0 || share == (MAP_SHARED | MAP_PRIVATE))
		return (-EINVAL);
	if ((flags & MAP_FIXED) && (addr & (PAGE_SIZE - 1)))
		return (-EINVAL);
	if (file) {
		if (fd < 0 || fd >= NFD || !cur->uk_fds[fd].used ||
		    cur->uk_fds[fd].vp == 0 ||
		    cur->uk_fds[fd].vp->type != VREG)
			return (-EBADF);
		vp = cur->uk_fds[fd].vp;
		if (share == MAP_SHARED && vp->ops->write == 0 && prot &
		    PROT_WRITE)
			return (-EROFS);
		vn_ref(vp);
		vid = pagecache_key(vp);
	}
	if (flags & MAP_FIXED) {
		start = addr;
		if (start < mmap_base || start + len > mmap_limit ||
		    vma_overlaps(cur, start, len)) {
			if (vp)
				vn_put(vp);
			return (-EINVAL);
		}
	} else {
		start = (cur->uk_p_mmap_base + PAGE_SIZE - 1) &
		    ~(PAGE_SIZE - 1);
		if (start + len > mmap_limit) {
			if (vp)
				vn_put(vp);
			return (-ENOMEM);
		}
	}
	v = vma_alloc(cur);
	if (v == 0) {
		if (vp)
			vn_put(vp);
		return (-ENOMEM);
	}
	/*
	 * Pages are populated on the first fault by mmap_fault(), not here:
	 * mmap only records the VMA so a large mapping costs no memory until
	 * it is touched (os.md mechanism 3, demand paging).
	 * 页面在首次访问时由 mmap_fault() 填充；mmap 只记录 VMA，大映射在
	 * 未触碰前不占物理页（os.md 机制 3，按需分页）。
	 */
	bzero(v, sizeof(*v));
	v->used = 1;
	v->start = start;
	v->len = len;
	v->off = 0;
	v->vid = vid;
	v->vp = vp;
	v->prot = prot;
	v->flags = flags;
	if (!(flags & MAP_FIXED))
		cur->uk_p_mmap_base = start + len;
	return ((int)start);
}

/* 中文：按需填充 mmap 映射页：匿名映射分配零页，共享文件映射页缓存页本身，私有映射拷贝一份并解除页缓存引用 */
/* EN: Demand-fill an mmap page: anonymous mappings get a zeroed page, shared file mappings map the cache page itself, private mappings copy it and drop the cache reference */
static int
mmap_fault(unsigned va)
{
	struct kvma *v = vma_find(cur, va);
	unsigned idx, pa;
	unsigned char *src;

	if (v == 0)
		return (0);
	idx = (v->off + (va - v->start)) / PAGE_SIZE;
	if (v->vp == 0) {
		/* anonymous mapping: zero page on first touch */
		pa = page_alloc();
		zero_page(pa);
		/* S431: a concurrent touch of the same page may have won */
		if (!user_map_if_absent(cur->uk_pd, va, pa, v->prot))
			page_free(pa);
		return (1);
	}
	pa = pagecache_get(v->vp, idx, &src);
	if (pa == 0)
		return (0);
	if (v->flags & MAP_SHARED) {
		/* shared file page: map the page-cache page itself */
		user_map_prot(cur->uk_pd, va, pa, v->prot);
		return (1);
	}
	/* private file page: copy the cache page into a process-owned page */
	{
		unsigned pa2 = page_alloc();
		char *dst = map_page(SCRATCH_PAGE, pa2);

		zero_page(pa2);
		bcopy(src, dst, PAGE_SIZE);
		/* S431: idempotent install; on a lost race drop our copy but
		 * still give back the page-cache reference taken above. */
		if (!user_map_if_absent(cur->uk_pd, va, pa2, v->prot))
			page_free(pa2);
		pagecache_unref(v->vp, idx);
	}
	return (1);
}

/* 中文：压缩页缺页重填：把 PG_ZCOMP 压缩槽的页解压回物理页，重装 PTE 并激活地址空间；失败返回 0 */
/* EN: Refill a compressed-page fault: decompress a PG_ZCOMP slot back into a physical page, reinstall the PTE and activate the address space; returns 0 on failure */
static int
zcomp_refault(unsigned va)
{
	unsigned *pt;
	unsigned pti, slot, pa;
	char *dst;

	/*
	 * S431: check the compressed PTE and install the new one under the
	 * pmap lock.  Without it two CPUs faulting the same slot could both
	 * decompress it and the loser would overwrite the winner's PTE,
	 * leaking a page and (because zcomp_load() frees the slot) losing the
	 * data of the mapping that had just been made present.
	 * 在 pmap 锁内检查压缩 PTE 并安装新 PTE。否则两个 CPU 同时缺页到同一个
	 * 槽时会各解压一遍，后写者覆盖先写者的 PTE，泄漏一页；而 zcomp_load()
	 * 已经释放了槽，刚变成 present 的那个映射的数据也随之丢失。
	 */
	pmap_lock_enter();
	pti = user_pte_ptr(cur->uk_pd, va & ~(PAGE_SIZE - 1), &pt);
	if (pt == 0) {
		pmap_lock_exit();
		return (0);
	}
	if ((pt[pti] & PG_V) != 0) {
		/*
		 * Already present and not COW: either another thread of this
		 * process fixed it, or this is a protection fault (write to a
		 * read-only page).  Keep the original verdict - "not handled" -
		 * because claiming success here would retry the instruction,
		 * and this port never shoots down TLB entries of other CPUs
		 * (ipi_tlb stays 0), so a stale read-only entry would fault
		 * again forever.
		 * 已 present 且不是 COW：要么别的线程修好了，要么这是保护性错误
		 * （写只读页）。维持原判"未处理"：报成功会重试指令，而本端口从不
		 * 给别的核冲刷 TLB（ipi_tlb 恒为 0），过期的只读表项会让它一直
		 * 缺页下去。
		 */
		pmap_lock_exit();
		return (0);
	}
	if ((pt[pti] & PG_ZCOMP) == 0) {
		pmap_lock_exit();
		return (0);
	}
	slot = (pt[pti] & PG_FRAME) >> 12;
	pa = page_alloc();
	dst = map_page(SCRATCH_PAGE, pa);
	if (zcomp_load(slot, dst) < 0) {
		page_put(pa);
		pt[pti] = 0;
		pmap_lock_exit();
		return (0);
	}
	pt[pti] = pa | PG_V | PG_RW | PG_u;
	pmap_lock_exit();
	/*
	 * S7.9.5: the slot just became a present page.  A sibling thread that
	 * still caches "not present" for this address would refault and
	 * decompress the same slot a second time - allocating and leaking a
	 * second frame while both CPUs believe they own the page.  Flush the
	 * other CPUs, not just this one.
	 * 中文：这个槽刚变成 present 页。仍缓存着"不存在"的兄弟线程会再次缺页、
	 * 把同一个槽解压第二遍——多分配并泄漏一张帧，而两个核都以为自己拥有这一页。
	 * 要冲刷别的核，不只是本核。
	 */
	smp_tlb_shootdown(va & ~(PAGE_SIZE - 1));
	if (hal_address_space_current() != cur->uk_pd)
		hal_address_space_activate(cur->uk_pd);
	return (1);
}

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

struct aio_slot {
	int		 a_used;
	int		 a_token;
	int		 a_op;
	int		 a_pid;
	unsigned	 a_pd;		/* address space a_ubuf belongs to */
	int		 a_cancel;	/* owner exited: never touch a_ubuf */
	int		 a_done;
	int		 a_woken;
	int		 a_result;
	unsigned	 a_ubuf;
	unsigned	 a_len;
	unsigned	 a_off;
	unsigned a_user_data;	/* ring CQE payload */
	void		*a_ring;	/* struct uring_ring * when from a ring */
	unsigned char	*a_kbuf;
	struct process	*a_proc;
	struct kiocb	 a_ki;
	unsigned	 a_probe_fp;	/* S7.8.5 probe: fingerprint at submit */
};

#define	NURING		2
#define	URING_KVA	KVA_URING
#define	URING_UVA	0x31000000

struct uring_ring {
	int		 r_used;
	struct process	*r_proc;
	unsigned	 r_pd;
	unsigned	 r_uva;
	unsigned	 r_pa;
	unsigned	 r_entries;
	int		 r_wait_pid;
	int		 r_wait_result;
	int		 r_expected;	/* completions this batch must produce */
	int		 r_done;	/* completions seen for this batch */
	struct uring_header *r_hdr;
	struct uring_sqe *r_sq;
	struct uring_cqe *r_cq;
};

static struct uring_ring rings[NURING];
static int		uring_inited;

static void uring_wake(struct uring_ring *r);
static int uring_cqe_push(struct uring_ring *r, unsigned user_data, int res);

static struct aio_slot	aios[NAIO];
static int		aio_next_token;
/* PROBE (temporary): completions that found the waiter awake. */
static int		aio_probe;
/*
 * S432: aio_slot handshake lock.
 *
 * The waiter (aio_wait_sys) and the completer (aio_soft) used to race on
 * plain fields: the waiter tested a_done, then blocked, while aio_soft
 * decided "anybody waiting?" from uk_state.  A completion landing between
 * those two steps saw P_RUN, concluded nobody was waiting, and left the
 * waiter asleep on a token that was already complete - a permanent hang
 * with every CPU idle.  Both sides now take aio_lock around
 * {test + block} and {test + wake}, so the decision can no longer straddle
 * the block.
 * S432：aio 槽的握手锁。原先等待方先查 a_done 再阻塞，完成方靠 uk_state
 * 判断"有没有人在等"；完成正好落在两步之间时，完成方看到 P_RUN 就认为无人
 * 等待，等待方随即睡在一个已完成的 token 上——永久挂起且所有 CPU 空转。
 * 现在两侧都在 aio_lock 内做 {检查+阻塞} 与 {检查+唤醒}。
 *
 * Lock order: aio_lock -> sc_rqlock (sched_runnable/sched_unrunnable) and
 * aio_lock -> vfs_lock (vn_put).  No path takes either of those first.
 * 锁序：aio_lock -> sc_rqlock、aio_lock -> vfs_lock，反向路径不存在。
 */
static struct qspinlock	aio_lock;

static void aio_soft(void *arg);

/* 中文：初始化用户态异步 I/O：清零 aio 槽、为每个槽分配并映射内核缓冲页，注册延迟软中断处理 */
/* EN: Initialize userland async I/O: clear aio slots, allocate and map a kernel buffer page per slot, and register the deferred softirq handler */
void
aio_user_init(void)
{
	int i;
	unsigned pa;

	bzero(aios, sizeof(aios));
	qspin_init(&aio_lock);
	aio_next_token = 1;
	for (i = 0; i < NAIO; i++) {
		pa = vfs_page_alloc();
		pmap_map((vm_offset_t)(AIO_VA + i * PAGE_SIZE),
		    (vm_offset_t)pa, (vm_offset_t)pa + PAGE_SIZE,
		    VM_PROT_READ | VM_PROT_WRITE);
		aios[i].a_kbuf = (unsigned char *)(AIO_VA + i * PAGE_SIZE);
	}
	printf("aio: %d submission slots at %x\n", NAIO, AIO_VA);
}

/* 中文：异步 I/O 完成回调：记录结果，读操作把内核缓冲拷回用户，若来自 ring 则压 CQE 并唤醒，否则触发 aio_soft */
/* EN: Async I/O completion callback: record the result, copy kernel buffer back to user for reads, push a CQE and wake if from a ring, else raise aio_soft */
static void
aio_complete_kiocb(struct kiocb *ki, int r)
{
	struct aio_slot *s = (struct aio_slot *)ki->ki_private;
	struct process *save = cur;
	unsigned savepd = hal_address_space_current();
	int token;

	if (s == 0)
		return;
	token = s->a_token;		/* S7.8.6: re-checked when freeing */
	s->a_result = r;
	s->a_done = 1;
	if (s->a_op == KI_READ && r > 0) {
		struct process *ap = s->a_proc;

		/*
		 * S7.8.6: three separate defects lived in the four lines below,
		 * and together they are "the kernel writes a foreign value into
		 * another process's memory":
		 *
		 *   1. `cur` was overwritten for the whole copy while this CPU
		 *      was really running the aio worker.  `cur` is
		 *      sched_cpu[].sc_cur, i.e. "the process this CPU is
		 *      running"; a timer tick inside that window finds a user
		 *      process there and a kernel thread in cur_thread, and the
		 *      scheduler's "put the caller back" branch then resumes
		 *      the *worker* with a process's address space loaded.
		 *   2. a_proc is a raw struct process * and a_ubuf a raw user
		 *      VA.  If the owner exited while the I/O was in flight,
		 *      proc_alloc() bzeroes the slot and hands it to a
		 *      different process: the copyout then lands in whatever
		 *      that process has at a_ubuf.  a_pd/a_pid are compared so
		 *      a recycled slot is refused, and a_cancel (set by
		 *      aio_proc_exit) refuses the copy even earlier.
		 *   3. the fallback switched CR3 and did a blind bcopy.  It was
		 *      reached on -EFAULT too, i.e. exactly when the page is
		 *      NOT mapped, so it wrote into an unmapped user address
		 *      from kernel mode.  A buffer that is gone is now a failed
		 *      read (-EFAULT), never a write.
		 *
		 * The copy itself stays CR3-free (S7.8.2): the owner's pages are
		 * reached through the SCRATCH window, and `cur` only has to be
		 * true for user_ok_w()'s own faulting, which is why it is
		 * restored immediately and why the whole window is non-preemptable.
		 * 中文：S7.8.6：下面这段原有三个独立缺陷，合起来就是"内核把别人的值写进了
		 * 另一个进程的内存"：
		 *   1. 整个拷贝期间改写了 `cur`，而本核真正跑的是 aio worker。`cur` 就是
		 *      sched_cpu[].sc_cur，意思是"本核正在运行的进程"；窗口里来一次时钟中断，
		 *      调度器就在那里看到一个用户进程、而 cur_thread 是内核线程，
		 *      它的"把调用者放回去"分支会用进程的地址空间去恢复 *worker*。
		 *   2. a_proc 是裸指针、a_ubuf 是裸用户地址。属主在 I/O 在途时退出后，
		 *      proc_alloc() 会把槽位清零交给另一个进程，拷回就落进那个进程在
		 *      a_ubuf 处的内容里。所以比较 a_pd/a_pid 拒绝回收过的槽，更早还有
		 *      aio_proc_exit 设的 a_cancel。
		 *   3. 回退分支切 CR3 后盲写。它连 -EFAULT（页根本没映射）也会走到，
		 *      于是从内核态写进一个未映射的用户地址。缓冲没了现在就是读失败
		 *      （-EFAULT），不再是写。
		 * 拷贝本身仍然不切 CR3（S7.8.2）：属主的页经 SCRATCH 窗口访问，`cur` 只在
		 * user_ok_w() 自己缺页时才需要为真——所以它立刻被还原，整个窗口禁抢占。
		 */
		if (ap == 0 || s->a_cancel != 0 || ap->uk_pd == 0 ||
		    ap->uk_pd != s->a_pd || ap->uk_pid != s->a_pid) {
			s->a_result = -EFAULT;
		} else {
			preempt_disable();
			cur = ap;
			if (!user_ok_w(s->a_ubuf, (unsigned)r) ||
			    user_copy_noswitch(ap->uk_pd, s->a_ubuf, s->a_kbuf,
			    (unsigned)r, 1) != 0)
				s->a_result = -EFAULT;
			cur = save;
			preempt_enable();
			if (hal_address_space_current() != savepd)
				hal_address_space_activate(savepd);
		}
	}
	/*
	 * S7.8.6: the owner gave the request up (proc_exit).  Nothing will
	 * ever claim this token, and the ring (if any) now belongs to nobody,
	 * so drop the reference and the slot here - the completer is the only
	 * party left.  Re-check the token: a poller that saw a_done could
	 * already have freed this slot and a new submit could own it.
	 * 中文：属主已经放弃了这个请求（proc_exit）。再没有谁会认领这个 token，
	 * ring（如果有）也已经不属于任何人，所以由完成方——唯一剩下的当事方——
	 * 放掉 vnode 引用与槽位。复查 token：已经看到 a_done 的轮询方可能已经把槽
	 * 释放掉、并被新的提交占用了。
	 */
	if (s->a_cancel != 0) {
		qspin_lock(&aio_lock);
		if (s->a_used && s->a_token == token) {
			vn_put(s->a_ki.ki_vp);
			s->a_used = 0;
			s->a_woken = 1;
		}
		qspin_unlock(&aio_lock);
		return;
	}
	if (s->a_ring != 0) {
		struct uring_ring *rg = (struct uring_ring *)s->a_ring;
		(void)uring_cqe_push(rg, s->a_user_data, r);
		rg->r_done++;
		uring_wake(rg);
		return;
	}
	/*
	 * Call the completion directly instead of softirq_defer()ing it.
	 *
	 * The callback runs on the aio worker kernel thread (see
	 * aio_worker()), i.e. ordinary process context holding no locks, so
	 * there is nothing to defer *for*.  Deferring went through a 64-entry
	 * ring that a) was touched by several CPUs without a lock and b)
	 * silently dropped callbacks when full - a dropped completion strands
	 * its waiter forever, which is a permanent hang with every CPU idle.
	 * The ring stays for page reclaim, where a lost callback only delays
	 * reclaim.
	 * 直接调用完成回调，不再经 softirq_defer() 转投。回调本来就在 aio
	 * worker 内核线程上执行（普通进程上下文、不持锁），没有任何"延后"的
	 * 必要。而转投要经过一个 64 项环形队列：多核无锁写、满时静默丢弃——
	 * 丢掉的完成会把等待者永久留在睡眠里（整机空转的死挂）。队列保留给
	 * 页回收，那里丢一次只是推迟回收。
	 */
	aio_soft(s);
}

/* 中文：aio 完成软中断：找到等待该 token 的进程，把结果写入其 regs.eax、置为可运行并释放槽位；ring 完成不走此路 */
/* EN: aio completion softirq: find the process waiting on the token, write the result into regs.eax, make it runnable and free the slot; ring completions skip this */
static void
aio_soft(void *arg)
{
	struct aio_slot *s = (struct aio_slot *)arg;
	struct process *p = 0;
	int i;

	if (s == 0)
		return;
	/*
	 * S432: the whole test-and-wake is one critical section against
	 * aio_wait_sys().  Without it a completion that arrives while the
	 * waiter is between "a_done is clear" and "P_BLOCKED is set" finds
	 * no waiter and the token is never claimed again.
	 * S432：整个"判断并唤醒"与 aio_wait_sys() 互斥。否则完成落在
	 * "a_done 仍为 0"与"P_BLOCKED 置位"之间时会找不到等待者，token 再也
	 * 没人认领。
	 */
	qspin_lock(&aio_lock);
	if (s->a_woken || s->a_ring != 0) {
		qspin_unlock(&aio_lock);
		return;			/* already claimed / ring woke the caller */
	}
	/*
	 * S7.8.6: match the slot's owner by identity, not only by pid.  A pid
	 * is reused (proc_alloc bzeroes the slot), so the old scan could wake
	 * and feed a result to a process that merely inherited the number.
	 * 中文：按身份而不是只按 pid 匹配属主。pid 会被复用（proc_alloc 会清零
	 * 槽位），只比数字会唤醒一个只是继承了同一个号的进程并把结果喂给它。
	 */
	for (i = 0; i < NPROC; i++)
		if (procs[i].uk_state != P_FREE && procs[i].uk_pid == s->a_pid &&
		    &procs[i] == s->a_proc) {
			p = &procs[i];
			break;
		}
	if (p != 0 && p->uk_state == P_BLOCKED &&
	    p->uk_aio_wait_token == s->a_token) {
		p->uk_aio_wait_token = 0;
		p->uk_regs.eax = (unsigned)s->a_result;
		proc_wake(p);
		vn_put(s->a_ki.ki_vp);
		s->a_used = 0;
		s->a_woken = 1;
	} else if (p != 0 && p->uk_aio_wait_token == s->a_token) {
		/*
		 * PROBE (temporary): the waiter still owns the token but is not
		 * P_BLOCKED, so this completion wakes nobody.  Either the
		 * waiter has not reached kthread_block_tcb() yet (the aio_lock
		 * window) or its state was published too late - a permanent
		 * hang either way.
		 * 探针：等待者仍持有该 token 却不是 P_BLOCKED，本次完成不会唤醒
		 * 任何人——要么它还没走到 kthread_block_tcb()，要么状态发布晚了，
		 * 两者都会永久挂起。
		 */
		if (aio_probe++ < 8)
			printf("aio: token %d done but pid %d state %d, not woken\n",
			    s->a_token, s->a_pid, p->uk_state);
	}
	qspin_unlock(&aio_lock);
}

/*
 * S7.8.6: detach the in-flight aio requests of a process that is exiting.
 *
 * A slot holds `struct process *a_proc` and a raw user VA `a_ubuf`; both stop
 * meaning anything the moment the address space is freed, and proc_alloc()
 * will hand the slot to a completely different process.  A completion that
 * arrives afterwards would then copy a stale read into whatever lives at that
 * VA in the new owner - the only mechanism in this kernel that writes into
 * another process's memory from the aio worker.  Mark, don't wait: the I/O is
 * already queued on the worker and the user buffer is going away, so the
 * result is meaningless and the completer frees the slot.
 * 中文：进程退出时摘掉在途的异步请求。槽里存的是 `struct process *a_proc` 和裸
 * 用户地址 `a_ubuf`；地址空间一释放，两者都不再有任何含义，而 proc_alloc() 会把
 * 槽交给一个完全不同的进程。此时到达的完成会把一次过期的读拷进新属主在那个
 * 地址处的内容——这是本内核里唯一一条"aio worker 写进别人内存"的通道。标记而
 * 不是等待：I/O 已经排在 worker 上、用户缓冲也即将消失，结果没有意义，由完成方
 * 释放槽位。
 */
static void
aio_proc_exit(struct process *p)
{
	int i;

	qspin_lock(&aio_lock);
	for (i = 0; i < NAIO; i++) {
		struct aio_slot *s = &aios[i];

		if (!s->a_used || s->a_proc != p)
			continue;
		s->a_cancel = 1;
		s->a_proc = 0;
		if (s->a_done) {	/* nobody is left to wait for it */
			vn_put(s->a_ki.ki_vp);
			s->a_used = 0;
			s->a_woken = 1;
		}
	}
	qspin_unlock(&aio_lock);
}

/* 中文：提交一次异步读写：校验 fd、长度与用户缓冲，占用一个 aio 槽，写时拷入用户数据并发起异步 VFS 读写，成功返回 token */
/* EN: Submit one async read/write: validate fd, length and user buffer, reserve an aio slot, copy in user data for writes and start async VFS I/O, returning a token on success */

/*
 * S7.8.5 probe (temporary): aiotest occasionally reports "data mismatch"
 * with the read-back all zeros, which means the async write carried zeros
 * even though the submit reported success.  Two probes bisect the chain:
 *
 *   aio_kbuf_fp()    - byte-sum fingerprint of the slot's kernel buffer.
 *   aio_kbuf_probe() - called by the aio worker right before it runs the
 *                      write backend; recomputes the fingerprint and
 *                      complains when the buffer no longer matches what
 *                      submit copied in.  Silent when everything holds.
 *
 * 探针（临时）：aiotest 偶发"data mismatch"且读回全零——异步写明明报成功
 * 却带的是零。两个探针做二分：提交时记录内核缓冲指纹，worker 执行写后端前
 * 重算比对，不一致才喊一声。一切正常时完全静默。
 */
static int	aio_probe_clob;

static unsigned
aio_kbuf_fp(const unsigned char *p, unsigned n)
{
	unsigned fp = 0;
	int j;

	for (j = 0; j < (int)n && j < PAGE_SIZE; j++)
		fp = fp * 31 + p[j];
	return (fp);
}

void
aio_kbuf_probe(struct kiocb *ki)
{
	struct aio_slot *s;
	unsigned fp;

	if (ki == 0 || ki->ki_private == 0)
		return;
	s = (struct aio_slot *)ki->ki_private;
	if (!s->a_used || s->a_kbuf == 0)
		return;
	fp = aio_kbuf_fp(s->a_kbuf, s->a_len);
	if (fp == s->a_probe_fp)
		return;
	if (aio_probe_clob++ < 8)
		printf("aio: kbuf clobbered slot %d fp %x want %x len %u\n",
		    (int)(s - aios), fp, s->a_probe_fp, s->a_len);
}

static int
aio_submit_sys(int fd, int op, unsigned ubuf, unsigned len, unsigned off)
{
	struct aio_slot *s = 0;
	struct vnode *vp;
	int i, token, r;

	if (fd < 0 || fd >= NFD || !cur->uk_fds[fd].used ||
	    cur->uk_fds[fd].vp == 0)
		return (-EBADF);
	vp = cur->uk_fds[fd].vp;
	if (len == 0 || len > PAGE_SIZE)
		return (-EINVAL);
	if (op == KI_READ ? !user_ok_w(ubuf, len) : !user_ok(ubuf, len))
		return (-EFAULT);
	/*
	 * S432: claiming a slot and handing out the token are one step.  Two
	 * CPUs submitting at the same time used to scan the table, both see
	 * slot i free, both bzero it and both increment aio_next_token, so
	 * one submission silently overwrote the other (and the two could end
	 * up with the same token).  The slot is fully initialised under
	 * aio_lock; the copy-in and the I/O start happen outside it because
	 * they can fault and block.
	 * S432：认领槽位与发 token 必须是一步。两个核同时提交时会都看到同一个
	 * 空槽，互相覆盖，还可能拿到同一个 token。槽位字段在 aio_lock 内初始化
	 * 完毕；拷入与发起 I/O 放在锁外，因为它们可能缺页、可能阻塞。
	 */
	qspin_lock(&aio_lock);
	for (i = 0; i < NAIO; i++)
		if (!aios[i].a_used) {
			s = &aios[i];
			break;
		}
	if (s == 0) {
		qspin_unlock(&aio_lock);
		return (-EAGAIN);
	}
	{
		unsigned char *kbuf = s->a_kbuf;

		bzero(s, sizeof(*s));
		s->a_kbuf = kbuf;
	}
	s->a_used = 1;
	token = aio_next_token++;
	if (aio_next_token <= 0)
		aio_next_token = 1;
	s->a_token = token;
	s->a_op = op;
	s->a_pid = cur->uk_pid;
	s->a_pd = cur->uk_pd;		/* S7.8.6: a_ubuf is only valid here */
	s->a_cancel = 0;
	s->a_proc = cur;
	s->a_ubuf = ubuf;
	s->a_len = len;
	s->a_off = off;
	qspin_unlock(&aio_lock);
	if (op == KI_WRITE) {
		if (ucopyin((void *)ubuf, s->a_kbuf, len) < 0) {
			s->a_used = 0;
			return (-EFAULT);
		}
		/* S7.8.5 probe (temporary): remember what we copied in so the
		 * worker can verify the buffer survived the queue trip. */
		s->a_probe_fp = aio_kbuf_fp(s->a_kbuf, len);
	} else
		bzero(s->a_kbuf, len);

	s->a_ki.ki_vp = vp;
	s->a_ki.ki_op = op;
	s->a_ki.ki_flags = KI_ASYNC;
	s->a_ki.ki_off = off;
	s->a_ki.ki_buf = s->a_kbuf;
	s->a_ki.ki_len = len;
	s->a_ki.ki_complete = aio_complete_kiocb;
	s->a_ki.ki_private = s;
	vn_ref(vp);
	r = (op == KI_READ) ? vfs_read_async(&s->a_ki) :
	    vfs_write_async(&s->a_ki);
	if (r != EIOCBQUEUED) {
		vn_put(vp);
		s->a_used = 0;
		return (r < 0 ? r : -EIO);
	}
	return (token);
}

/* 中文：等待异步 I/O token：已完成则立即返回结果并释放槽，否则保存上下文、阻塞进程并调度，由 aio_soft 唤醒 */
/* EN: Wait for an async I/O token: return the result and free the slot if done, else save context, block the process and schedule, to be woken by aio_soft */
static int
aio_wait_sys(int token, struct sysregs *r)
{
	struct aio_slot *s = 0;
	int i, res;

	qspin_lock(&aio_lock);
	for (i = 0; i < NAIO; i++)
		if (aios[i].a_used && aios[i].a_token == token) {
			s = &aios[i];
			break;
		}
	if (s == 0) {
		qspin_unlock(&aio_lock);
		return (-EINVAL);
	}
	/*
	 * S432: from here to kthread_block_tcb() is one critical section
	 * against aio_soft().  Two things it buys us:
	 *   - a completion that already happened is returned without blocking
	 *     (the slot cannot be freed under us between the test and the
	 *     block);
	 *   - a completion that happens after we blocked always sees
	 *     P_BLOCKED and the published token, so it always wakes us.
	 * The spinlock is dropped before proc_sched(): blocking must not
	 * happen with a spinlock held, but the block *state* is already
	 * published by kthread_block_tcb().
	 * S432：从这里到 kthread_block_tcb() 与 aio_soft() 互斥——已完成的
	 * 直接返回不阻塞；阻塞之后再来的完成一定看到 P_BLOCKED 与已发布的
	 * token，因此一定会唤醒。锁在 proc_sched() 之前释放：不能在持自旋锁
	 * 时切换栈，但"已阻塞"这个状态在 kthread_block_tcb() 里已经发布了。
	 */
	if (s->a_done) {
		res = s->a_result;
		vn_put(s->a_ki.ki_vp);
		s->a_used = 0;
		qspin_unlock(&aio_lock);
		return (res);
	}
	/*
	 * Block the calling process; aio_soft() writes the result into
	 * p->uk_regs.eax and makes it runnable again.
	 * 阻塞调用进程；aio_soft() 把结果写进 p->uk_regs.eax 并让它重新可运行。
	 */
	cur->uk_aio_wait_token = token;
	cur->uk_regs = *r;
	kthread_block_tcb(0);
	qspin_unlock(&aio_lock);
	proc_sched();
	return (0);
}

/* 中文：轮询异步 I/O token：完成则返回结果并释放槽，未完成返回 -EAGAIN，token 无效返回 -EINVAL */
/* EN: Poll an async I/O token: return result and free the slot if done, -EAGAIN if still pending, -EINVAL for an invalid token */
static int
aio_poll_sys(int token)
{
	struct aio_slot *s = 0;
	int i, res;

	/*
	 * S432: same lock as aio_soft() - a poll and a completion softirq
	 * both free the slot (vn_put + a_used = 0), so without it the same
	 * vnode reference could be dropped twice.
	 * S432：与 aio_soft() 用同一把锁——轮询与完成软中断都会释放槽位
	 * （vn_put + a_used=0），不加锁会把同一个 vnode 引用放两次。
	 */
	qspin_lock(&aio_lock);
	for (i = 0; i < NAIO; i++)
		if (aios[i].a_used && aios[i].a_token == token) {
			s = &aios[i];
			break;
		}
	if (s == 0) {
		qspin_unlock(&aio_lock);
		return (-EINVAL);
	}
	if (!s->a_done) {
		qspin_unlock(&aio_lock);
		return (-EAGAIN);
	}
	res = s->a_result;
	vn_put(s->a_ki.ki_vp);
	s->a_used = 0;
	s->a_woken = 1;			/* a later softirq must not re-post it */
	qspin_unlock(&aio_lock);
	return (res);
}

/* 中文：向 io_uring 环的完成队列压入一个 CQE（user_data/result），队列满则增加 overflow 并返回 0 */
/* EN: Push a CQE (user_data/result) onto an io_uring ring's completion queue; on overflow increment the counter and return 0 */
static int
uring_cqe_push(struct uring_ring *rg, unsigned user_data, int result)
{
	struct uring_cqe *cq;

	if ((rg->r_hdr->cq_tail - rg->r_hdr->cq_head) >= rg->r_entries) {
		rg->r_hdr->cq_overflow++;
		return (0);
	}
	cq = &rg->r_cq[rg->r_hdr->cq_tail % rg->r_entries];
	cq->cq_user_data = user_data;
	cq->cq_result = result;
	cq->cq_flags = 0;
	rg->r_hdr->cq_tail++;
	return (1);
}

/* 中文：唤醒等待 io_uring 的进程：当本批完成数达到期望值时把结果写入其 regs.eax 并置为可运行 */
/* EN: Wake the process waiting on an io_uring ring: when this batch's completions reach the expected count, write the result into regs.eax and make it runnable */
static void
uring_wake(struct uring_ring *rg)
{
	struct process *p = 0;
	int i;

	if (rg->r_wait_pid == 0)
		return;
	if (rg->r_done < rg->r_expected)
		return;
	for (i = 0; i < NPROC; i++)
		if (procs[i].uk_state != P_FREE && procs[i].uk_pid == rg->r_wait_pid) {
			p = &procs[i];
			break;
		}
	if (p != 0 && p->uk_state == P_BLOCKED) {
		p->uk_uring_wait = 0;
		p->uk_regs.eax = (unsigned)rg->r_wait_result;
		proc_wake(p);
	}
	rg->r_wait_pid = 0;
}

/* 中文：创建 io_uring 环：分配空闲环与一页共享内存，映射内核/用户视图，初始化 SQE/CQ 头并返回用户虚拟地址 */
/* EN: Set up an io_uring ring: allocate a free ring and a shared page, map kernel/user views, initialize SQE/CQ headers and return the user VA */
static int
uring_setup_sys(unsigned entries)
{
	struct uring_ring *rg = 0;
	struct uring_header *h;
	unsigned pa, kva, uva;
	int i;

	if (!uring_inited) {
		bzero(rings, sizeof(rings));
		uring_inited = 1;
	}
	if (entries == 0 || entries > URING_ENTRIES)
		entries = URING_ENTRIES;
	for (i = 0; i < NURING; i++)
		if (!rings[i].r_used) {
			rg = &rings[i];
			break;
		}
	if (rg == 0)
		return (-ENOMEM);
	pa = vfs_page_alloc();
	kva = URING_KVA + (unsigned)i * PAGE_SIZE;
	pmap_map((vm_offset_t)kva, (vm_offset_t)pa,
	    (vm_offset_t)pa + PAGE_SIZE, VM_PROT_READ | VM_PROT_WRITE);
	bzero((void *)kva, PAGE_SIZE);
	uva = URING_UVA + (unsigned)i * 0x10000;
	user_map_prot(cur->uk_pd, uva, pa, PROT_READ | PROT_WRITE);
	hal_address_space_activate(cur->uk_pd);

	rg->r_used = 1;
	rg->r_proc = cur;
	rg->r_pd = cur->uk_pd;
	rg->r_uva = uva;
	rg->r_pa = pa;
	rg->r_entries = entries;
	rg->r_wait_pid = 0;
	rg->r_hdr = (struct uring_header *)kva;
	rg->r_sq = (struct uring_sqe *)(kva + URING_OFF_SQ);
	rg->r_cq = (struct uring_cqe *)(kva + URING_OFF_CQ);
	h = rg->r_hdr;
	h->magic = URING_MAGIC;
	h->entries = entries;
	h->sq_head = h->sq_tail = 0;
	h->cq_head = h->cq_tail = 0;
	printf("uring: ring %d entries %d uva %x\n", i, entries, uva);
	return ((int)uva);
}

/* 中文：进入/提交 io_uring：取出提交队列中的 SQE 逐个发起 aio 操作并关联到环，可选阻塞等待本批完成，返回提交数 */
/* EN: Enter/submit an io_uring: take SQEs from the submission queue, start aio operations tied to the ring, optionally block waiting for the batch, returning the submitted count */
static int
uring_enter_sys(unsigned to_submit, int wait, struct sysregs *r)
{
	struct uring_ring *rg = 0;
	struct uring_header *h;
	unsigned avail, submitted = 0;
	int i;

	for (i = 0; i < NURING; i++)
		if (rings[i].r_used && rings[i].r_proc == cur) {
			rg = &rings[i];
			break;
		}
	if (rg == 0)
		return (-EINVAL);
	h = rg->r_hdr;
	if (h->magic != URING_MAGIC)
		return (-EINVAL);
	avail = h->sq_tail - h->sq_head;
	if (to_submit < avail)
		avail = to_submit;
	rg->r_expected = 0;
	rg->r_done = 0;
	while (avail > 0) {
		struct uring_sqe *sqe;
		int token, j;

		if ((h->cq_tail - h->cq_head) >= rg->r_entries) {
			h->sq_dropped += avail;
			break;
		}
		sqe = &rg->r_sq[h->sq_head % rg->r_entries];
		token = aio_submit_sys((int)sqe->sq_fd, (int)sqe->sq_op,
		    sqe->sq_buf, sqe->sq_len, sqe->sq_off);
		if (token > 0) {
			for (j = 0; j < NAIO; j++)
				if (aios[j].a_used &&
				    aios[j].a_token == token) {
					aios[j].a_ring = rg;
					aios[j].a_user_data =
					    sqe->sq_user_data;
					break;
				}
		} else {
			(void)uring_cqe_push(rg, sqe->sq_user_data, token);
		}
		h->sq_head++;
		submitted++;
		avail--;
	}
	if (wait && rg->r_done < submitted) {
		rg->r_expected = (int)submitted;
		rg->r_wait_pid = cur->uk_pid;
		rg->r_wait_result = (int)submitted;
		cur->uk_uring_wait = 1;
		cur->uk_regs = *r;
		kthread_block_tcb(0);
		proc_sched();
	}
	return ((int)submitted);
}

/* 中文：拆除 io_uring 环：解除用户映射与内核映射、释放物理页并标记环空闲 */
/* EN: Tear down an io_uring ring: unmap user and kernel views, free the physical page and mark the ring unused */
static int
uring_teardown_sys(void)
{
	struct uring_ring *rg = 0;
	int i;

	for (i = 0; i < NURING; i++)
		if (rings[i].r_used && rings[i].r_proc == cur) {
			rg = &rings[i];
			break;
		}
	if (rg == 0)
		return (-EINVAL);
	user_unmap(cur->uk_pd, rg->r_uva);
	vfs_page_unmap(URING_KVA + (unsigned)i * PAGE_SIZE);
	page_free(rg->r_pa);
	rg->r_used = 0;
	hal_address_space_activate(cur->uk_pd);
	return (0);
}

/* 中文：回收最多 n 个当前进程的私有匿名页：把候选页压缩进 zcomp 池并以 PG_ZCOMP 项替换 PTE，释放原物理页 */
/* EN: Reclaim up to n private anonymous pages of the current process: compress candidates into the zcomp pool, replace their PTEs with PG_ZCOMP entries and free the pages */
static int
zcomp_reclaim(int n)
{
	unsigned *pd;
	int i, j, done = 0;

	if (in_zcomp || cur == 0)
		return (0);
	in_zcomp = 1;
	/*
	 * S431: the candidate scan and the PTE rewrite are one critical
	 * section with the pmap lock, and page_put() inside it can recurse
	 * back into page_alloc() - which is why pmap_lock is recursive on the
	 * owning CPU.  in_zcomp still keeps that recursion from looping.
	 * 候选扫描与 PTE 改写合成一段 pmap 临界区；里面的 page_put() 可能递归回到
	 * page_alloc()，这正是 pmap_lock 对持有 CPU 可递归的原因。in_zcomp 仍然
	 * 阻止这种递归无限套下去。
	 */
	pmap_lock_enter();
	pd = map_page(SCRATCH_PD, cur->uk_pd);
	for (i = 0; i < USER_PDE_LIMIT && n > 0; i++) {
		unsigned *pt;
		unsigned pte;

		if ((pd[i] & PG_V) == 0)
			continue;
		pt = map_page(SCRATCH_PT, pd[i] & PG_FRAME);
		for (j = 0; j < (int)(PAGE_SIZE / 4) && n > 0; j++) {
			unsigned va = ((unsigned)i << 22) |
			    ((unsigned)j << 12);
			unsigned pa, slot, len;
			unsigned char *src;

			pte = pt[j];
			if ((pte & PG_V) == 0 || (pte & PG_RW) == 0 ||
			    (pte & PG_u) == 0)
				continue;
			if (pte & PG_COW)
				continue;
			if (vma_find(cur, va) != 0)
				continue;
			pa = pte & PG_FRAME;
			if (page_ref_get(pa) > 1)
				continue;
			src = map_page(SCRATCH_PAGE, pa);
			if (zcomp_store(src, &slot, &len) < 0)
				continue;
			pt[j] = (slot << 12) | PG_ZCOMP | PG_u;
			page_put(pa);
			done++;
			n--;
		}
		hal_address_space_activate(cur->uk_pd);
	}
	in_zcomp = 0;
	pmap_lock_exit();
	/*
	 * S7.9.5: this pass replaced present writable PTEs with PG_ZCOMP
	 * entries and freed the frames behind them.  A sibling thread on another
	 * CPU that still has one of those pages in its TLB will write straight
	 * into a frame that is now in the compressed pool (and may already have
	 * been recycled).  One broadcast covers every page the sweep touched.
	 * 中文：这一趟把 present 可写 PTE 换成了 PG_ZCOMP 项，并释放了背后的帧。
	 * 另一个核上的兄弟线程若 TLB 里还有这些页，就会直接写进已经进了压缩池
	 * （甚至已被回收）的帧。改过多少页，一次广播全覆盖。
	 */
	if (done > 0)
		smp_tlb_shootdown_all();
	return (done);
}

/* 中文：munmap 核心：找到起始地址处的 VMA，逐页解除映射；共享页释放页缓存引用，私有页释放物理页，并收缩或清空 VMA */
/* EN: munmap core: find the VMA at addr, unmap pages; shared pages drop page-cache references, private pages are freed, then shrink or clear the VMA */
static int
do_munmap(unsigned addr, unsigned len)
{
	struct kvma *v = vma_find(cur, addr);
	unsigned i;

	if (v == 0 || addr != v->start)
		return (-EINVAL);
	if (len == 0 || len > v->len)
		len = v->len;
	len = (len + PAGE_SIZE - 1) & ~(PAGE_SIZE - 1);
	for (i = 0; i < len; i += PAGE_SIZE) {
		unsigned va = addr + i;

		if (v->vp != 0 && (v->flags & MAP_SHARED)) {
			unsigned pa = user_getpa(cur->uk_pd, va);

			user_unmap(cur->uk_pd, va);
			if (pa)
				pagecache_unref_key(v->vid, i / PAGE_SIZE);
		} else {
			/*
			 * private/anon page is owned by the process
			 *
			 * S439: "private" does not mean "unshared".  After fork()
			 * every page - including the ones behind a MAP_PRIVATE
			 * vma - is COW-shared with the child, so its refcount is
			 * 2 and this process only owns one of them.  page_free()
			 * here returned the page to the free list with the other
			 * process still mapping it: the next allocation handed
			 * that page to somebody else and the survivor read,
			 * executed or stored into whatever landed there.  Only
			 * the last reference may free it, which is exactly what
			 * page_put() decides.
			 * 中文："私有"不等于"没有被共享"。fork() 之后包括
			 * MAP_PRIVATE 在内的每一页都与子进程 COW 共享，引用计数是 2，
			 * 本进程只拥有其中一份。这里用 page_free() 会把页直接放回空闲
			 * 链表，而另一个进程还映射着它：下一次分配把该页交给别人，活下来
			 * 的那个进程就会读到、执行到或写进别人放进去的内容。只有最后
			 * 一个引用才能释放，这正是 page_put() 的判断。
			 */
			unsigned pa = user_getpa(cur->uk_pd, va);

			user_unmap(cur->uk_pd, va);
			if (pa)
				page_put(pa);
		}
	}
	if (len >= v->len) {
		if (v->vp)
			vn_put(v->vp);
		bzero(v, sizeof(*v));
	} else {
		v->start += len;
		v->len -= len;
		v->off += len;
	}
	return (0);
}

/*
 * msync(addr, len): write a MAP_SHARED file mapping back through the vnode.
 * The ISO9660 root is read-only, so only tmpfs mappings can succeed.
 */
/* 中文：msync 核心：把 MAP_SHARED 文件映射的脏页经 vnode write 写回，仅 tmpfs 可写成功，ISO9660 只读则跳过 */
/* EN: msync core: write back dirty MAP_SHARED file-mapping pages via vnode write; only tmpfs succeeds, read-only ISO9660 is skipped */
static int
do_msync(unsigned addr, unsigned len)
{
	struct kvma *v = vma_find(cur, addr);
	unsigned i;

	if (v == 0)
		return (-EINVAL);
	if (v->vp == 0 || !(v->flags & MAP_SHARED))
		return (0);
	if (len == 0 || len > v->len)
		len = v->len;
	len = (len + PAGE_SIZE - 1) & ~(PAGE_SIZE - 1);
	for (i = 0; i < len; i += PAGE_SIZE) {
		unsigned pindex = v->off / PAGE_SIZE + i / PAGE_SIZE;
		unsigned char *src;
		unsigned mode = 0, size = 0, n;
		unsigned pa = pagecache_get(v->vp, pindex, &src);

		if (pa == 0)
			continue;
		v->vp->ops->getattr(v->vp, &mode, &size);
		n = 0;
		if (size > pindex * PAGE_SIZE) {
			n = size - pindex * PAGE_SIZE;
			if (n > PAGE_SIZE)
				n = PAGE_SIZE;
		}
		if (n > 0 && v->vp->ops->write != 0)
			(void)v->vp->ops->write(v->vp, pindex * PAGE_SIZE,
			    src, n);
		pagecache_unref(v->vp, pindex);
	}
	return (0);
}

/*
 * Drop all mappings before the address space goes away.  Shared pages belong
 * to the page cache: unmap the PTE (free_address_space() must not free them)
 * and drop the page reference.  Private pages are owned by the process and
 * are left for free_address_space().
 */
/* 中文：地址空间销毁前清理所有映射：共享页解除映射并释放页缓存引用，私有页留给 free_address_space 处理 */
/* EN: Drop all mappings before the address space goes away: unmap shared pages and drop cache references, leaving private pages to free_address_space */
static void
mmap_teardown(struct process *p)
{
	int i;
	unsigned k;

	for (i = 0; i < NMAP; i++) {
		struct kvma *v = &p->uk_p_vma[i];

		if (!v->used)
			continue;
		if (v->vp != 0 && (v->flags & MAP_SHARED)) {
			for (k = 0; k < v->len; k += PAGE_SIZE) {
				if (user_getpa(p->uk_pd, v->start + k) == 0)
					continue;
				user_unmap(p->uk_pd, v->start + k);
				pagecache_unref_key(v->vid,
				    v->off / PAGE_SIZE + k / PAGE_SIZE);
			}
		}
		if (v->vp)
			vn_put(v->vp);
		bzero(v, sizeof(*v));
	}
	p->uk_p_mmap_base = mmap_base;
}

/* 中文：把 ELF 映像的 PT_LOAD 段按程序头逐页映射到指定页目录，设置保护权限并回写入口地址 */
/* EN: Map the ELF image's PT_LOAD segments page by page into a page directory with proper protections, writing back the entry address */
static void
load_elf(unsigned pdpa, const unsigned char *img, unsigned len, unsigned *entry)
{
	const unsigned *eh = (const unsigned *)img;
	unsigned phoff = eh[7];
	unsigned phnum = *(const unsigned short *)(img + 0x2c);
	unsigned i;

	*entry = eh[6];
	for (i = 0; i < phnum; i++) {
		const unsigned *ph = (const unsigned *)(img + phoff + i * 32);
		unsigned type = ph[0], off = ph[1], vaddr = ph[2];
		unsigned filesz = ph[4], memsz = ph[5];
		unsigned prot = PROT_READ |
		    ((ph[6] & 2) ? PROT_WRITE : 0) |
		    ((ph[6] & 1) ? PROT_EXEC : 0);
		unsigned poff = vaddr & (PAGE_SIZE - 1);
		unsigned base = vaddr - poff;
		unsigned fbase = off - poff;	/* file offset of vaddr's page */
		unsigned n;

		if (type != 1)
			continue;
		/*
		 * A PT_LOAD segment is page-congruent but not necessarily
		 * page-aligned: ld -m elf_i386 gives .data a p_vaddr like
		 * 0x080550e0 (the PE/objcopy path happens to align it, which
		 * is why this only showed up on the Linux build).  Map whole
		 * pages from the page containing p_vaddr and let the file
		 * bytes land at their in-page offset.
		 */
		for (n = 0; n < memsz + poff; n += PAGE_SIZE) {
			unsigned pa = page_alloc();
			char *dst;
			unsigned chunk = memsz + poff - n;
			unsigned pos = fbase + n;	/* file offset of this page */
			unsigned fend = off + filesz;	/* segment's file end */

			if (chunk > PAGE_SIZE)
				chunk = PAGE_SIZE;
			zero_page(pa);
			dst = map_page(SCRATCH_PAGE, pa);
			if (pos < fend) {
				unsigned c = fend - pos;

				if (c > chunk)
					c = chunk;
				bcopy(img + pos, dst, c);
			}
			user_map_prot(pdpa, base + n, pa, prot);
		}
	}
}

/*
 * Lay out argc/argv/envp on a fresh page mapped at USER_ARG_PAGE.
 * Returns the user ESP to start with.
 */
/* 中文：在新用户栈上布局 argc/argv/envp 与指针数组，映射参数页并返回初始 ESP */
/* EN: Lay out argc/argv/envp and pointer arrays on a fresh user stack, map the argument page and return the initial ESP */
static unsigned
build_args(unsigned pdpa, char **argv, int argc, char **envp, int envc)
{
	unsigned pa = page_alloc();
	char *pg;
	unsigned esp = USER_STACK_TOP;
	unsigned aptr[MAXARG], eptr[MAXENV];
	int i, n;

	zero_page(pa);
	pg = map_page(SCRATCH_PAGE, pa);

	for (i = 0; i < envc; i++) {
		n = strlen(envp[i]) + 1;
		esp -= n;
		bcopy(envp[i], pg + (esp - USER_ARG_PAGE), n);
		eptr[i] = esp;
	}
	for (i = 0; i < argc; i++) {
		n = strlen(argv[i]) + 1;
		esp -= n;
		bcopy(argv[i], pg + (esp - USER_ARG_PAGE), n);
		aptr[i] = esp;
	}
	esp &= ~3;

	esp -= 4;
	*(unsigned *)(pg + (esp - USER_ARG_PAGE)) = 0;		/* envp NULL */
	for (i = envc - 1; i >= 0; i--) {
		esp -= 4;
		*(unsigned *)(pg + (esp - USER_ARG_PAGE)) = eptr[i];
	}
	esp -= 4;
	*(unsigned *)(pg + (esp - USER_ARG_PAGE)) = 0;		/* argv NULL */
	for (i = argc - 1; i >= 0; i--) {
		esp -= 4;
		*(unsigned *)(pg + (esp - USER_ARG_PAGE)) = aptr[i];
	}
	esp -= 4;
	*(unsigned *)(pg + (esp - USER_ARG_PAGE)) = argc;

	user_map(pdpa, USER_ARG_PAGE, pa);
	return (esp);
}

/* 中文：从 ELF 映像构建可执行用户映像：创建页目录、加载 ELF 段、压入 argv/envp，返回页目录与入口/栈指针 */
/* EN: Build an executable user image from an ELF blob: create a page directory, load ELF segments, push argv/envp, returning the PD and entry/stack pointers */
static unsigned
build_image(const unsigned char *img, unsigned len, unsigned *entry,
    char **argv, int argc, char **envp, int envc, unsigned *uesp)
{
	unsigned pd = user_pd_create();

	load_elf(pd, img, len, entry);
	/*
	 * The stack is demand-paged too: only the argument page is mapped
	 * here; the first push below USER_STACK_TOP faults in a zero page.
	 * 栈也按需分页：这里只映射参数页；首次向 USER_STACK_TOP 以下压栈时
	 * 由缺页处理分配零页。
	 */
	*uesp = build_args(pd, argv, argc, envp, envc);
	return (pd);
}

/* ------------------------------------------------------------------ ramfs */

/* 中文：安全读取用户字符串到内核缓冲 dst：校验地址已映射并逐字节拷贝，遇 NUL 返回长度，越界或无映射返回 -1 */
/* EN: Safely read a user string into kernel buffer dst: verify pages are mapped and copy bytes, return length at NUL or -1 if invalid */
static int
user_str(unsigned p, char *dst, int max)
{
	int i;

	if (p < USER_LOAD || p >= 0xC0000000 || max <= 1)
		return (-1);
	for (i = 0; i < max - 1; i++) {
		if (user_getpa(cur->uk_pd, (p + i) & ~(PAGE_SIZE - 1)) == 0)
			return (-1);
		dst[i] = ((const char *)p)[i];
		if (dst[i] == 0)
			return (i);
	}
	dst[max - 1] = 0;
	return (-1);
}

/* 中文：从用户地址安全读取一个机器字到 vp，成功返回 0，失败返回 -1 */
/* EN: Safely read one machine word from a user address into vp, returning 0 on success or -1 on failure */
static int
user_word(unsigned p, unsigned *vp)
{

	if (ucopyin((void *)p, vp, sizeof(*vp)) < 0)
		return (-1);
	return (0);
}

/* 中文：在只读 ramfs 表中按名字查找文件，找到返回 struct file 指针，否则 0 */
/* EN: Look up a file by name in the read-only ramfs table, returning its struct file pointer or 0 */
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
/* EN: Check whether a path exists on the ISO9660 image: returns 1 if mounted and iso_lookup succeeds */
static int
isofile_exists(const char *path)
{
	unsigned lba, size;

	return (iso_mounted() && iso_lookup(path, &lba, &size) == 0);
}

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
/* 中文：P2 fd 表锁：fd 表在 struct process 内、由同进程所有线程共享；BKL 一旦不再覆盖整条系统调用，pthread 就会在不同核上并发读写它。规则：只做 fd 数组扫描/校验/偏移更新，绝不跨后端调用；锁内可递增 vnode 引用，锁序 fd_lock -> vfs_lock，反向不存在。§7.2.1 第 7 条起，所有槽位认领与"把一个描述符拷成另一个"时的引用递增都必须在本锁内：close(2) 交还槽位时已不持 BKL（§6.2.16），只靠 BKL 不再能串行化这张表。 */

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
 * the process table is allocated as one block at PROC_TABLE_VA (sized by the
 * loader's low-memory ceiling); growing every slot by a cache line would
 * move that block's size, and the array costs the same memory in .bss
 * without touching a structure that assembly and the loader both look at.
 * 中文：每个进程槽一把锁，而不是全内核一把。fd 表本来就在 struct process 里，
 * 全局锁会让所有核上的所有 fd 操作互相排队——`fdbench 8 20000` 里 BKL 外的
 * read/lseek/close 大部分时间就耗在这把锁上。进程之间不共享 fd 表，所以锁跟着
 * 表走、按槽下标取。锁单独放一个数组而不是塞进 struct process：进程表是按
 * 加载器低端内存上限一次性分配在 PROC_TABLE_VA 的整块内存，给每个槽加一条
 * cache line 会改变这块内存的大小；放 .bss 花同样的内存，却不动汇编和加载器
 * 都要看的那个结构。
 */
static struct qspinlock fd_tab_locks[NPROC];

/* EN: The fd-table lock of process p (slot 0 when p is not from procs[]). */
/* 中文：进程 p 的 fd 表锁（p 不属于 procs[] 时退回 0 号槽）。 */
static struct qspinlock *
fd_lock_of(struct process *p)
{
	int i;

	i = (p != 0) ? (int)(p - procs) : 0;
	if (i < 0 || i >= NPROC)
		i = 0;
	return (&fd_tab_locks[i]);
}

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
 * 8 lanes (fd & 7) per process: NFD is 16, so two descriptors share a lane;
 * fdbench mode 6's six threads take fds 3..8, whose lanes 3,4,5,6,7,0 are all
 * distinct, so the six run in parallel.
 * 中文：按槽分片。每进程一把表锁会让同进程所有线程的 read/lseek/fstat 即使
 * 用的是**不同**描述符也互相排队（fdbench mode 6 六线程仍是 1×）。热路径只
 * 碰一个描述符，所以每 (进程, fd&7) 一把就够；结构变更（alloc/close/dup/
 * dup2/pipe/open/fork 拷表）继续用表锁，需要让某槽的在飞热路径失效时再取
 * 该槽锁，顺序恒为 表→槽（热路径只取槽锁，不成环）。每进程 8 条道：
 * NFD=16，两个描述符共用一条道；mode 6 的六个线程取 fd 3..8，道号
 * 3,4,5,6,7,0 互不相同，因此可并行。
 */
#define	FD_SLOT_LANES	8
/*
 * The shard locks live in a fixed kernel VA window, NOT in .bss.  A
 * struct qspinlock is one cache line (64 B) by design, so NPROC*8 = 8192 of
 * them is 512 KB: in .bss that pushed _end from 0xFE1F1000 to 0xFE271000,
 * which moved atdevbase (the device window base tracks the image end) up and
 * made the 1 MB device window overlap the 0xFE300000 scratch window - the
 * new S462 boot guard caught it as a panic.  kern_table_alloc() maps these at
 * 0xFD000000 instead (the 16 MB gap between the 16 MB kernel-stack window at
 * 0xFC000000 and the kernel image at 0xFE000000), exactly like procs[] and
 * the TCB pool, so the image stays small and atdevbase stays low.
 * 中文：槽锁放在固定内核 VA 窗口，**不进 .bss**。qspinlock 按设计占一整条
 * 缓存行（64B），NPROC*8=8192 把就是 512KB：放 .bss 会把 _end 从 0xFE1F1000
 * 顶到 0xFE271000，进而把 atdevbase（设备窗口基址随镜像末尾走）抬高、让 1MB
 * 设备窗口压到 0xFE300000 的 scratch 上——新加的 S462 启动护栏当场 panic。
 * 改为用 kern_table_alloc() 映射到 0xFD000000（0xFC000000 的 16MB 内核栈窗口
 * 与 0xFE000000 内核镜像之间那段空闲 16MB），与 procs[]/TCB 池同法，镜像不变大，
 * atdevbase 也就留在低位。
 */
#define	FD_SLOT_VA	0xFD000000
static struct qspinlock *fd_slot_locks;

static struct qspinlock *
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
/* EN: Allocate an FD_FILE descriptor for ramfs file f in the current process and init its data/len/offset, returning the fd or -1 */
static int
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
			cur->uk_fds[i].node = -1;
			qspin_unlock(lk);
			return (i);
		}
		qspin_unlock(lk);
	}
	return (-1);
}

/* 中文：为 vnode vp 分配一个文件描述符（FD_FILE 或 FD_DIR），设置 rw 与偏移并增加引用，返回 fd 号或 -1 */
/* EN: Allocate a file descriptor for vnode vp (FD_FILE or FD_DIR), set rw and offset and take a reference, returning the fd or -1 */
static int
fd_alloc_vnode(struct vnode *vp, int rw, unsigned off)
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
/* EN: Allocate an FD_DIR descriptor for an ISO9660 directory, recording its start lba and size, returning the fd or -1 */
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
			cur->uk_fds[i].node = -1;
			qspin_unlock(lk);
			return (i);
		}
		qspin_unlock(lk);
	}
	return (-1);
}



/* ---------------------------------------------------------------- pipes */

static struct process *proc_find(int pid);
static void proc_sched(void);

#define	NPIPE	8
#define	PIPESZ	4096

struct pipe {
	int		used;
	int		readers;
	int		writers;
	unsigned	rpos, wpos, count;
	int		rpid;		/* pid blocked in read */
	int		wpid;		/* pid blocked in write */
	unsigned char	buf[PIPESZ];
};

static struct pipe pipes[NPIPE];

/*
 * P2: one lock for the eight-slot pipe table.  It covers slot allocation,
 * reader/writer counts, the ring positions and the blocked pid fields.
 * Rule: never call proc_sched()/block while holding it; mark the blocker,
 * drop the lock, then schedule.  Lock order: pipe_lock -> sc_rqlock (via
 * proc_wake/sched_runnable).  No path takes sc_rqlock and then pipe_lock.
 */
static struct qspinlock pipe_lock;

/* 中文：分配一个空闲管道槽位并清零，返回管道指针，无空闲则返回 0 */
/* EN: Allocate and clear a free pipe slot, returning its pointer or 0 if none */
static struct pipe *
pipe_alloc(void)
{
	struct pipe *pp = 0;
	int i;

	qspin_lock(&pipe_lock);
	for (i = 0; i < NPIPE; i++) {
		if (!pipes[i].used) {
			bzero(&pipes[i], sizeof(pipes[i]));
			pipes[i].used = 1;
			pp = &pipes[i];
			break;
		}
	}
	qspin_unlock(&pipe_lock);
	return (pp);
}

/* EN: Add one reader/writer reference to a pipe under pipe_lock. */
/* 中文：在 pipe_lock 保护下给管道增加一个读端/写端引用。 */
static void
pipe_addref(struct pipe *pp, int rw)
{

	if (pp == 0)
		return;
	qspin_lock(&pipe_lock);
	if (rw == 1)
		pp->readers++;
	else if (rw == 2)
		pp->writers++;
	qspin_unlock(&pipe_lock);
}

/* 中文：在指定进程页目录下在内核缓冲与用户地址 va 之间拷贝 n 字节。S7.8.2 起先走不切 CR3 的 SCRATCH 直写；仅当目标页是 COW（需要为属主私有化）时才回退到临时切 CR3 的老路径。 */
/* EN: Copy n bytes between a kernel buffer and user address va under a given page directory.  Since S7.8.2 this goes through the CR3-free SCRATCH path first and only falls back to the old temporary-CR3 switch when a target page is COW (it must be privatised for its owner). */
static void
pipe_copy(unsigned pd, unsigned va, const void *kbuf, unsigned n, int touser)
{
	unsigned save;

	if (user_copy_noswitch(pd, va, (void *)kbuf, n, touser) == 0)
		return;
	save = hal_address_space_current();
	hal_address_space_activate(pd);
	if (touser)
		bcopy(kbuf, (void *)va, n);
	else
		bcopy((const void *)va, (void *)kbuf, n);
	hal_address_space_activate(save);
}

/* ==================================================================== */
/* S400: IPC 会合（rendezvous）——用户态 recv 真正阻塞、send 直接投递      */
/* S400: IPC rendezvous - user recv blocks, send delivers directly        */
/* ==================================================================== */

/*
 * 中文：找到阻塞在 port 上的用户接收者并把消息写进它的用户缓冲，填好返回值后
 * 唤醒。返回 1 表示已投递。这类接收者在 ipc_recv  syscall 里保存了
 * uk_ipc_waiting/port/msguser 与完整 uk_regs，恢复后就像 syscall 正常返回。
 * EN: Find a user receiver blocked on port, write the message into its user
 * buffer, set the return value and wake it.  Returns 1 if delivered.  Such a
 * receiver saved uk_ipc_waiting/port/msguser plus full uk_regs in the recv
 * syscall; on resume it looks like the syscall returned normally.
 */
static int
ipc_deliver_waiter(unsigned port, const struct ipc_msg *m)
{
	struct process *p;
	int i;

	for (i = 0; i < NPROC; i++) {
		p = &procs[i];
		if (p->uk_state != P_BLOCKED || !p->uk_ipc_waiting ||
		    p->uk_ipc_port != port)
			continue;
		/* 中文：在等待者页目录上下文把消息拷进它的用户缓冲 */
		/* EN: copy the message into the waiter's user buffer under its PD */
		pipe_copy(p->uk_pd, p->uk_ipc_msguser, m, sizeof(*m), 1);
		p->uk_ipc_waiting = 0;
		p->uk_regs.eax = 0;
		proc_wake(p);
		return (1);
	}
	return (0);
}

/*
 * 中文：端口释放/服务退出时，给所有阻塞在该端口的用户接收者返回 -EIO，
 * 实现"服务崩溃 → 在飞请求返回 EIO"的故障隔离契约。
 * EN: On port release / service exit, fail all user receivers blocked on the
 * port with -EIO, implementing the "service crash -> in-flight EIO" contract.
 */
void
ipc_fail_waiters(unsigned port)
{
	struct process *p;
	int i;

	for (i = 0; i < NPROC; i++) {
		p = &procs[i];
		if (p->uk_state != P_BLOCKED || !p->uk_ipc_waiting ||
		    p->uk_ipc_port != port)
			continue;
		p->uk_ipc_waiting = 0;
		p->uk_regs.eax = (unsigned)-EIO;
		proc_wake(p);
	}
}


/*
 * Hand pending data to a reader blocked inside read().  The copy happens in
 * the writer's context, so the reader's page directory is installed for the
 * duration; the kernel is mapped in both.
 */
/* 中文：把管道中待读数据交给阻塞的读者：在读者页目录上下文把数据拷入其缓冲，处理环形回绕，置结果并唤醒；eof 时返回 0 */
/* EN: Hand pending pipe data to a blocked reader: copy into its buffer under its page directory handling ring wrap, set result and wake; EOF yields 0 */
static void
pipe_wake_reader_locked(struct pipe *pp, int eof)
{
	struct process *p;
	unsigned n, first;

	if (pp->rpid == 0)
		return;
	p = proc_find(pp->rpid);
	pp->rpid = 0;
	if (p == 0 || p->uk_state != P_BLOCKED || p->uk_pipeidx != pp - pipes)
		return;
	if (eof) {
		p->uk_regs.eax = 0;
		proc_wake(p);
		return;
	}
	n = pp->count;
	if (n > p->uk_pipelen)
		n = p->uk_pipelen;
	first = PIPESZ - pp->rpos;
	if (first > n)
		first = n;
	pipe_copy(p->uk_pd, p->uk_pipeat, pp->buf + pp->rpos, first, 1);
	if (n > first)
		pipe_copy(p->uk_pd, p->uk_pipeat + first, pp->buf, n - first, 1);
	pp->rpos = (pp->rpos + n) % PIPESZ;
	pp->count -= n;
	p->uk_regs.eax = n;
	proc_wake(p);
}

/* 中文：把管道数据在写者上下文拷入阻塞读者缓冲，处理环形回绕并置结果唤醒；epipe 时返回 -EPIPE */
/* EN: Copy pipe data into a blocked writer's buffer in the writer's context handling ring wrap, set result and wake; epipe yields -EPIPE */
static void
pipe_wake_writer_locked(struct pipe *pp, int epipe)
{
	struct process *p;
	unsigned space, n, first;

	if (pp->wpid == 0)
		return;
	p = proc_find(pp->wpid);
	pp->wpid = 0;
	if (p == 0 || p->uk_state != P_BLOCKED || p->uk_pipeidx != pp - pipes)
		return;
	if (epipe) {
		p->uk_regs.eax = (unsigned)-EPIPE;
		proc_wake(p);
		return;
	}
	space = PIPESZ - pp->count;
	n = p->uk_pipelen;
	if (n > space)
		n = space;
	first = PIPESZ - pp->wpos;
	if (first > n)
		first = n;
	pipe_copy(p->uk_pd, p->uk_pipeat, pp->buf + pp->wpos, first, 0);
	if (n > first)
		pipe_copy(p->uk_pd, p->uk_pipeat + first, pp->buf, n - first, 0);
	pp->wpos = (pp->wpos + n) % PIPESZ;
	pp->count += n;
	p->uk_regs.eax = n;
	proc_wake(p);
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
static void
fd_close_common(int fd, int bklfree)
{
	struct kfd *fp;
	struct pipe *pp;
	struct vnode *vp;
	int pidx, prw;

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
	int held = smp_bkl_held();	/* S452: see open_resolve() */

	if (bklfree && held)
		smp_bkl_drop();
	if (pidx >= 0) {
		pp = &pipes[pidx];
		qspin_lock(&pipe_lock);
		if (prw == 1)
			pp->readers--;
		else if (prw == 2)
			pp->writers--;
		if (pp->readers <= 0)
			pipe_wake_writer_locked(pp, 1);
		if (pp->writers <= 0)
			pipe_wake_reader_locked(pp, 1);
		if (pp->readers <= 0 && pp->writers <= 0 &&
		    pp->wpid == 0 && pp->rpid == 0)
			pp->used = 0;
		qspin_unlock(&pipe_lock);
	}
	if (vp != 0)
		vn_put(vp);
	if (bklfree && held)
		smp_bkl_enter();
}

/* 中文：关闭文件描述符：管道端减少读/写者计数并按需唤醒对端，释放 vnode 引用，最后标记 fd 空闲 */
/* EN: Close a file descriptor: decrement pipe reader/writer counts and wake peers as needed, drop the vnode reference and mark the fd free */
static void
fd_close(int fd)
{

	fd_close_common(fd, 0);
}

/* 中文：为 fd 结构持有的 vnode 增加一次引用计数 */
/* EN: Increment the reference count of the vnode held by an fd structure */
static void
fd_ref(struct kfd *fp)
{

	if (fp->vp != 0)
		vn_ref(fp->vp);
}

/* --------------------------------------------------------------- process */

static int user_ok(unsigned p, unsigned len);
extern void resume_user(unsigned pd, struct sysregs *r);
extern int vfs_absolutize(const char *, const char *, char *, unsigned);

/*
 * S420: second per-CPU scratch group (see SCRATCH_GRP above).
 *
 * S462 (2026-12-05): these three VAs used to live at 0xFE203000.., i.e.
 * inside the 1 MB device window (atdevbase+0..atdevbase+0x100000, with the
 * VGA text page at atdevbase+0x18000).  S7.9.3 moved SCRATCH_PD/PT/PAGE to
 * 0xFE300000 to escape that window but left this second group behind; on
 * this kernel atdevbase sits high enough that the VGA text page lands on
 * 0xFE20F000, which is exactly SCRATCH2_PD of CPU 2 (0xFE203000 + 6*2*0x1000).
 * The result was the intermittent `sig 11 (eip == va)`:
 *   - fork's copy_address_space_cow() does map_page(SCRATCH2_PD, dstpd),
 *     which pmap_kmap_fast() satisfies by rewriting that one PTE in place;
 *     that PTE is the console's VGA PTE, so it now points at the child's
 *     new page directory;
 *   - every later printf() paints character/attribute bytes into that page
 *     directory, zeroing/garbling its PDEs (the dump showed pde[20] == 0 and
 *     page tables full of 0x07xxxxxx ASCII);
 *   - the child, reloaded with its own (now corrupted) PD and a correct CR3,
 *     faults on the first instruction fetch at its image entry: err=4,
 *     cr3 == ukpd, "no page table".
 * Each CPU's scratch allocation is a 6-page group (SCRATCH_GRP steps by
 * 6 pages) of which only the first three pages were used, so the second
 * group moves into the three unused slots of the *same* group:
 * pages 3/4/5 => 0xFE303000/40/50.  No new address space is touched, the
 * group still ends at 0xFE360000, and the device window is never reused.
 * The page table for this 4 MB PDE (0x3f8) already exists (kernel text is
 * in it), so pmap_kmap_fast() keeps working with no on-demand install.
 */
#define	SCRATCH2_PD	(KVA_SCRATCH2_BASE + SCRATCH_GRP * 0x1000u)
#define	SCRATCH2_PT	(KVA_SCRATCH2_BASE + 0x1000u + SCRATCH_GRP * 0x1000u)
#define	SCRATCH2_PAGE	(KVA_SCRATCH2_BASE + 0x2000u + SCRATCH_GRP * 0x1000u)

/*
 * Deep copy of a user address space: new page directory, new page tables
 * and new pages with the same contents.  The kernel's high mappings are
 * shared, as usual.
 */
/* 中文：深拷贝用户地址空间：新建页目录与页表并逐页复制内容，内核高端映射共享 */
/* EN: Deep-copy a user address space: create new page directory and tables and copy each page, sharing kernel high mappings */
static unsigned
copy_address_space(unsigned srcpd)
{
	unsigned dstpd;
	unsigned *spd, *dpd;
	int i, j;

	pmap_lock_enter();
	dstpd = user_pd_create();
	spd = map_page(SCRATCH_PD, srcpd);
	dpd = map_page(SCRATCH2_PD, dstpd);
	for (i = 0; i < USER_PDE_LIMIT; i++) {
		unsigned *spt, *dpt;
		unsigned dptpa;

		if ((spd[i] & PG_V) == 0)
			continue;
		dptpa = page_alloc();
		spt = map_page(SCRATCH_PT, spd[i] & PG_FRAME);
		dpt = map_page(SCRATCH2_PT, dptpa);
		for (j = 0; j < PAGE_SIZE / 4; j++)
			dpt[j] = 0;
		for (j = 0; j < PAGE_SIZE / 4; j++) {
			unsigned spa, dpa;
			char *s, *d;

			if ((spt[j] & PG_V) == 0)
				continue;
			spa = spt[j] & PG_FRAME;
			dpa = page_alloc();
			s = map_page(SCRATCH_PAGE, spa);
			d = map_page(SCRATCH2_PAGE, dpa);
			bcopy(s, d, PAGE_SIZE);
			dpt[j] = dpa | (spt[j] & 0xfff);
		}
		dpd[i] = dptpa | (spd[i] & 0xfff);
	}
	pmap_lock_exit();
	return (dstpd);
}

/*
 * os.md mechanism 2/3: fork() installs copy-on-write mappings instead of
 * copying every page.  Both parent and child point at the same physical
 * page (PG_COW set, PG_RW clear); the first write in either one takes a
 * page fault and gets a private copy.  Pages that were already read-only
 * (text) are shared read-only as before.
 */
/* 中文：写时复制方式克隆用户地址空间：父子共享物理页并置 PG_COW、清 PG_RW，增加引用计数，首次写入再私有复制 */
/* EN: Clone a user address space copy-on-write: parent and child share pages with PG_COW set and PG_RW cleared, bumping refcounts until first write */
static unsigned
copy_address_space_cow(unsigned srcpd)
{
	unsigned dstpd;
	unsigned *spd, *dpd;
	int i, j;

	/*
	 * S431: this loop *writes the parent's PTEs* (clears PG_RW, sets
	 * PG_COW) while the parent may be running on another CPU, and the
	 * refcount bump it pairs with must be atomic.  Both happen under the
	 * pmap lock, so a concurrent fault on the parent either sees the page
	 * still writable (and does nothing) or sees PG_COW (and copies).
	 * 这段循环**修改父进程的 PTE**（清 PG_RW、置 PG_COW），而父进程可能正在
	 * 另一个 CPU 上跑；与之配对的引用计数自增也必须是原子的。两者都在 pmap
	 * 锁内完成，因此父进程的并发缺页要么看到页仍可写（什么都不做），要么看到
	 * PG_COW（去复制）。
	 */
	pmap_lock_enter();
	dstpd = user_pd_create();
	spd = map_page(SCRATCH_PD, srcpd);
	dpd = map_page(SCRATCH2_PD, dstpd);
	for (i = 0; i < USER_PDE_LIMIT; i++) {
		unsigned *spt, *dpt;
		unsigned dptpa;

		if ((spd[i] & PG_V) == 0)
			continue;
		dptpa = page_alloc();
		spt = map_page(SCRATCH_PT, spd[i] & PG_FRAME);
		dpt = map_page(SCRATCH2_PT, dptpa);
		for (j = 0; j < PAGE_SIZE / 4; j++)
			dpt[j] = 0;
		for (j = 0; j < PAGE_SIZE / 4; j++) {
			unsigned pa;

			if ((spt[j] & PG_V) == 0)
				continue;
			pa = spt[j] & PG_FRAME;
			if (spt[j] & PG_RW) {
				spt[j] &= ~PG_RW;
				spt[j] |= PG_COW;
			}
			dpt[j] = spt[j];
			page_ref_inc(pa);
			cow_shared++;
		}
		dpd[i] = dptpa | (spd[i] & 0xfff);
	}
	pmap_lock_exit();
	return (dstpd);
}

/*
 * Demand-zero heap page: a not-present access below the current brk gets a
 * fresh zero page mapped read/write.  Anything outside [heap_start, brk)
 * is still an invalid access and becomes SIGSEGV.
 * 按需零页：访问当前 brk 以下但尚未映射的地址时，分配并映射一个零页；
 * 堆范围之外的访问仍是非法访问，最终投递 SIGSEGV。
 */
/*
 * Is this an address demand_page() may zero-fill?  Split out so callers can
 * ask the question before touching anything.
 * 这个地址是否属于 demand_page() 可以零填的范围？单独抽出来，方便调用方在动手
 * 之前先判断。
 */
static int
demand_zero_addr(unsigned va)
{
	unsigned page = va & ~(PAGE_SIZE - 1);

	if (cur == 0)
		return (0);
	if (page >= USER_HEAP_START && page < cur->uk_brk_mapped)
		return (1);		/* heap */
	if (page >= USER_STACK_TOP - USER_STACK_SIZE && page < USER_STACK_TOP)
		return (1);		/* main 2 MB stack (S411) */
	if (page >= UTHREAD_STACK_BASE &&
	    page < UTHREAD_STACK_BASE + UTHREAD_STACKS * UTHREAD_STACK_SIZE)
		return (1);		/* per-thread 2 MB stack (S411) */
	return (0);
}

/* 中文：按需零页缺页处理：堆或栈范围内的未映射访问分配一个零页映射并激活地址空间，范围外返回 0 */
/* EN: Handle demand-zero faults: map a fresh zeroed page for unmapped heap/stack accesses and activate the address space, returning 0 outside those ranges */
static int
demand_page(unsigned va)
{
	unsigned page = va & ~(PAGE_SIZE - 1);
	unsigned pa;

	if (!demand_zero_addr(va))
		return (0);
	pa = page_alloc();
	zero_page(pa);
	if (!user_map_if_absent(cur->uk_pd, page, pa,
	    PROT_READ | PROT_WRITE)) {
		page_free(pa);		/* S431: lost a race, drop our copy */
	}
	hal_address_space_activate(cur->uk_pd);
	return (1);
}

/*
 * Write fault on a COW page: if we are the last user just make it
 * writable, otherwise allocate and copy.  Returns 1 when handled.
 *
 * S431: read the COW PTE, take ownership and install the result as one pmap
 * critical section.  Two threads of the same process faulting on one shared
 * page used to be serialized by the BKL; the pmap lock keeps that ordering.
 * The loser sees a PTE that is already private, and reports "not handled" -
 * unchanged from before, because this port never shoots down another CPU's
 * TLB entry and claiming success could retry a stale read-only mapping
 * forever.
 * 把"读 COW PTE、取得所有权、写回结果"合成一段 pmap 临界区。后到者看到 PTE
 * 已经私有，仍按"未处理"返回——本端口不给别的核冲刷 TLB，报成功可能让过期的
 * 只读映射无限重试。
 */
static int
cow_fault(unsigned va)
{
	unsigned *pt;
	unsigned pti, pa, npa;
	char *s, *d;

	pmap_lock_enter();
	pti = user_pte_ptr(cur->uk_pd, va & ~(PAGE_SIZE - 1), &pt);
	if (pt == 0) {
		pmap_lock_exit();
		return (0);
	}
	if ((pt[pti] & PG_V) != 0 && (pt[pti] & PG_COW) == 0) {
		/*
		 * Present and not COW: either another thread of this process
		 * already fixed it, or this is a write to a read-only page.
		 * Keep the original verdict ("not handled"); claiming success
		 * would retry the instruction, and this port never shoots down
		 * another CPU's TLB entry (ipi_tlb stays 0), so a stale
		 * read-only entry would fault forever.
		 * 已 present 且不是 COW：要么别的线程已修好，要么这是写只读页。
		 * 维持原判"未处理"：报成功会重试指令，而本端口不给别的核冲刷 TLB
		 * （ipi_tlb 恒为 0），过期的只读表项会让它一直缺页。
		 */
		pmap_lock_exit();
		return (0);
	}
	if ((pt[pti] & PG_V) == 0) {
		pmap_lock_exit();
		return (0);
	}
	pa = pt[pti] & PG_FRAME;
	cow_faults++;
	if (page_ref_get(pa) <= 1) {
		/* sole owner: keep the page, drop the COW marker */
		pt[pti] = (pt[pti] & ~PG_COW) | PG_RW;
	} else {
		npa = page_alloc();
		s = map_page(SCRATCH_PAGE, pa);
		d = map_page(SCRATCH2_PAGE, npa);
		bcopy(s, d, PAGE_SIZE);
		page_put(pa);
		pt[pti] = npa | PG_V | PG_RW | PG_u;
		cow_copies++;
	}
	pmap_lock_exit();
	/*
	 * S7.9.5: the entry changed from read-only-COW to writable, or to a
	 * private copy.  A sibling thread of this process may be running this
	 * very page on another CPU with the old translation cached; without a
	 * shootdown it keeps writing through the stale read-only entry, which
	 * either faults forever or - worse - writes into the frame this CPU just
	 * handed to the child.  Reloading CR3 locally only fixes this CPU.
	 * 中文：这一项从"只读-COW"变成可写，或换成了私有副本。本进程的兄弟线程
	 * 可能正在另一个核上跑同一页，TLB 里还是旧翻译；不冲刷它就会一直用过期
	 * 的只读项，要么反复缺页，要么更糟——写进本核刚交给子进程的那张帧。
	 * 只在本核重载 CR3 只修了本核。
	 */
	smp_tlb_shootdown(va & ~(PAGE_SIZE - 1));
	if (hal_address_space_current() != cur->uk_pd)
		hal_address_space_activate(cur->uk_pd);
	return (1);
}

/* 中文：用户态缺页入口：非 present 页交给压缩重填/按需零页/mmap 缺页处理，COW 写故障则独占或复制页，返回是否处理成功 */
/* EN: User page-fault entry: route not-present faults to zcomp/demand-zero/mmap handlers and handle COW write faults by taking ownership or copying, returning whether handled */
static int user_page_fault_locked(unsigned, unsigned);

static unsigned pf_single, pf_multi;	/* S473: fault buckets, see S471 block */
int
user_page_fault(unsigned va, unsigned err)
{
	int r;

	/*
	 * S410: mark the fault path so page_alloc() does not try to reclaim
	 * (compress) pages out from under the handler.  See in_fault.
	 * S410：标记缺页路径，避免 page_alloc() 在处理过程中压缩页面（见 in_fault）。
	 */
	/*
	 * S413: a page fault edits page tables, the zcomp cache and the COW
	 * tables - all still single-writer structures, and page_alloc() reaches
	 * malloc() through pmap_enter() (which only masks interrupts, never
	 * takes an SMP lock).  Take the BKL like a syscall; nesting is counted,
	 * so a fault inside a syscall (ucopyin) is free.  P3 (faults off the
	 * BKL) has to wait until that allocator path is SMP-safe - see §7.3.
	 * S413：缺页要改页表、zcomp 缓存和 COW 表，且 page_alloc() 经 pmap_enter()
	 * 会走到 malloc()（后者只关中断、没有 SMP 锁）。所以和系统调用一样进
	 * BKL；嵌套会计数，系统调用内部缺页不额外加锁。P3（缺页离开 BKL）必须
	 * 等那条分配路径 SMP 安全之后再做，见 §7.3。
	 */
	/*
	 * S473: split the load by whether the faulting process has a sibling
	 * thread.  Single-threaded is the only subset a BKL-free path could
	 * take without first proving cross-CPU PTE invalidation, so the ratio
	 * of these two counters bounds what P3 could ever buy.
	 * 中文：按"缺页进程是否有兄弟线程"分桶。只有单线程这一子集才能在未证明
	 * 跨核 PTE 失效之前做成免 BKL，所以这两个计数的比值就是 P3 的收益上界。
	 */
	if (cur != 0) {
		if (cur->uk_p_nthreads <= 1)
			pf_single++;
		else
			pf_multi++;
	}
	smp_bkl_enter();
	in_fault = 1;
	r = user_page_fault_locked(va, err);
	in_fault = 0;
	smp_bkl_exit();
	return (r);
}

/*
 * S471: fault-type profile, for sizing P3 (page faults off the BKL) instead of
 * guessing which handler dominates.  Counters only - no behaviour change.
 *
 * Why this exists: P3 was attempted twice (§7.3, S430) and both attempts ended
 * in triple faults, because the fault handlers reach page_alloc() -> pmap_enter()
 * -> malloc(), which is only "interrupts masked", not SMP-safe.  Before touching
 * the locking again we need to know what the faults actually are: a COW fault
 * needs the COW table and a copy, a zero-fill needs a page from the allocator,
 * a zcomp refault needs the decompressor - they have very different prerequisites.
 *
 * 中文：缺页类型画像，用来给 P3（缺页离开 BKL）定量，而不是靠猜。只加计数、不改行为。
 * P3 在 §7.3/S430 试过两次都以 triple fault 收场，因为处理路径经 page_alloc() →
 * pmap_enter() → malloc()，而那条分配路径只关中断、不是 SMP 安全的。再动锁之前要
 * 先知道缺页到底是什么：COW 要 COW 表与一次拷贝，零页填充要向分配器要页，
 * zcomp 重缺页要解压器——三者前置条件完全不同。
 */
static unsigned pf_notuser, pf_present_ro, pf_zcomp, pf_demand, pf_mmap, pf_cow;
/*
 * S473: how much of the fault load could even be *considered* for a BKL-free
 * path.  A fault taken by a single-threaded process cannot race with another
 * CPU in the same address space (only one CPU can be in that pd at a time), so
 * it is the only subset that could be made safe without solving cross-CPU PTE
 * invalidation first.  A multi-threaded process needs the full shootdown
 * audit.  Splitting the counts here turns "is P3 worth it" into a number.
 * 中文：S473——把缺页按"单线程进程 / 多线程进程"分桶。单线程进程的缺页不可能与
 * 另一个核在同一地址空间竞争（同一 pd 同时只可能有一个核在跑），这是唯一
 * 不需要先解决跨核 PTE 失效就能做安全子集的部分；多线程进程则必须等完整的
 * shootdown 审计。分桶之后"P3 值不值得做"就是一个数字问题。
 */

void
cow_print(void)
{

	printf("cow: shared %d faults %d copies %d\n",
	    cow_shared, cow_faults, cow_copies);
	printf("pf: notuser %u present_ro %u zcomp %u demand %u mmap %u cow %u "
	    "single %u multi %u\n",
	    pf_notuser, pf_present_ro, pf_zcomp, pf_demand, pf_mmap, pf_cow,
	    pf_single, pf_multi);
}

static int
user_page_fault_locked(unsigned va, unsigned err)
{

	if (cur == 0)
		return (0);
	if ((err & 4) == 0) {		/* not a user access */
		pf_notuser++;
		return (0);
	}
	if ((err & 1) == 0) {		/* not present: compressed/heap/stack/mmap */
		if (zcomp_refault(va)) {
			pf_zcomp++;
			return (1);
		}
		if (demand_page(va)) {
			pf_demand++;
			return (1);
		}
		if (mmap_fault(va & ~(PAGE_SIZE - 1))) {
			pf_mmap++;
			return (1);
		}
		return (0);
	}
	if ((err & 7) != 7) {		/* present + write + user */
		pf_present_ro++;
		return (0);
	}
	pf_cow++;
	return (cow_fault(va));
}

/* S471: cow_print() now also reports the fault-type profile (moved up next to
 * the counters it prints, so the two cannot drift apart). */

/* 中文：为进程 p 生成用户态内核执行载体线程（主线程），初始化线程与线程链表指针 */
/* EN: Spawn the main user-mode kernel thread for process p and initialize its thread list pointers */
static struct kthread *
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

/* 中文：分配一个空闲进程槽并初始化：设置 cwd、mmap 基址及 0/1/2 三个控制台 fd，返回进程指针或 0 */
/* EN: Allocate and init a free process slot: set cwd, mmap base and console fds 0/1/2, returning its pointer or 0 */
/*
 * S411: derive the user heap and mmap windows from the boot memory plan.
 *
 * heap   = [USER_HEAP_START, USER_HEAP_START + addressable/2)
 * mmap   = [heap_end, heap_end + addressable/8)
 * stacks = [UTHREAD_STACK_BASE, +32 MB) and the main 2 MB stack at the top
 *
 * All three are address-space caps; pages are demand-paged.  The clamp
 * below UTHREAD_STACK_BASE keeps a 24 GB policy from producing a 12 GB
 * heap that this 32-bit port could never map.
 * S411：由内存规划推导用户堆与 mmap 窗口，全部是地址空间上限，页按需分配。
 */
static void
user_layout_init(void)
{
	unsigned base_kb, heap_bytes, mmap_bytes, max_heap;

	base_kb = mem_plan.addressable_kb;
	heap_bytes = (base_kb / 2u) * 1024u;
	mmap_bytes = (base_kb / 8u) * 1024u;
	max_heap = UTHREAD_STACK_BASE - USER_HEAP_START - 0x100000u;
	if (heap_bytes > max_heap)
		heap_bytes = max_heap;
	user_heap_max = USER_HEAP_START + heap_bytes;
	mmap_base = (user_heap_max + PAGE_SIZE - 1) & ~(PAGE_SIZE - 1);
	if (mmap_base >= UTHREAD_STACK_BASE)
		mmap_bytes = 0;
	else if (mmap_bytes > UTHREAD_STACK_BASE - mmap_base)
		mmap_bytes = UTHREAD_STACK_BASE - mmap_base;
	mmap_limit = mmap_base + mmap_bytes;
	printf("usermode: user VA heap %x-%x (%d MB), mmap %x-%x (%d MB)\n",
	    USER_HEAP_START, user_heap_max, (int)(heap_bytes >> 20),
	    mmap_base, mmap_limit, (int)(mmap_bytes >> 20));
}

/* 中文：进程表初始化：清零静态进程表（保留此入口以便引导顺序不变） */
/* EN: Process table init: zero the static table (kept as an entry point so the boot order is unchanged). */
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
	procs = (struct process *)kern_table_alloc((unsigned)PROC_TABLE_VA,
	    (unsigned)NPROC * (unsigned)sizeof(struct process));
	printf("usermode: %d proc slots at %x (%d KB)\n", NPROC,
	    PROC_TABLE_VA, (NPROC * sizeof(struct process)) / 1024);
	/*
	 * S454/S463: the per-slot shard locks.  Allocated here (not .bss) so
	 * the image and atdevbase stay small; see FD_SLOT_VA above.
	 */
	fd_slot_locks = (struct qspinlock *)kern_table_alloc(
	    (unsigned)FD_SLOT_VA,
	    (unsigned)NPROC * FD_SLOT_LANES * (unsigned)sizeof(struct qspinlock));
	{
		int i, s;

		for (i = 0; i < NPROC; i++)
			for (s = 0; s < FD_SLOT_LANES; s++)
				qspin_init(&fd_slot_locks[i * FD_SLOT_LANES + s]);
	}
	printf("usermode: fd slot locks at %x (%d KB)\n", FD_SLOT_VA,
	    (NPROC * FD_SLOT_LANES * (int)sizeof(struct qspinlock)) / 1024);
}

static struct process *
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
			procs[i].uk_p_cwd[0] = '/';
			procs[i].uk_p_cwd[1] = 0;
			procs[i].uk_p_mmap_base = mmap_base;
			for (fd = 0; fd < 3; fd++) {
				procs[i].uk_fds[fd].used = 1;
				procs[i].uk_fds[fd].type = FD_CONSOLE;
				procs[i].uk_fds[fd].rw = (fd == 0) ? 1 : 2;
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
/* EN: Record the executable basename of a path into p_comm for /dev/ps; the kernel does not keep argv */
static void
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
static struct process *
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
static int
proc_children(int pid)
{
	int i, n = 0;

	for (i = 0; i < NPROC; i++)
		if (procs[i].uk_state != P_FREE && procs[i].uk_ppid == pid)
			n++;
	return (n);
}

/*
 * S413: per-CPU scheduler bring-up for an AP.
 *
 * The AP owns an "idle" carrier TCB that lives outside the TCB pool, so the
 * scan below can never hand it to another CPU.  Its kernel stack is the
 * stack the AP booted on, which is also what its TSS esp0 points at until
 * the first real thread is dispatched.
 * S413：为 AP 建立每核调度状态。AP 拥有一个池外的 idle 载体 TCB，下面的扫描
 * 永远不会把它交给别的核；它的内核栈就是 AP 启动时用的那段，在被第一次真正
 * 调度前，TSS 的 esp0 也指向这里。
 */
void
sched_percpu_init(int id, unsigned stack_top)
{
	struct kthread *t;

	if (id <= 0 || id >= MAXCPU)
		return;
	t = &per_cpu_idle[id];
	bzero(t, sizeof(*t));
	t->t_runq_cpu = -1;		/* S428: carriers are never queued */
	t->t_state = KT_RUNNING;	/* it *is* this CPU's current TCB */
	t->t_tid = -1;
	t->t_name = "idle";
	t->t_used = 1;			/* valid carrier, but not pooled */
	t->t_proc = 0;
	t->t_stack_top = stack_top & ~15u;
	t->t_oncpu = -1;
	t->t_base_ipl = 0;
	t->t_preemptable = 1;
	sched_cpu[id].sc_idle = t;
	sched_cpu[id].sc_cur = 0;
	sched_cpu[id].sc_curthread = t;
	sched_cpu[id].sc_cur_pd = 0;
	sched_cpu[id].sc_need_resched = 0;
	sched_cpu[id].sc_switches = 0;
	/* S428: this CPU's run queue starts empty */
	sched_cpu[id].sc_rqhead = 0;
	sched_cpu[id].sc_rqtail = 0;
	sched_cpu[id].sc_nrun = 0;
	spin_init(&sched_cpu[id].sc_rqlock);
	sched_cpu[id].sc_online = 1;
	hal_kernel_stack_set(t->t_stack_top);
}

/* EN: AP entry into the shared scheduler loop (never returns). */
void
ap_sched(void)
{

	sched_cpu[cpu_id()].sc_online = 1;
	proc_sched();
}

/*
 * Pick the next runnable process and return to user mode.
 * Never returns.
 */
/* 中文：进程调度器：循环运行内核线程与可运行用户线程（先投递信号再 resume_user），无任务时停机；永不返回 */

/*
 * S456: is this TCB pointer one of ours?  Mirrors the range checks the
 * scheduler and the heartbeat already do, collected in one place so the
 * assertion below cannot drift from them.
 * 中文：这个 TCB 指针是否合法？把调度器与心跳里已有的范围检查收到一处，
 * 使下面的断言不会与它们漂移。
 */
static int
tcb_in_range(struct kthread *t)
{

	if (t >= kthreads && t < kthreads + nkthread)
		return (1);
	if (t >= per_cpu_idle && t < per_cpu_idle + MAXCPU)
		return (1);
	return (0);
}

/* EN: Process scheduler: loop running kernel threads and runnable user threads (deliver signals then resume_user), halting when idle; never returns */
static void
proc_sched(void)
{
	struct process *me = cur;
	struct kthread *mt;
	int cid = cpu_id();

	/*
	 * S417: keep the "thread that called the scheduler" in a per-CPU
	 * global, NOT in a stack local.  The TRAP 12 at the end of this loop
	 * (mt suddenly reading as a page directory, 0x6c6000, while `me` in
	 * the adjacent slot stayed valid) was a stack-local `mt` being
	 * overwritten somewhere in the deep signal/exit call chain: resume_user()
	 * leaves this frame via iret and a later syscall re-enters the kernel on
	 * a different stack, so the value has to survive outside the frame.
	 * Any probe added inside this function changed the frame layout and
	 * hid the bug - a sure sign of a stack-slot clobber.  A per-CPU slot
	 * is immune to that and is the natural home for scheduler state.
	 */
	if (cid < 0 || cid >= MAXCPU) {
		printf("smp: impossible cpu id %d\n", cid);
		return;
	}
	/*
	 * S434: the BSP has to be online in the scheduler's own view too.
	 *
	 * sched_percpu_init() refuses id 0 (it would have to invent an idle
	 * carrier and a kernel stack for the CPU that is already running), so
	 * sched_cpu[0].sc_online stayed 0 for the whole life of the machine.
	 * Every "is this CPU usable" test therefore excluded cpu0: work
	 * stealing never looked at the BSP's queue, sched_rq_sweep() refused
	 * to move a TCB owned by cpu0 back home, and - worse - sched_rq_put()
	 * treats an offline target by re-queueing locally, so a TCB owned by
	 * cpu0 landed on the *other* CPU's queue, where nobody may pick it
	 * (owned_by_other) and cpu0 never looks.  The baseline never noticed
	 * because everything ran on cpu0 and the redirect happened to be a
	 * no-op; with threads placed on APs it turned into "cpu1 queued tid 1
	 * owned by cpu0" in every run.
	 * S434：BSP 自己也要在调度器眼里"在线"。sched_percpu_init() 拒绝 id 0
	 * （它没法给正在运行的 BSP 编一个 idle 载体和内核栈），于是
	 * sched_cpu[0].sc_online 终身是 0：窃取从不看 BSP 的队列、sweep 不肯把
	 * 属主为 cpu0 的 TCB 搬回家，而 sched_rq_put() 见到"目标核离线"就改排
	 * 本地——属主是 cpu0 的 TCB 于是排到别的核的队列上，别人按属主规则跳过
	 * 它，cpu0 自己又不会去看。基线全在 cpu0 上跑，这个改排恰好是空操作，
	 * 所以一直没暴露。
	 */
	/*
	 * S436: the BSP is a real scheduling target whether or not balancing
	 * is on.  Leaving sc_online[0] == 0 made sched_rq_put() redirect every
	 * enqueue aimed at cpu0 to the *caller's* CPU while t_oncpu still said
	 * cpu0 - a TCB queued on cpu5 but owned by cpu0, invisible to both
	 * (cpu5 skips an owned TCB, cpu0 is "offline").  The 200-round
	 * default-path soak stopped exactly there:
	 * `tid 3 user state 1 oncpu 0 rq 5`, cpu5 parked with nrun 1.
	 * Placement stays behind smp_bal; APs are kept from stealing the
	 * BSP's queue by sched_rq_steal() while smp_bal is off, so the
	 * validated single-dispatch path keeps its distribution.
	 * 中文：无论是否打开负载均衡，BSP 都是真实的调度目标。让
	 * sc_online[0] 恒为 0 会使 sched_rq_put() 把目标 cpu0 的入队改排到
	 * 调用者所在核，而 t_oncpu 仍写着 cpu0——TCB 排在 cpu5、属主是 cpu0，
	 * 两边都不认（cpu5 跳过有主 TCB，cpu0 又"离线"）。200 轮默认路径
	 * soak 正是停在这里：`tid 3 state 1 oncpu 0 rq 5`，cpu5 parked 且
	 * nrun 1。投放仍然只在 smp_bal 后；smp_bal 关闭时 sched_rq_steal()
	 * 禁止 AP 偷 BSP 的队列，保持已验证的单核派发分布。
	 */
	sched_cpu[cid].sc_online = 1;
	mt = cur_thread;
	ps_mt[cid] = mt;
	/*
	 * S414: defence in depth.  sc_curthread must be 0, an AP idle
	 * carrier (per_cpu_idle[]) or a TCB from the pool; a value like a
	 * page-directory address means this CPU's scheduler state was
	 * overwritten (the S413 TRAP 12 was exactly that: mt became
	 * 0x6c6000, a page-directory pointer).  Drop it and keep scheduling
	 * instead of faulting on a wild pointer.
	 */
	if (mt != 0 &&
	    (mt < kthreads || mt >= kthreads + nkthread) &&
	    (mt < per_cpu_idle || mt >= per_cpu_idle + MAXCPU)) {
		printf("smp: cpu%d bad cur_thread %p (cur %p), resetting\n",
		    cid, mt, cur);
		mt = 0;
		ps_mt[cid] = 0;
		cur_thread = 0;
	}

	for (;;) {
		unsigned pd_to_load;

		/*
		 * S417: re-read the caller TCB from the per-CPU slot at the
		 * top of every iteration.  `mt` is a stack local and can be
		 * clobbered by the deep call chain below (that was the TRAP 12);
		 * the per-CPU copy is not on this stack.
		 */
		mt = ps_mt[cid];
		/*
		 * S456: catch a wild pointer where it is used, before it is
		 * dereferenced.  S455's TRAP 12 was `mov (%edi)' with edi equal
		 * to a user stack address - i.e. ps_mt[] (or a copy) had been
		 * overwritten.  Printing here names the CPU and the slot while
		 * the machine can still print.
		 * 中文：在**使用点**抓野指针，而不是解引用之后。S455 的 TRAP 12
		 * 是 `mov (%edi)' 而 edi 等于用户栈地址，即 ps_mt[]（或副本）被
		 * 覆盖。在这里打印能给出核号与槽内容，且机器还能打印。
		 */
		if (mt != 0 && !tcb_in_range(mt)) {
			printf("sched: BAD ps_mt cpu%d=%p where %d caller %p\n",
			    cid, (void *)mt, sched_where[cid],
			    __builtin_return_address(0));
			printf("sched: procs %p..%p threads %p..%p idle %p..%p\n",
			    (void *)procs, (void *)(procs + NPROC),
			    (void *)kthreads, (void *)(kthreads + nkthread),
			    (void *)per_cpu_idle,
			    (void *)(per_cpu_idle + MAXCPU));
			for (;;)
				cpu_halt();
		}
		SCHED_WHERE(3);		/* S438: in the scheduler loop */

		/*
		 * S413: the caller's kernel epoch ends here, on every path -
		 * including the "nothing to run, go idle" one.  Dropping the
		 * BKL only just before resume_user() was not enough: a CPU
		 * that parks in hlt with the lock still held blocks every
		 * other CPU in smp_bkl_enter(), which is exactly how the first
		 * SMP run deadlocked (BSP waiting in wait4, AP spinning on the
		 * BKL with the `ls` child it had just dispatched).
		 * S413：调用者的内核临界区在这里结束，所有路径都一样——包括“没活干
		 * 就去 idle”。只在 resume_user 之前放锁不够：持锁停在 hlt 的核会
		 * 把其它核全卡在 smp_bkl_enter 里，这正是第一版 SMP 的死锁
		 * （BSP 在 wait4 里等，AP 拿着刚派发的 ls 子进程在 BKL 上自旋）。
		 */
		/*
		 * S441a: the caller's "kernel entry" ends at exactly the same
		 * point the BKL epoch does, and for the same reason - from here
		 * on this CPU is no longer executing that thread's kernel code,
		 * it is choosing the next one.  Clearing the mark here is what
		 * makes the kernel-concurrency counter leak-proof: every
		 * blocking syscall ends up in this loop, and none of them ever
		 * returns to the decrement on the syscall exit path.
		 * 中文：调用者的"内核进入"和 BKL 临界区在同一点结束，理由也一样——从此
		 * 这颗核不再执行那个线程的内核代码，而是在挑下一个线程。在这里清标记
		 * 正是内核并发计数不会泄漏的原因：每个阻塞型系统调用都会走到这个循环，
		 * 而它们没有一个会返回到系统调用出口的减计数上。
		 */
		kern_leave();
		smp_bkl_drop();
		/*
		 * S424: drop the ownership of the TCB this CPU left last time
		 * round, so it can migrate to an idle CPU.
		 */
		sched_release_prev();
		/*
		 * S413: publish TCB slots whose owner threads have already left
		 * their stacks (see kthread_reap).  `mt` is the stack this CPU
		 * is on, so its own slot is never recycled under its feet.
		 */
		kthread_reap(mt);
		/*
		 * S21: kernel threads (softirq, page reclaim, IRP workers)
		 * get their own execution carrier first.
		 *
		 * S429: only the BSP does this *before* user dispatch.  An AP
		 * reaches this point with the previous thread's CR3 still
		 * loaded, and a kernel thread that touches a user buffer would
		 * then run in the wrong address space.  APs poll from the idle
		 * path below instead, where CR3 is IdlePTD - the same context
		 * the BSP has always used for them.
		 */
		if (cid == 0)
			kthread_run();
		/*
		 * S25: the scheduler walks threads, not processes.  Each
		 * user thread names its address-space container through
		 * t_proc; run state still lives on the process for now.
		 */
		/*
		 * S424: ONE selection policy for the whole scheduler.  This
		 * loop used to dispatch the first claimable KT_RUNNABLE slot in
		 * table order - i.e. "lowest TCB index wins" - while
		 * sched_tick() used fair_pick_next() (effective priority,
		 * then estcpu, then SMT affinity).  So a CPU-bound thread in
		 * a low slot took the CPU at every voluntary switch point
		 * (block/exit/syscall) and the priority decision only ever
		 * applied on timer ticks.  fair_pick_next() already filters
		 * with tcb_runnable(), which carries the same process-state
		 * rules this loop used to duplicate.
		 *
		 * S413: with AP user dispatch switched off, an AP keeps its
		 * LAPIC/IPI path alive but never runs user threads; `smpuser`
		 * toggles this at runtime.
		 */
		if (cid == 0 || smp_user_dispatch) {
			struct kthread *t = fair_pick_next(mt);
			struct process *p;
			struct sysregs *regs;
			int main_thread;

			/*
			 * S437: fair_pick_next() claimed the TCB and set
			 * KT_RUNNING under the queue lock, so it is already
			 * ours and already off every queue.  Claiming again
			 * here would open exactly the window this closes.
			 * 中文：fair_pick_next() 已在队列锁内 claim 并置
			 * KT_RUNNING，TCB 已经属于本核、且已离开所有队列；这里再 claim
			 * 一次只会重新打开那道窗口。
			 */
			if (t != 0) {
				p = t->t_proc;
				main_thread = (t->t_tid == p->uk_pid);
				regs = main_thread ? &p->uk_regs : &t->t_regs;
				cur = p;
				cur_thread = t;
				cpus[cid].ci_curthread = t;
				t->t_want_cpu = cid;	/* S424: affinity hint */
				/*
				 * S424: a dispatched thread starts a fresh
				 * quantum.  sched_on_tick() only increments
				 * t_ticks and the preemption test is
				 * "t_ticks >= t_quantum", so without this
				 * reset a thread that once exhausted its
				 * quantum stayed "expired" forever and every
				 * tick switched it out - disabling
				 * QUANTUM_IO/QUANTUM_CPU and turning the
				 * scheduler into a fixed 1-tick round robin.
				 */
				t->t_ticks = 0;
				/* KLT: pass 0 to resume_user when staying in
				 * the same address space (it then keeps CR3). */
				pd_to_load = switch_pd_for(p);
				hal_kernel_stack_set(t->t_stack_top);
				sig_deliver(p, regs);
				if (KT_IS_ONCPU(t->t_state)) {
					/* Leaving kernel cooperation: the BKL
					 * must not travel into user mode. */
					if (kstack_overflowed(t))
						printf("smp: STACK OVERFLOW tid %d cpu %d\n",
						    t->t_tid, cid);
					smp_bkl_drop();
					sched_cpu[cid].sc_switches++;
					idle_reported = 0;	/* dispatched */
					idle_tick_start = 0;
					idle_dumped = 0;
					/*
					 * S428: this CPU is leaving the caller
					 * (mt).  It is KT_RUNNING, so it has to be
					 * on somebody's run queue before we switch
					 * away - otherwise it would only come back
					 * through the repair sweep.
					 */
					if (mt != t)
						sched_leave(mt, cid);
					/* S424: release mt on the next entry */
					sched_cpu[cid].sc_prev = mt;
					sched_cpu[cid].sc_parked = 0;
					resume_user(pd_to_load, regs);
				}
				kthread_release_cpu(t);	/* sig_deliver killed it */
			}
		}
		if (me != 0 && mt != 0 && KT_IS_ONCPU(mt->t_state) &&
		    me->uk_state != P_ZOMBIE && me->uk_state != P_EXITING) {
			/*
			 * S438: resume the caller with ITS OWN saved context.
			 *
			 * This branch is "nothing else to run, put the caller
			 * back".  It used to pass &me->uk_regs unconditionally -
			 * the *process's* register block, which only belongs to
			 * the main thread.  For a secondary thread (pthmain's
			 * workers) that is the wrong user context: the worker
			 * came here through thread_yield() (a contended stdio
			 * lock), and got resumed at the main thread's eip/esp
			 * instead of its own.  Both workers then ran on one
			 * stack and the next return went to address 0:
			 *   user fault: pid 2 tid 1033 sig 11 eip 0 va 0
			 *     (cpu 3 state 4 oncpu 3 rq -1)
			 * Only reachable with real parallelism (smpbal on) and
			 * only when the yielding thread has nothing else to run
			 * - the main thread was already a zombie, so the workers
			 * were the whole run queue.
			 * 中文：用*它自己的*保存上下文恢复调用者。这个分支是"没别人可跑，
			 * 把调用者放回去"。原来无条件传 &me->uk_regs——那是*进程*的寄存器
			 * 块，只属于主线程。对次级线程（pthmain 的两个 worker）来说那是
			 * 别人的用户上下文：worker 经 thread_yield（stdio 锁争抢）进来，
			 * 却被按主线程的 eip/esp 恢复，两个 worker 因此跑在同一张用户栈上，
			 * 下一次 ret 就跳到地址 0：
			 *   user fault: pid 2 tid 1033 sig 11 eip 0 va 0
			 *     (cpu 3 state 4 oncpu 3 rq -1)
			 * 该路径只在真并行（smpbal 开）且让出者无别人可跑时出现——主线程
			 * 已是僵尸，可运行队列里只有这两个 worker。
			 */
			struct sysregs *mregs;

			mregs = (mt->t_tid == me->uk_pid) ?
			    &me->uk_regs : &mt->t_regs;
			cur = me;
			cur_thread = mt;
			cpus[cid].ci_curthread = mt;
			pd_to_load = switch_pd_for(me);
			hal_kernel_stack_set(mt->t_stack_top);
			sig_deliver(me, mregs);
			smp_bkl_drop();
			sched_cpu[cid].sc_switches++;
			sched_cpu[cid].sc_prev = mt;	/* S424 */
			sched_cpu[cid].sc_parked = 0;
			resume_user(pd_to_load, mregs);
		}
		/* nothing runnable: let deferred work drain, then halt */
		kthread_run();
		if (kthread_runnable())
			continue;
		/*
		 * S413: with SMP on, an idle CPU must stay in the loop: a
		 * woken thread can be claimed here at any time, and the BSP
		 * itself may have work again.  Interrupts are enabled before
		 * hlt so the next tick/IPI brings us back.
		 * S413：开 SMP 后空闲核要留在循环里——随时可能有被唤醒的线程归它领，
		 * BSP 自己也可能又有活。hlt 前开中断，下一个 tick/IPI 会把它叫回来。
		 */
		if (smp_enabled) {
			/*
			 * S425: park on the kernel directory.  An idle CPU has
			 * no user thread, and leaving a process PD in CR3 both
			 * keeps that address space un-freeable (proc_exit()'s
			 * quiesce waits for exactly this) and leaves its page
			 * tables hot for nothing.  Everyone coming back through
			 * switch_pd_for() compares against the live CR3, so the
			 * reload happens automatically.
			 */
			if (hal_address_space_current() != (unsigned)IdlePTD) {
				hal_address_space_activate((unsigned)IdlePTD);
				cur_pd = (unsigned)IdlePTD;
			}
			/*
			 * S424: mark the CPU as parked on the kernel directory.
			 * proc_exit()'s address-space quiesce uses this: a
			 * parked CPU has already loaded IdlePTD, so it is off
			 * every user address space even though t_oncpu still
			 * names it.
			 *
			 * Do NOT release the TCB ownership here.  The slot's
			 * publication is keyed off t_oncpu (kthread_user_free
			 * defers only while an owner exists), and this CPU is
			 * still executing the idle loop on that very 16 KB
			 * stack: publishing it would let another CPU's
			 * kstack_alloc() bzero the stack underneath us, which
			 * showed up as a garbage iret frame inside resume_user
			 * (kernel TRAP 9, esp=0 ss=0, "system halted").
			 */
			sched_cpu[cid].sc_parked = 1;	/* S424 */
			/*
			 * S434: symmetric half of the enqueue-side wake.  The
			 * enqueuer links the TCB and then reads sc_parked; an
			 * enqueue landing between our "nothing to run" decision
			 * and the store above sees 0, sends no IPI, and we halt
			 * with takeable work on our own queue.  Re-check after
			 * publishing: if something is there, stay awake and let
			 * the top of the loop pick it up.
			 */
			if (sched_local_work(cid)) {
				sched_cpu[cid].sc_parked = 0;
				continue;
			}
			/*
			 * S413: one summary per busy->idle transition so the
			 * multi-core work is visible: the per-CPU switch
			 * counts only differ if user threads really ran on
			 * more than one CPU.
			 */
			if (!idle_reported) {
				idle_reported = 1;
				if (cid == 0)
					smp_print();
			}
			/*
			 * PROBE (temporary): this CPU is about to sleep because it
			 * found nothing to run.  If some thread is nonetheless
			 * KT_RUNNABLE while sitting on no run queue, it is invisible
			 * every CPU and the work it belongs to hangs forever with
			 * the machine looking perfectly healthy.  Say so.
			 * 探针：本核因为找不到可运行者而准备睡眠。此时若仍有 TCB 处于
			 * KT_RUNNABLE 却不在任何队列上，它对所有核都是隐身的，它所属的工作
			 * 会永久挂起，而整机看起来毫无异常。这里把它打出来。
			 */
			if ((++idle_checks & 1023) == 0)
				kthread_report_invisible();
			/*
			 * PROBE (temporary): nothing to run for two seconds while a
			 * process exists means someone is never coming back.  Dump
			 * every TCB once so the stuck one can be named (blocked?
			 * queued on a CPU that never picks it? owner of a stack?).
			 * 探针：还有进程存在却连续两秒无事可做，说明有谁再也回不来。
			 * 打一次全量 TCB，指出卡住的到底是哪个（阻塞？排在没人取的
			 * 队列上？还占着栈？）。
			 */
			if (idle_tick_start == 0)
				idle_tick_start = clock_get_ticks();
			/*
			 * S438: only while `schedtrace` is on.  An idle machine
			 * with a shell waiting at the prompt is *normal*, not a
			 * wedge, and the dump is long enough to land in the
			 * middle of the prompt line - which is exactly what made
			 * qdrive report "no prompt" on a perfectly healthy box
			 * (the log showed `pthmai# kthread dump (idle >2s)`).
			 * The operator turns the trace on when chasing a hang
			 * and gets the dump then; the hard `[no runnable
			 * process]` dump below still fires unconditionally.
			 * 中文：只在 `schedtrace` 打开时打印。空闲机器上 shell 停在
			 * 提示符等输入是*正常*的，不是卡死；而这份转储长到会落在提示符
			 * 那一行中间——正是它让 qdrive 在完全正常的机器上报
			 * "no prompt"（日志里的 `pthmai# kthread dump (idle >2s)`）。
			 * 排查挂死时打开轨迹才需要它；下面 `[no runnable process]`
			 * 的硬停机转储仍然无条件打印。
			 */
			if (!idle_dumped && sched_trace_on &&
			    (unsigned)(clock_get_ticks() - idle_tick_start) > 200) {
				int pi;

				idle_dumped = 1;
				kthread_dump_all("idle >2s");
				sched_dump_queues();
				/*
				 * S437 probe: the TCB dump only shows live TCBs
				 * (t_used).  A process that has been marked FREE
				 * while its parent still waits in wait4 is
				 * invisible there, so print the process slots too.
				 * 中文：TCB 转储只显示 t_used 的槽。若进程已被置
				 * FREE、父进程却还在 wait4 里等，它在 TCB 转储里完全
				 * 看不见，因此这里把进程槽也打出来。
				 */
				for (pi = 0; pi < NPROC; pi++) {
					struct process *pp = &procs[pi];

					if (pp->uk_state == P_FREE || pp->uk_pid == 0)
						continue;
					printf("  proc %d state %d nthreads %d "
					    "main %d ppid %d wait %d/%d cwd %s\n",
					    pp->uk_pid, pp->uk_state,
					    pp->uk_p_nthreads,
					    pp->uk_p_thread != 0 ?
					    pp->uk_p_thread->t_tid : -1,
					    pp->uk_ppid, pp->uk_wait_pid,
					    pp->uk_wait_status,
					    pp->uk_p_cwd);
				}
			}
			/*
			 * S432: `sti; hlt` used to be inlined here; it is now
			 * hal_cpu_idle() -> cpu_idle() in arch/i386/x86.asm,
			 * because asmble.md allows assembly only under arch/.
			 * The pair must not be split: an interrupt taken
			 * between sti and hlt would be serviced and the CPU
			 * would then sleep through the following tick.
			 * S432：原内联的 `sti; hlt` 改为 hal_cpu_idle()（汇编在
			 * arch/i386/x86.asm）。二者不可拆开，否则中断落在中间时
			 * 处理完会一直睡到再下一个时钟。
			 */
			SCHED_WHERE(6);	/* S438: parked in hlt */
			hal_cpu_idle();
			continue;
		}
		printf("\n[no runnable process]\n");
		/*
		 * S434 probe: this branch kills the machine, so it must say what
		 * the scheduler actually saw - every live TCB with its state,
		 * owner and queue, every queue's real contents, and every
		 * process slot.  Without this the only symptom is "the box
		 * stopped", which is exactly the kind of report that invites
		 * guessing.
		 * 探针：这个分支会停机，所以必须把调度器看到的现场打出来——每个存活
		 * TCB 的状态/属主/队列、每条队列的真实内容、每个进程槽。否则唯一的
		 * 现象就是"整机停了"，而这种报告最容易让人靠猜。
		 */
		kthread_dump_all("no runnable");
		sched_dump_queues();
		{
			int pi;

			for (pi = 0; pi < NPROC; pi++) {
				struct process *pp = &procs[pi];

				if (pp->uk_state == P_FREE || pp->uk_pid == 0)
					continue;
				printf("  proc %d state %d nthreads %d "
				    "main %d cwd %s\n", pp->uk_pid,
				    pp->uk_state, pp->uk_p_nthreads,
				    pp->uk_p_thread != 0 ?
				    pp->uk_p_thread->t_tid : -1, pp->uk_p_cwd);
			}
		}
		/*
		 * Idle report: physical pages still held when the last process
		 * exits.  Fork/exit churn is only visible here - a per-spawn leak
		 * (kstack_alloc used to map a fresh 8 KB stack every time and
		 * never release it) shows up as page_ninuse growing with the
		 * number of forks while next_pa stays put.
		 * 停机报告：最后一个进程退出时仍占用的物理页。fork/exit 抖动只在
		 * 这里可见——每次 spawn 都新分配 8KB 内核栈且从不归还时，
		 * page_ninuse 会随 fork 次数增长而 next_pa 不动。
		 */
		mem_report();
		for (;;)
			hal_cpu_halt();
	}
}

/*
 * os.md mechanism 4, rule 1: the clock interrupt preempts a user thread.
 *
 * The interrupt frame on the shared kernel stack describes the interrupted
 * user context.  We store it in that thread's slot, pick the next runnable
 * thread in round-robin order, load its address space, and rewrite the
 * frame; irq0_entry's iret then returns straight into the new thread.
 * Interrupts are off (interrupt gate) for the whole switch, and we never
 * switch while the interrupted context is in kernel mode: kernel-side
 * deferred work is handled at syscall exit via softirq_dispatch().
 */
unsigned sched_switches;

/*
 * S438 probe: per-CPU "where is this CPU inside the kernel" breadcrumb.
 *
 * The idle dump can say that a CPU holds the BKL and never comes back, but
 * not *which loop* it is sitting in - "spinning for the BKL", "polling the
 * keyboard with the lock released", "parked in hlt" and "inside a syscall"
 * look identical from the outside.  Every suspect loop stamps a small
 * number here, and sched_dump_queues() prints it next to the CPU, so the
 * wedge names itself instead of being inferred from a TCB dump.
 * 编号：0 内核外/未知，1 刚进系统调用（准备取 BKL），2 系统调用体内（持 BKL），
 * 3 调度器循环，4 正在自旋等 BKL，5 控制台等键（已放 BKL），6 停放 hlt，
 * 7 正在恢复用户态。
 */
int	sched_where[MAXCPU];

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

void
sched_heartbeat(void)
{
	static int	hb_prev_holder = -1;
	static unsigned	hb_since;
	static unsigned	hb_last_print;
	unsigned t = clock_get_ticks();
	int i, h;

	h = console_holder();
	if (h != hb_prev_holder) {		/* changed hands: restart the clock */
		hb_prev_holder = h;
		hb_since = t;
		return;
	}
	if (h < 0 || (unsigned)(t - hb_since) < 200)
		return;				/* nobody stuck: stay quiet */
	if (hb_last_print != 0 && (unsigned)(t - hb_last_print) < 100)
		return;
	hb_last_print = t;

	con_raw_puts("\n!!HB t=");
	con_raw_num(t, 10);
	con_raw_puts(" console-held-by-cpu ");
	con_raw_num((unsigned)h, 10);
	con_raw_puts(" for ");
	con_raw_num((unsigned)(t - hb_since), 10);
	con_raw_puts(" ticks, bkl owner ");
	con_raw_num((unsigned)smp_bkl_owner_dbg(), 10);
	for (i = 0; i < MAXCPU; i++) {
		struct kthread *ct;

		if (!sched_cpu[i].sc_online)
			continue;
		/*
		 * A dead CPU's sc_curthread can be a wild pointer, so it is
		 * range-checked exactly like the scheduler's own S414 guard.
		 * 死掉的核 sc_curthread 可能是野指针，像 S414 那样做范围校验。
		 */
		ct = sched_cpu[i].sc_curthread;
		if (ct != 0 && (ct < kthreads || ct >= kthreads + nkthread) &&
		    (ct < per_cpu_idle || ct >= per_cpu_idle + MAXCPU))
			ct = 0;
		con_raw_puts(" |c");
		con_raw_num((unsigned)i, 10);
		con_raw_puts(" w");
		con_raw_num((unsigned)sched_where[i], 10);
		con_raw_puts(" t");
		con_raw_num(ct != 0 ? (unsigned)ct->t_tid : 999u, 10);
		con_raw_puts(" s");
		con_raw_num(ct != 0 ? (unsigned)ct->t_state : 999u, 10);
		con_raw_puts(" p");
		con_raw_num(ct != 0 ? (unsigned)ct->t_preempt_cnt : 999u, 10);
	}
	con_raw_puts("\n");
}

/* Forward declaration: declared with the scheduler switches further down. */

/*
 * S413: runtime switch for AP user-thread dispatch (monitor `smpuser`).
 * Default ON.  smpon brings the APs up (per-CPU TSS, scheduler state, IPI);
 * this switch decides whether they also dispatch user threads.  It used to
 * default off because some workloads still tripped over the coarse kernel
 * locking (see os_smp.md section 7); with it off the system behaves exactly
 * like the single-CPU build, only with the APs parked in hlt.
 * S413：AP 运行用户线程的运行时开关（monitor `smpuser`）。默认开：
 * smpon + 这个开关才让用户线程真正跑在多个核上。关掉后 AP 仍在线（IPI 通路
 * 正常），但只有 BSP 做调度——遇到内核锁粒度不足导致的负载时，这是安全退路。
 *
 * S432: 默认改为 ON。原来的 OFF 是"AP 派发用户线程还会踩内核粗粒度锁"时期的
 * 安全退路；§7.1 的 200 轮 8 核 soak（0 TRAP / 0 user fault / 0 挂死）与 26 套
 * 验收之后，默认路径已经是"AP 一起调度"。`smpuser` 保留为应急开关：敲一次即可
 * 退回 BSP-only，不需要重新编译。
 * S432: default flipped to ON.  OFF was the safe retreat while coarse kernel
 * locking still tripped up AP user dispatch; after the 200-round 8-core soak
 * (0 TRAP / 0 user fault / 0 hang) and the 26 acceptance suites the default
 * path is "APs schedule too".  `smpuser` stays as the emergency switch: one
 * command drops back to BSP-only without a rebuild.
 */
int	smp_user_dispatch = 1;

/*
 * S413: need_resched is per-CPU now (see sched_cpu above).  The clock
 * interrupt still has to ask for a reschedule, but timer.c is a separate
 * translation unit and cannot see the macro, so it calls these.
 */
void
smp_need_resched(void)
{

	need_resched = 1;
}

int
smp_resched_pending(void)
{

	return (need_resched);
}

/* EN: S413: per-CPU context-switch counter (monitor 'smpinfo'). */
unsigned
sched_cpu_switches(int id)
{

	return ((id >= 0 && id < MAXCPU) ? sched_cpu[id].sc_switches : 0);
}

/* S7.9: per-CPU count of ticks taken in user mode (parallelism evidence) */
/* 中文：每核在用户态被打断的 tick 数（真并行的证据） */
unsigned
sched_cpu_userticks(int id)
{

	return ((id >= 0 && id < MAXCPU) ? sched_cpu[id].sc_userticks : 0);
}

/* S463: per-CPU kernel entries - the measure of where the work landed. */
/* 中文：S463：每核内核入口数——"工作量落在哪个核"的度量。 */
unsigned
sched_cpu_syscalls(int id)
{

	return ((id >= 0 && id < MAXCPU) ? sched_cpu[id].sc_syscalls : 0);
}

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

static volatile unsigned	kern_depth[KERN_CPU_MAX];
static volatile int	kern_peak;
static unsigned		kern_nobkl;
static unsigned		kern_entries;
static unsigned		kern_overlap;	/* entries that started while another CPU was in */
static unsigned		kern_t0[KERN_CPU_MAX];	/* S476: tick at kernel entry */
static unsigned		kern_stretch_max, kern_stretch_slow;
static unsigned		kern_level_hist[KERN_CPU_MAX];	/* entries per level */

/*
 * How many *other* CPUs are inside the kernel right now.  Only reads other
 * CPUs' slots.  A read of another CPU's half-updated slot can only make the
 * answer smaller, never larger, so the number is a lower bound - which is the
 * safe direction for evidence of parallelism.
 * 中文：有多少"别的"核正在内核里。只读别人的槽；读到对方正在半更新的值只会
 * 让结果偏小、不会偏大，所以这个数是下界——对"并行证据"来说是安全的方向。
 */
static int
kern_others(int self, int *level)
{
	int i, n = 0;

	for (i = 0; i < KERN_CPU_MAX; i++)
		if (i != self && kern_depth[i] != 0)
			n++;
	if (level != 0)
		*level = n + 1;
	return (n);
}

void
kern_enter(void)
{
	int cid = cpu_id();
	int others, level;

	if (cid < 0 || cid >= KERN_CPU_MAX)
		return;
	if (kern_depth[cid]++ != 0)
		return;			/* nested entry: counted once */
	kern_entries++;
	kern_t0[cid] = clock_get_ticks();	/* S476: start of this kernel stretch */
	others = kern_others(cid, &level);
	if (level >= 1 && level <= KERN_CPU_MAX)
		kern_level_hist[level - 1]++;
	if (others > 0) {
		kern_overlap++;
		if (level > kern_peak)
			kern_peak = level;
	}
}

void
kern_leave(void)
{
	int cid = cpu_id();

	if (cid < 0 || cid >= KERN_CPU_MAX)
		return;
	/*
	 * No "leaving twice" counter: leaving is deliberately idempotent, and
	 * it happens twice on the normal path (syscall exit, then the
	 * scheduler loop).  Counting that as an error would be counting the
	 * design.
	 * 中文：不统计"重复离场"：离场本来就是幂等的，正常路径上本来就会发生两次
	 * （系统调用出口 + 调度循环）。把它算成错误等于把设计当成错误。
	 */
	/*
	 * S476: how long a CPU actually stayed inside the kernel.  This is the
	 * yardstick for kernel preemption: without it, "preemption helps" is an
	 * opinion.  A stretch of N ticks means that for N ticks no other thread
	 * of this process (and, with the BKL, no filesystem call anywhere) could
	 * make progress on this CPU.
	 *
	 * Measured only on the real leave: kern_leave() is idempotent and the
	 * normal path calls it twice (syscall exit, then the scheduler loop), so
	 * gating on kern_depth keeps the second call from turning a stale t0 into
	 * a huge fake stretch.
	 * 中文：记录本核真正在内核里待了多久——这是内核抢占的尺子，没有它就只是"感觉有用"。
	 * 只在实际离场时测量：kern_leave() 是幂等的、正常路径会调两次（系统调用出口 + 调度
	 * 循环），用 kern_depth 做门限，避免第二次把过期的 t0 算成一次巨大片段。
	 */
	if (kern_depth[cid] != 0) {
		unsigned d = clock_get_ticks() - kern_t0[cid];

		if (d > kern_stretch_max)
			kern_stretch_max = d;
		if (d >= 2)
			kern_stretch_slow++;
	}
	kern_depth[cid] = 0;
}

int
kern_concurrent_now(void)
{

	return (kern_others(cpu_id(), 0) + 1);
}

int
kern_concurrent_peak(void)
{

	return (kern_peak);
}

/* S443: append to a plain char line buffer; no state, so SMP-safe. */
static unsigned
hist_putc(char *b, unsigned n, char c)
{

	b[n++] = c;
	return (n);
}

static unsigned
hist_puts(char *b, unsigned n, const char *s)
{

	while (*s != 0)
		b[n++] = *s++;
	return (n);
}

static unsigned
hist_putnum(char *b, unsigned n, unsigned v)
{
	char t[12];
	int k = 0;

	if (v == 0)
		t[k++] = '0';
	while (v != 0) {
		t[k++] = '0' + (v % 10);
		v /= 10;
	}
	while (k > 0)
		b[n++] = t[--k];
	return (n);
}

void
kern_concurrency_print(void)
{
	char line[256];
	unsigned n;
	int i;

	printf("kern: entries %u bkl-free %u now %d peak %d overlap %u\n",
	    kern_entries, kern_nobkl, kern_concurrent_now(), kern_peak,
	    kern_overlap);
	/* S476: longest in-kernel stretch, and how many stretched >= 2 ticks. */
	printf("kern: stretch max %u ticks slow %u\n",
	    kern_stretch_max, kern_stretch_slow);
	/*
	 * S443: one printf for the whole histogram line.
	 *
	 * This used to be printf("kern: level histogram") followed by one
	 * printf per level, i.e. the console lock was released between
	 * fragments.  A shell prompt written in one of those windows lands in
	 * the middle of the line, and the soak log has it verbatim:
	 *
	 *	kern: level histogram ... 6:0#  7:0 8:0
	 *	                        ^^ the prompt, after "6:0"
	 *
	 * Every prompt anchor used by the test driver ("\r# ", "\n# ") needs
	 * the prompt at a line start, so that one was invisible: the command
	 * then burned the full 90 s ceiling and qdrive reported `no prompt`
	 * on a machine that had already answered.  Formatting into a local
	 * buffer makes the line indivisible without holding the console lock
	 * any longer than a single printf does - a block-wide hold would also
	 * have worked, but it would keep other CPUs' interrupts off for the
	 * milliseconds a UART line takes, which this kernel's IPI timeouts do
	 * not tolerate.
	 * 中文：整条直方图用一次 printf。原来是先打 "kern: level histogram"、
	 * 再每级一次 printf，也就是片段之间会放开控制台锁。shell 的提示符正好
	 * 落在这种窗口里，就进了行的中间——soak 日志原文：
	 *
	 *	kern: level histogram ... 6:0#  7:0 8:0
	 *	                        ^^ 提示符，在 "6:0" 之后
	 *
	 * 测试驱动的提示符锚点（"\r# "、"\n# "）都要求它在行首，那一个于是等于
	 * 不存在：命令白等满 90 秒上限，qdrive 在一台早就应答过的机器上报
	 * `no prompt`。先在本地缓冲里拼好再打，这一行就不可分割，而且不像"整段
	 * 加锁"那样把别的核的中断关掉串口一行所需的毫秒数——这个内核的 IPI 超时
	 * 承受不了那个。
	 */
	n = 0;
	n = hist_puts(line, n, "kern: level histogram");
	for (i = 0; i < KERN_CPU_MAX; i++) {
		n = hist_putc(line, n, ' ');
		n = hist_putnum(line, n, (unsigned)(i + 1));
		n = hist_putc(line, n, ':');
		n = hist_putnum(line, n, kern_level_hist[i]);
	}
	line[n] = 0;
	printf("%s\n", line);
}

/*
 * Syscalls that touch nothing shared and write only this thread's return
 * register.  Each one is a *claim* that it is safe without the BKL, so the
 * list is deliberately short and each entry is justified:
 *
 *   20 getpid    reads cur->uk_pid          (per-process, this CPU's `cur`)
 *   39 getppid   reads cur->uk_ppid         (same)
 *   24/25/43/47  uid/gid -> constant 0      (no state at all)
 *   81 getpgrp   reads cur->p_pgrp          (per-process)
 *   430 getticks reads a 32-bit counter     (monotonic, no invariant)
 *
 * Deliberately absent: gettimeofday (talks to the CMOS chip through ports -
 * two cores reading the RTC at once can latch a half-updated time), brk
 * (changes the process map), and anything that can sleep.
 * 中文：不碰共享状态、只写本线程返回寄存器的系统调用。每一条都是"无 BKL 也
 * 安全"的**声明**，所以清单刻意很短且逐条给出理由。刻意不在里面的：
 * gettimeofday（走端口读 CMOS，两个核同时读会锁存到半更新的时间）、brk（改
 * 进程映射）、以及任何可能睡眠的调用。
 */
static int
syscall_bkl_free(unsigned n)
{

	switch (n) {
	case 20:		/* getpid */
	case 39:		/* getppid */
	case 24: case 25: case 43: case 47:	/* uid/gid */
	case 81:		/* getpgrp */
	case 430:		/* getticks */
	/*
	 * S473: thread_yield(444).  Yielding touches scheduler state only: the
	 * per-CPU run queues under their own lock, plus the TCB it switches to.
	 * It has no filesystem or device state to protect, so taking the BKL
	 * made a *yield* serialize every other core for nothing - measured as
	 * "bkl: sys 444 acquires 20001" in a matrix that otherwise runs 98.98%
	 * BKL-free.  A yield that queues on a machine-wide lock is the opposite
	 * of what the caller asked for.
	 * 中文：thread_yield(444) 只动调度器状态（每核运行队列与它要切的 TCB，
	 * 各有自己的锁），没有任何文件系统/设备状态要保护。取 BKL 等于让"让出
	 * CPU"这个动作把别的核全串起来——实测 "bkl: sys 444 acquires 20001"，
	 * 而同一轮 98.98% 的系统调用本来就不碰 BKL。
	 */
	case 444:		/* thread_yield */
		return (1);
	default:
		return (0);
	}
}

/*
 * S442 "third path": syscalls whose bodies already contain their own
 * BKL-free critical sections, but whose entry still took the BKL.  They may
 * skip it, provided the exit still drains softirq.  The fd is checked here so
 * only the backends that were audited are let through:
 *
 *   read(fd)   regular file vnode (page cache / tmpfs, both have locks)
 *   write(fd)  tmpfs vnode only (JLFS still needs the BKL for ATA/journal)
 *   lseek      pure fd-table + getattr, already BKL-free internally
 *   fstat      same
 *
 * open(2) is deliberately not here yet: O_TRUNC/getattr can reach a disk
 * backend and has not been audited for a BKL-free entry.
 * 中文：第三条通路——系统调用体内部本来就有免 BKL 临界区，但入口仍取了 BKL。
 * 允许跳过入口 BKL，但出口仍要排空 softirq。这里先检查 fd，只放行已审计的
 * 后端：read 普通文件 vnode（页缓存/tmpfs 都有锁）、write 仅 tmpfs vnode
 * （JLFS 仍需 BKL 走 ATA/日志）、lseek/fstat 纯 fd 表 + getattr（内部本就
 * 免 BKL）。S466 起 open/close 也在此列：S452 的 2.6× 回归是在下游锁分片
 * 之前测的，重测见下面 S466 注释。
 */
static int
syscall_bkl_free_path(unsigned n, struct sysregs *r)
{
	unsigned fd;
	int ok;

	if (n == 188 || n == 199)	/* fstat / lseek */
		return (1);
	/*
	 * S452 tried open/close here and reverted: at that time six threads
	 * on six cores regressed 5.65 -> 14.8 s because every core ended up
	 * spinning on the next lock in the chain (name cache, page cache).
	 * S463-S465 later sharded the page cache, made read hits lock-free,
	 * and moved fd claims to per-slot locks; S466 corrected the BKL
	 * counter (it used to print `acquires 0` in the default naive mode,
	 * so the old "BKL unused" conclusion was unfounded) and re-ran the
	 * six-core A/B: mode 0 7.67 -> 4.09 s, BKL acquisitions 1 198 025
	 * -> 717, no regression.  The per-process fd table then still showed
	 * 145 519 contentions, so fd_alloc() moved to per-slot claims too:
	 * mode 0 4.09 -> 3.47 s.  The S452 "all cores busy" cliff was caused
	 * by the downstream locks, not by removing the BKL itself.
	 * 中文：S452 曾在此加入 open/close 后撤回（六线程 5.65→14.8 s）。
	 * S463-S465 已把页缓存分片、读命中做成无锁、fd 认领改为逐槽；S466
	 * 修正 BKL 计数（默认朴素锁下原来恒为 0，"BKL 没被用"是假象）并重测：
	 * mode 0 7.67→4.09 s、BKL 获取 1198025→717，无回归；再把 fd 表锁
	 * 改为逐槽后 mode 0 进一步到 3.47 s。当年的满核悬崖来自下游锁，
	 * 不是"拆 BKL"本身。
	 */
	if (n == 5 || n == 6)		/* open / close */
		return (1);
	if (n != 3 && n != 4)		/* read / write */
		return (0);
	if (cur == 0)
		return (0);
	fd = tf_arg1(r);
	if (fd >= NFD)
		return (0);
	qspin_lock(fd_slot_lock(cur, fd));
	ok = cur->uk_fds[fd].used && cur->uk_fds[fd].vp != 0;
	if (ok && n == 4 && !tmpfs_is_vnode(cur->uk_fds[fd].vp))
		ok = 0;
	qspin_unlock(fd_slot_lock(cur, fd));
	return (ok);
}

/* S413: big kernel lock                                              */
/* ------------------------------------------------------------------ */

/*
 * User code runs in parallel on every CPU.  The kernel is not yet split
 * into fine-grained locks (proc table, VFS, pipes, address space and the
 * page allocator all assume they are alone), so kernel entries serialize
 * on one lock.  This is deliberately the Linux 2.0 model: correctness
 * first, user-space parallelism now, kernel parallelism later.
 *
 * Contract:
 *   - smp_bkl_enter() at a kernel entry (syscall, user page fault);
 *   - smp_bkl_exit() when the CPU returns to user mode;
 *   - smp_bkl_drop() right before a context switch, because the CPU may
 *     not return to this code path at all and the other CPUs must not
 *     spin behind a thread that is asleep.
 * The owner is recorded so a nested entry on the same CPU does not
 * self-deadlock, and drop/exit are safe to call when not held.
 */
/*
 * S446: this lock is a NAIVE test-and-set spinlock on purpose, and the
 * S446-rc1 experiment of making it a queued (MCS) lock hung the machine -
 * `fdbench t 8` never completed.  The reason is load-bearing, so it gets a
 * full paragraph:
 *
 * A queued lock's waiter publishes its node and then spins with preemption
 * disabled (the node belongs to this CPU; a preempted waiter would hand the
 * node to the next thread on the same CPU).  A test-and-set waiter spins
 * with preemption ENABLED, so the clock can switch it away.
 *
 * The BKL is held across operations that sleep (page faults in the JLFS
 * path, kmem limits).  When the holder sleeps: with a naive lock the waiters
 * keep getting preempted, and the woken holder eventually gets a CPU and
 * releases; with a queued lock every waiter is pinned spinning, the sleeping
 * holder is runnable-but-never-scheduled (the tick only sets need_resched in
 * kernel context), nobody ever frees the lock, and the machine livelocks
 * with a heartbeat still printing - exactly what the 180 s no-prompt showed.
 *
 * So: naive BKL until nothing sleeps under it.  The faster fix for the
 * contention is the third BKL-free path (more syscalls skipping it), not a
 * fancier lock.
 * 中文：这把锁刻意保持朴素 test-and-set。S446 的第一次实验把它改成排队
 * （MCS）锁后机器直接挂死——`fdbench t 8` 永远不结束。原因必须写全：
 *
 * 排队锁的等待者发布自己的节点后要**关抢占**自旋（节点属于本核，被抢占的
 * 等待者会把节点让给同核的下一个线程）；朴素锁的等待者**抢占开着**，时钟
 * 可以把它切走。
 *
 * 而 BKL 会跨睡眠持有（JLFS 路径的缺页、kmem 上限等待）。持锁者睡眠后：
 * 朴素锁下等待者不断被切走，被唤醒的持有者最终能上 CPU 并放锁；排队锁下
 * 所有等待者都被钉死在自旋里，睡眠的持有者"可运行但永远排不上"（tick 在
 * 内核态只置 need_resched），没人放锁，机器活锁且心跳还在打印——180 秒
 * no prompt 的现场正是如此。
 *
 * 所以：在"BKL 下无人睡眠"之前保持朴素锁。争抢的正解是扩大第三条免 BKL
 * 通路（更多系统调用绕过它），而不是换一把更聪明的锁。
 */
static struct spinlock	smp_bkl_lock;
static volatile int	smp_bkl_owner = -1;
static int		smp_bkl_depth;
static unsigned		smp_bkl_waits;

/*
 * S448: an alternative BKL implementation, selectable at run time:
 * `bkltype 0' = naive test-and-set (default), `bkltype 1' = ticket lock.
 *
 * Why not a sleeping mutex, which is what the design asked for: this port has
 * no tsleep() (kern_synch.c is not built) and, more fundamentally, its
 * scheduler cannot resume a thread *inside* the kernel - a blocked TCB is
 * restarted in user mode (see aio_wait: the waker writes the result into
 * uk_regs and the syscall returns).  So "queue and sleep" is not expressible
 * here without extending the context-switch model, and a lock built on it
 * would link but never resume correctly.
 *
 * What a ticket lock buys over the naive form: FIFO order.  Test-and-set has
 * no queue, so under eight-way contention a thread can lose the race
 * repeatedly while newcomers keep cutting in (starvation), and every unlock
 * restarts the whole race.  A ticket lock hands out numbers and waits for
 * `serving' to reach yours, so every acquirer is bounded by the number of
 * entries ahead of it.
 *
 * What it deliberately does NOT do: disable preemption (that is what made the
 * MCS experiment livelock - a pinned waiter can never be switched away, so a
 * holder that sleeps is never scheduled to release).
 * 中文：BKL 的另一种实现，运行时可选：`bkltype 0' 朴素 test-and-set（默认），
 * `bkltype 1' 票据锁。
 *
 * 为什么不是设计里说的睡眠互斥：本移植没有 tsleep()（kern_synch.c 不在构建
 * 内），更根本的是调度器**无法在内核中途恢复**一个线程——被阻塞的 TCB 是从
 * 用户态重启的（见 aio_wait：唤醒者把结果写进 uk_regs，系统调用返回）。所以
 * "排队并睡眠"在不扩展上下文切换模型的前提下无法表达，基于它的锁能链接但
 * 永远不会正确恢复。
 *
 * 票据锁相对朴素锁的收益是**FIFO**：test-and-set 没有队列，八路争抢下某个
 * 线程可能反复抢输、被新来者不断插队（饿死），而且每次解锁都重开一场混战。
 * 票据锁发票号、等 `serving' 轮到自己，每个获取者的等待上界是前面的人数。
 *
 * 它刻意**不**关抢占——那正是让 MCS 实验活锁的原因：被钉住的等待者永远无法
 * 被切走，睡眠的持有者也就永远排不上来放锁。
 */
static volatile unsigned	bkl_next;	/* ticket dispenser        */
static volatile unsigned	bkl_serving;	/* now serving             */
static int			bkl_type;	/* 0 = naive, 1 = ticket   */
static unsigned			bkl_waits;	/* acquisitions that had to spin */
static unsigned			bkl_acquires;

/*
 * S466: attribute those acquisitions to the syscall that caused them.
 * `kern_cur_sysno[cpu]` is set at syscall entry and cleared on exit, so a
 * BKL taken from a user page fault is counted under 0 rather than blamed on
 * the previous syscall.  Counter-only, no behaviour change.
 */
#define	BKL_SYSNO_MAX	512
static unsigned			bkl_by_sys[BKL_SYSNO_MAX];
static unsigned			kern_cur_sysno[MAXCPU];

void
bkl_set_type(int t)
{

	bkl_type = (t != 0);
	printf("bkl: type %d (%s)\n", bkl_type,
	    bkl_type ? "ticket lock" : "naive spinlock");
}

int
bkl_get_type(void)
{

	return (bkl_type);
}

void
bkl_stats_print(void)
{

	printf("bkl: type %d acquires %u queued-waits %u next %u serving %u\n",
	    bkl_type, bkl_acquires, bkl_waits, bkl_next, bkl_serving);
	{
		int j, k, best;

		for (k = 0; k < 8; k++) {
			best = -1;
			for (j = 0; j < BKL_SYSNO_MAX; j++)
				if (bkl_by_sys[j] != 0 &&
				    (best < 0 || bkl_by_sys[j] >
				     bkl_by_sys[best]))
					best = j;
			if (best < 0 || bkl_by_sys[best] == 0)
				break;
			printf("bkl: sys %d acquires %u\n", best,
			    bkl_by_sys[best]);
			bkl_by_sys[best] = 0;	/* next slot for the next dump */
		}
	}
}

/*
 * S448: take a ticket and wait for our turn.  The spin leaves preemption
 * alone on purpose (see above), so a waiter is still preemptible the moment
 * it reaches a safe point, and a holder that blocks elsewhere can be woken
 * and release.
 * 中文：领号并等轮到自己。自旋刻意不动抢占（见上），所以等待者一旦到达安全点
 * 仍可被切换，别处阻塞的持有者也就能被唤醒并放锁。
 */
static void
smp_bkl_acquire_ticket(int me)
{
	unsigned my = (unsigned)atomic_fetch_add((atomic_t *)&bkl_next, 1);
	unsigned spins = 0;

	while (bkl_serving != my) {
		cpu_relax();
		if (++spins == 1000) {
			bkl_waits++;
			spins = 0;
		}
	}
	smp_bkl_owner = me;
}

/* EN: Hand the lock to the next ticket.  Only the holder writes serving. */
static void
smp_bkl_release_ticket(void)
{

	smp_bkl_owner = -1;
	sync_wmb();			/* publish "free" before the grant */
	bkl_serving = bkl_serving + 1;
}

void
smp_bkl_enter(void)
{
	int me = cpu_id();

	if (smp_bkl_owner == me) {	/* nested kernel entry on this CPU */
		smp_bkl_depth++;
		return;
	}
	SCHED_WHERE(4);			/* S438: spinning for the BKL */
	/*
	 * S466: count acquisitions in BOTH implementations.  Until now the
	 * counter lived only in smp_bkl_acquire_ticket(), so the default
	 * naive lock always printed `acquires 0` and every "BKL is unused"
	 * conclusion drawn from that line was unfounded.  A naive-lock
	 * waiter is detected by seeing another CPU own it before we spin.
	 */
	bkl_acquires++;
	{
		unsigned sn = kern_cur_sysno[me];

		if (sn < BKL_SYSNO_MAX)
			bkl_by_sys[sn]++;
	}
	if (bkl_type)
		smp_bkl_acquire_ticket(me);
	else {
		if (smp_bkl_owner >= 0 && smp_bkl_owner != me)
			bkl_waits++;
		spin_lock(&smp_bkl_lock);
		smp_bkl_owner = me;
	}
	smp_bkl_depth = 1;
	SCHED_WHERE(2);
}

void
smp_bkl_exit(void)
{
	int me = cpu_id();

	if (smp_bkl_owner != me)
		return;
	if (--smp_bkl_depth > 0)
		return;
	sched_where[me] = 0;		/* S438: back out of the kernel body */
	if (bkl_type)
		smp_bkl_release_ticket();
	else {
		smp_bkl_owner = -1;
		spin_unlock(&smp_bkl_lock);
	}
}

int
smp_bkl_held(void)
{

	return (smp_bkl_owner == cpu_id());
}

/*
 * S446: called from the boot sequence next to smp_init(), before any AP can
 * run a syscall.  A zeroed qspinlock happens to be free, but the documented
 * invariant is owner == -1 - do not rely on BSS luck for the hottest lock in
 * the machine.
 * 中文：在启动序列里紧跟 smp_init() 调用，先于任何 AP 能跑系统调用。全零的
 * qspinlock 恰好等于空闲，但文档约定的不变量是 owner == -1——全机最热的锁
 * 不靠 BSS 运气。
 */
void
smp_bkl_init(void)
{

	spin_init(&smp_bkl_lock);
}

/* S434 probe: who owns the BKL right now (-1 = nobody). */
int
smp_bkl_owner_dbg(void)
{

	return (smp_bkl_owner);
}

/* S438 probe: nesting depth of the BKL (a leaked re-entry shows as depth > 1
 * on a CPU that is not in a syscall). */
int
smp_bkl_depth_dbg(void)
{

	return (smp_bkl_depth);
}

/* EN: Release the BKL before this CPU switches to another thread. */
void
smp_bkl_drop(void)
{

	if (!smp_bkl_held())
		return;
	smp_bkl_depth = 1;		/* collapse nesting: we are leaving */
	smp_bkl_exit();
	kern_cur_sysno[cpu_id()] = 0;
}

/*
 * S442: syscall bodies that used to run only under the BKL now also have a
 * BKL-free entry (the "third path").  Their inner critical sections must drop
 * the BKL only if this CPU actually holds it, otherwise an already-BKL-free
 * entry would acquire it halfway through and never release it on that path.
 * Returns 1 when it dropped, so the caller knows whether to re-enter.
 * 中文：原来只在 BKL 下跑的系统调用现在也有免 BKL 入口（第三条通路）。它们
 * 内部的临界区必须"确实持锁才 drop"，否则本来免 BKL 的入口会在中途反而取锁，
 * 而且这条路径不会释放。返回 1 表示确实 drop 了，调用者据此决定是否重新进入。
 */
static int
smp_bkl_try_drop(void)
{

	if (!smp_bkl_held())
		return (0);
	smp_bkl_drop();
	return (1);
}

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

static unsigned estcpu_tick_count;	/* ticks since last 1-second decay */

static int tcb_runnable(struct kthread *t);	/* forward decl */

/* EN: Approximate loadavg as the number of runnable threads (min 1). */
static int
estcpu_loadavg(void)
{
	int i, n = 0;

	for (i = 0; i < nkthread; i++)
		if (tcb_runnable(&kthreads[i]))
			n++;
	return (n < 1 ? 1 : n);
}

/* EN: One-second BSD decay of every process's estcpu. */
static void
estcpu_decay_all(void)
{
	int i, L2 = 2 * estcpu_loadavg();	/* 2 * loadavg */

	for (i = 0; i < NPROC; i++) {
		struct process *p = &procs[i];

		if (p->uk_state == P_FREE)
			continue;
		/* estcpu = estcpu * 2L/(2L+1) + nice */
		p->uk_estcpu = (p->uk_estcpu * L2) / (L2 + 1) +
		    (unsigned)(p->p_nice > 0 ? p->p_nice : 0);
		if (p->uk_estcpu > ESTCPU_MAX)
			p->uk_estcpu = ESTCPU_MAX;
	}
	/*
	 * S424: the scheduling penalty is charged per thread now, so the
	 * per-thread charge has to decay on the same schedule as the
	 * process one - otherwise t_estcpu would only ever grow and every
	 * long-lived thread would sink to the lowest priority.
	 */
	for (i = 0; i < nkthread; i++) {
		struct kthread *t = &kthreads[i];

		if (!t->t_used || t->t_estcpu <= 0)
			continue;
		t->t_estcpu = (t->t_estcpu * L2) / (L2 + 1);
		if (t->t_estcpu > ESTCPU_MAX)
			t->t_estcpu = ESTCPU_MAX;
	}
}

/* EN: Is a TCB currently runnable (TCB state + whole-process block rule)? */
static int
tcb_runnable(struct kthread *t)
{
	struct process *p;

	if (t == 0 || !t->t_used || t->t_proc == 0 ||
	    KT_BASE(t->t_state) != KT_RUNNABLE)
		return (0);
	p = t->t_proc;
	if (p->uk_state == P_FREE || p->uk_state == P_ZOMBIE ||
	    p->uk_state == P_ALLOC || p->uk_state == P_EXITING)
		return (0);
	if (p->uk_state == P_BLOCKED && p->uk_p_nthreads <= 1)
		return (0);
	return (1);
}

/*
 * EN: BSD-style interaction penalty: a high estcpu (CPU-bound) or a high
 * p_nice (voluntary yield) lowers the thread's effective priority;
 * interactive (low estcpu) tasks stay high.
 *
 * S424: the charge is per THREAD (t_estcpu).  It used to read uk_estcpu,
 * which is charged once per tick to the whole process: an N-thread process
 * therefore collected N times the charge of a single-threaded process at
 * the same nice (getting N times the CPU share), while all its threads
 * shared one penalty.  uk_estcpu is still maintained for /dev/ps.
 */
int
sched_interaction_penalty(struct kthread *t)
{
	struct process *p;
	int penalty;

	if (t == 0 || (p = t->t_proc) == 0)
		return (0);
	/* 4.4BSD: usrpri = PUSER + estcpu/4 + 2*nice.  estcpu (0..255)
	 * contributes 0..63; compress into a few priority levels here. */
	penalty = (int)(t->t_estcpu / 32);	/* estcpu/4 scaled to levels */
	penalty += 2 * (int)(p->p_nice > 0 ? p->p_nice : 0) / 4; /* 2*nice */
	if (penalty > 8)
		penalty = 8;
	return (penalty);
}

/*
 * S415: SMT/cache affinity score for dispatching TCB t on logical CPU cid.
 * This is a tie-breaker only - it never changes a thread's dynamic priority
 * or the preemption decision, so the BSD scheduler semantics stay intact.
 *   +3  thread last ran on this exact CPU       (hot L1/L2, no migration)
 *   +1  last ran on this physical core's SMT sibling (cheap intra-core move)
 *    0  last ran elsewhere / never ran          (cold, normal placement)
 * With no SMT (cpu_smt <= 1) the sibling case cannot occur.
 * S415：分发 TCB 时的 SMT/cache 亲和分。仅作同优先级时的裁决，不改变动态
 * 优先级或抢占语义。上次在本核跑过 +3；上次在同物理核的 SMT 兄弟上 +1；
 * 其余 0。无 SMT 时不存在兄弟情况。
 */
static int
smt_affinity_score(struct kthread *t, int cid)
{
	/*
	 * S424: t_want_cpu is where the thread last actually ran, i.e. where
	 * its L1/L2 lines still are.  Ownership (t_oncpu) is a stack mutex
	 * and is released as soon as the CPU switches away, so it can no
	 * longer stand in for affinity - this is a pure placement hint.
	 */
	int last = (t->t_want_cpu >= 0) ? t->t_want_cpu : t->t_lastcpu;

	if (last < 0 || last >= MAXCPU)
		return (0);
	if (last == cid)
		return (3);
	if (cpu_smt > 1 && smt_phys_core((int)cpus[cid].ci_apicid) ==
	    smt_phys_core((int)cpus[last].ci_apicid))
		return (1);
	return (0);
}

/*
 * EN: Pick the best runnable TCB.  Primary key is the DYNAMIC effective
 * priority (HIGHER = better, 0 lowest .. 19 highest).  I/O-woken, starved
 * and priority-inherited threads get boosted; CPU-bound threads stay low.
 * estcpu and SMT affinity break ties so a process with many threads cannot
 * dominate and a thread prefers the CPU (or physical core) it last used.
 *
 * S428: the candidates now come from the per-CPU run queues instead of a walk
 * over the whole TCB table: this CPU's own queue first (O(1) amortised), then
 * one stealing pass over the other queues, and only if both come up empty the
 * repair sweep costs an O(nkthread) walk to make sure nothing was lost.  The
 * normal steady state never touches another CPU's cache lines.
 */
static struct kthread *
fair_pick_next(struct kthread *me)
{
	struct kthread *t;
	int cid = cpu_id();

	(void)me;		/* the caller's TCB is never on a queue */
	if (cid < 0 || cid >= MAXCPU)
		return (0);
	if ((t = sched_rq_pick(cid)) != 0)
		return (t);
	if ((t = sched_rq_steal(cid)) != 0)
		return (t);
	sched_rq_sweep(cid);
	if ((t = sched_rq_pick(cid)) != 0)
		return (t);
	return (0);
}

/* 中文：时钟中断抢占处理：保存被中断用户线程的上下文，按进程公平选中下一线程并改写中断帧，iret 直接进入新线程 */
/* EN: Clock-tick preemption: save context, pick the next thread with process-level fairness and rewrite the frame so iret enters it */
void
sched_tick(struct sysregs *r)
{
	struct kthread *me = cur_thread;
	struct process *mp = cur;
	struct kthread *t;
	struct sysregs *regs;
	struct process *p;
	int main_thread;

	if (cur == 0 || me == 0 || r == 0)
		return;
	/* S7.9: proof counter - this CPU was in user mode at this tick */
	if (hal_intr_from_user(r))
		sched_cpu[cpu_id()].sc_userticks++;
	/* S424: the TCB this CPU left on an earlier tick may migrate now */
	sched_release_prev();
	/*
	 * Preemption rule: user mode is always preemptable; kernel mode may
	 * be inside a critical section (t_preempt_cnt > 0) or an opted-out
	 * thread, in which case we only set the flag and defer the switch to
	 * the next safe point (return to user mode).
	 */
	if (!hal_intr_from_user(r)) {
		need_resched = 1;	/* deferred: no switch in kernel context */
		return;
	}
	if (me->t_preempt_cnt > 0 || me->t_base_ipl >= KTHREAD_NO_PREEMPT) {
		need_resched = 1;
		return;
	}

	/* save the interrupted context */
	if (me->t_tid == mp->uk_pid)
		mp->uk_regs = *r;
	else
		me->t_regs = *r;

	/* charge this tick: process CPU accounting + thread quantum/counters */
	if (mp->uk_estcpu < ESTCPU_MAX)
		mp->uk_estcpu++;		/* BSD: running process accumulates */
	sched_on_tick(me);			/* quantum + CPU-bound detection */
	/* BSD: decay once per second (100 PIT ticks), not every tick */
	if (++estcpu_tick_count >= ESTCPU_HZ) {
		estcpu_tick_count = 0;
		estcpu_decay_all();
	}

	/*
	 * Anti-starvation aging + sleep accounting.
	 *
	 * Every waiting-but-runnable thread ages upward (so a CPU-bound
	 * thread cannot sit on the same low priority forever), and every
	 * blocked thread accumulates sleep ticks - that is what makes
	 * "slept long enough to be interactive" measurable; before this,
	 * t_sleep_ticks only ever counted wakeups, not time.
	 *
	 * S424: it walks the whole TCB table and writes into live TCBs, so
	 * it now runs on alternate ticks per CPU.  At 1024 slots x 16 CPUs x
	 * 100 Hz the old version issued ~1.6 M written cache lines per
	 * second at other CPUs' live threads - pure false sharing - and the
	 * aging threshold is a wall-clock heuristic anyway.
	 */
	if ((++sched_cpu[cpu_id()].sc_tick & 1) == 0) {
		int j;

		for (j = 0; j < nkthread; j++) {
			struct kthread *o = &kthreads[j];

			if (!o->t_used || o == me)
				continue;
			if (KT_IS_RUN(o->t_state)) {
				if (o->t_starve < STARVE_THRESHOLD * 2)
					o->t_starve++;
			} else if (KT_BASE(o->t_state) == KT_BLOCK) {
				if (o->t_sleep_ticks < 0x40000000)
					o->t_sleep_ticks++;
			}
		}
	}

	/*
	 * Preemptive decision (priority scheduling): switch immediately if a
	 * strictly higher-priority thread became runnable, OR the current
	 * thread exhausted its quantum.  Need_resched from syscall exit is
	 * still honoured.  A high-priority thread need not wait for the
	 * quantum to expire -- that is the essence of preemption.
	 */
	t = fair_pick_next(me);
	{
		int me_prio = sched_effective_prio(me);
		int next_prio = (t != 0) ? sched_effective_prio(t) : PRI_LOWEST;
		int quantum_expired = (me->t_ticks >= me->t_quantum);

		/* higher-priority next preempts immediately (no wait for quantum) */
		if (t == 0 || (!quantum_expired && !need_resched &&
		               next_prio <= me_prio)) {
			/*
			 * S428/S437: fair_pick_next() returned a *claimed,
			 * KT_RUNNING* TCB (claim and unlink are one critical
			 * section now).  Keeping the current thread means
			 * releasing it through the normal leave path, not
			 * sched_rq_put_home() - the latter would enqueue a TCB
			 * that still says RUNNING and still owns this CPU.
			 * 中文：fair_pick_next() 现在返回的是已 claim、已置
			 * KT_RUNNING 的 TCB（claim 与摘链在同一临界区）。保持当前
			 * 线程时要走正常的 leave 路径；sched_rq_put_home() 会把一个
			 * 仍自称 RUNNING、仍占着本核的 TCB 直接挂回队列。
			 */
			if (t != 0)
				sched_leave(t, cpu_id());
			return;			/* keep running current thread */
		}
	}
	need_resched = 0;
	if (t == 0) {
		/* nobody else runnable: current thread keeps the CPU */
		if (me->t_tid == mp->uk_pid)
			mp->uk_regs = *r;
		else
			me->t_regs = *r;
		return;
	}
	p = t->t_proc;
	main_thread = (t->t_tid == p->uk_pid);
	regs = main_thread ? &p->uk_regs : &t->t_regs;
	/*
	 * S437: fair_pick_next() already claimed this TCB and set KT_RUNNING
	 * while unlinking it, so the scan cannot hand the same thread to a
	 * second CPU.  Nothing to claim here any more.
	 * S437：fair_pick_next() 已经在摘链时 claim 并置了 KT_RUNNING，扫描
	 * 不可能再把同一个线程交给第二个核，这里不再重复 claim。
	 */
	cur = p;
	cur_thread = t;
	cpus[cpu_id()].ci_curthread = t;
	t->t_ticks = 0;		/* S424: fresh quantum, see proc_sched() */
	/* KLT: irq0's iret does not reload CR3, so switch it here —
	 * but only when the selected thread is from another process.
	 * Same-process thread switches keep the current page table. */
	/* S421: compare with the live CR3 - proc_exit() may have switched to
	 * IdlePTD behind cur_pd's back; trusting the cache here would iret to
	 * user mode with the kernel directory still loaded (#SS err=4). */
	if (p->uk_pd != hal_address_space_current()) {
		cur_pd = p->uk_pd;
		hal_address_space_activate(cur_pd);
	} else
		cur_pd = p->uk_pd;
	hal_kernel_stack_set(t->t_stack_top);
	*r = *regs;
	/*
	 * S428: the preempted thread is still runnable (KT_RUNNING until this
	 * switch), so it has to go back on a
	 * run queue before this CPU leaves its stack - another CPU may pick it
	 * up straight away.  (The idle carrier has t_proc == 0, so it is
	 * ignored by the queue code.)
	 */
	sched_leave(me, cpu_id());
	/* S424: this CPU is about to leave me's stack - release it next entry */
	sched_cpu[cpu_id()].sc_prev = me;
	sched_cpu[cpu_id()].sc_parked = 0;
	hal_intr_user_resume(r);
	(void)atomic_fetch_add((volatile int *)&sched_switches, 1);
	sched_cpu[cpu_id()].sc_switches++;
}

/* 中文：fork 实现：分配子进程、COW 克隆地址空间、继承 fd/管道/工作目录、复制上下文，子进程返回 0，父进程返回子 pid */
/* EN: fork implementation: allocate a child, COW-clone its address space, inherit fds/pipes/cwd, copy context; child returns 0, parent returns child pid */
static int
do_fork(struct sysregs *r)
{
	struct process *p;
	unsigned pd;

	if ((p = proc_alloc()) == 0)
		return (-EAGAIN);
	pd = copy_address_space_cow(cur->uk_pd);
	if (pd == 0) {
		p->uk_state = P_FREE;
		return (-ENOMEM);
	}
	hal_address_space_activate(cur->uk_pd);		/* flush the parent's stale writable TLBs */
	/*
	 * S7.9.5: copy_address_space_cow() cleared PG_RW on every writable
	 * parent PTE.  That sweep only flushed *this* CPU; a sibling thread of
	 * the parent on another CPU would keep its writable translation and
	 * write through to a page the child now also maps - fork() semantics
	 * silently broken, and the COW refcount never split.  One broadcast.
	 * 中文：copy_address_space_cow() 把父进程每个可写 PTE 的 PG_RW 都清掉了。
	 * 那一趟只冲刷了**本核**；父进程在别的核上的兄弟线程仍持有可写翻译，会
	 * 直接写进子进程也映射着的页——fork 语义被悄悄破坏，COW 引用计数也不再
	 * 分裂。一次广播解决。
	 */
	smp_tlb_shootdown_all();
	p->uk_state = P_RUN;
	p->uk_pid = atomic_fetch_add(&next_pid, 1);
	p->uk_ppid = cur->uk_pid;
	p->uk_pd = pd;
	(void)proc_add_thread(p, p->uk_pid);	p->uk_p_next_tid = TID_USER_BASE + p->uk_pid * TID_STRIDE;
	p->uk_brk_mapped = cur->uk_brk_mapped;
	bcopy(cur->uk_p_cwd, p->uk_p_cwd, sizeof(p->uk_p_cwd));
	bcopy(cur->uk_p_comm, p->uk_p_comm, sizeof(p->uk_p_comm));
	{
		int i;

		/*
		 * §7.2.1 item 7: copy the table and take the references in one
		 * fd_lock section.  A sibling thread of the parent may be in
		 * close(2) right now (it drops the BKL), and the vnode whose
		 * descriptor we just copied could reach ref 0 before our
		 * vn_ref() -- which would resurrect a freed vnode.
		 * 中文：拷贝 fd 表与取引用在同一段 fd_lock 内完成。父进程的兄弟
		 * 线程此刻可能正在 close(2)（它会放掉 BKL），我们刚拷过来的那个
		 * 描述符的 vnode 可能在 vn_ref() 之前就降到 ref 0，从而被复活。
		 */
		qspin_lock(fd_lock_of(cur));
		for (i = 0; i < NFD; i++) {
			qspin_lock(fd_slot_lock(cur, i));
			p->uk_fds[i] = cur->uk_fds[i];
			if (p->uk_fds[i].used && p->uk_fds[i].vp != 0)
				vn_ref(p->uk_fds[i].vp);
			qspin_unlock(fd_slot_lock(cur, i));
		}
		for (i = 0; i < NFD; i++)
			if (p->uk_fds[i].used && p->uk_fds[i].type == FD_PIPE &&
			    p->uk_fds[i].pipeidx >= 0)
				pipe_addref(&pipes[p->uk_fds[i].pipeidx],
				    p->uk_fds[i].rw);
		qspin_unlock(fd_lock_of(cur));
	}
	p->uk_regs = *r;
	p->uk_regs.eax = 0;		/* the child returns 0 from fork() */
	/*
	 * S413: publish the child last.  The TCB was created KT_BLOCK, so no
	 * CPU could dispatch it while uk_pd / uk_regs were still being filled;
	 * flipping it to KT_RUNNABLE here is the single point where the child
	 * becomes visible to every scheduler.
	 * S413：最后才发布子进程。TCB 建出来是 KT_BLOCK，填 uk_pd / uk_regs 期间
	 * 没有核能派发它；这里置 KT_RUNNABLE 是子进程对所有调度器可见的唯一时刻。
	 */
	if (p->uk_p_thread != 0) {
		int tc = sched_place_cpu();

		sched_runnable(p->uk_p_thread, tc);
		sched_wake_cpu(tc);	/* S434: the child starts on `tc` */
	}

	return (p->uk_pid);
}

/* 中文：vfork 实现：用 COW 私有拷贝共享地址空间，父进程阻塞直到子进程 exec/exit，子进程返回 0 */
/* EN: vfork implementation: use a COW private copy of the shared address space, block the parent until the child execs/exits, child returns 0 */
static int
do_vfork(struct sysregs *r)
{
	struct process *p;
	unsigned pd;

	if ((p = proc_alloc()) == 0)
		return (-EAGAIN);
	/*
	 * A strict vfork shares the address space, but our userland has no
	 * way to protect the parent's stack frame while the child runs (the
	 * child's own libc calls would clobber it).  A private copy plus the
	 * "parent waits for exec/exit" rule is a safe superset.  The private
	 * copy is COW, so vfork is cheap until either side writes.
	 */
	pd = copy_address_space_cow(cur->uk_pd);
	if (pd == 0) {
		p->uk_state = P_FREE;
		return (-ENOMEM);
	}
	hal_address_space_activate(cur->uk_pd);
	p->uk_state = P_RUN;
	p->uk_pid = atomic_fetch_add(&next_pid, 1);
	p->uk_ppid = cur->uk_pid;
	p->uk_pd = pd;
	(void)proc_add_thread(p, p->uk_pid);
	p->uk_p_next_tid = TID_USER_BASE + p->uk_pid * TID_STRIDE;
	p->uk_brk_mapped = cur->uk_brk_mapped;
	bcopy(cur->uk_p_cwd, p->uk_p_cwd, sizeof(p->uk_p_cwd));
	bcopy(cur->uk_p_comm, p->uk_p_comm, sizeof(p->uk_p_comm));
	bcopy(cur->uk_fds, p->uk_fds, sizeof(p->uk_fds));
	p->uk_regs = *r;
	p->uk_regs.eax = 0;
	p->uk_vfork_child = 1;
	/* S413: same publish-last rule as do_fork(). */
	if (p->uk_p_thread != 0) {
		int tc = sched_place_cpu();

		sched_runnable(p->uk_p_thread, tc);	/* S434: placement */
		sched_wake_cpu(tc);
	}

	/* the parent blocks until the child execs or exits */
	cur->uk_regs = *r;
	kthread_block_tcb(0);
	cur->uk_vfork_wait = 1;
	proc_sched();
	return (0);
}

#define	QUIESCE_TICKS	100	/* S425: max 1s wait for sibling CPUs */

/*
 * S425: make sure no CPU can still be running on this address space before
 * the page directory is handed back to the allocator.
 *
 * S423 fixed the single-CPU half of this (the exiting thread switched to
 * IdlePTD before publishing KT_ZOMBIE), but with threads the *siblings*
 * matter too: they are running on other CPUs with this PD loaded.  Once
 * free_address_space() returns the directory page to the pool, those CPUs
 * fault while fetching the page-fault entry itself (_Xpage is only mapped
 * through the PD) -> double -> triple fault.
 *
 * t_oncpu is exactly the "some CPU may still be on this TCB's stack" flag,
 * and a CPU clears it only after switching off that stack (and therefore
 * off this CR3), so waiting for it to reach -1 is the right barrier.
 *
 * Returns 1 when the address space is quiesced, 0 on timeout - the caller
 * then leaks the directory instead of corrupting a live CPU.
 */
static int
addrspace_quiesce(struct process *p)
{
	struct kthread *skip = cur_thread;
	int i, cid = cpu_id(), busy;
	unsigned deadline;

	if (!smp_enabled)
		return (1);
	/*
	 * This CPU is running on `skip`'s stack, so any other TCB it still
	 * "owns" is by definition off-stack and can be dropped right now.
	 */
	for (i = 0; i < nkthread; i++) {
		struct kthread *t = &kthreads[i];

		if (!t->t_used || t->t_proc != p || t == skip)
			continue;
		if (t->t_oncpu == cid)
			kthread_release_cpu(t);
		else if (t->t_oncpu >= 0)
			smp_resched_cpu(t->t_oncpu);
	}
	deadline = clock_get_ticks() + QUIESCE_TICKS;
	for (;;) {
		busy = -1;
		for (i = 0; i < nkthread; i++) {
			struct kthread *t = &kthreads[i];

			if (!t->t_used || t->t_proc != p || t == skip)
				continue;
			/*
			 * S434: a TCB that is no longer runnable cannot be on any
			 * stack.  proc_exit() retires the siblings with
			 * sched_unrunnable(t, KT_ZOMBIE) before calling this
			 * quiesce, and only a runnable TCB may be resumed - so the
			 * check below must look at it *before* the t_oncpu mark.
			 *
			 * S439d: kthread_user_free() now clears t_oncpu at the
			 * moment it publishes KT_FREE, so a dead thread can no
			 * longer hold a claim that blocks this wait.  Stack
			 * publication is tracked separately in t_reap_cpu.
			 * The runnable test below still matters: a zombie/ FREE
			 * TCB is never resumed, so even a stale claim on one must
			 * not wedge the exit ("pid 17: address space busy").
			 */
			if (!KT_IS_RUN(t->t_state))
				continue;
			if (t->t_oncpu >= 0) {
				/*
				 * S424: a CPU parked in the idle loop has
				 * already switched CR3 to IdlePTD, so it is
				 * off this address space even though it still
				 * owns the TCB.
				 */
				if (sched_cpu[t->t_oncpu].sc_parked)
					continue;
				busy = i;
				break;
			}
		}
		if (busy < 0)
			return (1);
		if ((int)(clock_get_ticks() - deadline) >= 0) {
			printf("smp: pid %d: address space busy (tid %d cpu %d),"
			    " directory leaked\n", p->uk_pid,
			    kthreads[busy].t_tid, kthreads[busy].t_oncpu);
			return (0);
		}
		/*
		 * A sibling may be spinning in smp_bkl_enter() with our CR3
		 * loaded; it cannot make progress while we hold the BKL, so
		 * let it through.  The process is P_EXITING, so nothing can
		 * dispatch it or reap it while the lock is dropped.
		 */
		smp_bkl_drop();
		smp_bkl_enter();
	}
}

/* 中文：进程退出：唤醒 vfork/wait4 等待者并写状态，关闭所有 fd、释放线程与 mmap 及地址空间，置为僵尸或空闲 */
/* EN: Process exit: wake vfork/wait4 waiters with status, close all fds, free thread/mmap/address space, then mark zombie or free */
static void
proc_exit(int code)
{
	struct process *p;
	int i, reaped = 0;

	for (i = 0; i < NPROC; i++) {
		p = &procs[i];
		if (p->uk_state != P_BLOCKED || p->uk_pid != cur->uk_ppid)
			continue;
		if (p->uk_vfork_wait) {
			p->uk_vfork_wait = 0;
			p->uk_regs.eax = cur->uk_pid;
			proc_wake(p);
			continue;
		}
		if (p->uk_wait_pid != 0 && p->uk_wait_pid != cur->uk_pid)
			continue;
		/*
		 * S7.8.2.1: the 4-byte status goes through the SCRATCH
		 * windows.  7.8.2 could not do this: map_page() then went
		 * through pmap_enter_internal(), whose splimp()/splx()
		 * bracket writes the global 8259A PIC mask and ends with
		 * sti, unbalancing proc_exit()'s critical section (pid 1
		 * died with sig 11 every ~120 soak rounds).  map_page() now
		 * rewrites the window PTE in place (pmap_kmap_fast) and
		 * touches neither the PIC nor CR3, and user_copy_noswitch()
		 * holds the per-CPU preemption count across map+copy so no
		 * thread can steal the window in between.
		 * A COW page still falls back to the old switch: it has to
		 * be privatised for the parent, which only user_page_fault()
		 * does, and only for cur.
		 */
		/* 中文：S7.8.2.1：4 字节退出状态改经 SCRATCH 窗口写入。7.8.2 做不到是因为 map_page() 走 pmap_enter_internal()，后者用 splimp()/splx() 写全局 8259 PIC 掩码并以 sti 结束，打乱了 proc_exit() 的临界区（约 120 轮 soak 必崩，pid 1 收 sig 11）。现在 map_page() 直接改窗口 PTE（pmap_kmap_fast），既不碰 PIC 也不动 CR3；user_copy_noswitch() 在 map+拷贝全程持有每核抢占计数，别的线程无法中途抢走窗口。COW 页仍回退老路径：它必须替父进程私有化，而只有 user_page_fault() 会做、且只对 cur 做。 */
		if (p->uk_wait_status != 0 && user_ok(p->uk_wait_status, 4)) {
			int st = cur->uk_p_termsig ?
			    (cur->uk_p_termsig & 0x7f) : ((code & 0xff) << 8);

			if (user_copy_noswitch(p->uk_pd, p->uk_wait_status,
			    &st, 4, 1) != 0) {
				unsigned save = hal_address_space_current();

				hal_address_space_activate(p->uk_pd);
				*(int *)p->uk_wait_status = st;
				hal_address_space_activate(save);
				cur_pd = save;
			}
		}
		p->uk_regs.eax = cur->uk_pid;
		proc_wake(p);
		reaped = 1;		/* the parent's wait4 gets the status */
	}

	/*
	 * S425: retire every sibling thread first.  A CPU may only resume a
	 * KT_RUNNABLE thread, so flipping them to KT_ZOMBIE is what stops new
	 * dispatches while the address space is torn down underneath them.
	 */
	cur->uk_state = P_EXITING;
	for (i = 0; i < nkthread; i++) {
		struct kthread *t = &kthreads[i];

		if (!t->t_used || t->t_proc != cur || t == cur_thread)
			continue;
		sched_unrunnable(t, KT_ZOMBIE);	/* S428: off the queue */
	}
	if (!addrspace_quiesce(cur)) {
		/*
		 * Degraded mode: a CPU is still on our CR3.  Keep the
		 * directory alive (leak it) rather than hand a live CPU a
		 * freed page table.
		 */
		cur->uk_pd_pinned = 1;
	}

	{
		int fd;

		for (fd = 0; fd < NFD; fd++)
			if (cur->uk_fds[fd].used)
				fd_close(fd);
	}
	/* S300: close this process's IPC ports; wake waiters with EIO */
	ipc_proc_exit((unsigned)cur->uk_pid);
	/*
	 * S7.8.6: before the address space goes away, detach every in-flight
	 * aio read.  Their destination VAs stop being meaningful here; a
	 * completion that still tried to copy out would write into whatever
	 * process gets this slot next.
	 * 中文：地址空间消失之前先摘掉所有在途的异步读。它们的目标地址从这里开始
	 * 就没有意义了；仍然去拷回的完成会写进下一个拿到这个槽位的进程。
	 */
	aio_proc_exit(cur);
	/*
	 * S17: release mmap bookkeeping first.  Shared page-cache pages must
	 * be unmapped here so free_address_space() does not return them to the
	 * page pool; private pages are left for it to free.
	 */
	mmap_teardown(cur);
	/*
	 * S10.1: give the address space back.  Switch to the kernel page
	 * directory first - the user PD is about to be freed and we are
	 * still running on its kernel-stack mapping (0x3f6 is shared, so the
	 * stack itself stays valid on IdlePTD).
	 */
	if (cur->uk_pd != 0) {
		unsigned save = cur->uk_pd;

		/* CR3 wants the *physical* address (IdlePTD), not pm_pdir's VA */
		hal_address_space_activate((unsigned)IdlePTD);
		cur_pd = (unsigned)IdlePTD;
		if (!cur->uk_pd_pinned)
			free_address_space(save, "proc_exit");
		cur->uk_pd = 0;
	}
	/*
	 * S425: release every TCB of this process, not just the main one.
	 * thread_exit_current() can reach here from any thread (the last one
	 * to exit finishes the process), so the siblings - including the
	 * early-exited main thread, which used to be left as a zombie no one
	 * could ever reap - have to be freed here.  The current TCB goes
	 * last: kthread_user_free() then takes the deferred path, so its
	 * stack is only republished after this CPU has switched off it.
	 */
	for (i = 0; i < nkthread; i++) {
		struct kthread *t = &kthreads[i];

		if (t == cur_thread || !t->t_used || t->t_proc != cur)
			continue;
		kthread_user_free(t);
	}
	cur->uk_p_thread = 0;
	if (cur_thread != 0)
		kthread_user_free(cur_thread);
	/*
	 * S425: orphans.  Nothing reaps on behalf of a dead parent, so a
	 * child whose parent disappears would keep pointing at a pid that no
	 * longer waits for it: its own zombie would never be collected and
	 * its children would be un-waitable forever (NPROC is 1024).  Adopt
	 * live children to init and release the slots of children that are
	 * already zombies - nobody is left to read their status.
	 */
	if (cur->uk_pid != 1) {
		for (i = 0; i < NPROC; i++) {
			struct process *c = &procs[i];

			if (c == cur || c->uk_state == P_FREE ||
			    c->uk_ppid != cur->uk_pid)
				continue;
			c->uk_ppid = 1;		/* adopted by init */
			if (c->uk_state == P_ZOMBIE)
				c->uk_state = P_FREE;	/* nobody to reap it */
		}
	}
	cur->uk_exitcode = code;
	if (cur->uk_ppid == 0) {
		cur->uk_state = P_FREE;
		printf("\n[user exit %d]\n", code);
		mem_report();		/* the whole workload is gone: idle snapshot */
		/*
		 * S433: the run is over - dump the per-CPU summary here.
		 * `smpinfo` is a monitor command and the monitor is gone once
		 * the shell is running, so without this the switch counts of
		 * a finished soak could only be read by guessing when CPU 0
		 * first goes idle.  A/B runs (§7.7) compare exactly these
		 * numbers, so they have to be in the log.
		 * 跑完就在这里打一次每核汇总：`smpinfo` 是监视器命令，shell 一
		 * 起来监视器就没了，否则 soak 结束时的 switch 计数只能靠"CPU0
		 * 第一次空转"去猜。§7.7 的 A/B 对比用的正是这些数字。
		 */
		if (smp_enabled && ncpu > 1)
			smp_print();
		for (;;)
			hal_cpu_halt();
	}
	/*
	 * S425: if there is no parent left to wait for us, do not leave a
	 * zombie behind - free the slot now.  `reaped` means a parent was
	 * blocked in wait4() and already got the pid and status above.
	 */
	p = proc_find(cur->uk_ppid);
	if (reaped || p == 0 || p->uk_state == P_FREE ||
	    p->uk_state == P_EXITING)
		cur->uk_state = P_FREE;
	else
		cur->uk_state = P_ZOMBIE;
	proc_sched();
}

/*
 * A user-mode exception (SIGSEGV/SIGFPE/SIGILL/...).  os.md mechanism 1:
 * the application dies, the kernel survives.  The faulting process is
 * terminated with the signal recorded in p_termsig so wait4() reports
 * WIFSIGNALED; the scheduler then runs another thread.
 */
/* 中文：用户态异常（SIGSEGV 等）处理：记录 p_termsig、终止该进程所有线程并调用 proc_exit，保证应用死而内核存活 */
/* EN: Handle a user-mode exception: record p_termsig, terminate all threads and call proc_exit so the app dies but the kernel survives */
/*
 * S7.8.5: defined with the user_ok() walkers further down; the fault dump
 * below needs it and sits above them in the file.
 * 中文：与下面的 user_ok() 遍历器定义在一起；故障转储在文件中位置更靠上，故前置声明。
 */
static int user_pte_val(unsigned pdpa, unsigned va, unsigned *valp,
    const char *who);

/*
 * S7.8.5.4: read what the user stack actually holds at the fault.
 *
 * The wild jump has two very different causes and the fault tuple alone
 * cannot separate them: either one slot (a saved return address) was
 * overwritten, or the whole page was replaced by another page's contents
 * (which is also how `ls /bin` loses its argv in the same boot - the shell
 * reads its own variables out of a page that now belongs to someone else).
 * Printing the dwords around the user esp answers that: one bad slot means a
 * stray store, a page full of one repeated value means the page was reused
 * underneath.  Reading is safe here because the directory entry was just
 * checked present, and the window is closed with preemption off so the CR3
 * cannot change under the read.
 * 中文：把用户栈在故障时刻的真实内容打出来。野跳有两种完全不同的成因，单看
 * 故障三元组分不开：要么某个槽（保存的返回地址）被单独写坏，要么整页被换成了
 * 别人的页内容（同一批坏启动里 `ls /bin` 丢 argv 也是这个形态——shell 从一块已经
 * 属于别人的页里读自己的变量）。打印用户 esp 附近的若干双字即可分辨：单个坏槽
 * = 一次野写；整页都是同一个重复值 = 页在脚下被回收复用。因为页目录项刚验过
 * present，读是安全的；禁用抢占保证读的期间 CR3 不会被换走。
 */
static void
user_stack_dump(unsigned usp)
{
	unsigned a, val, base;
	int i, n = 24, printed = 0;

	if (usp < USER_LOAD || usp >= 0xC0000000)
		return;
	base = usp & ~3u;
	printf("  fault dump user esp %08x:", base);
	preempt_disable();
	for (i = 0; i < n; i++) {
		a = base + i * 4;

		if ((i == 0 || (a & (PAGE_SIZE - 1)) == 0) &&
		    (!user_pte_val(cur->uk_pd, a, &val, "faultdump.stack") ||
		    (val & PG_V) == 0)) {
			printf(" [%08x unmapped]", a);
			break;
		}
		printf(" %08x", *(volatile unsigned *)a);
		printed++;
	}
	preempt_enable();
	if (printed > 0)
		printf("\n");
}

/*
 * S7.8.5: fault-site dump.  "sig 11 eip 7200720" alone cannot say whether the
 * user page was replaced, never mapped, or mapped to the wrong frame, and the
 * difference decides where to look next.  Print the live PTE and the page
 * reference count for the three addresses that matter: the faulting va, the
 * faulting eip and the top of the user stack.
 * 中文：故障现场转储。只看到 "sig 11 eip 7200720" 无法判断用户页是被替换、从未
 * 映射，还是映射到了错误的物理帧，而这三者的下一步完全不同。这里打印三个地址
 * 的活 PTE 与页引用计数：出错的 va、出错的 eip、用户栈顶。
 */
static void
user_fault_dump(unsigned eip, unsigned va, unsigned usp)
{
	static const char *what[3] = { "va", "eip", "stack" };
	unsigned addr[3];
	unsigned val;
	unsigned *pd, pdi;
	int i, present = 0;

	/*
	 * S7.8.5: which directory are we even looking at?  "no page table"
	 * for the *stack top* means the directory lost its user entries (or
	 * cur->uk_pd points somewhere else).  Print the directory frame, how
	 * many user PDEs are present, and the two entries that matter.
	 * 中文：先确认看的是哪个页目录。连*用户栈顶*都没有页表，意味着目录里的用户项
	 * 没了（或者 cur->uk_pd 指到了别处）。打印目录物理帧、现有用户 PDE 个数，
	 * 以及两个关键项。
	 */
	pdi = (eip >> 22) & (USER_PDE_LIMIT - 1);
	preempt_disable();
	pd = map_page(SCRATCH_PD, cur->uk_pd);
	for (i = 0; i < USER_PDE_LIMIT; i++)
		if ((pd[i] & PG_V) != 0)
			present++;
	/*
	 * The three that matter: 0x20 is where an exec'd image lives, 0x2ff is
	 * the user stack.  0 is *normally* absent, so printing pde[0] earlier
	 * read as "the directory is empty" when it was not - list the text and
	 * stack entries plus the entry that covers eip, and the CR3 the CPU is
	 * actually running on.
	 * 中文：关键的三项：0x20 是 exec 映像所在，0x2ff 是用户栈；0 本来就该缺，
	 * 早先打印 pde[0] 会被误读成"目录是空的"。这里列出代码项、栈项、覆盖 eip
	 * 的那一项，以及 CPU 当前真正的 CR3。
	 */
	printf("  fault dump pd %08x cr3 %08x present-pde %d pde[20] %08x "
	    "pde[2ff] %08x pde[eip %x] %08x\n",
	    cur->uk_pd, hal_address_space_current(), present, pd[0x20],
	    pd[0x2ff], pdi, pd[pdi]);
	/*
	 * S7.8.5.5: which entries does the directory actually still have?  "3
	 * present" for a running shell is normal (text + data/heap + stack), so
	 * the count alone cannot say whether the space was freed under it -
	 * the indexes can: 0x20 is the image, 0x2f8..0x2ff the stack.
	 * 中文：目录到底还剩哪些项？活着的 shell 有 3 个 present 是正常的（代码 +
	 * 数据/堆 + 栈），单看个数分不出"地址空间被抽走"，看下标才行：0x20 是映像，
	 * 0x2f8..0x2ff 是栈。
	 */
	printf("  fault dump pde-present:");
	{
		int n = 0;

		for (i = 0; i < USER_PDE_LIMIT && n < 12; i++)
			if ((pd[i] & PG_V) != 0) {
				printf(" %x=%08x", i, pd[i]);
				n++;
			}
	}
	printf("\n");
	preempt_enable();

	addr[0] = va;
	addr[1] = eip;
	/*
	 * The stack page is the one holding usp, NOT 0xbfffff00: the user
	 * stack grows down from 0xc0000000, so a live usp of 0xbfbffe14 lives
	 * in PDE 0x2fe while 0x2ff is legitimately absent.  Dumping 0x2ff
	 * always said "no page table" and hid the real page.
	 * 中文：要看的是 usp 所在页，不是 0xbfffff00：用户栈从 0xc0000000 向下长，
	 * 活的 usp（0xbfbffe14）落在 PDE 0x2fe，0x2ff 本来就该缺。一直打 0x2ff
	 * 只会得到 "no page table"，把真正的页挡住了。
	 */
	addr[2] = usp != 0 ? usp : 0xbfffff00;
	for (i = 0; i < 3; i++) {
		unsigned a = addr[i] & ~(PAGE_SIZE - 1);

		if (!user_pte_val(cur->uk_pd, a, &val, "faultdump")) {
			printf("  fault dump %-5s %08x: no page table\n",
			    what[i], addr[i]);
			continue;
		}
		if ((val & PG_V) == 0) {
			printf("  fault dump %-5s %08x: PTE %08x not present\n",
			    what[i], addr[i], val);
			continue;
		}
		printf("  fault dump %-5s %08x: PTE %08x frame %x ref %d%s%s\n",
		    what[i], addr[i], val, val & PG_FRAME,
		    page_ref_get(val & PG_FRAME),
		    (val & PG_RW) ? " rw" : " ro",
		    (val & PG_COW) ? " cow" : "");
	}
	user_stack_dump(usp);
}

void
user_fault(int sig, unsigned eip, unsigned va, unsigned usp, unsigned err)
{
	int i;

	if (cur == 0) {
		printf("\nfault in kernel context: sig %d eip %x va %x\n",
		    sig, eip, va);
		for (;;)
			hal_cpu_halt();
	}
	/*
	 * S438: name the thread, not just the process.  pthmain has three
	 * threads with one pid, and "pid 2 sig 11 eip 1" says nothing about
	 * which of them jumped to address 1 - or whether the CPU believed it
	 * was running a TCB that another CPU had already resumed.  The TCB
	 * dump that follows answers exactly that.
	 * 中文：要指出线程而不只是进程。pthmain 有三个线程共用一个 pid，
	 * "pid 2 sig 11 eip 1" 完全看不出是哪一个跳到了地址 1——也看不出这颗 CPU
	 * 是不是在跑一个已经被别的核恢复过的 TCB。后面的 TCB 转储正是回答这个的。
	 */
	printf("\nuser fault: pid %d tid %d sig %d eip %x va %x "
	    "(cpu %d state %d oncpu %d rq %d)\n",
	    cur->uk_pid,
	    cur_thread != 0 ? cur_thread->t_tid : -1, sig, eip, va,
	    cpu_id(),
	    cur_thread != 0 ? cur_thread->t_state : -1,
	    cur_thread != 0 ? cur_thread->t_oncpu : -1,
	    cur_thread != 0 ? cur_thread->t_runq_cpu : -1);
	/*
	 * S462-diagnostic: the decisive split for the intermittent sig 11.
	 * `err` says whether this was a not-present fetch fault (P=0 -> the
	 * CPU's live page directory lacks the mapping) or a present write
	 * fault (P=1/W=1 -> the cow_fault path).  `live_pd vs ukpd` says
	 * whether the faulting CPU is running with the process's own address
	 * space: if they differ, the TCB was resumed on a core whose CR3 still
	 * points at the old/other directory (the S459 exec-vs-migration
	 * window), and the PTE "present RO" printed below belongs to a
	 * directory the faulting instruction never used.
	 */
	{
		unsigned livepd = hal_address_space_current();

		printf("  fault diag: err %x  live_cr3 %x  ukpd %x  "
		    "cr3==ukpd %d\n", err, livepd, cur->uk_pd,
		    livepd == cur->uk_pd);
	}
	kthread_dump_all("user fault");
	user_fault_dump(eip, va, usp);
	cur->uk_p_termsig = sig;
	/* a thread-fatal signal ends the whole process (os.md 9.2/9.4) */
	for (i = 0; i < nkthread; i++) {
		struct kthread *t = &kthreads[i];

		if (t->t_used && t->t_proc == cur && t->t_tid != cur->uk_pid) {
			sched_unrunnable(t, KT_ZOMBIE);
			t->t_exitcode = 128 + sig;
		}
	}
	proc_exit(0);
}

/* ---------------------------------------------------------------- signals */

static int	console_fg_pgrp = 1;

/*
 * S491: struct sigframe, SIGFRAME_MAGIC/SIZE and the eight-byte sigreturn
 * trampoline moved to <machine/sigframe.h> - the struct layout follows this
 * port's saved-register order and the trampoline is instruction encodings.
 * The generic code below only knows SIGTRAMP_LEN and SIGTRAMP_BYTES.
 */
#define	SIGTRAMP		SIGTRAMP_LEN

/* 0 = ignore, 1 = terminate, 2 = stop */
/* 中文：返回信号的默认动作：忽略、终止(1)或停止(2)，SIGCHLD/SIGCONT 等忽略，停止类信号返回 2 */
/* EN: Return a signal's default action: ignore, terminate (1) or stop (2); SIGCHLD/SIGCONT are ignored, stop signals return 2 */
static int
sig_default(int sig)
{

	switch (sig) {
	case SIGCHLD: case SIGCONT: case 16: case 23: case 28: case 29:
		return (0);
	case SIGSTOP: case SIGTSTP: case SIGTTIN: case SIGTTOU:
		return (2);
	default:
		return (1);
	}
}

/* 中文：向进程 p 发送信号：SIGCONT 恢复停止进程，否则置挂起位；阻塞进程被置可运行并收到 -EINTR */
/* EN: Send a signal to process p: SIGCONT resumes a stopped process, else set the pending bit; a blocked process becomes runnable with -EINTR */
static void
sig_send(struct process *p, int sig)
{

	if (p == 0 || p->uk_state == P_FREE || sig <= 0 || sig >= NSIG)
		return;
	if (sig == SIGCONT) {
		if (p->uk_state == P_STOPPED) {
			p->uk_state = P_RUN;
			p->uk_p_stopsig = 0;
			p->uk_p_cont = 1;
		}
		return;
	}
	p->uk_p_sig |= SIG_TO_MASK(sig);
	/*
	 * S425: SIGKILL must also reach a stopped process - it never runs, so
	 * it could never execute the default terminate action itself and sat
	 * there forever holding its process slot.
	 */
	if (p->uk_state == P_STOPPED) {
		if (sig == SIGKILL) {
			p->uk_state = P_RUN;
			p->uk_p_stopsig = 0;
		}
		return;
	}
	/* a blocked process gets EINTR and is made runnable again */
	if (p->uk_state == P_BLOCKED) {
		proc_wake(p);
		p->uk_regs.eax = (unsigned)-EINTR;
	}
}

/* 中文：向进程组 pgrp 的所有进程发送信号 */
/* EN: Send a signal to every process in process group pgrp */
static void
sig_send_pgrp(int pgrp, int sig)
{
	int i;

	for (i = 0; i < NPROC; i++)
		if (procs[i].uk_state != P_FREE && procs[i].p_pgrp == pgrp)
			sig_send(&procs[i], sig);
}

/* 中文：按 pid 向单个进程发送信号，找不到则忽略 */
/* EN: Send a signal to a single process by pid, ignoring it if not found */
static void
sig_send_pid(int pid, int sig)
{
	struct process *p = proc_find(pid);

	if (p != 0)
		sig_send(p, sig);
}

/* push a sigframe + trampoline on the user stack and point the frame at it */
/* 中文：在用户栈上压入 sigframe 与返回跳板（sigreturn 系统调用），把上下文改为信号处理入口；栈无效返回 -1 */
/* EN: Push a sigframe and sigreturn trampoline on the user stack and redirect context to the handler; returns -1 for a bad stack */
static int
sig_setup(struct process *p, struct sysregs *r, int sig)
{
	static const unsigned char tramp[SIGTRAMP_LEN] = SIGTRAMP_BYTES;
	struct sigframe *fp;
	unsigned sp = tf_sp(r) & ~3u;
	unsigned stub;
	int i;

	sp -= SIGFRAME_SIZE;
	if (sp < 0x08000000 || !user_ok(sp, SIGFRAME_SIZE))
		return (-1);
	fp = (struct sigframe *)sp;
	fp->magic = SIGFRAME_MAGIC;
	fp->sig = sig;
	fp->mask = p->uk_p_sigmask;
	sf_ret(fp) = tf_sysno(r); sf_arg1(fp) = tf_arg1(r); sf_arg2(fp) = tf_arg2(r); sf_arg3(fp) = tf_arg3(r);
	sf_arg4(fp) = tf_arg4(r); sf_arg5(fp) = tf_arg5(r); fp->ebp = r->ebp;
	fp->ds = r->ds; fp->es = r->es;
	sf_pc(fp) = tf_pc(r); fp->cs = r->cs; fp->eflags = r->eflags;
	sf_sp(fp) = tf_sp(r); fp->ss = r->ss;

	sp -= SIGTRAMP;
	stub = sp;
	{
		unsigned char *d = (unsigned char *)sp;

		for (i = 0; i < SIGTRAMP; i++)
			d[i] = tramp[i];
	}
	sp -= 4;
	*(unsigned *)sp = (unsigned)sig;	/* handler argument */
	sp -= 4;
	*(unsigned *)sp = stub;			/* return address -> trampoline */

	tf_sp(r) = sp;
	tf_pc(r) = p->uk_p_sighand[sig];
	tf_ret(r) = (unsigned)sig;
	/* the handler runs with the signal blocked (no SA_NODEFER) */
	p->uk_p_sigmask |= SIG_TO_MASK(sig);
	return (0);
}

/* 中文：停止进程：置 P_STOPPED 与停止信号，并唤醒带 WUNTRACED 等待的父进程写入停止状态 */
/* EN: Stop a process: set P_STOPPED and the stop signal, then wake a WUNTRACED-waiting parent with the stop status */
static void
sig_stop(struct process *p, int sig)
{
	struct process *pp;

	p->uk_state = P_STOPPED;
	p->uk_p_stopsig = sig;
	pp = proc_find(p->uk_ppid);
	if (pp != 0 && pp->uk_state == P_BLOCKED && pp->uk_wait_status != 0 &&
	    (pp->uk_wait_options & WUNTRACED) &&
	    (pp->uk_wait_pid == 0 || pp->uk_wait_pid == p->uk_pid) &&
	    user_ok(pp->uk_wait_status, 4)) {
		int st = ((sig & 0xff) << 8) | 0x7f;

		/*
		 * S7.8.2: same treatment as the exit path -- write the 4-byte
		 * stop status through the SCRATCH windows, and only fall back
		 * to the CR3 switch for a COW page.
		 */
		/* 中文：S7.8.2：与退出路径同理——停止状态这 4 字节经 SCRATCH 窗口写入，仅 COW 页回退到切 CR3。 */
		if (user_copy_noswitch(pp->uk_pd, pp->uk_wait_status,
		    &st, 4, 1) != 0) {
			hal_address_space_activate(pp->uk_pd);
			*(int *)pp->uk_wait_status = st;
			hal_address_space_activate(cur->uk_pd);
		}
		pp->uk_regs.eax = p->uk_pid;
		proc_wake(pp);
	}
}

/*
 * Deliver at most one signal per return to user mode.  The caller must run
 * with the target process's page directory loaded.
 */
/* 中文：返回用户态前投递至多一个信号：处理 SIGCONT/忽略/捕获/默认动作，默认终止则退出或置僵尸；调用前须已加载目标页目录 */
/* EN: Deliver at most one pending signal before returning to user mode: handle SIGCONT/ignore/catch/default, terminating or zombifying as needed; caller must have the target PD loaded */
static void
sig_deliver(struct process *p, struct sysregs *r)
{
	int sig;
	unsigned pend, mask;
	struct kthread *t = 0;

	if (cur_thread != 0 && cur_thread->t_proc == p)
		t = cur_thread;
	else if (p->uk_p_thread != 0)
		t = p->uk_p_thread;
	mask = (t != 0) ? t->t_sigmask : p->uk_p_sigmask;
	for (;;) {
		pend = (p->uk_p_sig | (t != 0 ? t->t_sig : 0)) & ~mask;
		pend |= (p->uk_p_sig | (t != 0 ? t->t_sig : 0)) &
		    (SIG_TO_MASK(SIGKILL) | SIG_TO_MASK(SIGSTOP));
		if (pend == 0)
			return;
		for (sig = 1; sig < NSIG; sig++)
			if (pend & SIG_TO_MASK(sig))
				break;
		if (sig >= NSIG)
			return;
		p->uk_p_sig &= ~SIG_TO_MASK(sig);
		if (t != 0)
			t->t_sig &= ~SIG_TO_MASK(sig);

		if (sig == SIGCONT) {
			if (p->uk_p_stopsig != 0) {
				p->uk_p_stopsig = 0;
				p->uk_state = P_RUN;
			}
			continue;
		}
		if (p->uk_p_sigignore & SIG_TO_MASK(sig))
			continue;
		if ((p->uk_p_sigcatch & SIG_TO_MASK(sig)) && r != 0 &&
		    sig_setup(p, r, sig) == 0)
			return;
		if (sig_default(sig) == 2) {
			sig_stop(p, sig);
			return;
		}
		if (sig_default(sig) == 0)
			continue;
		/* terminate */
		if (p != cur) {
			/*
			 * S425: unreachable today - both callers pass the
			 * process they just loaded (proc_sched and the
			 * syscall-exit path hand in `cur`).  The old code set
			 * P_ZOMBIE here, which is a half exit: no fd close,
			 * no IPC port release, no TCB teardown, no address
			 * space free.  Route the signal back through the
			 * normal pending path so the target exits through
			 * proc_exit() on its own CPU instead.
			 */
			sig_send(p, sig);
			return;
		}
		p->uk_p_termsig = sig;
		proc_exit(sig);		/* never returns */
	}
}
/* 中文：wait4 实现：回收指定（或任意）僵尸/停止子进程并写状态，无子进程返回 ECHILD，WNOHANG 立即返回，否则阻塞调度 */
/* EN: wait4 implementation: reap a specific (or any) zombie/stopped child and write status; ECHILD if none, WNOHANG returns immediately, else block and schedule */
/*
 * S434: one reap attempt for do_wait4(); returns 1 when it produced a result
 * in r->eax.  Split out of do_wait4() so the wait path can run the *same*
 * scan twice: once before blocking (fast path) and once after publishing
 * P_BLOCKED.  See the comment at the second call - that re-check is what
 * closes the check-then-block race with proc_exit() on another CPU.
 */
static int
wait4_reap(struct process *self, int want, unsigned statusp, int options,
    struct sysregs *r)
{
	struct process *p;
	int i, pid;

	for (i = 0; i < NPROC; i++) {
		p = &procs[i];
		if (p->uk_state == P_FREE || p->uk_ppid != self->uk_pid)
			continue;
		if (want > 0 && p->uk_pid != want)
			continue;
		pid = p->uk_pid;
		if (p->uk_state == P_ZOMBIE) {
			if (statusp != 0 && user_ok(statusp, 4))
				*(int *)statusp = p->uk_p_termsig ?
				    (p->uk_p_termsig & 0x7f) :
				    ((p->uk_exitcode & 0xff) << 8);
			p->uk_state = P_FREE;
			tf_ret(r) = pid;
			return (1);
		}
		if (p->uk_state == P_STOPPED && (options & WUNTRACED)) {
			if (statusp != 0 && user_ok(statusp, 4))
				*(int *)statusp =
				    ((p->uk_p_stopsig & 0xff) << 8) | 0x7f;
			tf_ret(r) = pid;
			return (1);
		}
	}
	return (0);
}

static int
do_wait4(int want, unsigned statusp, int options, struct sysregs *r)
{

	/*
	 * S463: loop, and only ever return a *reaped* child (or an error).
	 *
	 * The old code blocked, and after being woken it fell straight through
	 * to `r->eax = 0; return 0` - a successful return with no status,
	 * which POSIX forbids without WNOHANG.  Whoever called it (ash's
	 * waitpid, libc wait4) then sees "resumed but nothing happened" and
	 * comes straight back: one command in this port measured the shell at
	 * 20 002 context switches and ~20 000 kernel entries for a single
	 * `fdbench t 1`, i.e. one syscall + one switch per wakeup.
	 * 中文：循环，且只在**真的回收到子进程**（或出错）时才返回。原代码阻塞，
	 * 被唤醒后直接落到 `r->eax = 0; return 0`——没有 WNOHANG 却"成功返回且无
	 * 状态"，POSIX 不允许。调用方（ash 的 waitpid、libc wait4）因此认为
	 * "醒了但什么都没发生"，立刻再进来一次：本端口实测一条 `fdbench t 1`
	 * 就让 shell 付出 20 002 次上下文切换、约 2 万次内核入口，即每次唤醒
	 * 一次系统调用加一次切换。
	 */
	for (;;) {
		if (wait4_reap(cur, want, statusp, options, r))
			return (0);
		if (proc_children(cur->uk_pid) == 0) {
			tf_ret(r) = (unsigned)-ECHILD;
			return (0);
		}
		if (options & WNOHANG) {
			tf_ret(r) = 0;
			return (0);
		}
		cur->uk_regs = *r;
		cur->uk_wait_pid = (want > 0) ? want : 0;
		cur->uk_wait_status = statusp;
		cur->uk_wait_options = options;
		kthread_block_tcb(0);
		/*
		 * S434: re-check *after* publishing P_BLOCKED.
		 *
		 * The scan above and the block below are two steps, and a child
		 * running on another CPU can exit in between: proc_exit() only
		 * wakes a parent that is already P_BLOCKED, so it looked at us
		 * while we were still P_RUN, found nobody to wake, and went away.
		 * We would then sleep with a zombie child and no waker - the shell
		 * of every soak loop hung at the "wait for the last command" step,
		 * with all 8 CPUs idle.
		 *
		 * With P_BLOCKED published, an exit from here on *does* wake us
		 * (proc_wake() restores the TCB to KT_RUNNABLE), so one re-scan
		 * closes the window from both sides: anything that happened before
		 * it, we find here; anything after it, finds us.
		 *
		 * Same BKL note as the first call: this is still inside the
		 * syscall, no lock is held across a context switch.
		 */
		if (wait4_reap(cur, want, statusp, options, r)) {
			proc_wake(cur);		/* undo the block we just took */
			return (0);
		}
		proc_sched();
		/*
		 * S463: woken without a reapable child (a spurious wakeup, a
		 * stopped sibling, another waiter).  Block again instead of
		 * reporting success with no status.
		 * 中文：唤醒后仍没有可回收的子进程（伪唤醒、兄弟进程被停止、别的等待
		 * 者）。重新阻塞，而不是"无状态的成功返回"。
		 */
	}
}


/* ---- S13: render the process table for the /dev/ps pseudo file ---- */

/* 中文：把字符串 s 追加到缓冲区 buf 的偏移 o 处（留一字节余量），返回新偏移 */
/* EN: Append string s to buffer buf at offset o (leaving one byte of slack), returning the new offset */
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
/* EN: Render the process table text for /dev/ps: list pid, ppid, pgrp, state and comm per process, NUL-terminate and return the length */
static int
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

/* --------------------------------------------------------------- syscalls */
/* Absolutize a path argument once, here in the syscall layer. */
/* 中文：在系统调用层把用户路径参数 uptr 读入 rel 并用当前 cwd 绝对化到 buf，读取失败返回 -EFAULT */
/* EN: Read a user path argument at uptr into rel and absolutize it against the current cwd into buf; returns -EFAULT on read failure */
static int
path_arg(unsigned uptr, char *buf, unsigned len)
{
	char rel[128];

	if (user_str(uptr, rel, sizeof(rel)) < 0)
		return (-EFAULT);
	return (vfs_absolutize(cur->uk_p_cwd, rel, buf, len));
}



/*
 * S7.8.5: read ONE user PTE and return its value, never the pointer.
 *
 * user_pte_ptr_pa() maps the page table that holds `va` into SCRATCH_PT and
 * returns a pointer into that window.  SCRATCH_PT is per-CPU scratch space,
 * not per-thread: if a clock tick preempts the walker between the map and the
 * dereference, the next thread on this CPU repoints the window and the
 * resumed walker reads a PTE out of an unrelated page table.  A misread
 * "not present" is not harmless - user_ok() then calls demand_page(), which
 * installs a fresh zero page over a live user page: argv strings turn into
 * zeros (`ls /bin` exec'd with argc 0) and a later return through that page
 * jumps into whatever the page now holds (the shell died at eip 7200720, a
 * page-free-list pointer).  So the window is entered with preemption off and
 * only a VALUE leaves it.
 * 中文：S7.8.5：只读取一个用户 PTE 的值，绝不把指针带出窗口。
 *
 * user_pte_ptr_pa() 把 va 所在页表映射进 SCRATCH_PT 并返回窗口内指针。
 * SCRATCH_PT 是每 CPU 的暂存区而非每线程：时钟中断在"映射"与"解引用"之间
 * 切走遍历者，下一个线程就会把窗口改指，恢复执行的遍历者读到的是别的页表
 * 里的 PTE。误判成"不存在"并非无害——user_ok() 随后调用 demand_page()，
 * 在活着的用户页上装一张新的零页：argv 字符串变成 0（`ls /bin` 以 argc 0
 * 执行），之后从该页返回就跳到页里现在的内容（shell 死在 eip 7200720，
 * 一个页空闲链指针）。因此进窗口前关抢占，只把"值"带出来。
 */
static int
user_pte_val(unsigned pdpa, unsigned va, unsigned *valp, const char *who)
{
	unsigned *pt;
	unsigned pti, ptpa, val = 0;
	int ok = 0;

	preempt_disable();
	pti = user_pte_ptr_pa(pdpa, va, &pt, &ptpa);
	if (pt != 0) {
		scratch_probe(ptpa, who);
		val = pt[pti];
		ok = 1;
	}
	preempt_enable();
	*valp = val;
	return (ok);
}

/* 中文：校验用户缓冲 [p,p+len) 可读：逐页检查映射，必要时补页/COW 私有化，全部有效返回 1，否则 0 */
/* EN: Validate that user buffer [p,p+len) is readable: check each page's mapping, demand-fault/COW as needed, return 1 if all valid else 0 */
static int
user_ok(unsigned p, unsigned len)
{
	unsigned a;

	if (len == 0)
		return (1);
	if (p < USER_LOAD || p >= 0xC0000000)
		return (0);
	if (len > 0xC0000000 - p)
		return (0);
	/*
	 * Walk the page tables instead of trusting the address range: a bad
	 * pointer inside the user window must return EFAULT, not fault in the
	 * kernel (os.md mechanism 1, access_ok + copy_from_user).
	 */
	for (a = p; a < p + len; a = (a + PAGE_SIZE) & ~(PAGE_SIZE - 1)) {
		unsigned val;

		if (!user_pte_val(cur->uk_pd, a, &val, "user_ok") ||
		    (val & PG_V) == 0) {
			/*
			 * A legal heap address below brk is demand-paged here,
			 * so syscall buffers on untouched heap work without a
			 * user fault; anything else is EFAULT.
			 * brk 以下的合法堆地址在此按需映射，系统调用缓冲区
			 * 可直接使用未触碰的堆页；其它地址仍返回 EFAULT。
			 */
			if (!zcomp_refault(a) && !demand_page(a) &&
			    !mmap_fault(a & ~(PAGE_SIZE - 1)))
				return (0);
			if (!user_pte_val(cur->uk_pd, a, &val, "user_ok.demand") ||
			    (val & PG_V) == 0)
				return (0);
		}
		if ((val & PG_COW) != 0) {
			/* output paths write here: give the page a private copy */
			if (!user_page_fault(a, 7))
				return (0);
			if (!user_pte_val(cur->uk_pd, a, &val, "user_ok.cow") ||
			    (val & PG_V) == 0)
				return (0);
		}
	}
	return (1);
}

/* Like user_ok(), but the kernel is going to write: the PTE must be RW. */
/* 中文：校验用户缓冲可写：在 user_ok 基础上额外要求每页 PTE 具 PG_RW，全部满足返回 1 */
/* EN: Validate that a user buffer is writable: on top of user_ok, additionally require PG_RW on every page's PTE, returning 1 if all satisfied */
static int
user_ok_w(unsigned p, unsigned len)
{
	unsigned a;

	if (!user_ok(p, len))
		return (0);
	for (a = p; a < p + len; a = (a + PAGE_SIZE) & ~(PAGE_SIZE - 1)) {
		unsigned val;

		if (!user_pte_val(cur->uk_pd, a, &val, "user_ok_w") ||
		    (val & PG_RW) == 0)
			return (0);
	}
	return (1);
}

/*
 * Page-validating user copies (os.md mechanism 1).  Named ucopy* to avoid
 * the 4.5BSD locore.s copyin/copyout assembly, which uses pcb_onfault and
 * is not wired into this port; the contract is the same: 0 or -EFAULT.
 */
/* 中文：校验用户地址后从用户缓冲拷贝 len 字节到内核 kaddr，成功返回 0，否则 -EFAULT */
/* EN: After validating the user address, copy len bytes from user buffer into kernel kaddr; returns 0 or -EFAULT */
static int
ucopyin(void *udaddr, void *kaddr, unsigned len)
{

	if (!user_ok((unsigned)udaddr, len))
		return (-EFAULT);
	bcopy(udaddr, kaddr, len);
	return (0);
}

/* 中文：校验用户地址可写后从内核 kaddr 拷贝 len 字节到用户缓冲，成功返回 0，否则 -EFAULT */
/* EN: After validating the user address is writable, copy len bytes from kernel kaddr into the user buffer; returns 0 or -EFAULT */
static int
ucopyout(void *kaddr, void *udaddr, unsigned len)
{

	if (!user_ok_w((unsigned)udaddr, len))
		return (-EFAULT);
	bcopy(kaddr, udaddr, len);
	return (0);
}

/*
 * S16: wall clock.  The kernel has no clock interrupt handler wired up, so
 * read the CMOS RTC directly instead: registers are indexed through port
 * 0x70 and read from 0x71 by rtcin() in locore.s.  The RTC holds local time
 * (the host's time zone); we hand it out as UTC until a timezone table
 * exists.  Sub-second resolution is not available, hence tv_usec = 0.
 */
extern unsigned char rtcin(int);

/* 中文：把 CMOS RTC 的 BCD 编码字节 v 转换为十进制整数 */
/* EN: Convert a BCD-encoded CMOS RTC byte v into a decimal integer */
static int
rtc_bcd(int v)
{

	return ((v & 0xf) + (v >> 4) * 10);
}

/* 中文：把年月日 (y,m,d) 换算为自 1970-01-01 起的天数，考虑闰年 */
/* EN: Convert a date (y,m,d) into days since 1970-01-01, accounting for leap years */
static long
rtc_days(int y, int m, int d)
{
	static const int mdays[12] = { 0, 31, 59, 90, 120, 151, 181, 212, 243,
	    273, 304, 334 };
	long days = 0;
	int i, leap;

	for (i = 1970; i < y; i++) {
		leap = (i % 4 == 0 && (i % 100 != 0 || i % 400 == 0));
		days += 365 + leap;
	}
	days += mdays[m - 1];
	if (m > 2 && (y % 4 == 0 && (y % 100 != 0 || y % 400 == 0)))
		days++;
	days += d - 1;
	return (days);
}

/* 中文：直接从 CMOS RTC 读取当前时间并换算为 Unix 纪元秒数，处理 12/24 小时与 BCD/二进制格式，非法日期返回 0 */
/* EN: Read the current time directly from the CMOS RTC and convert to Unix epoch seconds, handling 12/24-hour and BCD/binary formats; invalid dates return 0 */
static long
rtc_epoch(void)
{
	int sec, min, hour, day, mon, year, i;
	unsigned char sb;

	/* wait for the update-in-progress flag to clear */
	for (i = 0; i < 1000000; i++)
		if ((rtcin(0x0a) & 0x80) == 0)
			break;
	sb = rtcin(0x0b);
	sec = rtcin(0x00);
	min = rtcin(0x02);
	hour = rtcin(0x04);
	day = rtcin(0x07);
	mon = rtcin(0x08);
	year = rtcin(0x09);
	if ((sb & 0x02) == 0 && (hour & 0x80) != 0)	/* 12-hour clock, PM */
		hour = (hour & 0x7f) + 12;
	if ((sb & 0x04) == 0) {				/* BCD, not binary */
		sec = rtc_bcd(sec);
		min = rtc_bcd(min);
		hour = rtc_bcd(hour);
		day = rtc_bcd(day);
		mon = rtc_bcd(mon);
		year = rtc_bcd(year);
	}
	if (mon < 1 || mon > 12 || day < 1 || day > 31)
		return (0);
	return (rtc_days(year + 2000, mon, day) * 86400L +
	    hour * 3600L + min * 60L + sec);
}

/*
 * Fill a 4.4BSD i386 `struct stat` (96 bytes):
 *	0 dev, 4 ino, 8 mode(16), 10 nlink(16), 12 uid, 16 gid, 20 rdev,
 *	24 atimespec, 32 mtimespec, 40 ctimespec,
 *	48 size(64), 56 blocks(64), 64 blksize, 68 flags, 72 gen,
 *	76 lspare, 80 qspare[2]
 */
#define	STAT_SIZE	96

/* 中文：填充 4.4BSD i386 struct stat（96 字节）：清零后置 dev/ino/mode/nlink/size/blksize 等字段 */
/* EN: Fill a 4.4BSD i386 struct stat (96 bytes): zero it then set dev/ino/mode/nlink/size/blksize fields */
static void
fill_stat(unsigned mode, unsigned size, unsigned *sb)
{
	char *p = (char *)sb;
	int i;

	for (i = 0; i < STAT_SIZE; i++)
		p[i] = 0;
	*(unsigned *)(p + 0) = 0;		/* st_dev */
	*(unsigned *)(p + 4) = 1;		/* st_ino */
	*(unsigned short *)(p + 8) = (unsigned short)mode;
	*(unsigned short *)(p + 10) = 1;	/* st_nlink */
	*(unsigned *)(p + 48) = size;		/* st_size */
	*(unsigned *)(p + 52) = 0;
	*(unsigned *)(p + 64) = 4096;		/* st_blksize */
}

/*
 * EN: Is this page directory still mapped by another live process?  vfork
 * shares one between parent and child until the child execs, so the child
 * must not release it.
 * 中文：这个页目录是否还被别的活进程映射着？vfork 在子进程 exec 之前父子共用
 * 一个页目录，所以子进程不能把它释放掉。
 */
static int
pd_shared_with_other(unsigned pdpa, struct process *self)
{
	int i;

	for (i = 0; i < NPROC; i++) {
		struct process *q = &procs[i];

		if (q == self || q->uk_state == P_FREE || q->uk_pd != pdpa)
			continue;
		return (1);
	}
	return (0);
}

/* 中文：exec 核心：经 VFS 读取可执行文件到内核窗口，从用户态复制 argv/envp，构建新映像并切换地址空间与上下文；vfork 子进程唤醒父进程 */
/* EN: exec core: read the executable via VFS into a kernel window, copy argv/envp from user, build a new image and switch address space and context; a vfork child wakes its parent */
static int
exec_image(const char *path, unsigned uargv, unsigned uenvp, struct sysregs *r)
{
	struct file *f;
	const unsigned char *img;
	unsigned len;
	unsigned pd, entry, esp, oldpd;
	char *argv[MAXARG], *envp[MAXENV];
	static char argbuf[1024];
	int argc = 0, envc = 0;
	unsigned p, n;
	char *b = argbuf;

	/*
	 * Prefer the ISO9660 root: S4 moved /sbin/init and /bin/sh onto the
	 * CD.  The embedded ramfs images stay as a fallback for a kernel
	 * booted without a disc.
	 */
	f = 0;
	{
		struct vnode *vp = 0;
		unsigned char *buf;
		int rv;

		if (vfs_namei(path, &vp) < 0 || vp->type != VREG)
			return (-ENOENT);
		len = vp->size;
		buf = cd_map(len);
		if (buf == 0) {
			vn_put(vp);
			return (-ENOMEM);
		}
		rv = vp->ops->read(vp, 0, buf, len);
		if (rv < 0 || (unsigned)rv != len) {
			vn_put(vp);
			return (-EIO);
		}
		printf("execve %s: via vnode (%d bytes)\n", path, len);
		img = buf;
		vn_put(vp);
	}

	if (uargv != 0) {
		while (argc < MAXARG && user_word(uargv, &p) == 0 && p != 0) {
			n = user_str(p, b, 128);
			if ((int)n < 0)
				return (-EFAULT);
			argv[argc++] = b;
			b += n + 1;
			uargv += 4;
		}
	}
	envp[envc++] = "PATH=/bin:/sbin";

	pd = build_image(img, len, &entry, argv, argc, envp, envc, &esp);
	/* S17: the old address space is replaced, drop its mmap references */
	mmap_teardown(cur);
	/*
	 * S432: remember the address space being replaced.  It used to be
	 * overwritten here and never released, so every execve() leaked its
	 * page directory and all of its page tables back to nobody: measured
	 * at 12 pages (48 KB) per execve on this kernel, which is why a soak
	 * of 200 vs 400 identical rounds grew 8455 -> 15655 pages in use.
	 * S432：记下被替换掉的地址空间。原来这里直接覆盖、从不释放，于是每次
	 * execve() 都漏掉一整个页目录和它的全部页表：实测每次约 12 页（48KB），
	 * 200 轮与 400 轮同样负载下"在用页"从 8455 涨到 15655，正是这个比例。
	 */
	oldpd = cur->uk_pd;
	cur->uk_pd = pd;
	cur->uk_brk_mapped = USER_HEAP_START;
	printf("execve %s: entry %x esp %x pd %x argc %d\n",
	    path, entry, esp, pd, argc);
	hal_address_space_activate(pd);
	cur_pd = pd;
	/*
	 * Only release it once CR3 is on the new space (free_address_space()
	 * requires that) and only when nobody else still maps it: a vfork
	 * child shares its parent's directory, and the parent is resumed from
	 * this very function a few lines below.
	 * 只有 CR3 已经切到新空间（free_address_space() 要求这一点）、且没有
	 * 别人还映射着它时才释放：vfork 的子进程与父进程共用同一个页目录，而
	 * 父进程正是在下面几行被恢复的。
	 */
	{
		unsigned pr, v20, v2ff;

		v20 = pd_peek(pd, 0x20, &pr);
		v2ff = pd_peek(pd, 0x2ff, &pr);
		printf("execve watch pd %x before-free pde20 %x pde2ff %x present %d\n",
		    pd, v20, v2ff, pr);
	}
	if (oldpd != 0 && oldpd != pd && oldpd != (unsigned)IdlePTD &&
	    !cur->uk_pd_pinned && !pd_shared_with_other(oldpd, cur))
		free_address_space(oldpd, "execve");
	{
		unsigned pr, v20, v2ff;

		v20 = pd_peek(pd, 0x20, &pr);
		v2ff = pd_peek(pd, 0x2ff, &pr);
		printf("execve watch pd %x after-free  pde20 %x pde2ff %x present %d\n",
		    pd, v20, v2ff, pr);
	}
	tf_pc(r) = entry;
	tf_sp(r) = esp;
	tf_ret(r) = 0;
	if (cur->uk_vfork_child) {
		struct process *pp = proc_find(cur->uk_ppid);

		cur->uk_vfork_child = 0;
		if (pp != 0 && pp->uk_state == P_BLOCKED && pp->uk_vfork_wait) {
			pp->uk_vfork_wait = 0;
			pp->uk_regs.eax = cur->uk_pid;
			proc_wake(pp);
			cur->uk_regs = *r;
			cur->uk_state = P_RUN;
			/*
			 * S435: the vfork child has just become runnable in
			 * user mode (the image is built and *r holds its entry
			 * point), but it is still KT_RUNNING on this CPU.  This
			 * function then jumps straight into the parent, so the
			 * child must be put back on a run queue *before* the
			 * switch - exactly the "switching away from t" case
			 * sched_leave() exists for.  Leaving it KT_RUNNING with
			 * t_runq_cpu == -1 produced the test_proc stop:
			 * `tid 3 pid 3 user state 4+cs oncpu 0 rq -1` next to a
			 * blocked parent, and sched_rq_sweep() cannot repair it
			 * any more (S435 only requeues *unowned* TCBs, and this
			 * one still names cpu0 as its owner).
			 * 中文：vfork 子进程此时已经可进用户态（映像已建好，*r 里就是
			 * 入口），但状态仍是本核的 KT_RUNNING。下面直接跳到父进程，所以
			 * 必须在切换前把子进程放回运行队列——正是 sched_leave() 的
			 * "本核正从 t 切走"场景。若留成 KT_RUNNING / rq -1，就是
			 * test_proc 的停机现场：父进程已阻塞，子进程
			 * `state 4+cs oncpu 0 rq -1`，而 S435 的 sweep 只补"无主"的
			 * TCB，它的属主仍写着 cpu0，永远修不到。
			 */
			/*
			 * The BKL is a spinlock, so holding it also bumped this
			 * TCB's t_preempt_cnt (KT_CRITICAL_SECTION).  The normal
			 * syscall return releases it at syscall_dispatch()'s
			 * exit, but this path never goes there: it jumps
			 * straight into the parent.  Drop it here, while
			 * cur_thread is still the child, or the child would keep
			 * preempt_cnt 1 forever and could never be preempted
			 * (the trace showed `running tid 3 state 4 cs 1`).
			 * 中文：BKL 是自旋锁，持有它同时抬高了本 TCB 的
			 * t_preempt_cnt（KT_CRITICAL_SECTION）。正常系统调用在
			 * syscall_dispatch() 出口释放，但这条路径直接跳进父进程、根本
			 * 不经过那里。必须趁 cur_thread 还是子进程时放掉，否则子进程
			 * 的 preempt_cnt 永远是 1，再也无法被抢占（轨迹里的
			 * `running tid 3 state 4 cs 1` 就是它）。
			 */
			smp_bkl_drop();
			sched_leave(cur_thread, cpu_id());
			/*
			 * S437: the direct jump is only safe when this CPU can
			 * claim the parent's TCB.  With placement on, the parent
			 * may still be owned by the CPU it blocked on; claiming
			 * would fail, and resuming it here would put two CPUs on
			 * one kernel stack.  In that case leave it queued for
			 * its owner and let this child return from execve into
			 * its new image - the normal syscall exit does the rest.
			 * 中文：只有本核能 claim 父 TCB 时才能直接跳。开了投放后，
			 * 父进程可能仍属于它阻塞时所在的核；claim 会失败，从这里
			 * resume 就是两核同栈。失败时把它留给属主核排队，本子进程
			 * 按正常 execve 返回到新映像即可。
			 */
			if (pp->uk_p_thread != 0 &&
			    sched_running(pp->uk_p_thread, cpu_id())) {
				cur = pp;
				cur_thread = pp->uk_p_thread;
				hal_kernel_stack_set(cur_thread->t_stack_top);
				resume_user(pp->uk_pd, &pp->uk_regs);
			}
		}
	}
	return (0);
}


/*
 * Canonical console input for fd 0: echo, erase (BS/DEL), kill (^U),
 * word-erase (^W) and EOF (^D on an empty line).
 */
/* 中文：控制台 fd 0 的规范输入：回显并处理退格、^U 清行、^W 清词、^D EOF，以及 ^C/^Z/^\ 向前台进程组发信号 */
/* EN: Canonical console input for fd 0: echo with backspace, ^U kill-line, ^W kill-word, ^D EOF and ^C/^Z/^\ signals to the foreground pgrp */
static int
console_read(char *buf, unsigned len)
{
	unsigned i = 0;
	int c;

	while (i < len - 1) {
		/*
		 * §7.2.1 item 6: poll for a character with the BKL released.
		 *
		 * This loop can spin for as long as the user takes to type,
		 * and it used to spin holding the BKL -- on SMP a shell
		 * waiting at a prompt starved every other CPU for the whole
		 * idle period.  The keyboard ring needs no new lock to make
		 * this safe: pccngetc() already runs under spltty(), which
		 * masks the keyboard IRQ for the duration of the sgetc(), so
		 * the ring's head/tail can never be observed half updated.
		 * Everything that does need the BKL -- the line-discipline
		 * buffer, the echo and the ^C/^Z/^\ signal delivery to the
		 * foreground pgrp -- happens after smp_bkl_enter() below.
		 * 中文：§7.2.1 第 6 条：等按键时放掉 BKL。这个循环可能停到用户敲键
		 * 为止，原来一直持着 BKL，SMP 下一个停在提示符的空闲 shell 会把其它
		 * 核全饿死。键盘环形缓冲不需要新锁：pccngetc() 本来就在 spltty() 里
		 * 做 sgetc()，取字符期间键盘 IRQ 被屏蔽，head/tail 不会被看到半更新。
		 * 真正需要 BKL 的部分（行规程缓冲、回显、向台前进程组发 ^C/^Z/^\）
		 * 都在 smp_bkl_enter() 之后。
		 */
		smp_bkl_drop();
		/*
		 * S438: stamp *after* the drop.  smp_bkl_drop() ends in
		 * smp_bkl_exit(), which clears this CPU's breadcrumb on the way
		 * out of the kernel body - stamping before it would erase the
		 * very fact we want to see ("this CPU is not stuck, it is
		 * polling the keyboard"), and the idle dump showed `where 0`
		 * for a CPU that was plainly spinning in here.
		 * 中文：必须在放锁*之后*写面包屑。smp_bkl_drop() 最终走
		 * smp_bkl_exit()，而后者会在离开内核体时清掉本核的面包屑——放在
		 * 前面写等于立刻自我擦除，空闲转储于是对一个明明在这里自旋等键的核
		 * 显示 `where 0`。
		 */
		SCHED_WHERE(5);		/* waiting for a key, BKL released */
		do {
			c = cngetc();
		} while (c == 0);
		smp_bkl_enter();
		SCHED_WHERE(2);
		if (c == '\r' || c == '\n') {
			cnputc('\n');
			buf[i++] = '\n';
			break;
		}
		if (c == '\b' || c == 0x7f) {
			if (i > 0) {
				i--;
				cnputc('\b');
				cnputc(' ');
				cnputc('\b');
			}
			continue;
		}
		if (c == 0x15) {		/* ^U: kill line */
			while (i > 0) {
				i--;
				cnputc('\b');
				cnputc(' ');
				cnputc('\b');
			}
			continue;
		}
		if (c == 0x17) {		/* ^W: kill word */
			while (i > 0 && (buf[i - 1] == ' ' || buf[i - 1] == '\t')) {
				i--;
				cnputc('\b');
				cnputc(' ');
				cnputc('\b');
			}
			while (i > 0 && buf[i - 1] != ' ' && buf[i - 1] != '\t') {
				i--;
				cnputc('\b');
				cnputc(' ');
				cnputc('\b');
			}
			continue;
		}
		if (c == 0x04)			/* ^D: EOF on an empty line */
			break;
		if (c == 0x03) {		/* ^C: SIGINT to the foreground pgrp */
			cnputc('^');
			cnputc('C');
			cnputc('\n');
			sig_send_pgrp(console_fg_pgrp, SIGINT);
			return (-EINTR);
		}
		if (c == 0x1a) {		/* ^Z: SIGTSTP */
			cnputc('^');
			cnputc('Z');
			cnputc('\n');
			sig_send_pgrp(console_fg_pgrp, SIGTSTP);
			return (-EINTR);
		}
		if (c == 0x1c) {		/* ^\: SIGQUIT */
			cnputc('^');
			cnputc('\\');
			cnputc('\n');
			sig_send_pgrp(console_fg_pgrp, SIGQUIT);
			return (-EINTR);
		}
		if (c < 0x20 && c != '\t')
			continue;
		cnputc(c);
		buf[i++] = c;
	}
	return ((int)i);
}

/*
 * Termios for the console.  There is no real UART line discipline: the
 * console is always in canonical mode with echo, which is exactly what
 * isatty(3)/sh want to see.
 */
/* 中文：控制台 termios 处理：get 时填充规范模式+回显的 termios 结构，set 时接受但忽略（标志固定） */
/* EN: Console termios handling: on get fill a canonical+echo termios struct; on set accept but ignore since flags are fixed */
static int
console_termios(unsigned arg, int get)
{
	struct termios *t = (struct termios *)arg;

	if (!user_ok(arg, sizeof(*t)))
		return (-EFAULT);
	if (get) {
		bzero(t, sizeof(*t));
		t->c_iflag = ICRNL | IXON;
		t->c_oflag = OPOST | ONLCR;
		t->c_cflag = CS8 | CREAD | CLOCAL | B9600;
		t->c_lflag = ICANON | ECHO | ECHOE | ISIG | IEXTEN;
		t->c_cc[VINTR] = 3;
		t->c_cc[VEOF] = 4;
		t->c_cc[VERASE] = 0x7f;
		t->c_cc[VKILL] = 0x15;
		t->c_cc[VSTART] = 0x11;
		t->c_cc[VSTOP] = 0x13;
		t->c_cc[VSUSP] = 0x1a;
		t->c_cc[VMIN] = 1;
		t->c_cc[VTIME] = 0;
	}
	/* TIOCSETA*: accept and ignore, the console flags are fixed */
	return (0);
}

/*
 * The native 4.5BSD service ABI.  Personalities call this after translating
 * their own call numbers; it is the only function that knows the syscall
 * switch internals.
 */
/*
 * S25: user threads.  The main thread's context remains in proc->regs (so
 * the existing fork/wait/pipe paths are unchanged); additional threads keep
 * their context in kthread.t_regs and are scheduled by the thread table.
 */
/* 中文：创建用户级线程：分配 tid 与用户栈（或采用指定栈顶）、生成 kthread、设置入口/参数/上下文并置为可运行，返回 tid */
/* EN: Create a user thread: allocate a tid and user stack (or use a given top), spawn a kthread, set entry/arg/context and mark runnable, returning the tid */
static int
thread_create(struct sysregs *r)
{
	struct kthread *t;
	int tid;
	unsigned sva, top;

	/*
	 * S411: each extra thread owns a fixed 2 MB user stack slot.  The
	 * slot is derived from the low tid bits and pages are demand-paged,
	 * so creating a thread costs no stack memory until it runs.  More
	 * than UTHREAD_STACKS threads per process would alias slots, so the
	 * 16-slot window is also the per-process thread cap (TID_STRIDE=16).
	 * S411：每个线程固定 2MB 用户栈槽，按 tid 低位取槽，页按需分配；
	 * 超过 16 个线程会槽位重叠，因此 16 槽窗口同时是单进程线程上限。
	 */
	if (cur->uk_p_nthreads >= UTHREAD_STACKS)
		return (-EAGAIN);
	tid = cur->uk_p_next_tid++;
	if (tf_arg3(r) != 0)
		top = tf_arg3(r);
	else {
		sva = UTHREAD_STACK_BASE +
		    ((unsigned)(tid & (UTHREAD_STACKS - 1)) * UTHREAD_STACK_SIZE);
		top = sva + UTHREAD_STACK_SIZE - 16;
	}
	t = kthread_user_spawn(cur, tid);
	if (t == 0)
		return (-EAGAIN);
	t->t_regs = *r;
	t->t_regs.eip = tf_arg1(r);		/* entry */
	t->t_regs.eax = tf_arg2(r);		/* arg */
	t->t_regs.uesp = top;		/* user stack top */
	t->t_regs.ebp = 0;
	t->t_sigmask = (cur_thread != 0) ? cur_thread->t_sigmask :
	    cur->uk_p_sigmask;
	/* S428: publish through the queue, see sched_runnable() */
	{
		int tc = sched_place_cpu();	/* S434: spread threads */

		sched_runnable(t, tc);
		sched_wake_cpu(tc);
	}
	/* kthread_user_spawn already linked t and bumped uk_p_nthreads */
	return (tid);
}

/* 中文：终止当前线程：主线程走 proc_exit，其余线程置僵尸、减少计数、唤醒 join 者，分离线程则释放，最后调度 */
/* EN: Exit the current thread: main thread calls proc_exit; others become zombie, decrement count, wake joiners, free if detached, then schedule */
static void
thread_exit_current(int code)
{
	struct kthread *t = cur_thread;
	int i;

	if (t == 0 || t->t_tid == cur->uk_pid) {
		if (t == 0 || cur->uk_p_nthreads <= 1) {
			proc_exit(code);
			return;
		}
		/*
		 * S425: the main thread exits while its siblings are still
		 * alive.  The old code set KT_ZOMBIE and then called
		 * kthread_block_tcb(), whose multi-threaded branch rewrites
		 * t_state to KT_BLOCK - so the TCB was neither a zombie nor
		 * runnable, uk_p_nthreads was never decremented, and nothing
		 * ever finished the process when the last sibling exited:
		 * wait4() blocked forever and the address space leaked.
		 * Retire the TCB properly and hand the "finish the process"
		 * duty to the last thread to exit.
		 */
		cur->uk_exitcode = code;	/* the process status */
		cur->uk_p_maingone = 1;
		cur->uk_p_nthreads--;		/* S424: single owner */
		t->t_exitcode = code;
		hal_address_space_activate((unsigned)IdlePTD);
		cur_pd = (unsigned)IdlePTD;
		sched_unrunnable(t, KT_ZOMBIE);	/* S428 */
		prio_restore(t);
		proc_sched();			/* zombie: not resumable */
		return;
	}
	/*
	 * Leave the user address space BEFORE publishing KT_ZOMBIE.  The main
	 * thread may free the whole address space as soon as thread_join()
	 * observes the zombie state; if this CPU then sat in proc_sched()
	 * with the process CR3 still loaded, the page-directory page would
	 * already be back in the allocator.  A later trap would fault while
	 * fetching _Xpage itself (the kernel PDE 0x3f8 is only present while
	 * the PD is alive), escalating to a double/triple fault - exactly the
	 * pthpre-exit crash.  Publish the zombie state only after CR3 is on
	 * the kernel directory.
	 */
	hal_address_space_activate((unsigned)IdlePTD);
	cur_pd = (unsigned)IdlePTD;
	t->t_exitcode = code;
	sched_unrunnable(t, KT_ZOMBIE);	/* S428: off the queue */
	/* release inherited priority: the resource (this thread) is done */
	prio_restore(t);
	cur->uk_p_nthreads--;		/* S424: single owner of this counter */
	/*
	 * S425: this was the last live thread of the process.  Somebody has
	 * to run the process-level teardown now (nothing else will): the
	 * main thread may have exited long ago (uk_p_maingone) and is only
	 * waiting to be freed.  proc_exit() frees every remaining TCB,
	 * including this one, and never returns.
	 */
	if (cur->uk_p_nthreads <= 0) {
		proc_exit(cur->uk_p_maingone ? cur->uk_exitcode : code);
		return;
	}
	for (i = 0; i < nkthread; i++) {
		struct kthread *j = &kthreads[i];

		if (!j->t_used || j->t_join_tid != t->t_tid)
			continue;
		j->t_join_tid = 0;
		j->t_blocked_on = -1;	/* inherited priority released on wake */
		if (j->t_tid == j->t_proc->uk_pid) {
			j->t_proc->uk_regs.eax = code;
			proc_wake(j->t_proc);
		} else {
			j->t_regs.eax = code;
			sched_runnable(j, j->t_oncpu >= 0 ? j->t_oncpu :
			    cpu_id());
		}
	}
	if (t->t_detached) {
		/*
		 * Keep cur_thread == t across the free so kthread_user_free()
		 * takes the deferred path.  proc_sched() below keeps running
		 * on t's 16 KB stack; clearing cur_thread first (as the old
		 * code did) defeated the "this CPU is still on that stack"
		 * check and let a concurrent tcb_reserve()+kstack_alloc()
		 * bzero a live stack - the detached-thread form of TRAP 12.
		 */
		kthread_user_free(t);
	}
	proc_sched();
}

/* 中文：分离线程 tid：找不到返回 ESRCH，已被 join 返回 EINVAL，否则置分离标志 */
/* EN: Detach thread tid: ESRCH if not found, EINVAL if already joined, else set the detached flag */
static int
thread_detach(int tid)
{
	struct kthread *t;

	t = kthread_user_find(tid);
	if (t == 0)
		return (-ESRCH);
	if (t->t_join_tid != 0)
		return (-EINVAL);
	t->t_detached = 1;
	return (0);
}

/*
 * S464: join probes.  Only two increments per join incident, no printing.
 * 中文：S464：join 探针，每次进出各一次自增，不打印。
 */
static unsigned	join_calls;	/* 442 entered with a live target */
static unsigned	join_spurious;	/* woken while the target was still alive */

/* EN: S464: how many times a joiner had to re-block after an early wake. */
/* 中文：S464：joiner 被提前唤醒、必须重新阻塞的次数。 */
unsigned
sched_join_calls(void)
{

	return (join_calls);
}

unsigned
sched_join_spurious(void)
{

	return (join_spurious);
}

/* 中文：等待线程 tid：已僵尸则取退出码并释放，否则当前线程记录 join_tid、保存上下文、阻塞并调度 */
/* EN: Join thread tid: if zombie take its exit code and free it, else record join_tid, save context, block and schedule */
static int
thread_join(int tid, struct sysregs *r)
{
	struct kthread *t, *jt;
	int code;

	t = kthread_user_find(tid);
	if (t == 0)
		return (-ESRCH);
	/*
	 * S464: wake-and-recheck, not wake-and-return.
	 *
	 * The S463b run left the joiner doing ~20001 rounds of "one syscall +
	 * one context switch" (`fdbench t 1 300000 6`: cpu3 tid 2), i.e. 442
	 * blocked and was resumed again immediately, so the old code fell
	 * straight through to `return (0)` with the target still alive and the
	 * libc fallback spin took over.  Anything that makes a KT_BLOCK TCB
	 * runnable - an unrelated proc_wake(), a queue handoff - has the same
	 * effect, so the block must be re-armed whenever we come back and the
	 * target is not a zombie yet.
	 *
	 * This also fixes a leak the old shape hid: the zombie TCB is freed
	 * only on the fast path, so a join that *did* block returned without
	 * ever calling kthread_user_free() - one TCB plus its kernel stack
	 * stayed allocated per blocking join.
	 * 中文：醒来必须重新检查目标，不能直接返回；否则提前唤醒（任何把
	 * KT_BLOCK 置回可运行的路径）会让 join 带着目标还活着返回，libc 的
	 * 兜底自旋接过空转。顺带修掉一个泄漏：僵尸 TCB 只在快路径释放，
	 * 真正阻塞过的 join 从不调用 kthread_user_free()，每次泄漏一个 TCB
	 * 和它的内核栈。
	 */
	join_calls++;
	for (;;) {
		if (!t->t_used) {
			/* detached and freed while we were blocked */
			return (-ESRCH);
		}
		if (KT_BASE(t->t_state) == KT_ZOMBIE) {
			code = t->t_exitcode;
			/*
			 * S424: uk_p_nthreads was already decremented when this
			 * TCB became a zombie (thread_exit_current), and
			 * kthread_user_free() no longer touches it.  The extra
			 * decrement that used to live here made a joined thread
			 * cost 2-3 counts, so a process with live runnable
			 * siblings could look single-threaded and have them
			 * frozen by a blocking sibling.
			 */
			kthread_user_free(t);
			return (code);
		}
		jt = cur_thread;
		if (jt == 0)
			return (-ESRCH);
		jt->t_join_tid = tid;
		jt->t_blocked_on = t->t_tid;
		/* priority inheritance: if the joiner outranks the joinee, lend
		 * it our priority so it finishes and releases us quickly. */
		prio_inherit(jt, t);
		if (jt->t_tid == cur->uk_pid) {
			cur->uk_regs = *r;
			kthread_block_tcb(0);
		} else {
			jt->t_regs = *r;
			sched_unrunnable(jt, KT_BLOCK);
		}
		proc_sched();
		/*
		 * Back on a CPU.  Either the joinee is a zombie (the real wake
		 * from thread_exit_current()) or something else made us
		 * runnable; count the latter and re-arm the block above.
		 */
		if (t->t_used && KT_BASE(t->t_state) != KT_ZOMBIE)
			join_spurious++;
	}
	return (0);
}

/* 中文：返回当前线程的 tid，无当前线程时返回进程 pid */
/* EN: Return the current thread's tid, or the process pid when there is no current thread */
static int
thread_self(void)
{

	return (cur_thread != 0 ? cur_thread->t_tid : cur->uk_pid);
}

/* 中文：线程让出 CPU：保存当前上下文并置为可运行，然后调度其它线程 */
/* EN: Yield the CPU: save the current context and mark it runnable, then schedule another thread */
static void
thread_yield(struct sysregs *r)
{

	if (cur_thread == 0)
		return;
	if (cur_thread->t_tid == cur->uk_pid) {
		cur->uk_regs = *r;
		cur->uk_state = P_RUN;
	} else {
		cur_thread->t_regs = *r;
		/* S434: still on this CPU; proc_sched()/sched_tick() flip
		 * it to KT_RUNNABLE when the switch really happens. */
		cur_thread->t_state = KT_RUNNING;
	}
	proc_sched();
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
static int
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

	if (nobkl && held)
		smp_bkl_drop();
	rv = vfs_namei(path, &vp);
	if (rv < 0 && (flags & O_CREAT))
		rv = vfs_create(path, 0, &vp);
	if (nobkl && held)
		smp_bkl_enter();
	if (rv < 0)
		return (rv);
	*vpp = vp;
	return (0);
}

/* 中文：原生 4.5BSD 系统调用分发器：按 eax 调用号分派到各系统调用实现，结果写回 r->eax */
/* EN: Native 4.5BSD system-call dispatcher: dispatch on the eax call number to the various syscall implementations, writing the result back to r->eax */
int
bsd45_syscall(struct sysregs *r)
{
	unsigned n = tf_sysno(r);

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
			    cur->uk_fds[fd].rw != 2) {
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
				pp->wpid = cur->uk_pid;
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
			pipe_wake_reader_locked(pp, 0);
			qspin_unlock(&pipe_lock);
			if (had)
				smp_bkl_enter();
			tf_ret(r) = n;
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
			static char mbuf[256];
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
			static char vbuf[512];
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
			/* 中文：§7.2 第一条摘掉 BKL 的路径：普通文件 read(2)。锁内校验 fd、固定 vnode（fd_lock -> vfs_lock）并取偏移快照，页缓存读在放掉 BKL 后执行；它触及的结构都已加锁（pc_lock、vfs_lock -> nc_lock）。只有在 fd 仍指向同一 vnode 时才回写偏移。 */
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
			    cur->uk_fds[fd].rw != 1) {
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
				pp->rpid = cur->uk_pid;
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
		/* S11: the three character devices live outside the VFS */
		if (strcmp(path, "/dev/null") == 0 ||
		    strcmp(path, "/dev/zero") == 0 ||
		    strcmp(path, "/dev/tty") == 0 ||
		    strcmp(path, "/dev/mounts") == 0 ||
		    strcmp(path, "/dev/ps") == 0 ||
		    strcmp(path, "/dev/vmstat") == 0) {
			int t;

			t = (strcmp(path, "/dev/null") == 0) ? FD_NULL :
			    (strcmp(path, "/dev/zero") == 0) ? FD_ZERO :
			    (strcmp(path, "/dev/mounts") == 0) ? FD_MOUNTS :
			    (strcmp(path, "/dev/ps") == 0) ? FD_PS :
			    (strcmp(path, "/dev/vmstat") == 0) ? FD_VMSTAT :
			    FD_CONSOLE;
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
			cur->uk_fds[fd].pipeidx = -1;
			cur->uk_fds[fd].node = -1;
			cur->uk_fds[fd].vp = 0;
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
		/* 中文：§7.2.1 第 7 条：遍历本身不持 BKL（见 open_resolve()）。未带 O_CREAT 的查找失败仍报 ENOENT，与旧行为一致——后端的 -EIO/-ENOMEM 从来不会从这里漏给 open(2)。 */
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
		fd = fd_alloc_vnode(vp, rw, (flags & O_APPEND) ? size : 0);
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
		struct {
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
		unsigned a, i;

		a = (tf_sp(r) + 4 + SIGTRAMP) & ~3u;
		if (user_ok(a, SIGFRAME_SIZE) &&
		    ((struct sigframe *)a)->magic == SIGFRAME_MAGIC)
			fp = (struct sigframe *)a;
		else
			for (i = tf_sp(r) & ~3u; i < tf_sp(r) + 320; i += 4)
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
		r->ebp = fp->ebp; r->ds = fp->ds; r->es = fp->es;
		tf_pc(r) = sf_pc(fp); r->cs = fp->cs; r->eflags = fp->eflags;
		tf_sp(r) = sf_sp(fp); r->ss = fp->ss;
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
		/* 中文：§7.2.1 第 2 条：fstat 只读元数据。锁内固定 vnode，getattr 在放掉 BKL 后调用；stat 缓冲在重新进入 BKL 后才写，且不在持 fd_lock 时写用户内存。非 vnode 类型仍留在 BKL 内。 */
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
		int eflags, rv, namlen, reclen;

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
		    &esize, &eflags);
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
		((char *)buf)[6] = (eflags & 2) ? 4 : 8;	/* d_type */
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
		/* 中文：§7.2.1 第 1 条摘 BKL 的路径：lseek 纯 fd 表操作。锁内校验 fd 并固定 vnode，getattr（仅 SEEK_END 需要）在放掉 BKL 后调用（它会走 ISO/缓冲缓存）；只有 fd 仍指向同一 vnode 才回写偏移。tmpfs/目录/设备等非 vnode 类型只读内核字段，仍留在 BKL 内（tmpfs 尚无节点锁）。 */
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
			qspin_unlock(fd_slot_lock(cur, newfd));
			qspin_unlock(fd_slot_lock(cur, fd));
			qspin_unlock(fd_lock_of(cur));
			tf_ret(r) = newfd;
			break;
		}
		if (cmd >= 1 && cmd <= 4) {	/* F_GETFD/F_SETFD/F_GETFL/F_SETFL */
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
		bcopy("4.4BSD-Lite2 i386 ELF kernel", up->version,
		    sizeof("4.4BSD-Lite2 i386 ELF kernel"));
		bcopy("i386", up->machine, sizeof("i386"));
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

/* 中文：启动首个用户程序：经 VFS 读取并构建映像，初始化 pid 1 进程与主线程，安装系统调用门后经 enter_user 切到用户态 */
/* EN: Start the first user program: read and build the image via VFS, init pid 1 and its main thread, install the syscall gate and switch to user mode via enter_user */
void
start_prog(const char *path, const char *script)
{
	struct file *f;
	const unsigned char *img;
	unsigned len;
	unsigned pd, entry, esp;
	char *argv[4];
	int argc;
	char *envp[2];

	img = 0;
	len = 0;
	{
		struct vnode *vp = 0;
		unsigned char *buf;
		int rv;

		if (vfs_namei(path, &vp) < 0 || vp->type != VREG) {
			printf("no image for %s (vp=%x type=%d)\n", path,
			    (unsigned)vp, vp ? (int)vp->type : -1);
			return;
		}
		len = vp->size;
		buf = cd_map(len);
		if (buf == 0) {
			printf("no window for %s\n", path);
			vn_put(vp);
			return;
		}
		rv = vp->ops->read(vp, 0, buf, len);
		vn_put(vp);
		if (rv < 0 || (unsigned)rv != len) {
			printf("read failed for %s\n", path);
			return;
		}
		printf("exec %s: via vnode (%d bytes)\n", path, len);
		img = buf;
	}
	argv[0] = (char *)path;
	argc = 1;
	if (script != 0) {
		argv[argc++] = "-c";
		argv[argc++] = (char *)script;
	}
	envp[0] = "PATH=/bin:/sbin";

	pd = build_image(img, len, &entry, argv, argc, envp, 1, &esp);


	/* pid 1: the first user process, no parent */
	bzero(procs, (unsigned)NPROC * (unsigned)sizeof(struct process));
	cur = &procs[0];
	cur->uk_state = P_RUN;
	cur->uk_pid = 1;
	cur->uk_ppid = 0;
	cur->uk_pd = pd;
	cur->uk_brk_mapped = USER_HEAP_START;
	cur->uk_p_mmap_base = mmap_base;
	cur->uk_p_cwd[0] = '/';
	cur->uk_p_cwd[1] = 0;
	proc_setcomm(cur, path);
	{
		int fd;

		for (fd = 0; fd < 3; fd++) {
			cur->uk_fds[fd].used = 1;
			cur->uk_fds[fd].type = FD_CONSOLE;
			cur->uk_fds[fd].rw = (fd == 0) ? 1 : 2;
			cur->uk_fds[fd].pipeidx = -1;
			cur->uk_fds[fd].node = -1;
		}
	}
	next_pid = 2;
	(void)proc_add_thread(cur, 1);
	cur->uk_p_next_tid = TID_USER_BASE + 1 * TID_STRIDE;
	if (cur->uk_p_thread != 0) {
		hal_kernel_stack_set(cur->uk_p_thread->t_stack_top);
		/*
		 * S413: the pid-1 TCB becomes runnable only now that its
		 * address space, stack and registers are all in place.
		 *
		 * S434: it then goes straight into ring 3 below, without ever
		 * passing through the scheduler - so it must not stay on the
		 * queue it was just put on (a queued TCB offered to an AP
		 * would be a second CPU on the same kernel stack, which is
		 * exactly how the first SMP port died, during init's execve).
		 * sched_running() makes the three facts one: this CPU owns it,
		 * it is off every queue, and it is KT_RUNNING.  The CPU's
		 * cur_thread is set too, so the first clock tick can preempt
		 * init instead of finding no current TCB.
		 * S413：地址空间、栈、寄存器都就位后，pid 1 的 TCB 才变可运行。
		 * S434：它随后直接进 ring3，不经过调度器——所以不能留在刚挂上的队列里
		 * （把队列里的 TCB 交给 AP，就是两个核跑同一张内核栈，S413 第一版正是
		 * 死在 init 的 execve 期间）。sched_running() 把三件事一次做完：本核
		 * 持有它、它不在任何队列上、状态为 KT_RUNNING；同时设好本核的
		 * cur_thread，让第一个时钟中断就能正常抢占 init，而不是看不到当前 TCB。
		 */
		sched_running(cur->uk_p_thread, cpu_id());
		cur_thread = cur->uk_p_thread;
		cpus[cpu_id()].ci_curthread = cur->uk_p_thread;
	}

	syscall_gate_init();
	printf("exec %s: entry %x pd %x\n", path, entry, pd);
	enter_user(pd, entry, esp);
}

/* 中文：启动用户态入口：以 /sbin/init 和给定脚本调用 start_prog */
/* EN: Userland startup entry: call start_prog with /sbin/init and the given script */
void
start_userland(const char *script)
{

	start_prog("/sbin/init", script);
}

