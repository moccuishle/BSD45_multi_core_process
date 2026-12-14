/*
 * vm_meter.c - split out of kernel/sys/usermode.c (S534).
 * 由 usermode.c 按 4.5BSD 模块拆分，逻辑与拆分前逐行等价。
 */
#include <sys/um_private.h>

static unsigned con_pte_checks;

static int con_pte_warn;


void
console_pte_check(void)
{
	unsigned v, frame;

	if ((++con_pte_checks & 0x3ff) != 0)
		return;
	frame = hal_pmap_pte_frame((unsigned)Crtat);
	if (frame == 0xb8000)
		return;
	if (con_pte_warn++ >= 8)
		return;
	/*
	 * The raw PTE value is no longer available here; the port reports the
	 * frame it resolves to and the covering directory entry, which is what
	 * the diagnostic actually needs (the value only distinguished V/RW).
	 * 通用层不再读原生 PTE；端口报告解析出的物理帧与所在目录项，这正是本
	 * 诊断需要的（原生值只是额外区分 V/RW）。
	 */
	v = hal_pmap_pde_value((unsigned)Crtat);
	printf("\nconsole: VGA PTE clobbered frame %x crt %p "
	    "pde %08x pid %d tid %d cpu %d\n", frame, Crtat, v,
	    cur != 0 ? cur->uk_pid : -1,
	    cur_thread != 0 ? cur_thread->t_tid : -1, cpu_id());
}


/* 中文：分配一页物理内存：内存紧张时先尝试压缩回收私有匿名页，否则从空闲链表取或推进 bump 指针 */
/* EN: Allocate a physical page: under memory pressure first try to reclaim private anonymous
 * pages via compression, then pop the free list or bump the pointer
 */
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
int page_low_warn;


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
void
page_pt_report(const char *what, unsigned pa, void *ret)
{

	hal_pmap_kernel_pt_report(what, pa, ret,
	    cur != 0 ? cur->uk_pid : -1,
	    cur_thread != 0 ? cur_thread->t_tid : -1, cpu_id());
}


void
page_low_report(const char *what, unsigned pa, void *ret)
{
	unsigned *p;

	if (pa >= 0x100000)
		return;
	if (page_low_warn++ >= 16)
		return;
	p = 0;
	if (pa != 0 && (pa & (PAGE_SIZE - 1)) == 0)
		p = (unsigned *)pmap_as_kmap(pa);
	printf("page: %s LOW pa %x pid %d tid %d cpu %d ret %p first %08x\n",
	    what, pa, cur != 0 ? cur->uk_pid : -1,
	    cur_thread != 0 ? cur_thread->t_tid : -1, cpu_id(), ret,
	    p != 0 ? p[0] : 0);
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
void
mem_report(void)
{

	printf("mem: %d pages in use, %d allocated, next free %x\n",
	    page_ninuse, page_nalloc, next_pa);
	/*
	 * S557: 用户地址空间的分/收对账。交替执行两个不同可执行文件时
	 * page_ninuse 线性增长，而页缓存计数冻结；这四个计数把"多分配"和
	 * "少回收"分开：exec+fault+pt 是用户页的分配总量，release 是
	 * free_address_space 实际收回的页数。
	 */
	printf("mem: user pages exec %d fault %d pt %d released %d diff %d\n",
	    page_diag_exec, page_diag_fault, page_diag_pt, page_diag_release,
	    (int)(page_diag_exec + page_diag_fault + page_diag_pt) -
	    (int)page_diag_release);
	printf("mem: exec old-space freed %d skipped %d\n",
	    page_diag_exec_free, page_diag_exec_skip);
	printf("mem: pt pages alloc %d freed %d\n",
	    page_diag_pt, page_diag_pt_free);
	printf("mem: pools kstack %d cd %d kern %d aio %d\n",
	    page_diag_kstack, page_diag_cd, page_diag_kern, page_diag_aio);
	printf("mem: S574 oom %d tlb-pinned %d as-deferred %d reclaimed %d leaked %d qfull %d\n",
	    page_diag_oom, page_diag_tlb_pin, as_diag_deferred,
as_diag_reclaimed, as_diag_leak, as_diag_qfull);
	{
		/* S574 E2: static kernel-heap usage snapshot (sys/stubs.c arena). */
		unsigned ku, kh, kf;
		extern void malloc_stats(unsigned *, unsigned *, unsigned *);

		malloc_stats(&ku, &kh, &kf);
		printf("mem: kheap used %u high %u failures %u\n", ku, kh, kf);
	}
}
