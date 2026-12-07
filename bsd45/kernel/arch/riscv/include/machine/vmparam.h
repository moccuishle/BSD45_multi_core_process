/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * vmparam.h - RISC-V (RV32) virtual address space layout.
 *
 * Identity kernel window at 0x81000000; user space below it, with a UPT
 * window reserved for the Sv32 root/leaf tables.
 * 中文：内核恒等窗口在 0x81000000；用户空间在其下，并为 Sv32 根/叶页表预留
 * UPT 窗口。
 */
#ifndef _MACHINE_VMPARAM_H_
#define _MACHINE_VMPARAM_H_

#define	USRTEXT		0
#define	USRSTACK	0x80BFE000
#define	BTOPUSRSTACK	(0x80C00-(UPAGES))
#define	LOWPAGES	0
#define	HIGHPAGES	UPAGES

#define	MAXTSIZ		(6*1024*1024)
#ifndef DFLDSIZ
#define	DFLDSIZ		(6*1024*1024)
#endif
#ifndef MAXDSIZ
#define	MAXDSIZ		(32*1024*1024)
#endif
#ifndef DFLSSIZ
#define	DFLSSIZ		(512*1024)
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

#define	mapin(pte, v, pfnum, prot) \
	{(*(int *)(pte) = ((pfnum)<<PGSHIFT) | (prot)) ; }

#define	VM_MIN_ADDRESS		((vm_offset_t)0)
#define	VM_MAXUSER_ADDRESS	((vm_offset_t)0x80BFD000)
#define	UPT_MIN_ADDRESS		((vm_offset_t)0x80C00000)
#define	UPT_MAX_ADDRESS		((vm_offset_t)0x80DFF000)
#define	VM_MAX_ADDRESS		UPT_MAX_ADDRESS
#define	VM_MIN_KERNEL_ADDRESS	((vm_offset_t)0x81000000)
#define	UPDT			VM_MIN_KERNEL_ADDRESS
#define	KPT_MIN_ADDRESS		((vm_offset_t)0x81000000)
#define	KPT_MAX_ADDRESS		((vm_offset_t)0x810FF000)
#define	VM_MAX_KERNEL_ADDRESS	((vm_offset_t)0x8FFFFFFF)

#define	VM_MBUF_SIZE		(NMBCLUSTERS*MCLBYTES)
#define	VM_KMEM_SIZE		(NKMEMCLUSTERS*CLBYTES)
#define	VM_PHYS_SIZE		(USRIOSIZE*CLBYTES)
#define	VM_KERNEL_PT_PAGES	((vm_size_t)2)

#define	pcbb(p)		((u_int)(p)->p_addr)

#endif /* _MACHINE_VMPARAM_H_ */
