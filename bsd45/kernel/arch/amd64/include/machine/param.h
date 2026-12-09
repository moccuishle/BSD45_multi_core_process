/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * param.h - amd64 (long mode) machine-dependent constants.
 *
 * This is the real amd64 header, not the i386 copy: 4 KiB pages, 2 MiB large
 * pages, the kernel linked in the top 2 GiB at 0xFFFFFFFF80101000, and the
 * same port-capability macros the shared 4.4BSD headers ask about.
 * 中文：真正的 amd64 头，不是 i386 拷贝：4KB 页、2MB 大页、内核链接在
 * 0xFFFFFFFF80101000 的高 2GB，以及共享头查询的端口能力宏。
 */
#ifndef _MACHINE_PARAM_H_
#define _MACHINE_PARAM_H_

#define	MACHINE		"amd64"
#define	MACHINE_ARCH	"amd64"
#define	NCPUS		1

#define	ALIGNBYTES	7
#define	ALIGN(p)	(((u_long)(p) + ALIGNBYTES) &~ ALIGNBYTES)

#define	NBPG		4096		/* bytes/page */
#define	PGOFSET		(NBPG-1)
#define	PGSHIFT		12
#define	NPTEPG		(NBPG/(sizeof (struct pte)))	/* 512 */

#define	NBPDR		(512*NBPG)	/* 2 MiB large page */
#define	PDROFSET	(NBPDR-1)
#define	PDRSHIFT	21

#define	KERNBASE	0xFFFFFFFF80000000UL	/* kernel virtual base */
#define	KBOFF		KERNBASE
#define	MACHINE_PHYS_BASE	0	/* PC: RAM starts at physical 0 */
#define	BTOPKERNBASE	(KERNBASE >> PGSHIFT)

#define	DEV_BSIZE	512
#define	DEV_BSHIFT	9
#define	BLKDEV_IOSIZE	2048
#define	MAXPHYS		(128 * 1024)

#define	CLSIZE		1
#define	CLSIZELOG2	0
#define	SSIZE		1
#define	SINCR		1
#define	UPAGES		2

#define	MSIZE		256
#define	MCLBYTES	2048
#define	MCLSHIFT	11
#define	MCLOFSET	(MCLBYTES - 1)
#ifndef NMBCLUSTERS
#define	NMBCLUSTERS	256
#endif
#ifndef NKMEMCLUSTERS
#define	NKMEMCLUSTERS	(2048*1024/CLBYTES)
#endif

#define	ctos(x)		(x)
#define	stoc(x)		(x)
#define	ctod(x)		((x)<<(PGSHIFT-DEV_BSHIFT))
#define	dtoc(x)		((x)>>(PGSHIFT-DEV_BSHIFT))
#define	dtob(x)		((x)<<DEV_BSHIFT)
#define	ctob(x)		((x)<<PGSHIFT)
#define	btoc(x)		(((unsigned)(x)+(NBPG-1))>>PGSHIFT)
#define	btodb(bytes)	((bytes) >> DEV_BSHIFT)
#define	dbtob(db)	((db) << DEV_BSHIFT)
#define	bdbtofsb(bn)	((bn) / (BLKDEV_IOSIZE/DEV_BSIZE))

/* amd64 conversion macros (64-bit clean). */
#define	amd64_round_page(x)	((((u_long)(x)) + NBPG - 1) & ~(NBPG-1))
#define	amd64_trunc_page(x)	((u_long)(x) & ~(NBPG-1))
#define	amd64_btop(x)		((u_long)(x) >> PGSHIFT)
#define	amd64_ptob(x)		((u_long)(x) << PGSHIFT)

/* Port capabilities consumed by the shared 4.4BSD headers. */
#define	MACHINE_LABELSECTOR	1
#define	MACHINE_LABELOFFSET	0
#define	MACHINE_NETISR_SOFTCLOCK	1

#ifndef KERNEL
#define	DELAY(n)	{ register int N = (n); while (--N > 0); }
#endif

#ifndef _SIMPLELOCK_H_
#define _SIMPLELOCK_H_
/* 作用：简单锁（架构相关原子锁字） */
struct simplelock {
	/* lock_data：锁：数据区 */
	int	lock_data;
};
#endif

#endif /* _MACHINE_PARAM_H_ */
