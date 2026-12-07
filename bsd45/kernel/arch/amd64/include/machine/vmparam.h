/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * vmparam.h - amd64 virtual address space layout.
 *
 * Long mode gives a 48-bit canonical user range and the kernel in the top
 * 2 GiB.  The generic runtime only needs the numeric bounds; the pmap layer
 * owns the PML4/PDPT/PD/PT walk itself.
 * 中文：长模式用户空间为 48 位规范地址，内核位于高 2GB。通用运行时只需要数值
 * 边界，PML4/PDPT/PD/PT 的遍历属于 pmap。
 */
#ifndef _MACHINE_VMPARAM_H_
#define _MACHINE_VMPARAM_H_

#define	USRTEXT		0x0000000000400000UL
#define	USRSTACK	0x00007FFFFFFFFFF0UL
#define	BTOPUSRSTACK	(USRSTACK >> PGSHIFT)
#define	LOWPAGES	0
#define	HIGHPAGES	UPAGES

#define	MAXTSIZ		(64*1024*1024)
#ifndef DFLDSIZ
#define	DFLDSIZ		(128*1024*1024)
#endif
#ifndef MAXDSIZ
#define	MAXDSIZ		(1024*1024*1024)
#endif
#ifndef DFLSSIZ
#define	DFLSSIZ		(8*1024*1024)
#endif
#ifndef MAXSSIZ
#define	MAXSSIZ		MAXDSIZ
#endif

#define	DMMIN	32
#define	DMMAX	4096
#define	DMTEXT	1024

#define	SYSPTSIZE	(2*NPTEPG)
#define	USRPTSIZE	(2*NPTEPG)
#define	USRIOSIZE	300

#define	LOOPPAGES	(maxfree - firstfree)
#define	MAXSLP		20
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

/* user/kernel map constants */
#define	VM_MIN_ADDRESS		((vm_offset_t)0)
#define	VM_MAXUSER_ADDRESS	((vm_offset_t)0x00007FFFFFFFF000UL)
#define	UPT_MIN_ADDRESS		((vm_offset_t)0x00007FFFFFC00000UL)
#define	UPT_MAX_ADDRESS		((vm_offset_t)0x00007FFFFFDFF000UL)
#define	VM_MAX_ADDRESS		UPT_MAX_ADDRESS
#define	VM_MIN_KERNEL_ADDRESS	((vm_offset_t)KERNBASE)
#define	UPDT			VM_MIN_KERNEL_ADDRESS
#define	KPT_MIN_ADDRESS		((vm_offset_t)0xFFFFFFFF80100000UL)
#define	KPT_MAX_ADDRESS		((vm_offset_t)0xFFFFFFFF803FF000UL)
#define	VM_MAX_KERNEL_ADDRESS	((vm_offset_t)0xFFFFFFFFBFFFFFFFUL)

#define	VM_MBUF_SIZE		(NMBCLUSTERS*MCLBYTES)
#define	VM_KMEM_SIZE		(NKMEMCLUSTERS*CLBYTES)
#define	VM_PHYS_SIZE		(USRIOSIZE*CLBYTES)
#define	VM_KERNEL_PT_PAGES	((vm_size_t)2)

#define	pcbb(p)		((u_long)(p)->p_addr)

#endif /* _MACHINE_VMPARAM_H_ */
