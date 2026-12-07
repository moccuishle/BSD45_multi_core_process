/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * trap.c - amd64 trap/exception report.
 *
 * The generic kernel no longer contains any x86 frame handling; amd64 enters
 * here with its iretq frame.  Print the port's own fields and halt until the
 * generic signal/fault path is wired to this frame.
 * 中文：通用内核不再包含 x86 帧处理；amd64 带 iretq 帧进入这里。打印本端口
 * 自己的字段并停机，等待通用信号/缺页路径接入该帧。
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
	printf("\n\n*** kernel TRAP (amd64) cpu=%d vector=%lu err=%lx rip=%lx rsp=%lx\n",
	    cpu_id(), frame->tf_trapno, frame->tf_err, frame->tf_rip,
	    frame->tf_rsp);
	printf("system halted.\n");
	for (;;)
		;
}
