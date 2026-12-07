/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * trap.c - RISC-V trap/exception report.
 *
 * stvec enters here with the register frame saved by locore.s.  Report the
 * Sv32 cause/EPC/bad address from the port's own frame, then halt until the
 * generic fault path is wired in.
 * 中文：stvec 带 locore.s 保存的寄存器帧进入这里。用本端口自己的字段报告
 * Sv32 原因/EPC/出错地址，停机等待通用缺页路径接入。
 */
#include <sys/param.h>
#include <sys/systm.h>

#include <machine/frame.h>
#include <machine/trap.h>

#include "sys/smp.h"		/* cpu_id() */

extern void	console_emergency(void);

void
trap(struct trapframe *frame)
{

	console_emergency();
	printf("\n\n*** kernel TRAP (riscv) cpu=%d scause=%x stval=%x sepc=%x sp=%x\n",
	    cpu_id(), frame->tf_scause, frame->tf_stval, frame->tf_sepc,
	    frame->tf_sp);
	printf("system halted.\n");
	for (;;)
		;
}
