/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifndef	_SWAP_PAGER_
#define	_SWAP_PAGER_	1

/*
 * In the swap pager, the backing store for an object is organized as an
 * array of some number of "swap blocks".  A swap block consists of a bitmask
 * and some number of contiguous DEV_BSIZE disk blocks.  The minimum size
 * of a swap block is:
 *
 *	max(PAGE_SIZE, dmmin*DEV_BSIZE)			[ 32k currently ]
 *
 * bytes (since the pager interface is page oriented), the maximum size is:
 *
 *	min(#bits(swb_mask)*PAGE_SIZE, dmmax*DEV_BSIZE)	[ 128k currently ]
 *
 * where dmmin and dmmax are left over from the old VM interface.  The bitmask
 * (swb_mask) is used by swap_pager_haspage() to determine if a particular
 * page has actually been written; i.e. the pager copy of the page is valid.
 * All swap blocks in the backing store of an object will be the same size.
 *
 * The reason for variable sized swap blocks is to reduce fragmentation of
 * swap resources.  Whenever possible we allocate smaller swap blocks to
 * smaller objects.  The swap block size is determined from a table of
 * object-size vs. swap-block-size computed at boot time.
 */
typedef	int	sw_bm_t;	/* pager bitmask */

/* 作用：交换设备中一组连续页的描述 */
struct	swblock {
	/* sw_bm_t/swb_mask：状态字：bm：t；swb：位掩码 */
	sw_bm_t	 swb_mask;	/* bitmask of valid pages in this block */
	/* daddr_t/swb_block：虚拟内存子系统字段 daddr_t（类型 daddr_t）；虚拟内存子系统字段 swb_block（类型 daddr_t） */
	daddr_t	 swb_block;	/* starting disk block for this block */
};
typedef struct swblock	*sw_blk_t;

/*
 * Swap pager private data.
 */
/* 作用：交换分页器状态，管理交换对象的块与页 */
struct swpager {
	/* vm_size_t/sw_osize：虚拟内存：对象/缓冲区大小：t；状态字：osize */
	vm_size_t    sw_osize;	/* size of object we are backing (bytes) */
	/* sw_bsize：状态字：bsize */
	int	     sw_bsize;	/* size of swap blocks (DEV_BSIZE units) */
	/* sw_nblocks：状态字：nblocks */
	int	     sw_nblocks;/* number of blocks in list (sw_blk_t units) */
	/* sw_blk_t/sw_blocks：状态字：blk：t；状态字：占用块数 */
	sw_blk_t     sw_blocks;	/* pointer to list of swap blocks */
	/* sw_flags：状态字：标志位集合 */
	short	     sw_flags;	/* flags */
	/* sw_poip：状态字：poip */
	short	     sw_poip;	/* pageouts in progress */
};
typedef struct swpager	*sw_pager_t;

#define	SW_WANTED	0x01
#define SW_NAMED	0x02

#endif	/* _SWAP_PAGER_ */
