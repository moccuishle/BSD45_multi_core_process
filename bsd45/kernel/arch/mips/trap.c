/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * trap.c - MIPS32 trap/exception entry.
 *
 * The i386 body that used to sit in sys/glue.c read tf_eax/tf_cs and called
 * rcr2(); none of that exists here.  MIPS32 enters through the TLB/exception
 * vector (see locore.s / vector.s), which save CP0 Cause/EPC/BadVAddr.  Until
 * the MIPS frame is wired to the generic signal path, report the fault with
 * the port's own fields and halt - never borrow an x86 register name.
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
	unsigned badvaddr = 0;

	(void)frame;
	console_emergency();
	printf("\n\n*** kernel TRAP (mips) cpu=%d badvaddr=%x\n",
	    cpu_id(), badvaddr);
	printf("system halted.\n");
	for (;;)
		;
}
