/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * segments.h - SPARC address-space identifiers.
 *
 * SPARC has no x86-style segments; the numbers below name MMU contexts and
 * address-space identifiers (ASIs) for the few interfaces shaped like a
 * selector.
 * 中文：SPARC 没有 x86 段；下列编号是 MMU context 与地址空间标识（ASI），
 * 仅供少量“选择子”形状的接口使用。
 */
#ifndef _MACHINE_SEGMENTS_H_
#define _MACHINE_SEGMENTS_H_

#define	KCSEL	0
#define	KDSEL	0
#define	UCSEL	1
#define	UDSEL	1
#define	TSSSEL	0

#define	ASI_M_CONTROL	0x02
#define	ASI_M_FLUSH	0x04
#define	ASI_M_PTE	0x05
#define	ASI_M_SEGMAP	0x06
#define	ASI_M_CONTEXT	0x07
#define	ASI_S_CONTEXT	0x0b
#define	ASI_S_PTE	0x0c

#endif /* !_MACHINE_SEGMENTS_H_ */
