/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * vmparam.h - MIPS32 virtual address space layout.
 *
 * P2: real MIPS split instead of the i386 copy.
 *
 *   0x00000000 .. 0x7FBFFFFF   user space (2 GiB)
 *   0x7FBFF000 .. 0x7FBFFFFF   user stack top / u-area
 *   0x7FC00000 .. 0x7FDFFFFF   user page tables (UPT)
 *   0x80000000 .. 0x9FFFFFFF   kseg0: cached, unmapped kernel window
 *   0xA0000000 .. 0xBFFFFFFF   kseg1: uncached, unmapped
 *   0xC0000000 .. 0xDFFFFFFF   kseg2: TLB-mapped kernel space
 *   0xE0000000 .. 0xFFFFFFFF   kseg3
 *
 * The kernel image links at 0x80101000 (KBOFF 0x80000000), so kernel VAs are
 * "physical + KERNBASE" in kseg0 until arch/mips installs TLB entries.
 */
#ifndef _MACHINE_VMPARAM_H_
#define _MACHINE_VMPARAM_H_

#define	USRTEXT		0
#define	USRSTACK	0x7FBFE000
#define	BTOPUSRSTACK	(0x7FC00-(UPAGES))	/* btop(USRSTACK) */
#define	LOWPAGES	0
#define	HIGHPAGES	UPAGES

/* Virtual memory related constants, all in bytes */
#define	MAXTSIZ		(6*1024*1024)		/* max text size */
#ifndef DFLDSIZ
#define	DFLDSIZ		(6*1024*1024)		/* initial data size limit */
#endif
#ifndef MAXDSIZ
#define	MAXDSIZ		(32*1024*1024)		/* max data size */
#endif
#ifndef	DFLSSIZ
#define	DFLSSIZ		(512*1024)		/* initial stack size limit */
#endif
#ifndef	MAXSSIZ
#define	MAXSSIZ		MAXDSIZ			/* max stack size */
#endif

#define	DMMIN	32
#define	DMMAX	4096
#define	DMTEXT	1024

/* Sizes of the system and user portions of the system page table. */
#define	SYSPTSIZE 	(2*NPTEPG)
#define	USRPTSIZE 	(2*NPTEPG)

#define	USRIOSIZE 	300

#define	LOOPPAGES	(maxfree - firstfree)

#define	MAXSLP 		20

#define	SAFERSS		8

#define	DISKRPM		60

#define	KLMAX	(4/CLSIZE)
#define	KLSEQL	(2/CLSIZE)
#define	KLIN	(4/CLSIZE)
#define	KLTXT	(4/CLSIZE)
#define	KLOUT	(4/CLSIZE)

#define	KLSDIST	3

#define	LOTSFREE	(512 * 1024)
#define	LOTSFREEFRACT	4
#define	DESFREE		(200 * 1024)
#define	DESFREEFRACT	8

#define	HANDSPREAD	(2 * 1024 * 1024)

#define	RATETOSCHEDPAGING	4

#define	LOTSOFMEM	2

#define	mapin(pte, v, pfnum, prot) \
	{(*(int *)(pte) = ((pfnum)<<PGSHIFT) | (prot)) ; }

/* user/kernel map constants */
#define VM_MIN_ADDRESS		((vm_offset_t)0)
#define VM_MAXUSER_ADDRESS	((vm_offset_t)0x7FBFD000)
#define UPT_MIN_ADDRESS		((vm_offset_t)0x7FC00000)
#define UPT_MAX_ADDRESS		((vm_offset_t)0x7FDFF000)
#define VM_MAX_ADDRESS		UPT_MAX_ADDRESS
#define VM_MIN_KERNEL_ADDRESS	((vm_offset_t)0x80000000)
#define UPDT			VM_MIN_KERNEL_ADDRESS
#define KPT_MIN_ADDRESS		((vm_offset_t)0x80000000)
#define KPT_MAX_ADDRESS		((vm_offset_t)0x800FF000)
#define VM_MAX_KERNEL_ADDRESS	((vm_offset_t)0xFFBFF000)

/* virtual sizes (bytes) for various kernel submaps */
#define VM_MBUF_SIZE		(NMBCLUSTERS*MCLBYTES)
#define VM_KMEM_SIZE		(NKMEMCLUSTERS*CLBYTES)
#define VM_PHYS_SIZE		(USRIOSIZE*CLBYTES)

/* # of kernel PT pages (initial only, can grow dynamically) */
#define VM_KERNEL_PT_PAGES	((vm_size_t)2)

/* pcb base */
#define	pcbb(p)		((u_int)(p)->p_addr)

#endif /* _MACHINE_VMPARAM_H_ */
