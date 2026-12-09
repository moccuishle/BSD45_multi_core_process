/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#define	NCDISKS	8			/* max # of component disks */

/*
 * A concatenated disk is described at config time by this structure.
 */
/* 作用：内核中使用的 cddevice 结构，字段含义见各成员注释 */
struct cddevice {
	/* cd_unit：CD-ROM：设备单元号 */
	int	cd_unit;		/* logical unit of this cd */
	/* cd_interleave：CD-ROM：interleave */
	int	cd_interleave;		/* interleave (DEV_BSIZE blocks) */
	/* cd_flags：CD-ROM：标志位集合 */
	int	cd_flags;		/* misc. information */
	/* cd_dk：CD-ROM：磁盘 */
	int	cd_dk;			/* disk number */
	/* dev_t/cd_dev/NCDISKS：设备号：t；CD-ROM：设备号；内核字段 NCDISKS（类型 dev_t） */
	dev_t	cd_dev[NCDISKS];	/* component devices */
};

/* cd_flags */
#define	CDF_SWAP	0x01	/* interleave should be dmmax */
#define CDF_UNIFORM	0x02	/* use LCD of sizes for uniform interleave */

/*
 * Component info table.
 * Describes a single component of a concatenated disk.
 */
/* 作用：内核中使用的 cdcinfo 结构，字段含义见各成员注释 */
struct cdcinfo {
	/* dev_t/ci_dev：设备号：t；ci：设备号 */
	dev_t		ci_dev;	 /* devno */
	/* size_t/ci_size：对象/缓冲区大小：t；ci：对象/缓冲区大小 */
	size_t		ci_size; /* size */
};

/*
 * Interleave description table.
 * Computed at boot time to speed irregular-interleave lookups.
 * The idea is that we interleave in "groups".  First we interleave
 * evenly over all component disks up to the size of the smallest
 * component (the first group), then we interleave evenly over all
 * remaining disks up to the size of the next-smallest (second group),
 * and so on.
 *
 * Each table entry describes the interleave characteristics of one
 * of these groups.  For example if a concatenated disk consisted of
 * three components of 5, 3, and 7 DEV_BSIZE blocks interleaved at
 * DEV_BSIZE (1), the table would have three entries:
 *
 *	ndisk	startblk	startoff	dev
 *	3	0		0		0, 1, 2
 *	2	9		3		0, 2
 *	1	13		5		2
 *	0	-		-		-
 *
 * which says that the first nine blocks (0-8) are interleaved over
 * 3 disks (0, 1, 2) starting at block offset 0 on any component disk,
 * the next 4 blocks (9-12) are interleaved over 2 disks (0, 2) starting
 * at component block 3, and the remaining blocks (13-14) are on disk
 * 2 starting at offset 5.
 */
/* 作用：内核中使用的 cdiinfo 结构，字段含义见各成员注释 */
struct cdiinfo {
	/* ii_ndisk：内核字段 ii_ndisk（类型 int） */
	int	ii_ndisk;	/* # of disks range is interleaved over */
	/* daddr_t/ii_startblk：内核字段 daddr_t（类型 daddr_t）；内核字段 ii_startblk（类型 daddr_t） */
	daddr_t	ii_startblk;	/* starting scaled block # for range */
	/* daddr_t/ii_startoff：内核字段 daddr_t（类型 daddr_t）；内核字段 ii_startoff（类型 daddr_t） */
	daddr_t	ii_startoff;	/* starting component offset (block #) */
	/* ii_index/NCDISKS：ii：索引；内核字段 NCDISKS（类型 char） */
	char	ii_index[NCDISKS];/* ordered list of components in range */
};

#ifdef KERNEL
extern	struct cddevice cddevice[];
#endif
