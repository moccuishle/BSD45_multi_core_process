/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifndef _SYS_DMAP_H_
#define	_SYS_DMAP_H_

/*
 * Definitions for the mapping of vitual swap space to the physical swap
 * area - the disk map.
 */
#define	NDMAP	38		/* size of the swap area map */

/* 作用：系统接口定义中使用的 dmap 结构，字段含义见各成员注释 */
struct dmap {
	/* swblk_t/dm_size：系统接口定义字段 swblk_t（类型 swblk_t）；dm：对象/缓冲区大小 */
	swblk_t dm_size;	/* current size used by process */
	/* swblk_t/dm_alloc：系统接口定义字段 swblk_t（类型 swblk_t）；系统接口定义字段 dm_alloc（类型 swblk_t） */
	swblk_t dm_alloc;	/* amount of physical swap space allocated */
	/* swblk_t/dm_map/NDMAP：系统接口定义字段 swblk_t（类型 swblk_t）；系统接口定义字段
	 * dm_map（类型 swblk_t）；系统接口定义字段 NDMAP（类型 swblk_t）
	 */
	swblk_t dm_map[NDMAP];	/* first disk block number in each chunk */
};
#ifdef KERNEL
struct dmap zdmap;
int dmmin, dmmax, dmtext;
#endif

/* The following structure is that ``returned'' from a call to vstodb(). */
/* 作用：系统接口定义中使用的 dblock 结构，字段含义见各成员注释 */
struct dblock {
	/* swblk_t/db_base：系统接口定义字段 swblk_t（类型 swblk_t）；db：基址 */
	swblk_t db_base;	/* base of physical contig drum block */
	/* swblk_t/db_size：系统接口定义字段 swblk_t（类型 swblk_t）；db：对象/缓冲区大小 */
	swblk_t db_size;	/* size of block */
};
#endif	/* !_SYS_DMAP_H_ */
