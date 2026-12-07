/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * kva.h - Tahoe kernel virtual address windows.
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
#define	KVA_KSTACK		(KERNBASE + 0x08000000)
#define	KVA_KTHREAD_TABLE	(KERNBASE + 0x09000000)

#endif /* !_MACHINE_KVA_H_ */
