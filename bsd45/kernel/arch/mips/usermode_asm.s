/*
 * usermode_asm.s - MIPS32 user-mode entry, syscall stub and context resume.
 *
 * The 16-field struct sysregs from include/sys/platform.h is the shared
 * cross-architecture ABI (16 machine words).  Field order matches the i386
 * twin so generic C code needs no changes:
 *
 *   ds es edi esi ebp esp ebx edx ecx eax eip cs eflags uesp ss
 *
 * MIPS maps the logical frame onto its register file as follows:
 *   v0(eax) a0(ecx) a1(edx) a2(ebx) a3(esi) t0(edi)
 *   s0(ebp) s1(esp) s2(eip) s3(eflags) s4(uesp) s5(ss)
 *
 * Symbols carry a leading underscore because the C side is compiled with
 * -fleading-underscore (tools-find.sh).  MIPS user transition uses the
 * ERET instruction with the EPC and Status registers.
 */
	.text
	.align	2

/* void enter_user(unsigned pd, unsigned entry, unsigned esp) */
	.globl	_enter_user
	.ent	_enter_user
_enter_user:
	/* a0=pd (page table base), a1=entry, a2=user esp */
	mfc0	$t0, $12		/* Status */
	li	$t1, 0x00000002		/* EXL bit */
	or	$t0, $t0, $t1
	mtc0	$t0, $12		/* disable interrupts while switching */
	/* set EPC to the user entry */
	mtc0	$a1, $14
	/* user stack */
	move	$sp, $a2
	/* Status: user mode, interrupts enabled, EXL cleared on eret */
	mfc0	$t0, $12
	li	$t1, 0xfffffffd
	and	$t0, $t0, $t1
	li	$t1, 0x00000001		/* UM=1 */
	or	$t0, $t0, $t1
	mtc0	$t0, $12
	eret				/* jump to EPC, switch to user mode */
	.end	_enter_user
	.size	_enter_user, .-_enter_user

/* void syscall_entry(void) - syscall/SYS entry from user mode */
	.globl	_syscall_entry
	.ent	_syscall_entry
_syscall_entry:
	addiu	$sp, $sp, -64
	sw	$a0, 0($sp)
	sw	$a1, 4($sp)
	sw	$a2, 8($sp)
	sw	$a3, 12($sp)
	/* syscall number is in v0 on MIPS; pass it as first arg */
	move	$a0, $v0
	jal	_syscall_dispatch
	nop
	lw	$a0, 0($sp)
	lw	$a1, 4($sp)
	lw	$a2, 8($sp)
	lw	$a3, 12($sp)
	addiu	$sp, $sp, 64
	eret
	.end	_syscall_entry
	.size	_syscall_entry, .-_syscall_entry

/*
 * void resume_user(unsigned pd, struct sysregs *r)
 * a0 = pd, a1 = saved context.  pd == 0 keeps the current page table.
 */
	.globl	_resume_user
	.ent	_resume_user
_resume_user:
	beq	$a0, $zero, 1f
	nop
	/* load new page table base into the MMU (Context/EntryHi) */
	mtc0	$a0, $10
1:
	/* restore logical registers from the sysregs frame */
	lw	$t0, 0($a1)		/* eax -> v0 */
	lw	$a0, 4($a1)		/* ecx */
	lw	$a1, 8($a1)		/* edx */
	lw	$a2, 12($a1)		/* ebx */
	lw	$a3, 16($a1)		/* esi */
	lw	$t1, 32($a1)		/* eip -> EPC */
	lw	$t2, 40($a1)		/* eflags -> Status */
	mtc0	$t1, $14		/* EPC */
	mtc0	$t2, $12		/* Status */
	move	$v0, $t0
	eret
	.end	_resume_user
	.size	_resume_user, .-_resume_user

/* void irq0_entry(void) - timer interrupt */
	.globl	_irq0_entry
	.ent	_irq0_entry
_irq0_entry:
	addiu	$sp, $sp, -64
	sw	$a0, 0($sp)
	sw	$a1, 4($sp)
	jal	_clock_irq
	nop
	lw	$a0, 0($sp)
	lw	$a1, 4($sp)
	addiu	$sp, $sp, 64
	eret
	.end	_irq0_entry
	.size	_irq0_entry, .-_irq0_entry
