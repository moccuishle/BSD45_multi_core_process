/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * param.h - SPARC V8 machine-dependent constants.
 *
 * 32-bit big-endian sun4c/sun4m class machine, 4 KiB pages, kernel window at
 * KBOFF 0xFE000000 (see boot/sparc/kernel.ld).
 * 中文：32 位大端 sun4c/sun4m 级机器，4KB 页，内核窗口基址 KBOFF=0xFE000000
 * （见 boot/sparc/kernel.ld）。
 */
#ifndef _MACHINE_PARAM_H_
#define _MACHINE_PARAM_H_

#define	MACHINE		"sparc"
#define	MACHINE_ARCH	"sparc"
#define	NCPUS		1

#define	ALIGNBYTES	7
#define	ALIGN(p)	(((u_int)(p) + ALIGNBYTES) &~ ALIGNBYTES)

#define	NBPG		4096
#define	PGOFSET		(NBPG-1)
#define	PGSHIFT		12
#define	NPTEPG		(NBPG/(sizeof (struct pte)))	/* 1024 */

#define	KERNBASE	0xFE000000
#define	KBOFF		0xFE000000
#define	BTOPKERNBASE	(KERNBASE >> PGSHIFT)

#define	DEV_BSIZE	512
#define	DEV_BSHIFT	9
#define	BLKDEV_IOSIZE	2048
#define	MAXPHYS		(64 * 1024)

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

#define	sparc_round_page(x)	((((unsigned)(x)) + NBPG - 1) & ~(NBPG-1))
#define	sparc_trunc_page(x)	((unsigned)(x) & ~(NBPG-1))
#define	sparc_btop(x)		((unsigned)(x) >> PGSHIFT)
#define	sparc_ptob(x)		((unsigned)(x) << PGSHIFT)

/* Port capabilities consumed by the shared 4.4BSD headers. */
#define	MACHINE_LABELSECTOR	0
#define	MACHINE_LABELOFFSET	64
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
