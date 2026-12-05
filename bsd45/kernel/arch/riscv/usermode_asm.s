/*
 * usermode_asm.s - RISC-V (RV32) user-mode entry, syscall stub and resume.
 *
 * The 16-field struct sysregs from include/sys/platform.h is the shared
 * cross-architecture ABI (16 machine words).  Field order matches the i386
 * twin so generic C code needs no changes:
 *
 *   ds es edi esi ebp esp ebx edx ecx eax eip cs eflags uesp ss
 *
 * RISC-V maps the logical frame onto its register file as follows:
 *   a0(eax) a1(ecx) a2(edx) a3(ebx) a4(esi) a5(edi)
 *   s0(ebp) s1(esp) s2(eip) s3(eflags) s4(uesp) s5(ss)
 *
 * Symbols carry a leading underscore because the C side is compiled with
 * -fleading-underscore (tools-find.sh).  RISC-V user transition uses sret
 * with sepc/stval; syscall entry uses the ecall trap vector.
 */
	.text
	.align	2

/* void enter_user(unsigned pd, unsigned entry, unsigned esp) */
	.globl	_enter_user
	.type	_enter_user,@function
_enter_user:
	/* a0=pd (page table root), a1=entry, a2=user esp */
	csrw	satp, a0			/* write page table root (SATP) */
	csrw	sepc, a1			/* user entry PC */
	/* user stack */
	mv	sp, a2
	/* sstatus: clear SPP (return to U-mode), enable interrupts (SPIE) */
	li	t0, 0x100
	csrc	sstatus, t0		/* SPP */
	li	t0, 0x2
	csrs	sstatus, t0		/* SPIE */
	sret
	.size	_enter_user, .-_enter_user

/* void syscall_entry(void) - ecall entry from user mode */
	.globl	_syscall_entry
	.type	_syscall_entry,@function
_syscall_entry:
	addi	sp, sp, -64
	sw	a0, 0(sp)
	sw	a1, 4(sp)
	sw	a2, 8(sp)
	sw	a3, 12(sp)
	sw	a4, 16(sp)
	sw	a5, 20(sp)
	/* syscall number is in a7 on RISC-V; pass it as first argument */
	mv	a0, a7
	call	_syscall_dispatch
	lw	a0, 0(sp)
	lw	a1, 4(sp)
	lw	a2, 8(sp)
	lw	a3, 12(sp)
	lw	a4, 16(sp)
	lw	a5, 20(sp)
	addi	sp, sp, 64
	sret
	.size	_syscall_entry, .-_syscall_entry

/*
 * void resume_user(unsigned pd, struct sysregs *r)
 * a0 = pd, a1 = saved context.  pd == 0 keeps the current page table.
 */
	.globl	_resume_user
	.type	_resume_user,@function
_resume_user:
	beqz	a0, 1f
	csrw	satp, a0			/* load new page table root */
1:
	/* restore logical registers from the sysregs frame */
	lw	t0, 0(a1)		/* eax -> a0 */
	lw	a1, 4(a1)		/* ecx */
	lw	a2, 8(a1)		/* edx */
	lw	a3, 12(a1)		/* ebx */
	lw	a4, 16(a1)		/* esi */
	lw	a5, 20(a1)		/* edi */
	lw	t1, 32(a1)		/* eip -> sepc */
	lw	t2, 40(a1)		/* eflags -> sstatus */
	csrw	sepc, t1
	csrw	sstatus, t2
	mv	a0, t0
	sret
	.size	_resume_user, .-_resume_user

/* void irq0_entry(void) - timer interrupt */
	.globl	_irq0_entry
	.type	_irq0_entry,@function
_irq0_entry:
	addi	sp, sp, -64
	sw	a0, 0(sp)
	sw	a1, 4(sp)
	sw	a2, 8(sp)
	sw	a3, 12(sp)
	call	_clock_irq
	lw	a0, 0(sp)
	lw	a1, 4(sp)
	lw	a2, 8(sp)
	lw	a3, 12(sp)
	addi	sp, sp, 64
	sret
	.size	_irq0_entry, .-_irq0_entry
	.section	.note.GNU-stack,"",@progbits
