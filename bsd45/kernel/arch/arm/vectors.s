/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * vectors.s - ARMv7-A exception vector table and IRQ entry.
 *
 * locore.s installs `_arm_vectors` into VBAR once the MMU is on.  IRQs are
 * taken in IRQ mode, but the handler immediately switches to SVC and runs on
 * the interrupted kernel stack: SRSDB saves the return PC/CPSR there, so no
 * separate IRQ stack is needed and a kernel-mode tick can call C safely.
 *
 * Aborts and undefined instructions are kernel-mode failures here: they report
 * the DFSR/IFSR/FAR and halt.  User faults still go through the generic
 * trap()/user_page_fault() path once user mode is enabled on this port.
 * 中文：locore.s 在 MMU 打开后把 `_arm_vectors` 写进 VBAR。IRQ 在 IRQ 模式
 * 进入，但立刻切到 SVC 并使用被打断的内核栈：SRSDB 把返回 PC/CPSR 压在上面，
 * 因此不需要单独的 IRQ 栈，内核态节拍也能安全调用 C。异常/未定义指令按内核态
 * 故障处理：打印 DFSR/IFSR/FAR 后停机；用户态故障留给 trap()/user_page_fault()。
 */
	.syntax	unified
	.arm
	.text
	.align	5

	.global	_arm_vectors
_arm_vectors:
	b	_arm_reset
	b	_arm_undef
	b	_arm_svc
	b	_arm_pabt
	b	_arm_dabt
	b	_arm_resv
	b	_arm_irq
	b	_arm_fiq
	.align	5

/* Reset should never reach here: the loader starts at `start` in locore.s. */
_arm_reset:
	cpsid	iaf
	mov	r0, #0
	b	_arm_fault_halt

/* Undefined instruction */
_arm_undef:
	sub	lr, lr, #4
	srsdb	sp!, #0x13
	cps	#0x13
	push	{r0-r12, lr}
	mov	r0, #1			/* type: undefined */
	mov	r1, #0			/* no FSR */
	mov	r2, #0			/* no FAR */
	ldr	r3, [sp, #56]		/* faulting PC (SRS-saved lr_mode) */
	bl	_arm_fault
	b	_arm_halt

/*
 * SVC.  User mode is not enabled on this port yet, so an SVC from kernel mode
 * is a bug and gets reported.  When user mode lands, this branch grows into
 * the syscall frame builder (see usermode_asm.s).
 */
_arm_svc:
	srsdb	sp!, #0x13
	cps	#0x13
	push	{r0-r12, lr}
	mov	r0, #2			/* type: SVC */
	mov	r1, #0
	mov	r2, #0
	ldr	r3, [sp, #56]
	bl	_arm_fault
	b	_arm_halt

/* Prefetch abort */
_arm_pabt:
	sub	lr, lr, #4
	srsdb	sp!, #0x13
	cps	#0x13
	push	{r0-r12, lr}
	mrc	p15, 0, r1, c5, c0, 1	/* IFSR */
	mrc	p15, 0, r2, c6, c0, 2	/* IFAR */
	ldr	r3, [sp, #56]		/* faulting PC */
	mov	r0, #3			/* type: prefetch abort */
	bl	_arm_fault
	b	_arm_halt

/* Data abort */
_arm_dabt:
	sub	lr, lr, #8
	srsdb	sp!, #0x13
	cps	#0x13
	push	{r0-r12, lr}
	mrc	p15, 0, r1, c5, c0, 0	/* DFSR */
	mrc	p15, 0, r2, c6, c0, 0	/* DFAR */
	ldr	r3, [sp, #56]		/* faulting PC */
	mov	r0, #4			/* type: data abort */
	bl	_arm_fault
	b	_arm_halt

_arm_resv:
	mov	r0, #5
	b	_arm_fault_halt

_arm_fiq:
	mov	r0, #6
	b	_arm_fault_halt

/*
 * IRQ: save the IRQ-mode return state on the SVC stack, switch to SVC, save
 * the interrupted registers, then run the generic tick handler.  clock_irq(0)
 * means "kernel context": no user frame to reschedule from yet, but the tick
 * counter, heartbeat and need_resched bookkeeping all advance.
 * 中文：IRQ 入口先把 IRQ 模式的返回状态压到 SVC 栈，切到 SVC 保存被打断的
 * 寄存器，再调用通用节拍处理。clock_irq(0) 表示内核上下文：暂时没有用户帧
 * 可调度，但 tick、heartbeat、need_resched 记账都会推进。
 */
_arm_irq:
	sub	lr, lr, #4
	srsdb	sp!, #0x13
	cps	#0x13
	push	{r0-r12, lr}
	mov	r0, #0
	bl	_clock_irq
	pop	{r0-r12, lr}
	rfeia	sp!
	.size	_arm_vectors, .-_arm_vectors

/* type in r0 only: report "unknown exception" then halt. */
_arm_fault_halt:
	mov	r1, #0
	mov	r2, #0
	mov	r3, #0
	bl	_arm_fault
_arm_halt:
	cpsid	iaf
1:	wfi
	b	1b

	.section	.note.GNU-stack,"",%progbits
