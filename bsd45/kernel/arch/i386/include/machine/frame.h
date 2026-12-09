/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * System stack frames.
 */

/*
 * Exception/Trap Stack Frame
 */

/* 作用：陷阱帧，保存陷入内核时完整的用户态寄存器现场 */
struct trapframe {
	/* tf_es：陷阱帧：附加段寄存器 */
	int	tf_es;
	/* tf_ds：陷阱帧：数据段寄存器 */
	int	tf_ds;
	/* tf_edi：陷阱帧：x86 目的变址寄存器 EDI */
	int	tf_edi;
	/* tf_esi：陷阱帧：x86 源变址寄存器 ESI */
	int	tf_esi;
	/* tf_ebp：陷阱帧：x86 基址指针寄存器 EBP */
	int	tf_ebp;
	/* tf_isp：陷阱帧：内核栈指针 */
	int	tf_isp;
	/* tf_ebx：陷阱帧：x86 基址寄存器 EBX */
	int	tf_ebx;
	/* tf_edx：陷阱帧：x86 数据寄存器 EDX */
	int	tf_edx;
	/* tf_ecx：陷阱帧：x86 计数寄存器 ECX */
	int	tf_ecx;
	/* tf_eax：陷阱帧：x86 累加器寄存器 EAX */
	int	tf_eax;
	/* tf_trapno：陷阱帧：trapno */
	int	tf_trapno;
	/* below portion defined in 386 hardware */
	/* tf_err：陷阱帧：错误码 */
	int	tf_err;
	/* tf_eip：陷阱帧：x86 指令指针 EIP */
	int	tf_eip;
	/* tf_cs：陷阱帧：代码段寄存器 */
	int	tf_cs;
	/* tf_eflags：陷阱帧：eflags */
	int	tf_eflags;
	/* below only when transitting rings (e.g. user to kernel) */
	/* tf_esp：陷阱帧：x86 栈指针寄存器 ESP */
	int	tf_esp;
	/* tf_ss：陷阱帧：栈段寄存器 */
	int	tf_ss;
};

/* Interrupt stack frame */

/* 作用：中断帧，保存中断发生时的寄存器现场 */
struct intrframe {
	/* if_vec：网络接口：vec */
	int	if_vec;
	/* if_ppl：网络接口：ppl */
	int	if_ppl;
	/* if_es：网络接口：附加段寄存器 */
	int	if_es;
	/* if_ds：网络接口：数据段寄存器 */
	int	if_ds;
	/* if_edi：网络接口：x86 目的变址寄存器 EDI */
	int	if_edi;
	/* if_esi：网络接口：x86 源变址寄存器 ESI */
	int	if_esi;
	/* if_ebp：网络接口：x86 基址指针寄存器 EBP */
	int	if_ebp;
	int	:32;
	/* if_ebx：网络接口：x86 基址寄存器 EBX */
	int	if_ebx;
	/* if_edx：网络接口：x86 数据寄存器 EDX */
	int	if_edx;
	/* if_ecx：网络接口：x86 计数寄存器 ECX */
	int	if_ecx;
	/* if_eax：网络接口：x86 累加器寄存器 EAX */
	int	if_eax;
	int	:32;		/* for compat with trap frame - trapno */
	int	:32;		/* for compat with trap frame - err */
	/* below portion defined in 386 hardware */
	/* if_eip：网络接口：x86 指令指针 EIP */
	int	if_eip;
	/* if_cs：网络接口：代码段寄存器 */
	int	if_cs;
	/* if_eflags：网络接口：eflags */
	int	if_eflags;
	/* below only when transitting rings (e.g. user to kernel) */
	/* if_esp：网络接口：x86 栈指针寄存器 ESP */
	int	if_esp;
	/* if_ss：网络接口：栈段寄存器 */
	int	if_ss;
};

/*
 * Call Gate/System Call Stack Frame
 */

/* 作用：系统调用帧，保存系统调用入口的寄存器现场 */
struct syscframe {
	/* sf_edi：sf：x86 目的变址寄存器 EDI */
	int	sf_edi;
	/* sf_esi：sf：x86 源变址寄存器 ESI */
	int	sf_esi;
	/* sf_ebp：sf：x86 基址指针寄存器 EBP */
	int	sf_ebp;
	int	:32;		/* redundant save of isp */
	/* sf_ebx：sf：x86 基址寄存器 EBX */
	int	sf_ebx;
	/* sf_edx：sf：x86 数据寄存器 EDX */
	int	sf_edx;
	/* sf_ecx：sf：x86 计数寄存器 ECX */
	int	sf_ecx;
	/* sf_eax：sf：x86 累加器寄存器 EAX */
	int	sf_eax;
	/* sf_eflags：中断/陷阱帧字段 sf_eflags（类型 int） */
	int	sf_eflags;
	/* below portion defined in 386 hardware */
/*	int	sf_args[N]; 	/* if call gate copy args enabled!*/
	/* sf_eip：sf：x86 指令指针 EIP */
	int	sf_eip;
	/* sf_cs：sf：代码段寄存器 */
	int	sf_cs;
	/* below only when transitting rings (e.g. user to kernel) */
	/* sf_esp：sf：x86 栈指针寄存器 ESP */
	int	sf_esp;
	/* sf_ss：sf：栈段寄存器 */
	int	sf_ss;
};
