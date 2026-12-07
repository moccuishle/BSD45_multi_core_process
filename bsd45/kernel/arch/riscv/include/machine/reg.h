/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * reg.h - RISC-V integer register numbers.
 *
 * The logical sysregs ABI is shared with the other ports; this header names
 * the RISC-V registers so port code does not use bare numbers.
 * 中文：逻辑 sysregs ABI 与其他端口共享；本头给出 RISC-V 寄存器名，端口代码
 * 不再使用裸数字。
 */
#ifndef _MACHINE_REG_H_
#define _MACHINE_REG_H_

#define	R_ZERO	0
#define	R_RA	1
#define	R_SP	2
#define	R_GP	3
#define	R_TP	4
#define	R_T0	5
#define	R_T1	6
#define	R_T2	7
#define	R_S0	8
#define	R_FP	8
#define	R_S1	9
#define	R_A0	10
#define	R_A1	11
#define	R_A2	12
#define	R_A3	13
#define	R_A4	14
#define	R_A5	15
#define	R_A6	16
#define	R_A7	17
#define	R_S2	18
#define	R_S3	19
#define	R_S4	20
#define	R_S5	21
#define	R_S6	22
#define	R_S7	23
#define	R_S8	24
#define	R_S9	25
#define	R_S10	26
#define	R_S11	27
#define	R_T3	28
#define	R_T4	29
#define	R_T5	30
#define	R_T6	31

#define	PC	0		/* sepc is not part of the GPR file */
#define	SP	R_SP
#define	FP	R_FP

#endif /* !_MACHINE_REG_H_ */
