/*
 * Copyright (c) 1987, 1991, 1993
 *	The Regents of the University of California.  All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. All advertising materials mentioning features or use of this software
 *    must display the following acknowledgement:
 *	This product includes software developed by the University of
 *	California, Berkeley and its contributors.
 * 4. Neither the name of the University nor the names of its contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE REGENTS AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE REGENTS OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 *
 *	@(#)kern_malloc.c	8.4 (Berkeley) 5/20/95
 */

#include <sys/param.h>
#include <sys/kprocess.h>
#include <sys/map.h>
#include <sys/kernel.h>
#include <sys/malloc.h>
#include "sys/smp.h"		/* S445: spin_lock - see the audit below */

/*
 * S445: the one lock for the bucket free lists.  A zeroed `struct spinlock'
 * is unlocked, so no explicit init is needed before the first use - but
 * kmeminit() still initialises it so the invariant holds even if the first
 * allocation ever happens before BSS is what we think it is.
 * 中文：桶空闲链表的唯一一把锁。全零的 `struct spinlock` 就是未锁定状态，
 * 所以首次使用前不需要显式初始化——但 kmeminit() 里仍然初始化一次，让
 * "第一次分配一定发生在 BSS 就绪之后"这个假设不依赖运气。
 */
/* S446: queued lock - malloc/free is on every kernel path. */
static struct qspinlock kmem_lock;

/*
 * S445: exported for the MALLOC/FREE macro fast path in sys/malloc.h, which
 * touches the same lists directly.  Keep the pair trivial so the macro path
 * stays as cheap as the unlocked one it replaces.
 * 中文：导出给 sys/malloc.h 的 MALLOC/FREE 宏快路径用，它们直接操作同一批
 * 链表。这对接口保持极简，让宏路径和它替换掉的无锁版本一样便宜。
 */
void
kmem_bucket_lock(void)
{

	qspin_lock(&kmem_lock);
}

void
kmem_bucket_unlock(void)
{

	qspin_unlock(&kmem_lock);
}

#include <vm/vm.h>
#include <vm/vm_kern.h>

struct kmembuckets bucket[MINBUCKET + 16];
struct kmemstats kmemstats[M_LAST];
struct kmemusage *kmemusage;
char *kmembase, *kmemlimit;
char *memname[] = INITKMEMNAMES;

#ifdef DIAGNOSTIC
/*
 * This structure provides a set of masks to catch unaligned frees.
 */
long addrmask[] = { 0,
	0x00000001, 0x00000003, 0x00000007, 0x0000000f,
	0x0000001f, 0x0000003f, 0x0000007f, 0x000000ff,
	0x000001ff, 0x000003ff, 0x000007ff, 0x00000fff,
	0x00001fff, 0x00003fff, 0x00007fff, 0x0000ffff,
};

/*
 * The WEIRD_ADDR is used as known text to copy into free objects so
 * that modifications after frees can be detected.
 */
#define WEIRD_ADDR	0xdeadbeef
#define MAX_COPY	32

/*
 * Normally the first word of the structure is used to hold the list
 * pointer for free objects. However, when running with diagnostics,
 * we use the third and fourth fields, so as to catch modifications
 * in the most commonly trashed first two words.
 */
/* 作用：malloc 空闲块链表节点 */
struct freelist {
	/* spare0：系统接口定义字段 spare0（类型 long） */
	long	spare0;
	/* type：类型 */
	short	type;
	/* spare1：系统接口定义字段 spare1（类型 long） */
	long	spare1;
	/* caddr_t/next：系统接口定义字段 caddr_t（类型 caddr_t）；指向下一个节点 */
	caddr_t	next;
};
#else /* !DIAGNOSTIC */
/* 作用：malloc 空闲块链表节点 */
struct freelist {
	/* caddr_t/next：系统接口定义字段 caddr_t（类型 caddr_t）；指向下一个节点 */
	caddr_t	next;
};
#endif /* DIAGNOSTIC */

/*
 * Allocate a block of memory
 */
/* 中文：从按大小分桶的空闲链表分配一块内核内存，必要时向 kmem_map 申请新页，并维护统计与诊断信息 */
/* EN: Allocate kernel memory from the size-bucketed free lists, obtaining new pages from kmem_map when needed, while maintaining statistics and diagnostics */
void *
malloc(size, type, flags)
	unsigned long size;
	int type, flags;
{
	register struct kmembuckets *kbp;
	register struct kmemusage *kup;
	register struct freelist *freep;
	long indx, npg, allocsize;
	caddr_t va, cp, savedlist;
#ifdef DIAGNOSTIC
	long *end, *lp;
	int copysize;
	char *savedtype;
#endif
#ifdef DEBUG
	extern int simplelockrecurse;
#endif
#ifdef KMEMSTATS
	register struct kmemstats *ksp = &kmemstats[type];

	if (((unsigned long)type) > M_LAST)
		panic("malloc - bogus type");
#endif
	indx = BUCKETINDX(size);
	kbp = &bucket[indx];
	/*
	 * S445: the bucket lists are machine-wide state, so they get a real
	 * lock.  The old `splimp()' here was worse than useless: it ends with
	 * `sti' (see isa/icu.s), so the "critical section" ran with interrupts
	 * ON and no lock - two cores freeing into the same bucket raced on the
	 * freelist, and it also wrote the global 8259 mask from any core.  The
	 * lock is dropped around everything that can sleep (tsleep, the
	 * kmem_malloc page fault), which is exactly what the old code pretended
	 * splimp did not need.
	 * 中文：桶链表是全机状态，必须用真锁。这里的 `splimp()` 比没用还糟：它以
	 * `sti` 结尾（见 isa/icu.s），所谓临界区实际是"中断开着、也没有锁"——两个
	 * 核往同一个桶 free 会在空闲链表上互踩，它还会从任意核写全局 8259 掩码。
	 * 锁在所有可能睡眠的地方（tsleep、kmem_malloc 的缺页）都放开——这正是旧
	 * 代码假装 splimp 不需要做的事。
	 */
	kmem_bucket_lock();
#ifdef KMEMSTATS
	while (ksp->ks_memuse >= ksp->ks_limit) {
		if (flags & M_NOWAIT) {
			kmem_bucket_unlock();
			return ((void *) NULL);
		}
		if (ksp->ks_limblocks < 65535)
			ksp->ks_limblocks++;
		kmem_bucket_unlock();
		tsleep((caddr_t)ksp, PSWP+2, memname[type], 0);
		kmem_bucket_lock();
	}
	ksp->ks_size |= 1 << indx;
#endif
#ifdef DIAGNOSTIC
	copysize = 1 << indx < MAX_COPY ? 1 << indx : MAX_COPY;
#endif
#ifdef DEBUG
	if (flags & M_NOWAIT)
		simplelockrecurse++;
#endif
	if (kbp->kb_next == NULL) {
		kbp->kb_last = NULL;
		if (size > MAXALLOCSAVE)
			allocsize = roundup(size, CLBYTES);
		else
			allocsize = 1 << indx;
		npg = clrnd(btoc(allocsize));
		/*
		 * S445: kmem_malloc can fault pages in, which sleeps - the
		 * lock must not be held across it.  Re-take it afterwards; the
		 * `savedlist' dance below already assumed somebody else could
		 * have filled this bucket in the meantime.
		 * 中文：kmem_malloc 可能缺页睡眠，不能持锁跨过它。回来后重新
		 * 拿锁；下面的 `savedlist` 逻辑本来就假设这期间可能有别人填过
		 * 这个桶。
		 */
		kmem_bucket_unlock();
		va = (caddr_t) kmem_malloc(kmem_map, (vm_size_t)ctob(npg),
					   !(flags & M_NOWAIT));
		if (va == NULL) {
			return ((void *) NULL);
#ifdef DEBUG
			if (flags & M_NOWAIT)
				simplelockrecurse--;
#endif
			return ((void *) NULL);
		}
		kmem_bucket_lock();
#ifdef KMEMSTATS
		kbp->kb_total += kbp->kb_elmpercl;
#endif
		kup = btokup(va);
		kup->ku_indx = indx;
		if (allocsize > MAXALLOCSAVE) {
			if (npg > 65535)
				panic("malloc: allocation too large");
			kup->ku_pagecnt = npg;
#ifdef KMEMSTATS
			ksp->ks_memuse += allocsize;
#endif
			goto out;
		}
#ifdef KMEMSTATS
		kup->ku_freecnt = kbp->kb_elmpercl;
		kbp->kb_totalfree += kbp->kb_elmpercl;
#endif
		/*
		 * Just in case we blocked while allocating memory,
		 * and someone else also allocated memory for this
		 * bucket, don't assume the list is still empty.
		 */
		savedlist = kbp->kb_next;
		kbp->kb_next = cp = va + (npg * NBPG) - allocsize;
		for (;;) {
			freep = (struct freelist *)cp;
#ifdef DIAGNOSTIC
			/*
			 * Copy in known text to detect modification
			 * after freeing.
			 */
			end = (long *)&cp[copysize];
			for (lp = (long *)cp; lp < end; lp++)
				*lp = WEIRD_ADDR;
			freep->type = M_FREE;
#endif /* DIAGNOSTIC */
			if (cp <= va)
				break;
			cp -= allocsize;
			freep->next = cp;
		}
		freep->next = savedlist;
		if (kbp->kb_last == NULL)
			kbp->kb_last = (caddr_t)freep;
	}
	va = kbp->kb_next;
	kbp->kb_next = ((struct freelist *)va)->next;
#ifdef DIAGNOSTIC
	freep = (struct freelist *)va;
	savedtype = (unsigned)freep->type < M_LAST ?
		memname[freep->type] : "???";
	if (kbp->kb_next &&
	    !kernacc(kbp->kb_next, sizeof(struct freelist), 0)) {
		printf("%s of object 0x%x size %d %s %s (invalid addr 0x%x)\n",
			"Data modified on freelist: word 2.5", va, size,
			"previous type", savedtype, kbp->kb_next);
		kbp->kb_next = NULL;
	}
#if BYTE_ORDER == BIG_ENDIAN
	freep->type = WEIRD_ADDR >> 16;
#endif
#if BYTE_ORDER == LITTLE_ENDIAN
	freep->type = (short)WEIRD_ADDR;
#endif
	if (((long)(&freep->next)) & 0x2)
		freep->next = (caddr_t)((WEIRD_ADDR >> 16)|(WEIRD_ADDR << 16));
	else
		freep->next = (caddr_t)WEIRD_ADDR;
	end = (long *)&va[copysize];
	for (lp = (long *)va; lp < end; lp++) {
		if (*lp == WEIRD_ADDR)
			continue;
		printf("%s %d of object 0x%x size %d %s %s (0x%x != 0x%x)\n",
			"Data modified on freelist: word", lp - (long *)va,
			va, size, "previous type", savedtype, *lp, WEIRD_ADDR);
		break;
	}
	freep->spare0 = 0;
#endif /* DIAGNOSTIC */
#ifdef KMEMSTATS
	kup = btokup(va);
	if (kup->ku_indx != indx)
		panic("malloc: wrong bucket");
	if (kup->ku_freecnt == 0)
		panic("malloc: lost data");
	kup->ku_freecnt--;
	kbp->kb_totalfree--;
	ksp->ks_memuse += 1 << indx;
out:
	kbp->kb_calls++;
	ksp->ks_inuse++;
	ksp->ks_calls++;
	if (ksp->ks_memuse > ksp->ks_maxused)
		ksp->ks_maxused = ksp->ks_memuse;
#else
out:
#endif
	kmem_bucket_unlock();
#ifdef DEBUG
	if (flags & M_NOWAIT)
		simplelockrecurse--;
#endif
	return ((void *) va);
}

/*
 * Free a block of memory allocated by malloc.
 */
/* 中文：释放由 malloc 分配的内存块，把它放回对应大小的空闲桶链表并更新统计，同时检查重复释放和数据被改写 */
/* EN: Free a block allocated by malloc, returning it to its size-bucket free list and updating statistics, with checks for duplicate frees and modified data */
void
free(addr, type)
	void *addr;
	int type;
{
	register struct kmembuckets *kbp;
	register struct kmemusage *kup;
	register struct freelist *freep;
	long size;
	long npg;			/* S445: read before dropping the lock */
#ifdef DIAGNOSTIC
	caddr_t cp;
	long *end, *lp, alloc, copysize;
#endif
#ifdef KMEMSTATS
	register struct kmemstats *ksp = &kmemstats[type];
#endif

	kup = btokup(addr);
	size = 1 << kup->ku_indx;
	kbp = &bucket[kup->ku_indx];
	kmem_bucket_lock();
#ifdef DIAGNOSTIC
	/*
	 * Check for returns of data that do not point to the
	 * beginning of the allocation.
	 */
	if (size > NBPG * CLSIZE)
		alloc = addrmask[BUCKETINDX(NBPG * CLSIZE)];
	else
		alloc = addrmask[kup->ku_indx];
	if (((u_long)addr & alloc) != 0)
		panic("free: unaligned addr 0x%x, size %d, type %s, mask %d\n",
			addr, size, memname[type], alloc);
#endif /* DIAGNOSTIC */
	if (size > MAXALLOCSAVE) {
		/*
		 * S445: kmem_free walks the vm map and can take pmap/vm locks,
		 * so it must run outside kmem_lock - holding it here would be
		 * the first kmem_lock -> vm_lock edge, and every other path
		 * (malloc's kmem_malloc, the callers) takes vm locks *without*
		 * kmem_lock.  Read the page count first, drop the lock, free,
		 * take it back for the bookkeeping, and do the wakeup at the
		 * very end - wakeup walks scheduler state, which must never be
		 * reached with this spinlock held.
		 * 中文：kmem_free 会走 vm 映射、拿 pmap/vm 锁，所以必须在
		 * kmem_lock 之外执行——否则就造出第一条 kmem_lock -> vm_lock 的
		 * 顺序，而其它路径（malloc 的 kmem_malloc、各调用方）都是不持
		 * kmem_lock 拿 vm 锁的。先读页数、放锁、释放、再拿锁记账；wakeup
		 * 会走调度器状态，绝不能持这把自旋锁时调用，放到最后。
		 */
		npg = kup->ku_pagecnt;
		kmem_bucket_unlock();
		kmem_free(kmem_map, (vm_offset_t)addr, ctob(npg));
		kmem_bucket_lock();
#ifdef KMEMSTATS
		size = npg << PGSHIFT;
		ksp->ks_memuse -= size;
		kup->ku_indx = 0;
		kup->ku_pagecnt = 0;
		ksp->ks_inuse--;
		kbp->kb_total -= 1;
#endif
		kmem_bucket_unlock();
#ifdef KMEMSTATS
		if (ksp->ks_memuse + size >= ksp->ks_limit &&
		    ksp->ks_memuse < ksp->ks_limit)
			wakeup((caddr_t)ksp);
#endif
		return;
	}
	freep = (struct freelist *)addr;
#ifdef DIAGNOSTIC
	/*
	 * Check for multiple frees. Use a quick check to see if
	 * it looks free before laboriously searching the freelist.
	 */
	if (freep->spare0 == WEIRD_ADDR) {
		for (cp = kbp->kb_next; cp; cp = *(caddr_t *)cp) {
			if (addr != cp)
				continue;
			printf("multiply freed item 0x%x\n", addr);
			panic("free: duplicated free");
		}
	}
	/*
	 * Copy in known text to detect modification after freeing
	 * and to make it look free. Also, save the type being freed
	 * so we can list likely culprit if modification is detected
	 * when the object is reallocated.
	 */
	copysize = size < MAX_COPY ? size : MAX_COPY;
	end = (long *)&((caddr_t)addr)[copysize];
	for (lp = (long *)addr; lp < end; lp++)
		*lp = WEIRD_ADDR;
	freep->type = type;
#endif /* DIAGNOSTIC */
#ifdef KMEMSTATS
	kup->ku_freecnt++;
	if (kup->ku_freecnt >= kbp->kb_elmpercl)
		if (kup->ku_freecnt > kbp->kb_elmpercl)
			panic("free: multiple frees");
		else if (kbp->kb_totalfree > kbp->kb_highwat)
			kbp->kb_couldfree++;
	kbp->kb_totalfree++;
	ksp->ks_memuse -= size;
	if (ksp->ks_memuse + size >= ksp->ks_limit &&
	    ksp->ks_memuse < ksp->ks_limit)
		wakeup((caddr_t)ksp);
	ksp->ks_inuse--;
#endif
	if (kbp->kb_next == NULL)
		kbp->kb_next = addr;
	else
		((struct freelist *)kbp->kb_last)->next = addr;
	freep->next = NULL;
	kbp->kb_last = addr;
	kmem_bucket_unlock();
}

/*
 * Initialize the kernel memory allocator
 */
/* 中文：初始化内核内存分配器：分配 kmemusage 数组、建立 kmem_map 子映射并初始化各内存桶的统计上限 */
/* EN: Initialize the kernel memory allocator: allocate the kmemusage array, create the kmem_map submap and initialize per-bucket statistics limits */
kmeminit()
{
	register long indx;
	int npg;

#if	((MAXALLOCSAVE & (MAXALLOCSAVE - 1)) != 0)
		ERROR!_kmeminit:_MAXALLOCSAVE_not_power_of_2
#endif
#if	(MAXALLOCSAVE > MINALLOCSIZE * 32768)
		ERROR!_kmeminit:_MAXALLOCSAVE_too_big
#endif
#if	(MAXALLOCSAVE < CLBYTES)
		ERROR!_kmeminit:_MAXALLOCSAVE_too_small
#endif
	npg = VM_KMEM_SIZE/ NBPG;
	qspin_init(&kmem_lock);		/* S445 audit + S446 queued form */
	kmemusage = (struct kmemusage *) kmem_alloc(kernel_map,
		(vm_size_t)(npg * sizeof(struct kmemusage)));
	kmem_map = kmem_suballoc(kernel_map, (vm_offset_t *)&kmembase,
		(vm_offset_t *)&kmemlimit, (vm_size_t)(npg * NBPG), FALSE);
#ifdef KMEMSTATS
	for (indx = 0; indx < MINBUCKET + 16; indx++) {
		if (1 << indx >= CLBYTES)
			bucket[indx].kb_elmpercl = 1;
		else
			bucket[indx].kb_elmpercl = CLBYTES / (1 << indx);
		bucket[indx].kb_highwat = 5 * bucket[indx].kb_elmpercl;
	}
	for (indx = 0; indx < M_LAST; indx++)
		kmemstats[indx].ks_limit = npg * NBPG * 6 / 10;
#endif
}
