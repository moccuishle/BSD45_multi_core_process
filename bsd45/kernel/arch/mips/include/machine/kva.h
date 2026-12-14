/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * kva.h - the kernel virtual address windows, MIPS32 map.
 *
 * S512: the i386 map (0xFE......) is replaced by windows in kseg2, the
 * TLB-mapped kernel area (0xC0000000..0xDFFFFFFF).  kseg0 (0x80000000) is the
 * unmapped cached identity window and stays reserved for the image; kseg1
 * (0xA0000000) is the uncached window used by early boot.
 * 中文：用 kseg2（TLB 映射的内核区 0xC0000000..0xDFFFFFFF）中的窗口取代 i386
 * 的 0xFE...... 映射。kseg0（0x80000000）是恒等映射的缓存窗口，留给内核镜像；
 * kseg1（0xA0000000）是早期引导使用的非缓存窗口。
 */
#ifndef _MACHINE_KVA_H_
#define _MACHINE_KVA_H_

/* per-CPU scratch: 6 pages per CPU, 16 CPUs = 96 pages = 384 KB */
#define	KVA_SCRATCH_BASE	0xC1000000u
#define	KVA_SCRATCH2_BASE	0xC1003000u	/* pages 3/4/5 of the same group */

#define	KVA_ZCOMP		0xC1100000u	/* 64 pages = 256 KB */

/*
 * VGA text pages.  driver/pc/pccon.c compiles on every port; there is no VGA
 * on MIPS, so these are only the VA contract, never used.
 * 中文：driver/pc/pccon.c 在每个端口都参与编译；MIPS 没有 VGA，这两个只是
 * VA 契约，实际不会使用。
 */
#define	KVA_VGA_TEXT_COLOR	0x800B8000u	/* kseg0 + 0xB8000 */
#define	KVA_VGA_TEXT_MONO	0x800B0000u	/* kseg0 + 0xB0000 */

#define	KVA_CD_IMAGE		0xC2000000u	/* up to 4 MB */
#define	KVA_AIO			0xC3000000u
#define	KVA_TMPFS		0xC4000000u
#define	KVA_URING		0xC5000000u
#define	KVA_BUF			0xC6000000u
#define	KVA_PCACHE		0xC7000000u
#define	KVA_PAGE_REF		0xC9000000u	/* 2 MB: 2 B/page covers 4 GB */
#define	KVA_KSTACK		0xC0000000u	/* 16 MB */
#define	KVA_KTHREAD_TABLE	0xCE000000u
#define	KVA_PROC_TABLE		0xCB000000u	/* S524: 1024 process slots */
#define	KVA_FD_SLOT		0xCD000000u	/* S524: per-slot fd shard locks */
#define	KVA_PIPE_TABLE		0xCD100000u	/* S574: NPIPE pipe slots */
#define	KVA_FREE_BITMAP	0xCD400000u	/* S574 item 9: 1 bit/page, up to 128 KiB, 4 MB aligned */
#define	KVA_MON_MAP		0xC8000000u	/* S542: monitor map window */
#define	KVA_MON_MAP_END		0xC8100000u	/* S542 */

#endif /* !_MACHINE_KVA_H_ */
