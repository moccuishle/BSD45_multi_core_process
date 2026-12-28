/*
 * mon.c - on-board monitor for the stand-alone 4.4BSD-Lite2 i386 kernel.
 *
 * The monitor is not part of 4.4BSD; it is the "userland" of this
 * bring-up kernel, exercising the genuine pmap/VM code from the source
 * tree.
 */

#include <sys/param.h>
#include <sys/systm.h>
#include <sys/types.h>
#include <sys/kprocess.h>
#include <sys/user.h>
#include <sys/reboot.h>
#include <sys/malloc.h>

#include <vm/vm.h>
#include <vm/vm_page.h>
#include <vm/vm_kern.h>

/* S486: cpu.h unused; S512: pmap.h unused (hal_pmap_* in sys/platform.h) */

#include "ata.h"
#include "isofs.h"
#include "ffs/ffs.h"
#include "vfs.h"
#include "sys/platform.h"
#include "thread/kthread.h"
#include "sys/sync.h"
#include "sys/smp.h"
#include "sys/intr.h"
#include "sys/ipi.h"
#include "sys/intr_route.h"
#include "sys/acpi.h"
#include "sys/kipc.h"
#include "vm/zcomp.h"
#include <vm/mem_plan.h>
extern void cow_print(void);
extern int install_to_disk(void);
extern void malloc_stats(unsigned *, unsigned *, unsigned *);
/* S574-B: deferred-reclaim drain experiment switch (defined in vm_map.c). */
extern volatile int as_drain_off;
extern int as_fill_queue(int n);
extern int as_pending_count(void);
extern int as_pending_drain(void);
extern unsigned as_diag_qfull;
extern unsigned as_diag_reclaimed;
extern unsigned as_diag_leak;

static void
cmd_kmalloctest(void)
{
	unsigned used0, high0, fail0, used1, high1, fail1;
	void *a, *b, *c;
	int i, ok = 1;

	malloc_stats(&used0, &high0, &fail0);
	a = malloc(300, M_TEMP, M_NOWAIT);
	b = malloc(4096, M_TEMP, M_NOWAIT);
	c = malloc(33, M_TEMP, M_NOWAIT);
	if (a == 0 || b == 0 || c == 0) {
		printf("kmalloctest: FAIL alloc\n");
		return;
	}
	for (i = 0; i < 300; i++)
		((unsigned char *)a)[i] = (unsigned char)i;
	for (i = 0; i < 33; i++)
		((unsigned char *)c)[i] = (unsigned char)(0xa0 + i);
	free(a, M_TEMP);
	free(b, M_TEMP);
	free(c, M_TEMP);
	malloc_stats(&used1, &high1, &fail1);
	if (used1 != used0) {
		printf("kmalloctest: FAIL used %u -> %u\n", used0, used1);
		ok = 0;
	}
	a = malloc(4096, M_TEMP, M_NOWAIT);
	if (a == 0) {
		printf("kmalloctest: FAIL reuse alloc\n");
		ok = 0;
	} else {
		for (i = 0; i < 4096; i += 257)
			((unsigned char *)a)[i] = (unsigned char)i;
		free(a, M_TEMP);
	}
	if (ok)
		printf("kmalloctest: PASS (used %u high %u failures %u)\n",
		    used0, high1, fail1 - fail0);
}

/*
 * S574 E2: kernel heap pressure / fragmentation probe.
 *
 * Exercises the static kernel heap (256 KiB arena, sys/stubs.c):
 *  - phase 1: blocks sized near the 256 KiB ceiling, written and verified;
 *  - phase 2: alternating large/small allocations with held smalls making
 *    holes, then released, to exercise fragmentation + coalescing;
 *  - phase 3: exhaust the arena until malloc returns NULL; exhaustion must
 *    return NULL without panic.  Every held block is released and the used
 *    bytes must return to the baseline captured at entry (no leak).
 */
#define	KMST_MAX	128

static void *kmst_hold[KMST_MAX];

static void
kmst_fill(void *p, unsigned n, unsigned seed)
{
	unsigned char *q = p;
	unsigned i;

	for (i = 0; i < n; i++)
		q[i] = (unsigned char)(seed + i);
}

static int
kmst_verify(void *p, unsigned n, unsigned seed)
{
	unsigned char *q = p;
	unsigned i;

	for (i = 0; i < n; i++)
		if (q[i] != (unsigned char)(seed + i))
			return (-1);
	return (0);
}

static void
kmst_walk(const char *tag)
{
	unsigned used, high, fail;

	malloc_stats(&used, &high, &fail);
	printf("kmst: %s used=%u high=%u fail=%u\n", tag, used, high, fail);
}

static void
cmd_kmallocstress(void)
{
	unsigned used0, high0, fail0, used1, high1, fail1;
	unsigned nnull = 0, nhold = 0, i, r;
	void *b;
	int ok = 1;

	malloc_stats(&used0, &high0, &fail0);
	kmst_walk("start");

	/* Phase A: near the 256 KiB ceiling: one large block, released, then
	 * three 48 KiB blocks held and released together. */
	b = malloc(250 * 1024, M_TEMP, M_NOWAIT);
	if (b == 0) {
		printf("kmallocstress: FAIL 250K NULL\n");
		return;
	}
	kmst_fill(b, 250 * 1024, 0x71);
	if (kmst_verify(b, 250 * 1024, 0x71) < 0) {
		printf("kmallocstress: FAIL 250K pattern\n");
		ok = 0;
	}
	free(b, M_TEMP);
	kmst_walk("after 250K");

	for (i = 0; i < 3; i++) {
		b = malloc(48 * 1024, M_TEMP, M_NOWAIT);
		if (b == 0) {
			printf("kmallocstress: FAIL 48K %u NULL\n", i);
			ok = 0;
			continue;
		}
		kmst_fill(b, 48 * 1024, 0x30 + i);
		if (kmst_verify(b, 48 * 1024, 0x30 + i) < 0) {
			printf("kmallocstress: FAIL 48K %u pattern\n", i);
			ok = 0;
		}
		kmst_hold[nhold++] = b;
	}
	for (i = 0; i < nhold; i++)
		free(kmst_hold[i], M_TEMP);
	nhold = 0;
	kmst_walk("after 3x48K");

	/* Phase B: repeated alloc/free churn; every block is released within
	 * its own round (no small block held across rounds). */
	for (r = 0; r < 4; r++) {
		void *x[4];

		x[0] = malloc(32 * 1024, M_TEMP, M_NOWAIT);
		x[1] = malloc(64, M_TEMP, M_NOWAIT);
		x[2] = malloc(64, M_TEMP, M_NOWAIT);
		x[3] = malloc(32 * 1024, M_TEMP, M_NOWAIT);
		for (i = 0; i < 4; i++)
			if (x[i]) free(x[i], M_TEMP);
	}
	kmst_walk("after churn");

	/* Phase C: exhaust the arena until malloc returns NULL; count NULL
	 * returns, then release every held block. */
	for (i = 0; i < KMST_MAX; i++) {
		b = malloc(4096, M_TEMP, M_NOWAIT);
		if (b == 0) {
			nnull++;
			continue;
		}
		kmst_hold[nhold++] = b;
	}
	for (i = 0; i < nhold; i++)
		free(kmst_hold[i], M_TEMP);
	nhold = 0;
	kmst_walk("after exhaust");

	malloc_stats(&used1, &high1, &fail1);
	if (used1 != used0) {
		printf("kmallocstress: FAIL leak used %u -> %u\n", used0, used1);
		ok = 0;
	}
	if (ok)
		printf("kmallocstress: PASS (kheap used %u -> %u, high %u, "
		    "exhaust NULL %u, failures %u)\n",
		    used0, used1, high1, nnull, fail1 - fail0);
}

extern vm_offset_t avail_start, avail_end, virtual_avail, virtual_end;
extern int KPTphys;
extern int Maxmem, physmem;
extern void start_userland(const char *script);
extern void start_prog(const char *path, const char *script);
extern char etext[], edata[], end[];
/* S574 item 9: rejected double-free / second-enqueue counter. */
extern unsigned page_diag_df;

static char line[128];

/* 中文：从控制台读取一行输入到全局 line 缓冲区，处理退格并回显，返回字符数 */
/* EN: Read a line of input from the console into the global line buffer, handling backspace
 * with echo and returning the character count
 */
static int
getline(void)
{
	int n = 0, c;

	for (;;) {
		c = cngetc();
		if (c == 0)
			continue;
		if (c == '\r' || c == '\n') {
			cnputc('\n');
			line[n] = 0;
			return (n);
		}
		if (c == '\b' || c == 0x7f) {
			if (n > 0) {
				n--;
				printf("\b \b");
			}
			continue;
		}
		if (c >= ' ' && c < 0x7f && n < (int)sizeof(line) - 1) {
			line[n++] = c;
			cnputc(c);
		}
	}
}

/* 中文：把单个十六进制字符转换为其数值，非法字符返回 -1 */
/* EN: Convert a single hexadecimal character to its numeric value, returning -1 for invalid
 * characters
 */
static int
hexval(int c)
{
	if (c >= '0' && c <= '9')
		return (c - '0');
	if (c >= 'a' && c <= 'f')
		return (c - 'a' + 10);
	if (c >= 'A' && c <= 'F')
		return (c - 'A' + 10);
	return (-1);
}

/* 中文：解析字符串 s 中的十六进制数（可带 0x 前缀与前导空格），结果写入 *vp 并返回解析的位数 */
/* EN: Parse a hexadecimal number from string s (optional 0x prefix and leading spaces),
 * storing the result in *vp and returning the digit count
 */
static int
parsehex(const char *s, unsigned *vp)
{
	unsigned v = 0;
	int n = 0, d;

	while (*s == ' ')
		s++;
	if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X'))
		s += 2;
	while ((d = hexval(*s)) >= 0) {
		v = (v << 4) | d;
		s++;
		n++;
	}
	*vp = v;
	return (n);
}

/* 中文：monitor 命令，打印物理内存与虚拟地址空间的统计和内核各段地址 */
/* EN: Monitor command that prints physical memory and virtual address space statistics and the
 * kernel segment addresses
 */
static void
cmd_mem(void)
{
	printf("Maxmem    %d pages  (%dK)\n", Maxmem, ctob(Maxmem));
	printf("physmem   %d pages  (%dK)\n", physmem, ctob(physmem));
	printf("avail     %x - %x\n", avail_start, avail_end);
	printf("virt      %x - %x\n", virtual_avail, virtual_end);
	printf("kernel    text %x data %x end %x\n", etext, edata, end);
}

/* 中文：monitor 命令，解析给定虚拟地址并打印其在内核页表中的页表项与属性位 */
/* EN: Monitor command that parses a given virtual address and prints its kernel page table
 * entry and attribute bits
 */
static void
cmd_pte(const char *arg)
{
	unsigned va;

	if (parsehex(arg, &va) == 0) {
		printf("usage: pte <hex-address>\n");
		return;
	}
	hal_pmap_print_pte(va);
}

/*
 * cmd_vstat - S10.1: vnode pool + physical page accounting.  Run it before
 * and after a stress loop: "vnode used" must come back down and
 * "pages alloc" must not keep growing.
 */
/* 中文：monitor 命令，打印 vnode 池与物理页的统计以及缓冲/名字/页缓存计数 */
/* EN: Monitor command that prints vnode pool and physical page statistics plus
 * buffer/name/page cache counters
 */
static void
cmd_vstat(void)
{
	unsigned vt, vu, vf, pa, pf, pi;
	char buf[512];

	vfs_stats(&vt, &vu, &vf, &pa, &pf, &pi);
	printf("vstat: vnode total %d used %d free %d\n", vt, vu, vf);
	printf("vstat: pages alloc %d freed %d inuse %d\n", pa, pf, pi);
	/* S17: buffer/name/page cache counters (/dev/vmstat has the same) */
	vfs_cache_report(buf, sizeof(buf));
	printf("%s", buf);
}

/* 中文：monitor 命令，测试 kstr 路径API，解析 /readme.txt 并报告 ASCII/UTF16 路径转换是否成功 */
/* EN: Monitor command that tests the kstr path API by resolving /readme.txt and reporting
 * whether ASCII/UTF16 path conversion succeeds
 */
static void
cmd_wtest(void)
{
#ifdef KERNEL_UNICODE
	unsigned short buf[64];
#else
	char buf[64];
#endif
	struct kstr s;
	struct vnode *vp = 0;

	kstr_init(&s, buf, sizeof(buf));
	if (kstr_set_a(&s, "/readme.txt") < 0 ||
	    vfs_namei_k(&s, &vp) < 0 || vp == 0) {
		printf("wtest: FAIL\n");
		return;
	}
	vn_put(vp);
	printf("wtest: kstr path %s\n", KSTR_UTF16 ? "utf16" : "ascii");
	printf("wtest: PASS\n");
}

/*
 * cmd_vstress - S10.1 self test: run VFS-heavy loops inside the kernel and
 * print the pool counters before/after.  If vnodes or pages leak, "used"
 * and "inuse" keep climbing instead of returning to the baseline.
 */
/* 中文：把前缀 prefix 与整数 n 的十进制表示拼接成路径字符串写入 buf */
/* EN: Build a path string in buf by concatenating the prefix and the decimal representation of
 * integer n
 */
static void
mkpath(char *buf, const char *prefix, int n)
{
	char *p = buf;

	while (*prefix)
		*p++ = *prefix++;
	if (n >= 100)
		*p++ = '0' + (n / 100) % 10;
	if (n >= 10)
		*p++ = '0' + (n / 10) % 10;
	*p++ = '0' + n % 10;
	*p = 0;
}

/* 中文：以给定标签 tag 打印 vnode 池与物理页的统计数据 */
/* EN: Print vnode pool and physical page statistics with the given tag label */
static void
show_vstat(const char *tag)
{
	unsigned vt, vu, vf, pa, pf, pi;

	vfs_stats(&vt, &vu, &vf, &pa, &pf, &pi);
	printf("vstat[%s]: vnode total %d used %d free %d\n", tag, vt, vu, vf);
	printf("vstat[%s]: pages alloc %d freed %d inuse %d\n",
	    tag, pa, pf, pi);
}

/* 中文：monitor 压力自测命令，反复执行 VFS 密集操作（ISO 查找读取、tmpfs 建删目录/重写文件）并对比前后池计数以检测泄漏 */
/* EN: Monitor stress self-test that repeatedly performs VFS-heavy operations (ISO
 * lookups/reads, tmpfs mkdir/rmdir and file rewrites) and compares pool counters before and
 * after to detect leaks
 */
static void
cmd_vstress(void)
{
	struct vnode *vp, *dv;
	char path[32], name[VFS_NAMELEN], buf[64];
	int i, ok;

	show_vstat("before");

	/* 100x ISO lookup + read + vn_put */
	ok = 0;
	for (i = 0; i < 100; i++) {
		if (vfs_namei("/readme.txt", &vp) == 0) {
			if (vp->ops->read)
				vp->ops->read(vp, 0, buf, sizeof(buf));
			vn_put(vp);
			ok++;
		}
	}
	printf("vstress: iso read 100x ok=%d\n", ok);

	/* 100x tmpfs mkdir + rmdir */
	ok = 0;
	for (i = 0; i < 100; i++) {
		mkpath(path, "/tmp/s", i);
		if (vfs_create(path, 1, &vp) == 0) {
			vn_put(vp);
			if (vfs_lookup_parent(path, &dv, name) == 0) {
				if (dv->ops->rmdir && dv->ops->rmdir(dv, name) == 0)
					ok++;
				vn_put(dv);
			}
		}
	}
	printf("vstress: tmpfs mkdir/rmdir 100x ok=%d\n", ok);

	/* 100x rewrite the same tmpfs file (truncate must free the old page) */
	ok = 0;
	for (i = 0; i < 100; i++) {
		if (vfs_create("/tmp/v", 0, &vp) == 0) {
			if (vp->ops->truncate)
				vp->ops->truncate(vp);
			if (vp->ops->write &&
			    vp->ops->write(vp, 0, "x", 1) == 1)
				ok++;
			vn_put(vp);
		}
	}
	printf("vstress: tmpfs rewrite 100x ok=%d\n", ok);
	if (vfs_lookup_parent("/tmp/v", &dv, name) == 0) {
		if (dv->ops->remove)
			dv->ops->remove(dv, name);
		vn_put(dv);
	}

	show_vstat("after");
}

/* 中文：monitor 命令，分配一个物理页映射到内核，写入并回读数据以验证 pmap 映射正确 */
/* EN: Monitor command that allocates and maps a physical page in the kernel, then writes and
 * reads it back to verify pmap mapping
 */
static void
cmd_map(void)
{
	void *p;
	int i;

	p = hal_pmap_bootstrap_alloc(PAGE_SIZE);
	if (p == NULL) {
		printf("pmap bootstrap alloc failed\n");
		return;
	}
	hal_debug_putc('m');
	printf("mapped page at %p\n", p);
	printf("pte new page frame: %x\n", hal_pmap_pte_frame((unsigned)p));
	((int *)p)[0] = 0x4f534442;	/* "BSDO" */
	((int *)p)[1023] = 0x444e4521;
	printf("readback %x %x\n", ((int *)p)[0], ((int *)p)[1023]);
	printf("ok\n");
}

/*
 * S574 item 9: targeted free-bitmap cases.
 *
 * `bmdfree <pa>` injects one page_free() call on a chosen physical address
 * and prints the allocator counters before/after, so a repeated release can
 * be observed from the monitor serial log.
 *
 * `bmdtest` runs the two cases in-kernel:
 *   positive: alloc -> legit free -> free the same PA again.  The second
 *     release must be rejected by the bitmap: df +1, but freed/inuse do not
 *     move again.
 *   negative:  alloc -> free -> alloc -> free, no repeated release.  df must
 *     stay flat, proving a legitimate release is not misjudged.
 * 中文：空闲位图针对性用例。bmdfree <pa> 对指定物理地址注入一次 page_free，
 * 打印前后分配器计数。bmdtest 内核内跑两组：正例 分配→合法释放→同 PA 再释放，
 * 第二次必须被位图拒绝（df +1，freed/inuse 不再变）；负例 分配→释放→再分配
 * →再释放，df 必须持平，证明合法释放不被误判。
 */
static void
bm_snapshot(unsigned *a, unsigned *f, unsigned *i, unsigned *df)
{

	vfs_page_stats(a, f, i);
	*df = page_diag_df;
}

static void
cmd_bmdfree(const char *arg)
{
	unsigned pa, a0, f0, i0, df0, a1, f1, i1, df1;

	if (parsehex(arg, &pa) == 0) {
		printf("usage: bmdfree <hex-pa>\n");
		return;
	}
	bm_snapshot(&a0, &f0, &i0, &df0);
	vfs_page_free(pa);
	bm_snapshot(&a1, &f1, &i1, &df1);
	printf("bmdfree: pa %x alloc %u->%u freed %u->%u inuse %u->%u df %u->%u\n",
	    pa, a0, a1, f0, f1, i0, i1, df0, df1);
}

static void
cmd_bmdtest(void)
{
	unsigned a0, f0, i0, df0;
	unsigned a1, f1, i1, df1;
	unsigned a2, f2, i2, df2;
	unsigned pa, pb, pc;
	int ok = 1;

	bm_snapshot(&a0, &f0, &i0, &df0);

	pa = vfs_page_alloc();
	if (pa == 0) {
		printf("bmdtest: FAIL alloc\n");
		return;
	}
	vfs_page_free(pa);			/* legitimate release */
	bm_snapshot(&a1, &f1, &i1, &df1);
	vfs_page_free(pa);			/* repeated release: must be rejected */
	bm_snapshot(&a2, &f2, &i2, &df2);

	printf("bmdtest: after legit free  : alloc %u freed %u inuse %u df %u\n",
	    a1, f1, i1, df1);
	printf("bmdtest: after second free : alloc %u freed %u inuse %u df %u\n",
	    a2, f2, i2, df2);

	if (df2 != df1 + 1) {
		printf("bmdtest: FAIL df not +1 on repeat (%u->%u)\n", df1, df2);
		ok = 0;
	}
	if (f2 != f1) {
		printf("bmdtest: FAIL freed grew on reject (%u->%u)\n", f1, f2);
		ok = 0;
	}
	if (i2 != i1) {
		printf("bmdtest: FAIL inuse moved on reject (%u->%u)\n", i1, i2);
		ok = 0;
	}

	/* Negative cycle: no frame is released twice. */
	pb = vfs_page_alloc();
	if (pb == 0) {
		printf("bmdtest: FAIL neg alloc\n");
		return;
	}
	vfs_page_free(pb);
	pc = vfs_page_alloc();
	if (pc == 0) {
		vfs_page_free(pb);
		printf("bmdtest: FAIL neg alloc 2\n");
		return;
	}
	vfs_page_free(pc);
	if (page_diag_df != df2) {
		printf("bmdtest: FAIL legit cycle raised df (%u->%u)\n",
		    df2, page_diag_df);
		ok = 0;
	}
	printf("bmdtest: negative cycle df %u->%u (alloc %u freed %u inuse %u)\n",
	    df2, page_diag_df, a0, f0, i0);
	printf(ok ? "bmdtest: PASS\n" : "bmdtest: FAIL\n");
}

/* 中文：通过键盘控制器复位重启系统，失败时以三重故障兜底 */
/* EN: Reboot the system via the keyboard controller, falling back to a triple fault if that
 * fails
 */
void
reboot_now(void)
{
	int i;

	printf("rebooting...\n");
	for (i = 0; i < 100000; i++)
		;
	hal_machine_reset();
	for (i = 0; i < 100000; i++)
		;
	*(int *)0 = 0;		/* triple fault fallback */
	for (;;)
		;
}

/* 中文：板载监控器主循环，打印提示符读取命令并分派执行内存、VFS、子系统、线程、时钟等测试与操作命令 */
/* EN: The on-board monitor main loop, printing a prompt, reading commands and dispatching
 * memory, VFS, subsystem, thread and clock tests and operations
 */

/*
 * S440: minimal argument scanner for the two-word monitor commands
 * (irqaff / irqroute).  The kernel has no sscanf, and these two commands
 * need exactly "<int> <int>" - nothing more.
 * 中文：给两个双参数监控命令（irqaff/irqroute）用的最小参数扫描。内核里没有
 * sscanf，而这两条命令只需要接受 "<整数> <整数>"。
 */
static int
mon_args2(const char *p, int *a, int *b)
{
	int vals[2], n = 0;

	while (n < 2) {
		int neg = 0, any = 0;

		while (*p == ' ' || *p == '\t')
			p++;
		if (*p == '-') {
			neg = 1;
			p++;
		}
		vals[n] = 0;
		if (p[0] == '0' && (p[1] == 'x' || p[1] == 'X')) {
			/* hex, for acpidump and friends */
			p += 2;
			while (1) {
				int d;

				if (*p >= '0' && *p <= '9')
					d = *p - '0';
				else if (*p >= 'a' && *p <= 'f')
					d = *p - 'a' + 10;
				else if (*p >= 'A' && *p <= 'F')
					d = *p - 'A' + 10;
				else
					break;
				vals[n] = vals[n] * 16 + d;
				p++;
				any = 1;
			}
		} else {
			while (*p >= '0' && *p <= '9') {
				vals[n] = vals[n] * 10 + (*p - '0');
				p++;
				any = 1;
			}
		}
		if (!any)
			break;
		if (neg)
			vals[n] = -vals[n];
		n++;
	}
	if (n == 2) {
		*a = vals[0];
		*b = vals[1];
	}
	return (n);
}

void
monitor(void)
{
	printf("BSD/386 monitor - type 'help' for commands\n");
#ifdef S10_AUTOTEST
	/* verification build only: run the S10.1 stress without a keyboard */
	cmd_vstress();
#endif
#ifdef VM_INSTALL_AUTOTEST
	/* verification build only: run the ISO->disk install without a keyboard.
	 * VMware serial pipes cannot be read reliably from the host, so the
	 * install is triggered in-kernel and the console is captured to a file. */
	if (install_to_disk() == 0)
		printf("AUTOINSTALL: SUCCESS\n");
	else
		printf("AUTOINSTALL: FAILED\n");
#endif
#ifdef VM_PROCTEST_AUTOTEST
	/* verification build only: run the dynamic process-count stress test
	 * without a keyboard; console is captured to the VMware serial file.
	 * VMware 验证构建：免键盘自动运行动态进程数压力测试，控制台捕获到串口文件。 */
	printf("AUTOTEST: launching /bin/proctest via init script\n");
	/* Go through init->sh -c so execve() does the path/name lookup, exactly
	 * like the interactive `shell|/bin/vfstest` flow that is known to work. */
	start_userland("/bin/proctest");
	/* start_userland enters user mode and does not return. */
#endif
#ifdef VM_SELFTEST_AUTOTEST
	/* verification build only: the ordinary acceptance tools, run without a
	 * keyboard.  VMware's serial port is output-only here, so the only way
	 * to run a regression set in a guest is to script it from the kernel.
	 * The script is handed to /bin/sh -c, so each tool's PASS/FAIL lines end
	 * up in the serial log next to the usual boot output.
	 * 仅验证构建：免键盘运行常规验收工具。VMware 的串口在这里只能输出，
	 * 想在 guest 里跑回归只能由内核代跑；脚本交给 /bin/sh -c，各工具的
	 * PASS/FAIL 行会和启动日志一起落进串口文件。 */
	printf("AUTOTEST: running vfstest/shmtest/mmaptest\n");
	start_userland("/bin/vfstest; /bin/shmtest; /bin/mmaptest; echo SELFTEST-DONE");
	/* start_userland enters user mode and does not return. */
#endif

	for (;;) {
		printf("bsd45> ");
		if (getline() == 0)
			continue;

		if (!strcmp(line, "help"))
			printf("help  kdb  mem  vstat  vstress  pte <addr>  map  banner  "
			    "usermode  shell  test  cd  reboot  halt\n"
			    			    "      kthread  softirq  kthreadtest  softirqtest\n"
			    "      schedtest  synctest  smpinfo  cpuinfo  smpping  ipitest\n"
			    "      qspintest  qspininfo  (S433 queued spinlock)\n"
			    "      smpon  smpuser  smpbal  bkltype  memplan  schedtrace\n"
			    "      ipctest  ipcinfo\n"
			    "      clock  lat  cow\n"
			    "      zcomp  zcomptest\n"
			    "      aio  aiotest\n"
			    "      wtest\n"
		    "      bmdtest  bmdfree <pa>  (S574 item 9: free-page double-free bitmap)\n"
			    "      memplan            (128MB..24GB memory policy table)\n"
			    "      install  disk      (ISO -> virtual disk install)\n"
			    "      panictest          (S439: panic with console_lock held)\n"
			    "      panicsmp           (S7.8.3: panic while other CPUs print)\n"
			    "      tlbfail N  asnodrain 0|1  asfill N  asdrain  (S574 VM diag)\n");
		else if (!strncmp(line, "tlbfail", 7)) {
			const char *q = line + 7;
			unsigned n = 0;

			while (*q == ' ' || *q == '\t')
				q++;
			while (*q >= '0' && *q <= '9') {
				n = n * 10 + (unsigned)(*q - '0');
				q++;
			}
			ipi_fail_next_tlb = n;
			printf("tlbfail: next %u full TLB barriers fail\n", n);
		}
		else if (!strncmp(line, "asnodrain", 9)) {
			/*
			 * S574-B: hold the deferred-reclaim drain back on demand.
			 * `asnodrain 1` leaves every queued entry in place so a
			 * controlled burst can fill NASFREE and exercise the
			 * full-queue fallback; `asnodrain 0` restores the normal
			 * drain-on-every-free behaviour.
			 * 中文：受控试验开关；1 时不取队列，0 恢复正常 drain。
			 */
			const char *q = line + 9;
			unsigned n = 0;

			while (*q == ' ' || *q == '\t')
				q++;
			while (*q >= '0' && *q <= '9') {
				n = n * 10 + (unsigned)(*q - '0');
				q++;
			}
			as_drain_off = (n != 0);
			printf("asnodrain: deferred drain %s, pending %d qfull %u\n",
			    as_drain_off ? "OFF" : "ON", as_pending_count(),
			    as_diag_qfull);
		}
		else if (!strncmp(line, "asfill", 6)) {
			/*
			 * S574-B: drive N address-space releases through the normal
			 * deferred-reclaim path.  With `tlbfail N` armed and the drain
			 * held off, the first NASFREE land in the queue and the rest
			 * take the full-queue fallback ("as-qfull:").
			 * 中文：制造 N 次地址空间释放；配合 asnodrain/tlbfail 就能把
			 * 队列真填满并打到队列满降级路径。
			 */
			const char *q = line + 6;
			unsigned n = 0;

			while (*q == ' ' || *q == '\t')
				q++;
			while (*q >= '0' && *q <= '9') {
				n = n * 10 + (unsigned)(*q - '0');
				q++;
			}
			(void)as_fill_queue((int)n);
		}
		else if (!strcmp(line, "asdrain")) {
			/*
			 * S574-B: force one safe point and report what it reclaimed.
			 * 中文：强制一个安全点，报告本次回收了多少。
			 */
			unsigned r = (unsigned)as_pending_drain();

			printf("asdrain: reclaimed %u this pass, pending %d "
			    "total-reclaimed %u leaked %u qfull %u\n", r,
			    as_pending_count(), as_diag_reclaimed, as_diag_leak,
			    as_diag_qfull);
		}
		else if (!strcmp(line, "kdb")) {
			extern void kdb_enter(void);

			kdb_enter();
		}
		else if (!strcmp(line, "mem"))
			cmd_mem();
		else if (!strcmp(line, "memplan"))
			mem_plan_table();
		else if (!strcmp(line, "vstat"))
			cmd_vstat();
		else if (!strcmp(line, "vstress"))
			cmd_vstress();
		else if (!strcmp(line, "kthread"))
			kthread_print();
		else if (!strcmp(line, "softirq"))
			softirq_print();
		else if (!strcmp(line, "schedtest")) {
			(void)sched_prio_selftest();
		}
		else if (!strcmp(line, "synctest")) {
			int n = sync_selftest();

			printf("synctest: %s\n", n ? "PASS" : "FAIL");
		}
		else if (!strcmp(line, "smpinfo"))
			smp_print();
		else if (!strcmp(line, "qspininfo"))
			qspin_print();
		else if (!strcmp(line, "qspintest"))
			printf("qspintest: %s\n", qspin_probe() ? "PASS" : "FAIL");
		else if (!strcmp(line, "panictest")) {
			/*
			 * S439: hold the console lock and panic.  Prints the
			 * panic text only if the emergency bypass works, so
			 * "hung with no dump" vs "dump" is the whole verdict.
			 * 中文：拿住控制台锁再 panic。只有紧急旁路生效才会打出
			 * panic 文本，所以"卡住无输出"与"有转储"就是全部判据。
			 */
			extern void console_panic_test(void);

			console_panic_test();
		}
		else if (!strcmp(line, "panicsmp")) {
			/*
			 * S7.8.3: three kernel threads print lines as fast as
			 * they can and this CPU panics on top of them.  The
			 * panic text must come out complete: the dying CPU
			 * owns the console, everyone else goes quiet.
			 * Run with `smpbal` to get the spammers onto APs.
			 * 中文：三个内核线程满速打行，本核在它们中间 panic。
			 * panic 文本必须完整：临终的核独占控制台，其它核沉默。
			 * 想覆盖跨核场景要先 `smpbal`。
			 */
			extern void console_panic_load(void);

			console_panic_load();
		}
		else if (!strncmp(line, "smpuser", 7)) {
			/*
			 * S413: AP user-thread dispatch.  `smpon` alone brings
			 * the APs up; this decides whether they also schedule
			 * user processes.
			 *
			 * S7.8.5.5: this used to be a bare toggle, and the
			 * default is already 1, so a script that wanted to turn
			 * dispatch *on* ("smpuser") actually turned it off - and
			 * every soak in §7.8.4 "proved" multi-core user
			 * scheduling while every AP showed switches 0 and
			 * userticks 0.  An explicit 0/1 argument removes the
			 * ambiguity; the bare form still toggles.
			 * 中文：AP 用户线程投放。`smpon` 只把 AP 拉起来，这条决定 AP 是否也调度
			 * 用户进程。S7.8.5.5：原来是无参取反，而默认值已经是 1——想"打开"的脚本
			 * 敲 `smpuser` 反而把它关掉了，于是 §7.8.4 的每次 soak 都在"证明"多核
			 * 用户调度，而所有 AP 都是 switches 0 / userticks 0。现在支持显式 0/1，
			 * 无参时仍旧取反。
			 */
			const char *a = line + 7;
			extern int smp_user_dispatch;

			while (*a == ' ' || *a == '\t')
				a++;
			if (*a == '0' || *a == '1')
				smp_user_dispatch = (*a == '1');
			else
				smp_user_dispatch = !smp_user_dispatch;
			printf("smpuser: AP user dispatch %s\n",
			    smp_user_dispatch ? "on" : "off (BSP only)");
		}
		else if (!strncmp(line, "bkltype", 7)) {
			/* S448: no atoi in this build - just look for a '1'. */
			char *q = line + 7;

			while (*q == ' ' || *q == '\t')
				q++;
			if (*q == '\0')
				bkl_stats_print();
			else
				bkl_set_type(*q == '1');
		}
		else if (!strcmp(line, "smpbal")) {
			/*
			 * S434: toggle cross-CPU load balancing: mark the
			 * BSP online in the scheduler's view and place each
			 * freshly published thread (fork/vfork/clone) on a
			 * rotating AP instead of the creating CPU.  Off by
			 * default: see §7.8.0 - the TCB lifetime rules still
			 * need work before this can be the default path.
			 */
			extern int smp_bal;

			smp_bal = !smp_bal;
			printf("smpbal: load balancing %s\n",
			    smp_bal ? "on (round robin)" :
			    "off (creating CPU)");
		}
		else if (!strcmp(line, "idledump")) {
			extern int sched_idle_dump;

			sched_idle_dump = !sched_idle_dump;
			printf("idledump: idle TCB/pipe dump %s\n",
			    sched_idle_dump ? "on" : "off");
		}
		else if (!strcmp(line, "schedtrace")) {
			/*
			 * S435: toggle the TCB state-transition trace.  The
			 * state model now has an invariant ("on a queue <=>
			 * KT_RUNNABLE"), so a wedged thread is a bug in one
			 * specific transition; this names it instead of leaving
			 * "state 1, rq -1, oncpu -1" to be guessed at.  Off by
			 * default because a soak produces thousands of lines.
			 * S435：切换 TCB 状态迁移轨迹。状态现在有不变式（"在队列上 ⟺
			 * KT_RUNNABLE"），卡住的线程一定是某次迁移写错；轨迹直接点名，
			 * 而不是让人对着 "state 1, rq -1, oncpu -1" 猜。默认关，因为
			 * soak 会打出上千行。
			 */
			extern int sched_trace_on;

			sched_trace_on = !sched_trace_on;
			printf("schedtrace: TCB state trace %s\n",
			    sched_trace_on ? "on (tids < 100)" : "off");
		}
		else if (!strcmp(line, "cpuinfo"))
			cpuinfo_print();
		else if (!strcmp(line, "smpping")) {
			smp_reschedule();
			printf("smpping: IPI sent to active APs\n");
		}
		else if (!strcmp(line, "smpon")) {
			int n = smp_enable();

			printf("smpon: %d CPU(s) online\n", n);
		}
		else if (!strcmp(line, "ipitest")) {
			int n = ipi_selftest();

			printf("ipitest: %s\n", n ? "PASS" : "FAIL");
		}
		else if (!strcmp(line, "ipistat"))
			ipi_print();
		else if (!strcmp(line, "acpi"))
			acpi_print();
		else if (!strncmp(line, "acpidump", 8)) {
			int pa = -1, n = 64;

			if (mon_args2(line + 8, &pa, &n) < 1)
				printf("usage: acpidump <pa> [len]\n");
			else if (n <= 0 || n > 256)
				printf("acpidump: len 1..256\n");
			else
				acpi_dump((unsigned)pa, n);
		}
		else if (!strcmp(line, "irqinfo"))
			intr_route_print();
		else if (!strcmp(line, "irqprobe"))
			intr_route_probe_print();
		else if (!strcmp(line, "irqbal")) {
			intr_route_balance();
			printf("irqbal: device lines spread over online CPUs\n");
			intr_route_print();
		}
		else if (!strncmp(line, "irqaff", 6)) {
			/*
			 * S440 step 5: pin a line to a CPU.  The route table
			 * records the wish; `irqroute' is what programs the
			 * IOAPIC.  Splitting them keeps "where it should go"
			 * separate from "what the controller currently does".
			 * 中文：把某条线钉在某个核上。路由表只记意愿，真正编程
			 * IOAPIC 的是 irqroute——"应该去哪"与"控制器现在怎么
			 * 做"因此分开。
			 */
			int irq = -1, cpu = -1;

			if (mon_args2(line + 6, &irq, &cpu) != 2 ||
			    irq < 0 || irq >= 16 || cpu < 0 || cpu >= 16)
				printf("usage: irqaff <irq 0-15> <cpu>\n");
			else if (intr_route_set_cpu(irq, cpu) < 0)
				printf("irqaff: irq %d -> cpu %d rejected "
				    "(cascade line or CPU offline)\n", irq,
				    cpu);
			else
				printf("irqaff: irq %d pinned to cpu %d\n",
				    irq, cpu);
		}
		else if (!strncmp(line, "irqroute", 8)) {
			/*
			 * S440 step 1: actually move a line.  This is the only
			 * place a device interrupt changes controller, and it
			 * prints the resulting entry so the effect is not
			 * inferred from behaviour alone.
			 * 中文：真正搬一条线。这是设备中断换控制器的唯一入口，并把
			 * 写好的表项打出来，效果不必靠行为反推。
			 */
			int irq = -1, cpu = -1;

			if (mon_args2(line + 8, &irq, &cpu) != 2 ||
			    irq < 0 || irq >= 16)
				printf("usage: irqroute <irq> <cpu>\n");
			else if (intr_route_activate(irq, cpu) < 0)
				printf("irqroute: irq %d -> cpu %d failed "
				    "(no interrupt controller, offline CPU or cascade)\n",
				    irq, cpu);
			else {
				printf("irqroute: irq %d now on cpu %d via "
				    "controller vector %x\n", irq, cpu,
				    INTR_PROBE_VECTOR);
				intr_route_print();
			}
		}
		else if (!strcmp(line, "intrctx"))
			intr_ctx_print();
		else if (!strncmp(line, "ipiwake", 7)) {
			/*
			 * S440: wake one parked CPU through the action layer.
			 * This is the cheapest end-to-end proof that a softint
			 * number maps to an action and that the ack arrives.
			 * 中文：通过动作层唤醒一个停着的核。这是"软中断号→动作"
			 * 与应答到达的最廉价端到端证明。
			 */
			const char *a = line + 7;
			extern int ncpu;
			int id = 1, left;

			while (*a == ' ' || *a == '\t')
				a++;
			if (*a >= '0' && *a <= '9')
				id = *a - '0';
			if (id <= 0 || id >= MAXCPU || id >= ncpu) {
				printf("ipiwake: cpu %d not online\n", id);
			} else {
				smp_wake_cpu(id);
				left = ipi_wait_ack(IPI_ACT_WAKEUP,
				    1u << id, 20);
				printf("ipiwake: cpu %d wakeup ack %s\n", id,
				    left ? "TIMEOUT" : "ok");
			}
		}
		else if (!strncmp(line, "tlbsync", 7)) {
			extern int smp_tlb_wait;
			const char *a = line + 7;

			while (*a == ' ' || *a == '\t')
				a++;
			if (*a == '0' || *a == '1')
				smp_tlb_wait = (*a == '1');
			else
				smp_tlb_wait = !smp_tlb_wait;
			printf("tlbsync: wait for shootdown acks %s\n",
			    smp_tlb_wait ? "on" : "off");
		}
		else if (!strcmp(line, "ipctest")) {
			int n = ipc_selftest();

			printf("ipctest: %s\n", n ? "PASS" : "FAIL");
		}
		else if (!strcmp(line, "ipcinfo"))
			ipc_print();
		else if (!strcmp(line, "kthreadtest")) {
			unsigned n = kthread_selftest();

			printf("kthreadtest: counter %d %s\n", n,
			    n == 3 ? "PASS" : "FAIL");
		}
		else if (!strcmp(line, "softirqtest")) {
			int n = softirq_selftest();

			printf("softirqtest: count %d %s\n", n,
			    n > 0 ? "PASS" : "FAIL");
		}
		else if (!strcmp(line, "clock"))
			clock_print();
		else if (!strcmp(line, "lat"))
			clock_lat_print();
		else if (!strcmp(line, "kmalloctest"))
			cmd_kmalloctest();
		else if (!strcmp(line, "kmallocstress"))
			cmd_kmallocstress();
		else if (!strcmp(line, "zcomp"))
			zcomp_print();
		else if (!strcmp(line, "zcomptest")) {
			if (zcomp_selftest() != 0)
				printf("zcomptest: FAIL\n");
		}
		else if (!strcmp(line, "aio")) {
			unsigned q, d, p;

			vfs_aio_stats(&q, &d, &p);
			printf("aio: queued %d done %d pending %d\n",
			    q, d, p);
		}
		else if (!strcmp(line, "aiotest")) {
			if (vfs_aio_selftest() != 0)
				printf("aiotest: FAIL\n");
		}
		else if (!strcmp(line, "cow"))
			cow_print();
		else if (!strcmp(line, "wtest"))
			cmd_wtest();
		else if (!strcmp(line, "bmdtest"))
			cmd_bmdtest();
		else if (!strncmp(line, "bmdfree", 7))
			cmd_bmdfree(line + 7);
		else if (!strncmp(line, "pte", 3))
			cmd_pte(line + 3);
		else if (!strcmp(line, "usermode"))
			start_userland("echo hello; exit 3");
		else if (!strcmp(line, "shell"))
			start_userland(0);
		else if (!strcmp(line, "cd")) {
			if (iso_mounted())
				printf("ISO9660 root: lba %d, %d bytes\n",
				    iso_root(), iso_root_size());
			else
				printf("no ISO9660 root mounted\n");
		}
		else if (!strcmp(line, "disk")) {
			if (ata_present())
				printf("ATA disk: %d sectors (%d MiB), FFS %s\n",
				    ata_capacity(), ata_capacity() / 2048,
				    ffs_mounted() ? "mounted" : "not mounted");
			else
				printf("no ATA disk detected\n");
		}
		else if (!strcmp(line, "install")) {
			if (install_to_disk() != 0)
				printf("install: FAILED (see messages above)\n");
		}
		else if (!strcmp(line, "test"))
			start_prog("/test", 0);
		else if (!strcmp(line, "map"))
			cmd_map();
		else if (!strcmp(line, "banner"))
			printf("4.5BSD-Lite2 ELF kernel, KERNBASE %x\n",
			    KERNBASE);
		else if (!strcmp(line, "reboot"))
			reboot_now();
		else if (!strcmp(line, "halt"))
			for (;;)
				;
		else if (line[0])
			printf("unknown command: %s\n", line);
	}
}
