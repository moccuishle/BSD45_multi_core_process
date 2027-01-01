/*
 * glue.c - minimal 4.4BSD-Lite2 kernel runtime for the i386 ELF port.
 *
 * The machine dependent core (locore.s, pmap.c, machdep.c, cons.c) is the
 * unmodified 4.4BSD-Lite2 source.  This file supplies only what a
 * stand-alone (no userland, no vfs) bring-up kernel needs:
 *	proc0 / curproc / proc0paddr
 *	kprintf / panic
 *	vm_set_page_size
 *	trap()
 *	main()
 */

#include <net_hooks.h>
#include <sys/param.h>
#include <sys/systm.h>
#include <sys/types.h>
#include <sys/kprocess.h>
#include <sys/user.h>
#include <sys/reboot.h>

#include <vm/vm.h>
#include <vm/vm_page.h>
#include <vm/vm_kern.h>
#include <vm/mem_plan.h>

/*
 * S506/P2: trap() moved to arch/<port>/trap.c.  This file is now the generic
 * runtime - it must not read a machine trapframe or a control register.
 * S508: nor the kernel page directory; hal_pmap_boot_report() owns that line.
 */
#include <machine/kva.h>	/* S489b: layout guards use the VA table */
#include "sys/intr.h"		/* S444: intr_local_disable/restore */
#include "arch/io.h"		/* cpu_relax/cpu_halt, resolved per port */

#include "atapi.h"
#include "ata.h"
#include "isofs.h"
#include "ffs/ffs.h"
#include "jlfs/jlfs.h"
#include "vfs.h"
#include "sys/smp.h"		/* S413: console lock, cpu_id() in trap dumps */
#include "lib/kstr.h"
#include "sys/platform.h"
#include "sys/smp.h"
#include "thread/kthread.h"
#include "vm/zcomp.h"

/* GCC builtins: the mingw <stdarg.h> is only an include_next stub.
 * S563: gcc 2.3.3 (the guest compiler) has no __builtin_va_list; its own
 * stdarg.h spells the same i386 ABI as void * with __builtin_next_arg and
 * pointer arithmetic (see rootfs_overlay/usr/gcc-2.3.3/gstdarg.h), so use
 * that form on pre-2.5 compilers and keep the modern one for the host. */
#if __GNUC__ > 2 || (__GNUC__ == 2 && __GNUC_MINOR__ >= 5)
typedef __builtin_va_list	va_list;
#define	va_start(ap, last)	__builtin_va_start(ap, last)
#define	va_arg(ap, type)	__builtin_va_arg(ap, type)
#define	va_end(ap)		__builtin_va_end(ap)
#else
typedef void			*va_list;
#define	__va_rounded_size(type)	\
	(((sizeof (type) + sizeof (int) - 1) / sizeof (int)) * sizeof (int))
#define	va_start(ap, last)	(ap = (void *) __builtin_next_arg())
#define	va_arg(ap, type)	\
	((ap = (void *) ((char *)(ap) + __va_rounded_size(type))),	\
	 *(type *)(void *)((char *)(ap) - __va_rounded_size(type)))
#define	va_end(ap)		((void)0)
#endif

struct process	proc0;
struct process	*curproc = &proc0;
struct user	*proc0paddr;
struct vmmeter	cnt;

extern char	etext[], edata[], end[];

void	monitor(void);
void	aio_user_init(void);
void	proc_table_init(void);
extern void	hal_outb(int, int);		/* shared-window proc table (usermode.c) */
int	pccom_present(void);
void	reboot_now(void);
int	user_page_fault(unsigned va, unsigned err);
void	user_fault(int sig, unsigned pc, unsigned va, unsigned usp, unsigned err);

/*
 * Called from pmap/machdep before page-size dependent code runs.
 */
/* 中文：在页面相关代码运行前设置系统页大小：校验并固定为 DEFAULT_PAGE_SIZE，计算页移位与页掩码 */
/* EN: Set the system page size before page-dependent code runs: validate and fix it to
 * DEFAULT_PAGE_SIZE, compute page shift and mask
 */
void
vm_set_page_size(void)
{

	if (cnt.v_page_size == 0)
		cnt.v_page_size = DEFAULT_PAGE_SIZE;
	if (cnt.v_page_size != DEFAULT_PAGE_SIZE)
		panic("vm_set_page_size: page size mismatch");
	page_shift = 12;
	page_mask = (vm_size_t)cnt.v_page_size - 1;
}

/*
 * S443: remember whether the console is at the start of a line.
 *
 * A "line" is not always one printf(): the SMP status dump builds several of
 * its lines out of a printf per field, so the console lock is released between
 * fragments.  A prompt written by the shell in one of those windows lands in
 * the *middle* of a line - the soak log has the byte-level evidence:
 *
 *	kern: level histogram ... 6:0#  7:0 8:0
 *	                        ^^ the shell prompt, glued after "6:0"
 *
 * Everything that wants to see a prompt (the soak driver's sync anchors are
 * "\r# ", "\n# ", "bsd45>") requires it at a line start, so that prompt was
 * invisible and the command burned the full 90 s ceiling - twice, on a machine
 * that was healthy and had already printed the prompt.  Tracking the column
 * lets the SMP status dump start a fresh line instead of splicing its first
 * line into whatever was being written.
 * 中文：记住控制台是否停在行首。所谓"一行"并不总是一次 printf()：SMP 状态
 * 转储里有几行是一个字段一次 printf 拼出来的，控制台锁在这些片段之间被释放，
 * 于是 shell 的提示符会落在一行的**中间**——soak 日志里有字节级证据：
 *
 *	kern: level histogram ... 6:0#  7:0 8:0
 *	                        ^^ shell 提示符，粘在 "6:0" 后面
 *
 * 所有想看见提示符的人（soak 驱动的同步锚点是 "\r# "、"\n# "、"bsd45>"）都
 * 要求它在行首，那个提示符于是等于不存在，命令白等满 90 秒上限——在一台健康、
 * 而且已经把提示符打出来的机器上发生了两次。记下列位置之后，
 * SMP 状态转储会先补一个换行，而不是把第一行接进别人正在写的那一行里。
 */
static volatile int	console_bol = 1;

static void
con_putc(int c)
{

	cnputc(c);
	console_bol = (c == '\n' || c == '\r');
}

/*
 * Formatting output.  Deliberately small: %c %s %d %u %x %o %p %b.
 */
/* 中文：按给定进制、宽度和填充字符把一个无符号长整型格式化输出到控制台 */
/* EN: Format and output an unsigned long to the console in the given base, width and pad
 * character
 */
static void
putnum(unsigned long v, int base, int width, int pad)
{
	char buf[32];
	int i = 0;

	if (v == 0)
		buf[i++] = '0';
	while (v) {
		int d = v % base;

		buf[i++] = d < 10 ? '0' + d : 'a' + d - 10;
		v /= base;
	}
	while (i < width--)
		buf[i++] = pad;
	while (i-- > 0)
		con_putc(buf[i]);
}

/* 中文：精简格式化输出核心：解析 %c/%s/%d/%u/%x/%o/%p/%b 等转换并逐字符经 cnputc 输出 */
/* EN: Minimal formatted-output core: parse conversions like %c/%s/%d/%u/%x/%o/%p/%b and emit
 * characters via cnputc
 */
static void
vprintf(const char *fmt, va_list ap)
{
	const char *p;

	for (p = fmt; *p; p++) {
		int width = 0, pad = ' ', lflag = 0;

		if (*p != '%') {
			con_putc(*p);
			continue;
		}
		p++;
		if (*p == '-') { pad = ' '; p++; }
		if (*p == '0') { pad = '0'; p++; }
		while (*p >= '0' && *p <= '9')
			width = width * 10 + (*p++ - '0');
		while (*p == 'l') { lflag++; p++; }
		switch (*p) {
		case 'd': {
			long v = lflag ? va_arg(ap, long) : va_arg(ap, int);

			if (v < 0) { con_putc('-'); v = -v; }
			putnum(v, 10, width, pad);
			break;
		}
		case 'u':
			putnum(lflag ? va_arg(ap, unsigned long) :
			    va_arg(ap, unsigned int), 10, width, pad);
			break;
		case 'x':
			putnum(lflag ? va_arg(ap, unsigned long) :
			    va_arg(ap, unsigned int), 16, width, pad);
			break;
		case 'o':
			putnum(lflag ? va_arg(ap, unsigned long) :
			    va_arg(ap, unsigned int), 8, width, pad);
			break;
		case 'p':
			con_putc('0'); con_putc('x');
			putnum((unsigned long)va_arg(ap, void *), 16, 8, '0');
			break;
		case 'c':
			con_putc(va_arg(ap, int));
			break;
		case 's': {
			char *s = va_arg(ap, char *);

			if (s == NULL)
				s = "(null)";
			while (*s)
				con_putc(*s++);
			break;
		}
		case 'b': {
			int v = va_arg(ap, int);

			putnum(v, 2, width, pad);
			break;
		}
		case '%':
			con_putc('%');
			break;
		default:
			con_putc('%');
			con_putc(*p);
			break;
		}
	}
}

/* 中文：可变参数格式化输出到控制台，封装 vprintf */
/* EN: Variadic formatted output to the console, wrapping vprintf */
/* S413: serialises whole lines from different CPUs onto the UART. */
static struct qspinlock	console_lock;

/*
 * S7.9.3: console output runs with the local CPU's interrupts off, and the
 * lock is recursive for its owner.
 *
 * Two CPUs printing at once was only half of the problem.  printf() holds
 * this lock across vprintf(), which formats into a static buffer; if a timer
 * or IPI lands on the *same* CPU during that window and its handler prints
 * (the scheduler and fault probes all do), spin_lock() sees the lock held by
 * itself and spins for ever - with interrupts enabled, so the machine keeps
 * ticking and simply stops printing, which is exactly how S7.9.1's hang
 * looked: output truncated at an arbitrary byte, timers still running.
 *
 * Interrupts off closes that path; the recursive flag keeps the *last
 * resort* path working, where a fault handler on the owning CPU must still
 * be able to speak instead of deadlocking on its own lock.
 * 中文：控制台输出期间关掉本核中断，并让锁对属主可重入。两个核同时打印只是
 * 问题的一半：printf 跨 vprintf 持锁，而 vprintf 往静态缓冲里格式化；如果这
 * 期间定时器/IPI 打到**同一个核**、且其处理程序也要打印（调度器与故障探针都
 * 会），spin_lock 会看到锁被自己持有而无限自旋——而且中断是开的，于是机器还在
 * 跑、只是不再输出，这正是 S7.9.1 挂死的形状：输出在任意字节处截断，定时器仍在
 * 运行。关中断堵住这条路；可重入标志则保住"临终路径"——属主核上的故障处理必须
 * 还能说话，而不是死在自己的锁上。
 */
static int		console_lock_inited;

/*
 * S443: how long a CPU had to wait for the console, and who waited worst.
 *
 * The 90 s `no prompt` looked exactly like a wedged guest and was not one:
 * the machine was printing the whole time.  The next time something like this
 * shows up, the dump itself has to answer "was it the console lock?" instead
 * of leaving it to a guess, so every console_enter() that actually had to wait
 * is timed here with the TSC and reported in the dump.
 * 中文：等控制台等了多久、哪个核等得最久。那次 90 秒 `no prompt` 看起来和挂死
 * 一模一样，其实机器一直在打印。下次再出现同类现象，转储本身要先回答"是不是
 * 控制台锁"，而不是留给猜：这里用 TSC 给每一次真正等待过的 console_enter()
 * 计时，并在转储里报出来。
 */
static unsigned		console_takes;		/* console_enter() calls        */
static unsigned		console_waits;		/* calls that had to wait       */
static unsigned		console_wait_ms;	/* total wait, ms               */
static unsigned		console_wait_max;	/* worst single wait, ms        */
static int		console_wait_cpu;	/* CPU that waited worst       */

extern unsigned		hal_rdtsc(void);
extern unsigned		ipi_tsc_per_ms(void);

static unsigned
console_enter(void)
{
	/*
	 * S444 (step 6): cli through the named per-CPU helper instead of a local
	 * copy of the instruction.  `cli' here means "no handler on *this* CPU
	 * can print while I am in the middle of a line" - it is not what keeps
	 * two CPUs from interleaving.  That is the console lock, and the reason
	 * both are needed is in the header comment of console_enter() below.
	 * 中文：改走具名的每核助手，而不是本地再抄一遍指令。这里的 `cli` 意思是
	 * "本核的中断处理程序不能在我写一行的中途打印"，它并不负责两个核之间的
	 * 互斥——那是控制台锁的事，为什么两者都需要见下面的注释。
	 */
	unsigned f = intr_local_disable();
	unsigned t0, dt, per_ms;

	/*
	 * Initialised on the first print, which happens on the BSP long before
	 * any AP exists, so the lazy form cannot race here.
	 * 第一次打印在 BSP 上、任何 AP 出现之前完成，所以懒初始化不会竞态。
	 */
	if (!console_lock_inited) {
		qspin_init_rec(&console_lock);
		console_lock_inited = 1;
	}
	t0 = hal_rdtsc();
	qspin_lock(&console_lock);
	/*
	 * S443: charge this acquisition, see the counters above.  hal_rdtsc()
	 * is only the low 32 bits of the counter, so a delta that has wrapped
	 * reads as a huge number; a console wait of 2 s or more cannot be real
	 * (the longest legitimate hold is one long line), so those samples are
	 * dropped rather than poisoning the maximum.
	 * 中文：给这次获取记账，见上面的计数器。hal_rdtsc() 只是计数器的低 32 位，
	 * 回绕过的差值读出来会是个巨大的数；2 秒以上的控制台等待不可能是真的
	 * （最长的一次合法占用就是一行很长的输出），所以这种样本直接丢掉，不让它
	 * 污染最大值。
	 */
	per_ms = ipi_tsc_per_ms();
	if (per_ms != 0) {
		dt = (hal_rdtsc() - t0) / per_ms;
		console_takes++;
		if (dt != 0 && dt < 2000) {
			console_waits++;
			console_wait_ms += dt;
			if (dt > console_wait_max) {
				console_wait_max = dt;
				console_wait_cpu = cpu_id();
			}
		}
	}
	return (f);
}

static void
	console_leave(unsigned f)
{

	qspin_unlock(&console_lock);
	intr_local_restore(f);
}


/*
 * S439: the last-resort path must not wait for that lock.
 *
 * The console lock is held for a whole line, so a CPU that is printing when
 * it takes a trap (or is simply descheduled inside the critical section)
 * leaves the lock held.  A panic on another CPU then spins in spin_lock()
 * for ever and the machine dies silently - no dump at all, which is the
 * worst possible outcome for a kernel that is trying to explain itself.
 *
 * panic() and the kernel-trap dump set this flag first: from then on printf
 * writes straight to the console without taking the lock.  Text from two
 * CPUs can interleave, and that is the correct trade at this point - a
 * garbled dump beats no dump.  It is a plain flag read/written by every CPU;
 * the only writer is a CPU that is about to halt.
 * 中文：临终路径不能等这把锁。控制台锁是按整行持有的：一个核正在输出时进了
 * trap（或者干脆在临界区里被切走），锁就一直被按着。此时另一个核 panic，会在
 * spin_lock() 里永远自旋，机器一声不响地死掉——对内核来说这是最糟的结局。
 * panic() 与内核 trap 转储先把标志置起来，此后 printf 直接写控制台、不再取锁。
 * 两个核的文本可能交错，这个时刻这是正确的取舍：乱掉的转储也好过没有转储。
 * 这个标志是普通变量，唯一的写者是即将停机的核。
 */
static volatile int console_emerg;	/* 1 = the dying CPU owns the console */
static volatile int console_owner = -1;	/* which CPU took it */

/* EN: Switch the console to lock-free output owned by this CPU; called by panic() and the
 * kernel-trap dump.
 */
/* 中文：把控制台切到无锁输出，并记下归哪个核所有；由 panic() 与内核 trap 转储调用。 */
/* S506/P2: non-static because arch/<port>/trap.c calls it after trap() moved
 * out of this file. */
void
console_emergency(void)
{

	/*
	 * S7.8.3: only the first CPU to arrive becomes the owner.  Everyone
	 * else keeps running (APs are not halted here), so without an owner
	 * a second CPU's printf would keep interleaving into the dump and the
	 * "complete panic text" this whole path exists for would be shredded.
	 * The swap is atomic so two simultaneous panics agree on one owner.
	 * 中文：先到者成为属主。这里不会停住其它核，所以若不定属主，第二个核的
	 * printf 会一直插进转储里，把这条路径存在的意义（完整的 panic 文本）撕碎。
	 * 用原子交换，两个核同时 panic 时也能选出一个属主。
	 */
	{
		int prev;

		/* atomic_xchg keeps the exchange in the port's atomic.c */
		prev = atomic_xchg((atomic_t *)&console_emerg, 1);
		if (prev == 0)
			console_owner = cpu_id();
	}
}

/* EN: True when this CPU is the one that took the console for a dump. */
/* 中文：本核是否就是接管控制台做转储的那个核。 */
static int
console_is_owner(void)
{

	return (console_emerg != 0 && console_owner == cpu_id());
}

/*
 * S443: is the console at the start of a line?
 *
 * Used by the SMP status dump so a block of diagnostic output begins on a
 * fresh line instead of continuing whatever the shell had just written (the
 * prompt).  It is a hint, not a lock: two CPUs can disagree by one character,
 * and the worst case is a blank line in the log.
 * 中文：控制台是否停在行首。SMP 状态转储用它来保证诊断输出从新行开始，而不是
 * 接着 shell 刚写完的东西（提示符）往下写。这是提示而非锁：两个核可能差一个字
 * 符，最坏情况是日志里多一个空行。
 */
int
console_at_bol(void)
{

	return (console_bol);
}

/* S443: the console-lock numbers, printed by smp_print(). */
void
console_stats_print(void)
{

	printf("console: takes %u waits %u total %ums max %ums cpu %d "
	    "per_ms %u\n", console_takes, console_waits, console_wait_ms,
	    console_wait_max, console_wait_cpu, ipi_tsc_per_ms());
}

/*
 * S7.8.3: why this is not a bounded acquire.
 *
 * An obvious next step is "give up after a long spin and take the console
 * over".  It was measured, not assumed: with a 50M-iteration give-up budget
 * the 200-round soak went from 0 aiotest failures to 64/200 (the first run
 * also lost two user processes to SIGSEGV).  So the hot path keeps plain
 * spin_lock().  Whatever the exact mechanism, a 50M-iteration xchg storm on
 * the console cache line while every CPU is printing is not something this
 * port's scheduler tolerates, and the dying path does not need it: panic()
 * and the kernel trap dump take the console over outright.
 * 中文：这里不用有界获取。看起来显然的下一步是"长自旋后放弃并接管控制台"，这是
 * 实测而非推测的结论：给 5000 万次自旋的放弃预算后，200 轮 soak 从 0 次 aiotest
 * 失败变成 64/200（第一轮还丢了两个用户进程，SIGSEGV）。所以热路径保留普通
 * spin_lock()。不论确切机理如何，全核输出时对控制台那一行做 5000 万次 xchg 风暴，
 * 这个端口的调度器承受不了；而临终路径本来也不需要——panic() 与内核 trap 转储
 * 直接接管控制台。
 */

void
printf(const char *fmt, ...)
{
	va_list ap;
	unsigned f = 0;
	int locked = 0;

	/*
	 * S413: one line at a time.  With more than one CPU running user
	 * threads, two printf() calls can reach the UART at once and the
	 * characters interleave into unreadable text - a trap dump from an AP
	 * mixed with monitor output from the BSP.  S7.9.3 closes the same-CPU
	 * half of that window by turning interrupts off while the lock is
	 * held (see console_enter()).
	 */
	if (console_emerg) {
		/*
		 * S7.8.3: the console belongs to the dying CPU.  Anyone else
		 * printing now would cut into the dump, so stay quiet - the
		 * whole point is that the dump arrives in one piece.
		 * 中文：控制台已归临终的核所有。此时别的核再输出只会切碎转储，
		 * 所以保持沉默——完整送达才是这条路径存在的意义。
		 */
		if (!console_is_owner())
			return;
	} else {
		f = console_enter();
		locked = 1;
	}
	va_start(ap, fmt);
	vprintf(fmt, ap);
	va_end(ap);
	if (locked)
		console_leave(f);
}

/*
 * S437: a user write(2) is one logical line, so it must hold the same
 * console lock as printf().  Without it, an AP's worker output and the
 * shell prompt interleave character by character (`pthmai#`, `worker arts
 * 2 workers`), and qdrive can no longer see the prompt - which turns into a
 * 90 s "no prompt" per command and makes an smpbal soak look wedged when
 * the shell is merely waiting for input.
 * 中文：用户 write(2) 通常就是一行，必须和 printf() 用同一把控制台锁。否则
 * AP 上的 worker 输出与 shell 提示符逐字符穿插（`pthmai#`、`worker arts 2
 * workers`），qdrive 就看不到提示符——每条命令白等 90 秒，smpbal soak 看起来
 * 像挂死，实际只是 shell 在等输入。
 */
void
console_write(const char *buf, unsigned len)
{
	unsigned i;
	unsigned f = 0;
	int locked = 0;

	if (buf == 0)
		return;
	if (console_emerg) {
		if (!console_is_owner())
			return;
	} else {
		f = console_enter();
		locked = 1;
	}
	for (i = 0; i < len; i++)
		con_putc(buf[i]);
	if (locked)
		console_leave(f);
}

/* 中文：内核 printf 别名，与 printf 同样经 vprintf 格式化输出 */
/* EN: Kernel printf alias, formatting output through vprintf just like printf */
extern void	kdb_panic_entry(void);

void
kprintf(const char *fmt, ...)
{
	va_list ap;
	unsigned f = 0;
	int locked = 0;

	if (console_emerg) {
		if (!console_is_owner())
			return;
	} else {
		f = console_enter();
		locked = 1;
	}
	va_start(ap, fmt);
	vprintf(fmt, ap);
	va_end(ap);
	if (locked)
		console_leave(f);
}

/* 中文：内核致命错误处理：打印 panic 前缀与消息后进入无限循环停机 */
/* EN: Kernel fatal-error handler: print a panic prefix and message, then halt in an infinite
 * loop
 */
void
panic(const char *fmt, ...)
{
	va_list ap;

	/*
	 * S439: claim the console before saying anything.  Something is
	 * already wrong, so the machine may well be holding console_lock
	 * (another CPU mid-line, or one that died inside it); waiting for it
	 * would produce exactly the silent death this message is meant to
	 * prevent.
	 * 中文：先把控制台抢过来再说话。此时已经出事了，console_lock 很可能正被
	 * 按着（另一个核正在输出，或已在临界区里死掉）；等它就等于制造这条消息
	 * 本来要防止的"一声不响地死掉"。
	 */
	console_emergency();
	printf("\npanic: ");
	va_start(ap, fmt);
	/* simple: panic strings are plain */
	printf("%s", fmt);
	va_end(ap);
	printf("\n");
	kdb_panic_entry();
	for (;;)
		;
}

/*
 * S439 self-test for the emergency console path (monitor: `panictest`).
 *
 * Take the console lock, keep it, and panic.  Before S439 the panic message
 * went through printf(), which waits for exactly this lock, so the machine
 * stopped with no dump at all - the failure this whole exercise is about.
 * With the emergency bypass the dump comes out, interleaved-proof or not.
 * It halts the machine on purpose: there is no way to test "the dying CPU
 * can still talk" without dying.
 * 中文：S439 紧急控制台路径的自检（监视器命令 `panictest`）：把控制台锁拿住不
 * 放，然后 panic。S439 之前 panic 消息要经 printf() 取同一把锁，于是机器一声
 * 不响地停住——正是这次要解决的问题。有了紧急旁路，转储能打出来。这个命令
 * 故意停机：不真的死一次，就没法验证"临终的核还能说话"。
 */
void
console_panic_test(void)
{

	printf("panictest: holding console_lock, then panicking\n"
	    "panictest: expect the panic text below; before S439 this hung\n");
	(void)console_enter();		/* S7.9.3: recursive, so this still holds */
	panic("S439 emergency console path");
}

/*
 * S7.8.3 self-test (monitor: `panicsmp`).
 *
 * panictest only covers "this CPU holds the lock and dies".  The other half
 * of the problem is a *different* CPU printing at full speed while we panic:
 * with the old lock-free bypass both CPUs wrote straight to the UART, so the
 * dump came out shredded.  Here three kernel threads print lines as fast as
 * they can, and then this CPU panics - the panic text must arrive in one
 * piece because the dying CPU takes the console over and the others go
 * quiet (see console_emergency()).
 *
 * The spammers only leave the BSP when work stealing is on, so run this with
 * `smpbal` for the cross-CPU case; without it the line count printed below
 * will be 0 and the test only covers the same-CPU case.
 * 中文：S7.8.3 的自检（监视器命令 `panicsmp`）。`panictest` 只覆盖"本核持锁然后死"；
 * 问题的另一半是别的核正在满速输出时本核 panic——旧的旁路会让两个核都直写 UART，
 * 转储被撕碎。这里起三个内核线程尽量快地打行，然后本核 panic；panic 文本必须
 * 完整送达，因为临终的核接管控制台、其它核转入沉默（见 console_emergency()）。
 * 打行线程只有在工作窃取打开时才会离开 BSP，所以跨核场景要带 `smpbal` 跑；
 * 不带时下面打印的行数是 0，那就只覆盖了同核场景。
 */
static volatile int cpl_run;
static volatile int cpl_lines;

static void
console_spammer(void *arg)
{
	int ch = (int)(long)arg;

	while (cpl_run) {
		printf("%c%c%c%c%c%c%c%c\n", ch, ch, ch, ch, ch, ch, ch, ch);
		cpl_lines++;
	}
}

void
console_panic_load(void)
{
	unsigned i;

	cpl_lines = 0;
	cpl_run = 1;
	(void)kthread_spawn("spam0", console_spammer, (void *)(long)'0');
	(void)kthread_spawn("spam1", console_spammer, (void *)(long)'1');
	(void)kthread_spawn("spam2", console_spammer, (void *)(long)'2');
	/*
	 * Bounded wait for the load to become real.  A plain spin: this CPU is
	 * in kernel mode, so it is not preempted and the spammers can only run
	 * once work stealing moves them to an AP.
	 */
	for (i = 0; i < 200000000u && cpl_lines < 12; i++)
		cpu_relax();
	printf("panicsmp: spammers printed %d lines, panicking now\n",
	    cpl_lines);
	panic("S7.8.3 panic while other CPUs print");
}

/* 中文：系统调用占位实现：打印未实现提示并返回 0 */
/* EN: Placeholder system-call implementation: print a not-implemented message and return 0 */
int
syscall(void)
{

	printf("syscall: not implemented\n");
	return (0);
}

/*
 * The 4.4BSD kernel proper enters userland here.  We have no userland:
 * hand control to the on-board monitor instead.
 */
/* 中文：内核主入口：打印系统信息，探测并挂载根文件系统（ISO/FFS/tmpfs），初始化压缩池、子系统、线程、软中断与时钟，最后交控制权给 monitor */
/* EN: Kernel main entry: print system info, probe and mount the root filesystem
 * (ISO/FFS/tmpfs), init zcomp pool, subsystems, threads, softirqs and clock, then hand control
 * to monitor
 */
void
main(vm_offset_t firstaddr)
{
	extern vm_offset_t avail_start, avail_end, virtual_avail, virtual_end;
	extern int Maxmem, physmem;
	extern void page_alloc_set_floor(unsigned);
	extern void page_ref_init(void);
	extern void page_free_bitmap_init(void);

	/*
	 * The bump allocator must start *after* this image.  locore passes the
	 * page-rounded _end plus its bootstrap pages, and the setter only ever
	 * clamps upwards (floor 0x200000), so a kernel that grows past 2 MB can
	 * never have its own pages handed out as free memory.
	 * bump 分配器起点必须在内核镜像之后（只向上取整，最低 0x200000），
	 * 内核长大后不会把自己的页当空闲页发出去。
	 */
	page_alloc_set_floor((unsigned)firstaddr);

	/*
	 * S411: turn the BIOS-reported RAM into one plan (heap caps, mmap,
	 * TCB slots).  Must run before page_ref_init()/kthread_init(), which
	 * size their tables from nkthread and mem_phys_limit.
	 * S411：把 BIOS 探测到的内存换算成统一规划（堆上限、mmap、TCB 槽数）。
	 * 必须在 page_ref_init()/kthread_init() 之前，它们按 nkthread 与
	 * mem_phys_limit 定容。
	 */
	mem_plan_init();

	/*
	 * COW refcount table, sized from the BIOS-reported physmem.  Must run
	 * after the bump-allocator floor is set (it takes pages itself) and
	 * before any user page can be shared, so that no fork can ever see an
	 * unaccounted page.
	 * COW 引用计数表按 BIOS 探测到的 physmem 定容。必须在 bump 起点设定之后
	 * （它自己要取页）、任何用户页被共享之前调用，保证 fork 永远看不到未计
	 * 数的页。
	 */
	page_ref_init();

	/*
	 * S574 item 9: per-page free bitmap.  After the refcount table so the
	 * bitmap's own backing pages are already accounted for; before any user
	 * alloc/free path can run, so a repeated release or a second enqueue
	 * is recognised from the first call.
	 * 中文：每页空闲位图。排在引用表之后、任何用户分配释放路径之前，
	 * 重复释放与二次入链从第一次调用起就能被认出来。
	 */
	page_free_bitmap_init();

	/*
	 * Layout guard: the scratch mapping pages (0xFE300000.., see
	 * SCRATCH_PD in usermode.c) are rewritten by map_page() on every page
	 * access, so the kernel image must stay below them.  A silent overlap
	 * corrupts kernel variables instead of faulting, which is very
	 * expensive to debug - fail loudly instead.
	 * locore passes firstaddr = page_rounded(_end) + 7 bootstrap pages.
	 *
	 * S7.9.3: the base moved from 0xFE200000 to 0xFE300000.  The old base
	 * was inside the device window (atdevbase 0xFE1F0000, 1 MB wide), which
	 * put cpu1's SCRATCH_PAGE on top of the VGA text page at 0xFE208000.
	 * (0xFEC00000 was tried first and is equally wrong - that is the COW
	 * refcount table.)
	 * See the long note at SCRATCH_GRP in sys/usermode.c.
	 * 布局护栏：临时映射页（见 usermode.c 的 SCRATCH_PD）每次访问物理页都会
	 * 被重写，镜像必须留在它们下面；重叠只会静默踩坏内核变量，所以显式 panic。
	 * S7.9.3：基址由 0xFE200000 移到 0xFE300000——旧基址落在设备窗口
	 * （atdevbase 0xFE1F0000，宽 1MB）里，使 cpu1 的 SCRATCH_PAGE 正好压在
	 * 0xFE208000 的 VGA 文本页上。详见 sys/usermode.c 中 SCRATCH_GRP 的说明。
	 */
	if (((unsigned)firstaddr - 7 * NBPG) >= KVA_SCRATCH_BASE)
		panic("kernel image ends %x, overlaps scratch window %x",
		    (unsigned)firstaddr - 7 * NBPG, KVA_SCRATCH_BASE);

	/*
	 * S462: both scratch groups now live at 0xFE300000..0xFE360000 and are
	 * rewritten in place by map_page() on every physical-page access.  They
	 * must sit *past* the 1 MB device window; if they overlap it, a rewrite
	 * repoints the console's VGA PTE and its text corrupts whatever frame
	 * that PTE was made to name (the original `sig 11 (eip == va)`).  Fail
	 * loudly if the device window ever grows up into the scratch range.
	 * S462：两组 scratch 现都在 0xFE300000..0xFE360000，且每次 map_page 都原地
	 * 改写。它们必须整体位于 1MB 设备窗口之上；一旦重叠，改写就会把控制台 VGA 的
	 * PTE 改指到别的帧，控制台文字进而踩坏那张帧（即最初的 sig 11 eip==va）。
	 * 设备窗口若长上来与 scratch 重叠，就立刻 panic，不留静默踩踏。
	 */
	{
		extern vm_offset_t atdevbase;

		if (KVA_SCRATCH_BASE < (unsigned)atdevbase + 0x100000u)
			panic("device window %x..%x overlaps scratch %x",
			    (unsigned)atdevbase,
			    (unsigned)atdevbase + 0x100000u, KVA_SCRATCH_BASE);
	}

	net_mem_init();

	printf("\n");
	printf("4.5BSD-Lite2 ELF kernel\n");
	printf("Kernel: KERNBASE %x, first free page %x\n",
	    KERNBASE, firstaddr);
	printf("Memory: maxmem %x, physmem %x, avail %x-%x\n",
	    ctob(Maxmem), ctob(physmem), avail_start, avail_end);
	hal_pmap_boot_report();
	printf("VM: virtual_avail %x virtual_end %x\n",
	    virtual_avail, virtual_end);
	printf("Console: VGA 80x25, COM1 %s\n",
	    pccom_present() ? "present" : "absent");

	/*
	 * S4 / install: pick the root filesystem.  When the live ISO is in
	 * the drive it wins (so the `install` command is available); with no
	 * CD we look for an FFS on the ATA disk -- that is the installed
	 * system booting from its VMware virtual disk.  vfs_init() is always
	 * called so rootvnode->ops is never NULL when the shell starts.
	 */
	{
		int from_disk = 0;
		int cd_root = 0;

		/*
		 * The ATA disk is probed first so that a JLFS on primary master
		 * is mounted even when the live CD provides the root: vfs_init()
		 * grafts it on /mnt as the writable scratch area.
		 * 中文：先探测 ATA 盘，这样即使根来自 live CD，主盘上的 JLFS 也已
		 * 挂好——vfs_init() 会把它挂到 /mnt 当可写暂存区。
		 */
		if (ata_probe() == 0 && ata_present()) {
			if (jlfs_mount() == 0) {
				printf("ata: ATA disk %d sectors, JLFS mounted (rw)\n",
				    ata_capacity());
				from_disk = 2;    /* VFS_ROOT_JLFS */
			} else if (ffs_mount() == 0) {
				printf("ata: ATA disk %d sectors, FFS mounted (ro)\n",
				    ata_capacity());
				from_disk = 1;    /* VFS_ROOT_FFS */
			} else
				printf("ata: no FFS/JLFS on ATA disk\n");
		} else
			printf("ata: no ATA disk\n");

		/*
		 * The live CD wins as the root even when a JLFS disk is
		 * attached: that disk is the scratch area, not the system.
		 * 中文：live CD 优先作根，即使同时挂着 JLFS 盘——那块盘是暂存区，
		 * 不是系统盘。
		 */
		if (atapi_probe() == 0) {
			char vendor[9], product[17];

			if (atapi_inquiry(vendor, product) == 0)
				printf("atapi: %s %s\n", vendor, product);
			{
				unsigned cap;

				if (atapi_capacity(&cap) == 0)
					printf("atapi: capacity %d sectors\n", cap + 1);
			}
			if (iso_mount() == 0) {
				cd_root = 1;
				vfs_set_root_source(VFS_ROOT_ISO);
				printf("root: ISO9660 on ATAPI CD, lba %d, %d bytes\n",
				    iso_root(), iso_root_size());
			}
		}
		/*
		 * atapi_probe() sends IDENTIFY PACKET to primary master - the
		 * ATA disk - which ABORTs and leaves ERR/ABRT + DRQ on that
		 * channel; QEMU then aborts the first WRITE with ERR=0x04.
		 * Clear the residue and re-probe before JLFS writes start
		 * (same work-around install_to_disk() uses).
		 * 中文：atapi_probe() 会向主通道主盘（也就是 ATA 盘）发 IDENTIFY
		 * PACKET，该命令被 ABORT，在该通道留下 ERR/ABRT + DRQ；QEMU 随后
		 * 会以 ERR=0x04 中止第一次写。写 JLFS 前先复位通道并重新探测
		 * （与 install_to_disk() 同一处理）。
		 *
		 * S566: this used to be gated on from_disk, so a disk with no
		 * filesystem on it (the mkfs.jlfs target) kept the residue and
		 * its very first raw WRITE failed.  The reset is needed whenever
		 * the ATA master answered IDENTIFY, mounted or not.
		 * 中文：S566：原来只在 from_disk（已挂载文件系统）时复位，于是
		 * 尚无文件系统的空盘（mkfs.jlfs 的目标盘）留着残留状态，第一次原始
		 * 写入即失败。只要主盘认出了设备就该复位。
		 */
		if (from_disk || ata_present()) {
			ata_reset();
			if (ata_probe() != 0)
				printf("ata: disk lost after channel reset\n");
		}
		if (!cd_root) {
			vfs_set_root_source(from_disk == 2 ? VFS_ROOT_JLFS :
			    (from_disk ? VFS_ROOT_FFS : VFS_ROOT_TMPFS));
			printf("root: %s (no ATAPI CD-ROM)\n", from_disk == 2 ?
			    "JLFS on ATA disk" : (from_disk ?
			    "FFS on ATA disk" : "tmpfs (empty)"));
		}
		vfs_init();
	}
	/*
	 * os.md mechanism 3: reserve the in-RAM compressed-page pool before
	 * userland starts.  No swap device exists; this is the reclaim layer.
	 * os.md 机制 3：在用户态启动前预留内存压缩池；本端口没有 swap
	 * 设备，这一层就是回收层。
	 */
	zcomp_init();
	printf("kstr: strings %s\n", KSTR_UTF16 ? "UTF-16" : "ASCII");
	/*
	 * Kernel execution carriers for deferred/page-reclaim work.  The old
	 * subsys/ personality layer and IPL/preemption space were removed:
	 * syscalls dispatch straight to bsd45_syscall(), and the PIT is a
	 * plain tick source.
	 */
	kthread_init();
	proc_table_init();		/* shared-window proc table (before pmap_create) */
	/*
	 * S574: the pipe table also lives in a fixed window now, so the image
	 * stops paying for it (see the note at KVA_PIPE_TABLE).  It must exist
	 * before the first pipe and before any user page directory is copied,
	 * because kern_table_alloc() opens that window's page table itself.
	 * 中文：管道表也放进固定窗口，镜像不再为它付账（见 KVA_PIPE_TABLE 注释）。
	 * 必须在第一个管道之前、任何用户页目录拷贝之前建好——4MB 页表由
	 * kern_table_alloc 自己开。
	 */
	pipe_table_init();
	/*
	 * S410: build the page tables for the upper halves of the 1024-slot
	 * kernel stack pool.  Must happen before any user page directory is
	 * created, because those copy the kernel PDEs once and the stacks
	 * themselves are mapped lazily.
	 * S410：为 1024 槽内核栈池的高地址窗口预建页表。必须早于任何用户页目录
	 * 创建——用户页目录只在创建时拷一次内核 PDE，而栈本身是按需映射的。
	 */
	kthread_prime_stacks();
	softirq_init();
	vfs_aio_init();
	aio_user_init();
	smp_init();			/* per-CPU state + interrupt controller probe */
	smp_bkl_init();			/* S446: BKL is a queued lock now */
	clock_init();
	net_init();
	printf("\n");

	monitor();
}

/*
 * 64-bit multiply for a freestanding kernel.
 *
 * i386 has no 64-bit multiply instruction, so cc1 emits a call to __muldi3
 * for any `(unsigned) long long' product (ipi.c: per_ms * timeout_ms).  The
 * host link silently fills that in from the mingw libgcc archive, but the
 * 1993 in-guest toolchain has no usable libgcc.a (rootfs's is a 780-byte
 * placeholder), so an in-guest link of the same sources fails on that one
 * symbol.  Providing it here keeps both links self-contained; when libgcc
 * does exist, archives are only searched for symbols that are still
 * undefined, so this definition is the one that wins and nothing clashes.
 *
 * Implemented with 32-bit operations only - the point is to not need the
 * very runtime function being defined.
 */
static unsigned
mulhi32(unsigned a, unsigned b)		/* high half of a * b */
{
	unsigned al = a & 0xffff, ah = a >> 16;
	unsigned bl = b & 0xffff, bh = b >> 16;
	unsigned t = al * bl;
	unsigned m = ah * bl + (t >> 16);
	unsigned n = al * bh + (m & 0xffff);

	return (ah * bh + (m >> 16) + (n >> 16));
}

unsigned long long
__muldi3(unsigned long long u, unsigned long long v)
{
	unsigned ul = (unsigned)u, uh = (unsigned)(u >> 16 >> 16);
	unsigned vl = (unsigned)v, vh = (unsigned)(v >> 16 >> 16);
	unsigned lo = ul * vl;
	unsigned hi = mulhi32(ul, vl) + uh * vl + ul * vh;

	return (((unsigned long long)hi << 16 << 16) | lo);
}

