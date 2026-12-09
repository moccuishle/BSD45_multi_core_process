/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * param.h - machine-dependent constants for ARMv7-A (AArch32).
 *
 * P2: this replaces the i386 copy that stood in as the P1 baseline.  The
 * values below are the ARM ones:
 *   - 4 KB hardware pages (NBPG/PGSHIFT), as in the ARMv7 short-descriptor
 *     translation scheme;
 *   - a 1 MB L1 section (NBPDR/PDRSHIFT 20), the unit an L1 entry can map
 *     directly;
 *   - KERNBASE 0xC0000000, matching KBOFF in boot/arm/kernel.ld: the kernel
 *     virtual base and the physical-to-virtual offset are the same number, so
 *     VA = PA + KERNBASE is the identity window the generic runtime expects.
 */
#ifndef _MACHINE_PARAM_H_
#define _MACHINE_PARAM_H_

#define	MACHINE		"arm"
#define	NCPUS		1

#define	ALIGNBYTES	3
#define	ALIGN(p)	(((u_int)(p) + ALIGNBYTES) &~ ALIGNBYTES)

#define	NBPG		4096		/* bytes/page */
#define	PGOFSET		(NBPG-1)	/* byte offset into page */
#define	PGSHIFT		12		/* LOG2(NBPG) */
#define	NPTEPG		(NBPG/(sizeof (struct pte)))

#define	NBPDR		(1024*NBPG)	/* bytes per L1 section: 1 MB */
#define	PDROFSET	(NBPDR-1)	/* byte offset into section */
#define	PDRSHIFT	20		/* LOG2(NBPDR) */

#define	KERNBASE	0xC0000000	/* start of kernel virtual (KBOFF) */
#define	MACHINE_PHYS_BASE	0x40000000	/* RAM base of the reference board */
/* PA -> kernel VA for page-table pages: VA = PA + (KERNBASE - PHYS_BASE). */
#define	MACHINE_PA_TO_KVA(pa)	((unsigned)(pa) + (KERNBASE - MACHINE_PHYS_BASE))
#define	BTOPKERNBASE	((u_long)KERNBASE >> PGSHIFT)

#define	DEV_BSIZE	512
#define	DEV_BSHIFT	9		/* log2(DEV_BSIZE) */
#define BLKDEV_IOSIZE	2048
#define	MAXPHYS		(64 * 1024)	/* max raw I/O transfer size */

#define	CLSIZE		1
#define	CLSIZELOG2	0

/* NOTE: SSIZE, SINCR and UPAGES must be multiples of CLSIZE */
#define	SSIZE	1		/* initial stack size/NBPG */
#define	SINCR	1		/* increment of stack/NBPG */

#define	UPAGES	2		/* pages of u-area */

#define	MSIZE		128		/* size of an mbuf */
#define	MCLBYTES	1024
#define	MCLSHIFT	10
#define	MCLOFSET	(MCLBYTES - 1)
#ifndef NMBCLUSTERS
#ifdef GATEWAY
#define	NMBCLUSTERS	512
#else
#define	NMBCLUSTERS	256
#endif
#endif

#ifndef NKMEMCLUSTERS
#define	NKMEMCLUSTERS	(2048*1024/CLBYTES)
#endif

/* Core clicks (4096 bytes) to segments and vice versa */
#define	ctos(x)	(x)
#define	stoc(x)	(x)

/* Core clicks (4096 bytes) to disk blocks */
#define	ctod(x)	((x)<<(PGSHIFT-DEV_BSHIFT))
#define	dtoc(x)	((x)>>(PGSHIFT-DEV_BSHIFT))
#define	dtob(x)	((x)<<DEV_BSHIFT)

#define	ctob(x)	((x)<<PGSHIFT)

#define	btoc(x)	(((unsigned)(x)+(NBPG-1))>>PGSHIFT)

#define	btodb(bytes)	((bytes) >> DEV_BSHIFT)
#define	dbtob(db)	((db) << DEV_BSHIFT)

#define	bdbtofsb(bn)	((bn) / (BLKDEV_IOSIZE/DEV_BSIZE))

/* ARM derived conversion macros */
#define arm_round_pdr(x)	((((unsigned)(x)) + NBPDR - 1) & ~(NBPDR-1))
#define arm_trunc_pdr(x)	((unsigned)(x) & ~(NBPDR-1))
#define arm_round_page(x)	((((unsigned)(x)) + NBPG - 1) & ~(NBPG-1))
#define arm_trunc_page(x)	((unsigned)(x) & ~(NBPG-1))
#define arm_btod(x)		((unsigned)(x) >> PDRSHIFT)
#define arm_dtob(x)		((unsigned)(x) << PDRSHIFT)
#define arm_btop(x)		((unsigned)(x) >> PGSHIFT)
#define arm_ptob(x)		((unsigned)(x) << PGSHIFT)

#ifndef KERNEL
/* DELAY is in locore.s for the kernel */
#define	DELAY(n)	{ register int N = (n); while (--N > 0); }
#endif

#ifndef _SIMPLELOCK_H_
#define _SIMPLELOCK_H_
/*
 * A simple spin lock.  On ARMv7-A the atomic test-and-set is LDREX/STREX (or
 * SWP on older cores); it is implemented in arch/arm/atomic.c.  NCPUS is 1 on
 * this port, so the inline fast path below is not compiled in; the structure
 * stays one word wide.
 */
/* 作用：简单锁（架构相关原子锁字） */
struct simplelock {
	/* lock_data：锁：数据区 */
	int	lock_data;
};
#endif /* !_SIMPLELOCK_H_ */

#endif /* _MACHINE_PARAM_H_ */
