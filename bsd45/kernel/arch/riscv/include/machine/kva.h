/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * kva.h - RISC-V kernel virtual address windows.
 *
 * The kernel is identity mapped at 0x81000000 by the boot stage; the windows
 * below are carved out of the same physical range.
 * 中文：引导阶段已把内核恒等映射到 0x81000000；下列窗口从同一物理区间划出。
 */
#ifndef _MACHINE_KVA_H_
#define _MACHINE_KVA_H_

#include <machine/param.h>

#define	KVA_SCRATCH_BASE	(KERNBASE + 0x00100000)
#define	KVA_SCRATCH2_BASE	(KERNBASE + 0x00140000)
#define	KVA_ZCOMP		(KERNBASE + 0x00200000)
#define	KVA_VGA_TEXT_COLOR	0
#define	KVA_VGA_TEXT_MONO	0
#define	KVA_CD_IMAGE		(KERNBASE + 0x01000000)
#define	KVA_AIO			(KERNBASE + 0x02000000)
#define	KVA_TMPFS		(KERNBASE + 0x03000000)
#define	KVA_URING		(KERNBASE + 0x04000000)
#define	KVA_BUF			(KERNBASE + 0x05000000)
#define	KVA_PCACHE		(KERNBASE + 0x06000000)
#define	KVA_PAGE_REF		(KERNBASE + 0x07000000)
#define	KVA_KSTACK		(KERNBASE + 0x10000000)
#define	KVA_KTHREAD_TABLE	(KERNBASE + 0x11000000)

#endif /* !_MACHINE_KVA_H_ */
