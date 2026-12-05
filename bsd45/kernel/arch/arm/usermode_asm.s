/*
 * usermode_asm.s - ARM (AArch32) user-mode entry, syscall stub and resume.
 *
 * The 16-field struct sysregs from include/sys/platform.h is the shared
 * cross-architecture ABI (16 machine words).  Field order matches the i386
 * twin so the generic C code needs no changes:
 *
 *   ds es edi esi ebp esp ebx edx ecx eax eip cs eflags uesp ss
 *
 * The ARM mapping of that logical frame is:
 *   r0(user eax) r1(ecx) r2(edx) r3(ebx) r4(esi) r5(edi)
 *   r6(ebp) r9  r10  r11  r12  sp  lr(eip)  cpsr(eflags)  uesp  ss
 *
 * Symbols carry a leading underscore because the C side is compiled with
 * -fleading-underscore (tools-find.sh).
 *
 * ARM user transition uses the return-from-exception trick: build an SVC
 * stack frame and return to user mode with `ldmfd sp^, {pc}^` / `movs pc, lr`.
 */
	.text
	.align	2

/* void enter_user(unsigned pd, unsigned entry, unsigned esp) */
	.global	_enter_user
	.type	_enter_user,%function
_enter_user:
	/* r0=pd, r1=entry, r2=user esp */
	mrc	p15, 0, r3, c2, c0, 0	/* load TTBR0 */
	mov	r12, r0
	mcr	p15, 0, r12, c2, c0, 0	/* write new page table base */
	isb
	/* disable IRQ, switch to user mode, install user stack */
	cpsid	i
	mrs	r12, cpsr
	bic	r12, r12, #0x1f
	orr	r12, r12, #0x10		/* USR mode */
	mov	sp, r2
	msr	spsr_c, r12
	mov	lr, r1			/* user entry PC */
	movs	pc, lr			/* return to user (CPSR <- SPSR) */
	.size	_enter_user, .-_enter_user

/* void syscall_entry(void) - SVC entry from user mode */
	.global	_syscall_entry
	.type	_syscall_entry,%function
_syscall_entry:
	/* On entry we are in SVC mode; the SVC frame is at sp (r0-r3, lr, spsr). */
	sub	sp, sp, #64
	stmia	sp, {r0-r12}		/* save user registers */
	mrs	r4, spsr
	str	r4, [sp, #52]		/* eflags slot */
	ldr	r5, [sp, #64]		/* user lr (eip) */
	str	r5, [sp, #44]		/* eip slot */
	/* syscall number is in r7 on ARM EABI; pass it as the first argument */
	mov	r0, r7
	bl	_syscall_dispatch
	/* restore */
	ldr	r4, [sp, #52]
	msr	spsr_c, r4
	ldmia	sp, {r0-r12}
	add	sp, sp, #64
	movs	pc, lr			/* return to user with SPSR */
	.size	_syscall_entry, .-_syscall_entry

/*
 * void resume_user(unsigned pd, struct sysregs *r)
 * r0 = pd, r1 = saved context.  pd == 0 keeps the current page table.
 */
	.global	_resume_user
	.type	_resume_user,%function
_resume_user:
	cmp	r0, #0
	beq	1f
	mcr	p15, 0, r0, c2, c0, 0	/* load new TTBR0 */
	isb
1:
	/* restore user registers from the logical sysregs frame */
	ldr	r12, [r1, #0]		/* eax -> r0 */
	ldr	r4,  [r1, #16]		/* esi -> r4 */
	ldr	r5,  [r1, #8]		/* edi -> r5 */
	ldr	r6,  [r1, #20]		/* ebp -> r6 */
	ldr	r7,  [r1, #40]		/* eip -> lr */
	ldr	r8,  [r1, #48]		/* eflags -> spsr */
	ldr	r9,  [r1, #56]		/* uesp -> user sp */
	msr	spsr_c, r8
	mov	sp, r9
	mov	lr, r7
	mov	r0, r12
	movs	pc, lr
	.size	_resume_user, .-_resume_user

/* void irq0_entry(void) - timer interrupt (IRQ mode) */
	.global	_irq0_entry
	.type	_irq0_entry,%function
_irq0_entry:
	sub	sp, sp, #64
	stmia	sp, {r0-r12}
	mrs	r4, spsr
	str	r4, [sp, #52]
	bl	_clock_irq
	ldr	r4, [sp, #52]
	msr	spsr_c, r4
	ldmia	sp, {r0-r12}
	add	sp, sp, #64
	subs	pc, lr, #4		/* return from IRQ, account for pipeline */
	.size	_irq0_entry, .-_irq0_entry
	.section	.note.GNU-stack,"",%progbits
