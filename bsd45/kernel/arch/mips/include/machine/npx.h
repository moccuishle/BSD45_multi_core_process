/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * 287/387 NPX Coprocessor Data Structures and Constants
 * W. Jolitz 1/90
 */

#ifndef	___NPX87___
#define	___NPX87___

/* Environment information of floating point unit */
/* 作用：浮点协处理器状态中使用的 env87 结构，字段含义见各成员注释 */
struct	env87 {
	/* en_cw：en：控制字 */
	long	en_cw;		/* control word (16bits) */
	/* en_sw：en：状态字 */
	long	en_sw;		/* status word (16bits) */
	/* en_tw：浮点协处理器状态字段 en_tw（类型 long） */
	long	en_tw;		/* tag word (16bits) */
	/* en_fip：en：浮点指令指针 */
	long	en_fip;		/* floating point instruction pointer */
	/* u_short/en_fcs：浮点协处理器状态字段 u_short（类型 u_short）；en：浮点代码段 */
	u_short	en_fcs;		/* floating code segment selector */
	/* u_short/en_opcode：浮点协处理器状态字段 u_short（类型 u_short）；en：操作码 */
	u_short	en_opcode;	/* opcode last executed (11 bits ) */
	/* en_foo：en：临时字段 */
	long	en_foo;		/* floating operand offset */
	/* en_fos：en：浮点操作数大小 */
	long	en_fos;		/* floating operand segment selector */
};

/* Contents of each floating point accumulator */
/* 作用：浮点协处理器状态中使用的 fpacc87 结构，字段含义见各成员注释 */
struct	fpacc87 {
	/* u_long/fp_mantlo：u：超长名称计数；帧指针/浮点状态：尾数低32位 */
	u_long	fp_mantlo;	/* mantissa low (31:0) */
	/* u_long/fp_manthi：u：超长名称计数；帧指针/浮点状态：尾数高32位 */
	u_long	fp_manthi;	/* mantissa high (63:32) */
	/* fp_exp：帧指针/浮点状态：指数 */
	int	fp_exp:15;	/* exponent */
	/* fp_sgn：帧指针/浮点状态：符号位 */
	int	fp_sgn:1;	/* mantissa sign */
};

/* Floating point context */
/* 作用：浮点协处理器状态中使用的 save87 结构，字段含义见各成员注释 */
struct	save87 {
	/* env87/sv_env：浮点协处理器状态字段 env87（类型 struct）；浮点保存区：浮点环境 */
	struct	env87 sv_env;		/* floating point control/status */
	/* fpacc87/sv_ac：浮点协处理器状态字段 fpacc87（类型 struct）；浮点保存区：浮点累加器控制字 */
	struct	fpacc87	sv_ac[8];	/* accumulator contents, 0-7 */
};

/* Cyrix EMC memory - mapped coprocessor context switch information */
/* 作用：浮点协处理器状态中使用的 emcsts 结构，字段含义见各成员注释 */
struct	emcsts {
	/* em_msw：浮点仿真寄存器：内存映射状态字 */
	long	em_msw;		/* memory mapped status register when swtched */
	/* em_tar：浮点仿真寄存器：临时寄存器 */
	long	em_tar;		/* memory mapped temp A register when swtched */
	/* em_dl：浮点仿真寄存器：数据低位寄存器 */
	long	em_dl;		/* memory mapped D low register when swtched */
};
#endif	___NPX87___
