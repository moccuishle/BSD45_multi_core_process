/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * vmparam.h - ARMv7-A virtual address space layout.
 *
 * P2: real ARM split instead of the i386 copy.
 *
 *   0x00000000 .. 0xBFBFFFFF   user space (3 GiB)
 *   0xBFBFF000 .. 0xBFBFFFFF   user stack top / u-area
 *   0xBFC00000 .. 0xBFDFFFFF   user page tables (UPT)
 *   0xC0000000 ..             kernel space (KBOFF, see boot/arm/kernel.ld)
 *
 * KERNBASE is 0xC0000000, so a kernel VA is "physical + KERNBASE" until the
 * port installs its own L1 entries - the same identity-window convention the
 * generic runtime uses.
 */
#ifndef _MACHINE_VMPARAM_H_
#define _MACHINE_VMPARAM_H_

#define	USRTEXT		0
#define	USRSTACK	0xBFBFE000
#define	BTOPUSRSTACK	(0xBFC00-(UPAGES))	/* btop(USRSTACK) */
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
#define VM_MAXUSER_ADDRESS	((vm_offset_t)0xBFBFD000)
#define UPT_MIN_ADDRESS		((vm_offset_t)0xBFC00000)
#define UPT_MAX_ADDRESS		((vm_offset_t)0xBFDFF000)
#define VM_MAX_ADDRESS		UPT_MAX_ADDRESS
#define VM_MIN_KERNEL_ADDRESS	((vm_offset_t)0xC0000000)
#define UPDT			VM_MIN_KERNEL_ADDRESS
#define KPT_MIN_ADDRESS		((vm_offset_t)0xC0000000)
#define KPT_MAX_ADDRESS		((vm_offset_t)0xC00FF000)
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
