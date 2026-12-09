/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * param.h - machine-dependent constants for MIPS32 (little-endian).
 *
 * P2: this replaces the i386 copy that stood in as the P1 baseline.  The
 * values below are the MIPS ones:
 *   - 4 KB hardware pages (NBPG/PGSHIFT);
 *   - KERNBASE 0x80000000, matching KBOFF in boot/mips/kernel.ld: kseg0 is
 *     the unmapped cached window whose virtual base is 0x80000000, so the
 *     kernel runs with the TLB off and VA = PA + KERNBASE is the identity
 *     window the generic runtime expects;
 *   - NBPDR/PDRSHIFT name a 4 MB granularity for the generic pager only; MIPS
 *     has no x86-style page directory.
 */
#ifndef _MACHINE_PARAM_H_
#define _MACHINE_PARAM_H_

#define	MACHINE		"mips"
#define	NCPUS		1

#define	ALIGNBYTES	3
#define	ALIGN(p)	(((u_int)(p) + ALIGNBYTES) &~ ALIGNBYTES)

#define	NBPG		4096		/* bytes/page */
#define	PGOFSET		(NBPG-1)	/* byte offset into page */
#define	PGSHIFT		12		/* LOG2(NBPG) */
#define	NPTEPG		(NBPG/(sizeof (struct pte)))

#define	NBPDR		(1024*NBPG)	/* generic 4 MB cluster, no HW page dir */
#define	PDROFSET	(NBPDR-1)
#define	PDRSHIFT	22

#define	KERNBASE	0x80000000	/* kseg0 virtual base (KBOFF) */
#define	MACHINE_PHYS_BASE	0	/* RAM starts at physical 0 on Malta */
/* kseg0 identity: VA = PA + KERNBASE (same relation boot/mips/kernel.ld uses). */
#define	MACHINE_PA_TO_KVA(pa)	((unsigned)(pa) + KERNBASE)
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

/* MIPS derived conversion macros */
#define mips_round_pdr(x)	((((unsigned)(x)) + NBPDR - 1) & ~(NBPDR-1))
#define mips_trunc_pdr(x)	((unsigned)(x) & ~(NBPDR-1))
#define mips_round_page(x)	((((unsigned)(x)) + NBPG - 1) & ~(NBPG-1))
#define mips_trunc_page(x)	((unsigned)(x) & ~(NBPG-1))
#define mips_btod(x)		((unsigned)(x) >> PDRSHIFT)
#define mips_dtob(x)		((unsigned)(x) << PDRSHIFT)
#define mips_btop(x)		((unsigned)(x) >> PGSHIFT)
#define mips_ptob(x)		((unsigned)(x) << PGSHIFT)

/* Port capability: this port has pageable floating-point state. */
#define	MACHINE_FPU_PAGEABLE	1

#ifndef KERNEL
/* DELAY is in locore.s for the kernel */
#define	DELAY(n)	{ register int N = (n); while (--N > 0); }
#endif

#ifndef _SIMPLELOCK_H_
#define _SIMPLELOCK_H_
/*
 * A simple spin lock.  On MIPS32 the atomic test-and-set is LL/SC (see
 * arch/mips/atomic.c).  NCPUS is 1 here, so the inline fast path is not
 * compiled in; the structure stays one word wide.
 */
/* 作用：简单锁（架构相关原子锁字） */
struct simplelock {
	/* lock_data：锁：数据区 */
	int	lock_data;
};
#endif /* !_SIMPLELOCK_H_ */

#endif /* _MACHINE_PARAM_H_ */
