/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * kva.h - the kernel virtual address windows, ARMv7-A map.
 *
 * S512: the i386 map (0xFE......) is replaced by windows inside the ARM kernel
 * space.  KERNBASE is 0xC0000000 and VM_MAX_KERNEL_ADDRESS is 0xFFBFF000, so
 * the windows live in 0xF0000000..0xFEFFFFFF, well above the identity-mapped
 * image and clear of the user range (0..0xBFBFFFFF).
 *
 * Rules are unchanged from the i386 file: this is a virtual map only, every
 * window is page aligned, and a new window claims a gap here before it is
 * used anywhere else.
 * 中文：用 ARM 内核空间里的窗口取代 i386 的 0xFE...... 映射。KERNBASE 为
 * 0xC0000000，VM_MAX_KERNEL_ADDRESS 为 0xFFBFF000，窗口放在 0xF0000000..
 * 0xFEFFFFFF，远离恒等映射的内核镜像，也不与用户区间（0..0xBFBFFFFF）重叠。
 */
#ifndef _MACHINE_KVA_H_
#define _MACHINE_KVA_H_

/* per-CPU scratch: 6 pages per CPU, 16 CPUs = 96 pages = 384 KB */
#define	KVA_SCRATCH_BASE	0xF1000000u
#define	KVA_SCRATCH2_BASE	0xF1003000u	/* pages 3/4/5 of the same group */

#define	KVA_ZCOMP		0xF1100000u	/* 64 pages = 256 KB */

/*
 * VGA text pages.  The PC console driver (driver/pc/pccon.c) compiles on every
 * port; on ARM there is no VGA, so these are only the VA contract, never used.
 * 中文：VGA 文本页。driver/pc/pccon.c 在每个端口都参与编译；ARM 没有 VGA，
 * 这两个只是 VA 契约，实际不会使用。
 */
#define	KVA_VGA_TEXT_COLOR	0xC00B8000u	/* KERNBASE + 0xB8000 */
#define	KVA_VGA_TEXT_MONO	0xC00B0000u	/* KERNBASE + 0xB0000 */

#define	KVA_CD_IMAGE		0xF2000000u	/* up to 4 MB */
#define	KVA_AIO			0xF3000000u
#define	KVA_TMPFS		0xF4000000u
#define	KVA_URING		0xF5000000u
#define	KVA_BUF			0xF6000000u
#define	KVA_PCACHE		0xF7000000u
#define	KVA_PAGE_REF		0xF9000000u	/* 2 MB: 2 B/page covers 4 GB */
#define	KVA_KSTACK		0xF0000000u	/* 16 MB */
#define	KVA_KTHREAD_TABLE	0xFE000000u
#define	KVA_PROC_TABLE		0xFB000000u	/* S524: 1024 process slots */
#define	KVA_FD_SLOT		0xFD000000u	/* S524: per-slot fd shard locks */
#define	KVA_PIPE_TABLE		0xFD100000u	/* S574: NPIPE pipe slots */
#define	KVA_FREE_BITMAP	0xFD400000u	/* S574 item 9: 1 bit/page, up to 128 KiB, 4 MB aligned */
#define	KVA_MON_MAP		0xF8000000u	/* S542: monitor map window */
#define	KVA_MON_MAP_END		0xF8100000u	/* S542 */

#endif /* !_MACHINE_KVA_H_ */
