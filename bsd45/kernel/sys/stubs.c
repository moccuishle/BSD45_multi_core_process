/*
 * stubs.c - minimal kernel services that the stand-alone bring-up
 * kernel needs in order to link the genuine 4.4BSD machine-dependent
 * code (locore.s, pmap.c, machdep.c, cons.c, icu.s).
 */

#include <sys/param.h>
#include <sys/systm.h>
#include <sys/types.h>
#include <sys/kprocess.h>
#include <sys/malloc.h>

#include <vm/vm.h>
#include <vm/vm_page.h>
#include <vm/vm_kern.h>

#include <sys/cpu_generic.h>	/* S501: astpending/want_resched */
#include <sys/smp.h>
/* S486: pmap.h unused */

int	bootdev;
int	page_shift = 12;
vm_size_t page_mask = 0xfff;
boolean_t vm_page_startup_initialized;

int	astpending;
int	want_resched;
int	whichqs;
int	netisr;

/*
 * pmap.c's debug printf macro (PMAP_DEBUG is off in a normal build).
 */
/* 中文：pmap 调试 printf 宏的空桩实现（正常构建下 PMAP_DEBUG 关闭），恒返回 0 */
/* EN: No-op stub for pmap's debug printf macro (PMAP_DEBUG is off in normal builds), always
 * returning 0
 */
int
pg(const char *fmt, ...)
{

	return (0);
}

/*
 * Classify interrupts / timer callbacks.  The bring-up kernel keeps the
 * PIC masked and polls, so these are never entered.
 */
/* 中文：原始中断入口的空桩：引导内核屏蔽 PIC 并轮询，故永不进入，返回 0 */
/* EN: No-op stub for the raw interrupt entry: the bring-up kernel masks the PIC and polls, so
 * it is never entered; returns 0
 */
int
rawintr(int unit)
{

	return (0);
}

/* 中文：ISA 杂散中断处理桩：仅打印一条杂散中断提示 */
/* EN: Stub ISA stray-interrupt handler that only prints a stray-interrupt message */
void
isa_strayintr(int d)
{

	printf("stray ISA interrupt %d\n", d);
}

/* 中文：软时钟处理的空桩，引导内核中不使用 */
/* EN: No-op stub for softclock processing, unused in the bring-up kernel */
void
softclock(void)
{
}

/*
 * Small kernel heap over a static arena.  This is deliberately not the
 * 4.4BSD kmem allocator: no map, no paging, no sleeping.  Blocks carry a
 * 16-byte header, freed neighbours coalesce, and exhaustion returns NULL.
 * The spinlock makes the allocator usable from the SMP fault paths; callers
 * that require sleeping must not spin waiting for memory here.
 */
#define	HEAP_SIZE	(256 * 1024)
#define	HEAP_ALIGN	16u
#define	HEAP_MAGIC	0x48454150u
#define	HEAP_USED	0x1u
struct heap_hdr {
	unsigned size;		/* payload bytes, excluding this header */
	unsigned flags;
	unsigned magic;
	unsigned reserved;
};
static unsigned char heap[HEAP_SIZE] __attribute__((aligned(16)));
static struct qspinlock heap_lock;
static unsigned heap_used_bytes;
static unsigned heap_high_bytes;
static unsigned heap_failures;

static unsigned
heap_block_size(const struct heap_hdr *h)
{
	return (h->size & ~(HEAP_ALIGN - 1));
}

static struct heap_hdr *
heap_next(struct heap_hdr *h)
{
	unsigned char *p = (unsigned char *)h + sizeof(*h) + heap_block_size(h);

	if (p >= heap + HEAP_SIZE)
		return (0);
	return ((struct heap_hdr *)p);
}

static void
heap_coalesce(struct heap_hdr *h)
{
	struct heap_hdr *n = heap_next(h);

	if ((h->flags & HEAP_USED) == 0) {
		while (n != 0 && (n->flags & HEAP_USED) == 0 &&
		    n->magic == HEAP_MAGIC) {
			h->size += sizeof(*h) + heap_block_size(n);
			n = heap_next(h);
		}
	}
}

void *
malloc(unsigned long size, int type, int flags)
{
	struct heap_hdr *h, *best = 0;
	unsigned total;
	(void)type;

	if (size > HEAP_SIZE - sizeof(*h) - HEAP_ALIGN) {
		heap_failures++;
		return (0);
	}
	size = (size + HEAP_ALIGN - 1) & ~(unsigned long)(HEAP_ALIGN - 1);
	qspin_lock(&heap_lock);
	if (((struct heap_hdr *)heap)->magic != HEAP_MAGIC) {
		h = (struct heap_hdr *)heap;
		h->size = HEAP_SIZE - sizeof(*h);
		h->flags = 0;
		h->magic = HEAP_MAGIC;
	}
	for (h = (struct heap_hdr *)heap; h != 0 && h->magic == HEAP_MAGIC;
	    h = heap_next(h)) {
		if ((h->flags & HEAP_USED) == 0 &&
		    heap_block_size(h) >= size &&
		    (best == 0 || heap_block_size(h) < heap_block_size(best)))
			best = h;
	}
	h = best;
	if (h == 0) {
		heap_failures++;
		qspin_unlock(&heap_lock);
		return (0);
	}
	if (heap_block_size(h) >= size + sizeof(*h) + HEAP_ALIGN) {
		struct heap_hdr *split;
		unsigned old = heap_block_size(h);

		split = (struct heap_hdr *)((unsigned char *)h +
		    sizeof(*h) + size);
		split->size = old - size - sizeof(*h);
		split->flags = 0;
		split->magic = HEAP_MAGIC;
		split->reserved = 0;
		h->size = size;
	}
	h->flags |= HEAP_USED;
	h->reserved = 0;
	total = sizeof(*h) + heap_block_size(h);
	heap_used_bytes += total;
	if (heap_used_bytes > heap_high_bytes)
		heap_high_bytes = heap_used_bytes;
	qspin_unlock(&heap_lock);
	return ((void *)(h + 1));
}

void
free(void *addr, int type)
{
	struct heap_hdr *h, *p;
	(void)type;

	if (addr == 0)
		return;
	if ((unsigned char *)addr < heap + sizeof(*h) ||
	    (unsigned char *)addr >= heap + HEAP_SIZE) {
		printf("malloc: free outside heap %p\n", addr);
		return;
	}
	h = (struct heap_hdr *)addr - 1;
	qspin_lock(&heap_lock);
	if (h->magic != HEAP_MAGIC || (h->flags & HEAP_USED) == 0) {
		qspin_unlock(&heap_lock);
		printf("malloc: duplicate/invalid free %p\n", addr);
		return;
	}
	h->flags &= ~HEAP_USED;
	heap_used_bytes -= sizeof(*h) + heap_block_size(h);
	heap_coalesce(h);
	/* Coalesce with the previous free block by walking from the arena
	 * start.  This is O(n), but frees are uncommon on this path. */
	p = (struct heap_hdr *)heap;
	while (p != 0 && p->magic == HEAP_MAGIC) {
		if (p != h && (p->flags & HEAP_USED) == 0)
			heap_coalesce(p);
		p = heap_next(p);
	}
	qspin_unlock(&heap_lock);
}

/* Diagnostic used by the monitor/dev vmstat path. */
void
malloc_stats(unsigned *used, unsigned *high, unsigned *failures)
{
	if (used)
		*used = heap_used_bytes;
	if (high)
		*high = heap_high_bytes;
	if (failures)
		*failures = heap_failures;
}

/* 中文：blkclr 桩：对指定内存块调用 bzero 清零 */
/* EN: blkclr stub that zero-fills a memory block via bzero */
void
blkclr(void *p, unsigned int len)
{

	bzero(p, len);
}

/* mingw/gcc inserts a call to __main() at the start of main(). */
/* 中文：__main 空桩：满足 mingw/gcc 在 main() 开头插入的 __main() 调用 */
/* EN: No-op __main stub to satisfy the __main() call mingw/gcc inserts at the start of main */
void
__main(void)
{
}
