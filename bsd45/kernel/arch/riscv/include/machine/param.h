/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * param.h - RISC-V (RV32) machine-dependent constants.
 *
 * RV32I/ILP32, little-endian, 4 KiB pages, Sv32 two-level paging.  The kernel
 * is linked and loaded at 0x81000000 (boot/riscv/kernel.ld), so KBOFF is 0.
 * 中文：RV32I/ILP32、小端、4KB 页、Sv32 两级分页。内核链接/装载地址均为
 * 0x81000000（boot/riscv/kernel.ld），因此 KBOFF 为 0。
 */
#ifndef _MACHINE_PARAM_H_
#define _MACHINE_PARAM_H_

#define	MACHINE		"riscv"
#define	MACHINE_ARCH	"riscv32"
#define	NCPUS		1

#define	ALIGNBYTES	3
#define	ALIGN(p)	(((u_int)(p) + ALIGNBYTES) &~ ALIGNBYTES)

#define	NBPG		4096
#define	PGOFSET		(NBPG-1)
#define	PGSHIFT		12
#define	NPTEPG		(NBPG/(sizeof (struct pte)))	/* 1024 */

#define	NBPDR		(4*1024*1024)	/* Sv32 megapage: 4 MiB */
#define	PDROFSET	(NBPDR-1)
#define	PDRSHIFT	22

#define	KERNBASE	0x81000000
#define	KBOFF		0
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

#define	MSIZE		128
#define	MCLBYTES	1024
#define	MCLSHIFT	10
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

#define	riscv_round_page(x)	((((unsigned)(x)) + NBPG - 1) & ~(NBPG-1))
#define	riscv_trunc_page(x)	((unsigned)(x) & ~(NBPG-1))
#define	riscv_btop(x)		((unsigned)(x) >> PGSHIFT)
#define	riscv_ptob(x)		((unsigned)(x) << PGSHIFT)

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
