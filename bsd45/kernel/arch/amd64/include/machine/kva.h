/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * kva.h - amd64 kernel virtual address windows.
 *
 * All windows live in the kernel's high half, KERNBASE + offset, so the same
 * macro names work for the generic code while the numeric base moves.
 * 中文：所有窗口位于内核高半区 KERNBASE + offset，宏名与通用代码一致，数值基址
 * 随 amd64 上移。
 */
#ifndef _MACHINE_KVA_H_
#define _MACHINE_KVA_H_

#include <machine/param.h>

#define	KVA_SCRATCH_BASE	(KERNBASE + 0x03000000UL)
#define	KVA_SCRATCH2_BASE	(KERNBASE + 0x03003000UL)
#define	KVA_ZCOMP		(KERNBASE + 0x03070000UL)
#define	KVA_VGA_TEXT_COLOR	(KERNBASE + 0x000B8000UL)
#define	KVA_VGA_TEXT_MONO	(KERNBASE + 0x000B0000UL)
#define	KVA_CD_IMAGE		(KERNBASE + 0x04000000UL)
#define	KVA_AIO			(KERNBASE + 0x05000000UL)
#define	KVA_TMPFS		(KERNBASE + 0x06000000UL)
#define	KVA_URING		(KERNBASE + 0x07000000UL)
#define	KVA_BUF			(KERNBASE + 0x08000000UL)
#define	KVA_PCACHE		(KERNBASE + 0x09000000UL)
#define	KVA_PAGE_REF		(KERNBASE + 0x0C000000UL)
#define	KVA_KSTACK		(KERNBASE + 0x20000000UL)
#define	KVA_KTHREAD_TABLE	(KERNBASE + 0x21000000UL)
#define	KVA_PROC_TABLE		(KERNBASE + 0x0B000000UL)	/* S524 */
#define	KVA_FD_SLOT		(KERNBASE + 0x0D000000UL)	/* S524 */
#define	KVA_PIPE_TABLE		(KERNBASE + 0x0D100000UL)	/* S574 */
#define	KVA_FREE_BITMAP		(KERNBASE + 0x0D400000UL)	/* S574 item 9: 1 bit/page, up to 128 KiB, 4 MB aligned */
#define	KVA_MON_MAP		(KERNBASE + 0x0A000000UL)	/* S541 */
#define	KVA_MON_MAP_END		(KERNBASE + 0x0B000000UL)	/* S541 */

#endif /* !_MACHINE_KVA_H_ */
