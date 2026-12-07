/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * vmparam.h - SPARC virtual address space layout (sun4c style).
 *
 * User space grows down from 0xE0000000; the kernel owns the top window at
 * 0xFE000000.  A UPT window is reserved just below the kernel.
 * 中文：用户空间从 0xE0000000 向下增长；内核占据 0xFE000000 起的顶端窗口，
 * UPT 窗口紧邻内核之下。
 */
#ifndef _MACHINE_VMPARAM_H_
#define _MACHINE_VMPARAM_H_

#define	USRTEXT		0
#define	USRSTACK	0xE0000000
#define	BTOPUSRSTACK	(0xE0000-(UPAGES))
#define	LOWPAGES	0
#define	HIGHPAGES	UPAGES

#define	MAXTSIZ		(16*1024*1024)
#ifndef DFLDSIZ
#define	DFLDSIZ		(16*1024*1024)
#endif
#ifndef MAXDSIZ
#define	MAXDSIZ		(64*1024*1024)
#endif
#ifndef DFLSSIZ
#define	DFLSSIZ		(2*1024*1024)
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

#define	VM_MIN_ADDRESS		((vm_offset_t)0)
#define	VM_MAXUSER_ADDRESS	((vm_offset_t)0xDFFFE000)
#define	UPT_MIN_ADDRESS		((vm_offset_t)0xFDC00000)
#define	UPT_MAX_ADDRESS		((vm_offset_t)0xFDFFF000)
#define	VM_MAX_ADDRESS		UPT_MAX_ADDRESS
#define	VM_MIN_KERNEL_ADDRESS	((vm_offset_t)0xFE000000)
#define	UPDT			VM_MIN_KERNEL_ADDRESS
#define	KPT_MIN_ADDRESS		((vm_offset_t)0xFE100000)
#define	KPT_MAX_ADDRESS		((vm_offset_t)0xFE1FF000)
#define	VM_MAX_KERNEL_ADDRESS	((vm_offset_t)0xFFFFFFFF)

#define	VM_MBUF_SIZE		(NMBCLUSTERS*MCLBYTES)
#define	VM_KMEM_SIZE		(NKMEMCLUSTERS*CLBYTES)
#define	VM_PHYS_SIZE		(USRIOSIZE*CLBYTES)
#define	VM_KERNEL_PT_PAGES	((vm_size_t)2)

#define	pcbb(p)		((u_int)(p)->p_addr)

#endif /* _MACHINE_VMPARAM_H_ */
