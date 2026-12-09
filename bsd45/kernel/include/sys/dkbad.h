/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * Definitions needed to perform bad sector revectoring ala DEC STD 144.
 *
 * The bad sector information is located in the first 5 even numbered
 * sectors of the last track of the disk pack.  There are five identical
 * copies of the information, described by the dkbad structure.
 *
 * Replacement sectors are allocated starting with the first sector before
 * the bad sector information and working backwards towards the beginning of
 * the disk.  A maximum of 126 bad sectors are supported.  The position of
 * the bad sector in the bad sector table determines which replacement sector
 * it corresponds to.
 *
 * The bad sector information and replacement sectors are conventionally
 * only accessible through the 'c' file system partition of the disk.  If
 * that partition is used for a file system, the user is responsible for
 * making sure that it does not overlap the bad sector information or any
 * replacement sectors.
 */
/* 作用：系统接口定义中使用的 dkbad 结构，字段含义见各成员注释 */
struct dkbad {
	/* int32_t/bt_csn：系统接口定义字段 int32_t（类型 int32_t）；坏扇区表：csn */
	int32_t   bt_csn;		/* cartridge serial number */
	/* u_int16_t/bt_mbz：系统接口定义字段 u_int16_t（类型 u_int16_t）；坏扇区表：mbz */
	u_int16_t bt_mbz;		/* unused; should be 0 */
	/* u_int16_t/bt_flag：系统接口定义字段 u_int16_t（类型 u_int16_t）；坏扇区表：标志位 */
	u_int16_t bt_flag;		/* -1 => alignment cartridge */
	/* 作用：磁盘坏扇区表条目，记录一个坏扇区的柱面与磁道扇区号 */
	struct bt_bad {
		/* u_int16_t/bt_cyl：系统接口定义字段 u_int16_t（类型 u_int16_t）；坏扇区表：柱面号 */
		u_int16_t bt_cyl;	/* cylinder number of bad sector */
		/* u_int16_t/bt_trksec：系统接口定义字段 u_int16_t（类型 u_int16_t）；坏扇区表：磁道/扇区号 */
		u_int16_t bt_trksec;	/* track and sector number */
	} bt_bad[126];
};

#define	ECC	0
#define	SSE	1
#define	BSE	2
#define	CONT	3
