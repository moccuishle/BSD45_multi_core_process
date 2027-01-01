/*
 * net_mem.c - network heap and mbuf cluster arena on the KVA_NET window.
 *
 * The 4.4BSD stack allocates socket buffers, PCBs, routing entries and mbuf
 * clusters from a long-lived kernel heap.  BSD45's original 256 KB static
 * malloc heap is far too small for a TCP/IP stack and cannot grow.  This file
 * maps the free 4 MB kernel PDE at KVA_NET and runs a power-of-two buddy
 * allocator over it:
 *
 *   [0x000000 .. 0x100000)  1 MB reserved mbuf cluster arena
 *   [0x100000 .. 0x400000)  3 MB general purpose heap
 */
#include <sys/param.h>
#include <sys/types.h>
#include <sys/systm.h>
#include <sys/smp.h>
#include <sys/pmap_as.h>
#include <sys/mbuf.h>
#include <machine/kva.h>
#include "net_compat.h"

extern unsigned page_alloc(void);

#define	NET_MEM_MAGIC	0x424D424Cu
#define	NET_MEM_MINORDER	6
#define	NET_MEM_MAXORDER	22

#define	NET_BF_USED	0
#define	NET_BF_FREE	1

struct net_bblk {
	unsigned	bb_magic;
	unsigned	bb_order;
	unsigned	bb_flags;
	struct net_bblk	*bb_next;
	struct net_bblk	*bb_prev;
	unsigned	bb_pad[3];
};

#define	NET_BBLK_SIZE	(sizeof(struct net_bblk))

static unsigned char *net_arena_base = (unsigned char *)KVA_NET;
static struct net_bblk *net_free_list[NET_MEM_MAXORDER + 1];
static struct qspinlock net_mem_lock;
static int net_mem_ready;
static int net_mem_lock_init;
static unsigned net_used_bytes;
static unsigned net_high_bytes;
static unsigned net_failures;
static unsigned net_bad_frees;

static unsigned char net_early_heap[65536];
static unsigned net_early_used;

int	nmbclusters;
static int net_mbufs_ready;
static char net_mclrefcnt_store[1024];

static void
net_mem_lock_enter(void)
{
	if (!net_mem_lock_init) {
		qspin_init(&net_mem_lock);
		net_mem_lock_init = 1;
	}
	qspin_lock(&net_mem_lock);
}

static void
net_mem_lock_exit(void)
{
	qspin_unlock(&net_mem_lock);
}

static void
bblk_setup(struct net_bblk *b, unsigned order, unsigned flags)
{
	b->bb_magic = NET_MEM_MAGIC;
	b->bb_order = order;
	b->bb_flags = flags;
	b->bb_next = 0;
	b->bb_prev = 0;
}

static void
free_push(struct net_bblk *b, unsigned order)
{
	b->bb_next = net_free_list[order];
	b->bb_prev = 0;
	if (net_free_list[order])
		net_free_list[order]->bb_prev = b;
	net_free_list[order] = b;
}

static void
free_remove(struct net_bblk *b, unsigned order)
{
	if (b->bb_prev)
		b->bb_prev->bb_next = b->bb_next;
	else
		net_free_list[order] = b->bb_next;
	if (b->bb_next)
		b->bb_next->bb_prev = b->bb_prev;
	b->bb_next = 0;
	b->bb_prev = 0;
}

static struct net_bblk *
bblk_alloc_raw(unsigned order)
{
	unsigned k, half;
	struct net_bblk *b, *right;

	for (k = order; k <= NET_MEM_MAXORDER; k++)
		if (net_free_list[k])
			break;
	if (k > NET_MEM_MAXORDER)
		return 0;
	b = net_free_list[k];
	free_remove(b, k);
	while (k > order) {
		half = 1u << (k - 1);
		right = (struct net_bblk *)((unsigned char *)b + half);
		k--;
		bblk_setup(b, k, NET_BF_USED);
		bblk_setup(right, k, NET_BF_FREE);
		free_push(right, k);
	}
	bblk_setup(b, order, NET_BF_USED);
	return b;
}

void
net_mem_init(void)
{
	unsigned i, pa;
	struct net_bblk *whole;
	unsigned char *base;

	if (net_mem_ready)
		return;
	base = net_arena_base;
	for (i = 0; i < KVA_NET_SIZE; i += NBPG) {
		pa = page_alloc();
		if (pa == 0) {
			printf("net_mem: page_alloc failed\n");
			return;
		}
		pmap_as_kern_map(KVA_NET + i, NBPG, pa);
	}
	net_mem_lock_enter();
	for (i = 0; i <= NET_MEM_MAXORDER; i++)
		net_free_list[i] = 0;
	whole = (struct net_bblk *)base;
	bblk_setup(whole, NET_MEM_MAXORDER, NET_BF_FREE);
	free_push(whole, NET_MEM_MAXORDER);
	net_used_bytes = 0;
	net_high_bytes = 0;
	net_failures = 0;
	net_bad_frees = 0;
	net_mem_ready = 1;
	net_mem_lock_exit();
	printf("net_mem: arena 0x%08x size %u KB\n", KVA_NET, KVA_NET_SIZE / 1024);
}

int
net_mbuf_pool_init(void)
{
	struct net_bblk *blk;
	union mcluster *cl, *next;
	int i;

	if (net_mbufs_ready)
		return 0;
	if (!net_mem_ready)
		return -1;
	net_mem_lock_enter();
	blk = bblk_alloc_raw(20);
	if (blk == 0) {
		net_mem_lock_exit();
		printf("net_mem: cannot reserve cluster arena\n");
		return -1;
	}
	net_used_bytes += (1u << 20);
	net_mem_lock_exit();

	mbutl = (struct mbuf *)((unsigned char *)blk + NET_BBLK_SIZE);
	mclrefcnt = net_mclrefcnt_store;
	bzero(mclrefcnt, sizeof(net_mclrefcnt_store));
	next = 0;
	for (i = 0; i < 1023; i++) {
		cl = (union mcluster *)((unsigned char *)mbutl +
		    (i << MCLSHIFT));
		cl->mcl_next = next;
		next = cl;
	}
	mclfree = next;
	nmbclusters = 1023;
	mbstat.m_clusters = 1023;
	mbstat.m_clfree = 1023;
	mbstat.m_mbufs = 0;
	mbstat.m_drops = 0;
	mbstat.m_wait = 0;
	mbstat.m_drain = 0;
	for (i = 0; i < 256; i++)
		mbstat.m_mtypes[i] = 0;
	net_mbufs_ready = 1;
	return 0;
}

int
net_mbuf_cluster_avail(void)
{
	return (mclfree != 0);
}

void *
malloc(unsigned long size, int type, int flags)
{
	unsigned long total;
	unsigned order, sz;
	struct net_bblk *b;
	void *p;

	(void)type;
	(void)flags;
	if (size == 0)
		size = 1;
	if (!net_mem_ready) {
		total = (size + 7UL) & ~7UL;
		if (net_early_used + total > sizeof(net_early_heap))
			return 0;
		p = &net_early_heap[net_early_used];
		net_early_used += (unsigned)total;
		return p;
	}
	if (size > KVA_NET_SIZE - NET_BBLK_SIZE) {
		net_failures++;
		return 0;
	}
	total = size + NET_BBLK_SIZE;
	order = NET_MEM_MINORDER;
	while (order <= NET_MEM_MAXORDER && (1UL << order) < total)
		order++;
	if (order > NET_MEM_MAXORDER) {
		net_failures++;
		return 0;
	}
	net_mem_lock_enter();
	b = bblk_alloc_raw(order);
	if (b != 0) {
		sz = 1u << order;
		net_used_bytes += sz;
		if (net_used_bytes > net_high_bytes)
			net_high_bytes = net_used_bytes;
	} else {
		net_failures++;
	}
	net_mem_lock_exit();
	if (b == 0) {
		printf("net_mem: malloc(%lu) failed\n", size);
		return 0;
	}
	return (void *)((unsigned char *)b + NET_BBLK_SIZE);
}

void
free(void *addr, int type)
{
	struct net_bblk *b, *buddy;
	unsigned long off, boff;
	unsigned order, sz;

	(void)type;
	if (addr == 0)
		return;
	if (!net_mem_ready) {
		if ((unsigned char *)addr >= net_early_heap &&
		    (unsigned char *)addr < net_early_heap + sizeof(net_early_heap))
			return;
		net_bad_frees++;
		return;
	}
	if ((unsigned char *)addr < net_arena_base + NET_BBLK_SIZE ||
	    (unsigned char *)addr >= net_arena_base + KVA_NET_SIZE) {
		net_bad_frees++;
		return;
	}
	b = (struct net_bblk *)((unsigned char *)addr - NET_BBLK_SIZE);
	net_mem_lock_enter();
	if (b->bb_magic != NET_MEM_MAGIC || b->bb_flags != NET_BF_USED ||
	    b->bb_order < NET_MEM_MINORDER || b->bb_order > NET_MEM_MAXORDER) {
		net_bad_frees++;
		net_mem_lock_exit();
		return;
	}
	order = b->bb_order;
	sz = 1u << order;
	off = (unsigned char *)b - net_arena_base;
	if ((off & (sz - 1)) != 0) {
		net_bad_frees++;
		net_mem_lock_exit();
		return;
	}
	b->bb_flags = NET_BF_FREE;
	b->bb_next = 0;
	b->bb_prev = 0;
	while (order < NET_MEM_MAXORDER) {
		boff = off ^ (1UL << order);
		if (boff >= KVA_NET_SIZE)
			break;
		buddy = (struct net_bblk *)(net_arena_base + boff);
		if (buddy->bb_magic != NET_MEM_MAGIC ||
		    buddy->bb_order != order ||
		    buddy->bb_flags != NET_BF_FREE)
			break;
		free_remove(buddy, order);
		buddy->bb_magic = 0;
		if (boff < off) {
			b->bb_magic = 0;
			b = buddy;
			off = boff;
		}
		order++;
		bblk_setup(b, order, NET_BF_FREE);
	}
	bblk_setup(b, order, NET_BF_FREE);
	free_push(b, order);
	if (net_used_bytes >= sz)
		net_used_bytes -= sz;
	else
		net_used_bytes = 0;
	net_mem_lock_exit();
}

void
malloc_stats(unsigned *used, unsigned *high, unsigned *failures)
{
	net_mem_lock_enter();
	if (used)
		*used = net_used_bytes;
	if (high)
		*high = net_high_bytes;
	if (failures)
		*failures = net_failures;
	net_mem_lock_exit();
}

unsigned
net_mem_used(void)
{
	unsigned u;

	u = 0;
	malloc_stats(&u, 0, 0);
	return u;
}
