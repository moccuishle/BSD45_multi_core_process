/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * segments.h - RISC-V privilege/CSR naming used where a port needs a
 * "segment selector" shaped interface.  RISC-V has no segments; the numbers
 * below are CSR addresses, not x86 selectors.
 * 中文：RISC-V 没有段；下列编号是 CSR 地址，不是 x86 选择子，仅用于给需要
 * “选择子”形状的端口接口一个名字。
 */
#ifndef _MACHINE_SEGMENTS_H_
#define _MACHINE_SEGMENTS_H_

#define	KCSEL	0	/* kernel code: S-mode */
#define	KDSEL	0	/* kernel data: S-mode */
#define	UCSEL	1	/* user code: U-mode */
#define	UDSEL	1	/* user data: U-mode */
#define	TSSSEL	0	/* no TSS */

#define	CSR_SSTATUS	0x100
#define	CSR_SIE		0x104
#define	CSR_STVEC	0x105
#define	CSR_SSCRATCH	0x140
#define	CSR_SEPC	0x141
#define	CSR_SCAUSE	0x142
#define	CSR_STVAL	0x143
#define	CSR_SIP		0x144
#define	CSR_SATP	0x180

#endif /* !_MACHINE_SEGMENTS_H_ */
