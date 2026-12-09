/*
 * locore.s - MIPS32 kernel entry point.
 *
 * Provides the `start` symbol required by ENTRY(start) in the linker script.
 * The loader has placed the kernel at KERNBASE in kernel mode with the MMU
 * off; this stub sets up the stack, clears BSS, then calls the C main.
 * Symbols carry a leading underscore because the C side uses
 * -fleading-underscore.
 */
	.text
	.align	2
	.globl	start
	.ent	start
start:
	/* QEMU's loader starts us at the physical LMA (0x101000).  Both kuseg
	 * and kseg0 are unmapped while ERL=1, so hop to the kseg0 alias first;
	 * once ERL is cleared, fetching from 0x00101000 would be an address
	 * error. */
	la	$t0, 1f
	jr	$t0
	nop
1:
	/* Interrupts off, out of ERL/EXL, BEV=0: mapped kseg2 windows (the
	 * KVA_* family) only go through the TLB when ERL=EXL=0, and BEV=0
	 * moves the exception vectors to 0x80000000 (.vectors in kernel.ld). */
	mfc0	$t0, $12
	li	$t1, 0xffbffff8		/* clear IE(0), EXL(1), ERL(2), BEV(22) */
	and	$t0, $t0, $t1
	mtc0	$t0, $12
	mtc0	$zero, $6		/* Wired = 0: all 32 TLB slots usable */
	mtc0	$zero, $5		/* PageMask = 0: 4 KB pages */

	/* Early marker on the PIIX COM1 at physical 0x100003f8 (kseg1
	 * 0xb00003f8).  Proves the loader reached the kernel before any C
	 * console probe runs.  QEMU connects -serial to this UART. */
	li	$t0, 0xb00003f8
	li	$t1, 'B'
	sb	$t1, 0($t0)

	/* clear BSS */
	la	$t0, __bss_start
	la	$t1, __bss_end
1:	slt	$t2, $t0, $t1
	beq	$t2, $zero, 2f
	nop
	sw	$zero, 0($t0)
	addiu	$t0, $t0, 4
	b	1b
	nop
2:
	/* kernel stack */
	la	$sp, tmpstk

	/* The i386 port calls cninit() and vm_set_page_size() from machdep
	 * before main(); this port has no machdep layer, so do both here.
	 * PAGE_SIZE is cnt.v_page_size, which is 0 until vm_set_page_size()
	 * runs, and main() divides by it before any VM init. */
	jal	_cninit
	nop
	jal	_vm_set_page_size
	nop

	/*
	 * main(firstaddr) wants the first physical page after the image plus
	 * the bootstrap pages.  _end is a kseg0 virtual address, so subtract
	 * KERNBASE to hand the bump allocator a physical address.
	 */
	la	$a0, _end
	li	$t0, 0x80000000
	subu	$a0, $a0, $t0
	addiu	$a0, $a0, (4096 - 1) + (7 * 4096)
	li	$t0, -4096
	and	$a0, $a0, $t0
	jal	_main
	nop
3:	b	3b
	nop
	.end	start
	.size	start, .-start

	.bss
	.align	2
	.globl	tmpstk
tmpstk:	.space	16384

/*
 * BEV=0 exception vectors, linked at 0x80000000 by boot/mips/kernel.ld.
 *
 * The TLB refill entry saves every caller-saved GPR (plus hi/lo) because the
 * C handler runs on the interrupted kernel stack and eret re-executes the
 * faulting load/store; the general entry only reports and halts.
 * 中文：BEV=0 异常向量。TLB refill 入口保存所有调用者保存寄存器与 hi/lo，
 * 因为 C 处理程序回来后 eret 要重新执行缺页指令；通用入口只报告并停机。
 */
	.section .vectors, "ax"
	.set	noreorder
	.globl	mips_tlb_refill_vector
mips_tlb_refill_vector:
	addiu	$sp, $sp, -80
	sw	$at, 0($sp)
	sw	$v0, 4($sp)
	sw	$v1, 8($sp)
	sw	$a0, 12($sp)
	sw	$a1, 16($sp)
	sw	$a2, 20($sp)
	sw	$a3, 24($sp)
	sw	$t0, 28($sp)
	sw	$t1, 32($sp)
	sw	$t2, 36($sp)
	sw	$t3, 40($sp)
	sw	$t4, 44($sp)
	sw	$t5, 48($sp)
	sw	$t6, 52($sp)
	sw	$t7, 56($sp)
	sw	$t8, 60($sp)
	sw	$t9, 64($sp)
	sw	$ra, 68($sp)
	mfhi	$k1
	sw	$k1, 72($sp)
	mflo	$k1
	sw	$k1, 76($sp)
	mfc0	$k0, $8			/* BadVAddr */
	move	$a0, $k0
	jal	_mips_tlb_refill
	nop
	lw	$k1, 76($sp)
	mtlo	$k1
	lw	$k1, 72($sp)
	mthi	$k1
	lw	$at, 0($sp)
	lw	$v0, 4($sp)
	lw	$v1, 8($sp)
	lw	$a0, 12($sp)
	lw	$a1, 16($sp)
	lw	$a2, 20($sp)
	lw	$a3, 24($sp)
	lw	$t0, 28($sp)
	lw	$t1, 32($sp)
	lw	$t2, 36($sp)
	lw	$t3, 40($sp)
	lw	$t4, 44($sp)
	lw	$t5, 48($sp)
	lw	$t6, 52($sp)
	lw	$t7, 56($sp)
	lw	$t8, 60($sp)
	lw	$t9, 64($sp)
	lw	$ra, 68($sp)
	addiu	$sp, $sp, 80
	eret
	nop

	.org	0x180
	.globl	mips_general_vector
mips_general_vector:
	/*
	 * A TLB entry that exists but has V=0 (the odd half of a pair) raises
	 * "TLB invalid" here, not at the refill vector.  Route both TLB causes
	 * back through the refill stub; everything else is reported.
	 * 中文：TLB 表项存在但 V=0（一对页里的奇页）会走通用入口的 "TLB
	 * invalid"，不是 refill 入口。两类 TLB 异常都转回 refill 存根，其余
	 * 原因才报告。
	 */
	mfc0	$k0, $13
	srl	$k0, $k0, 2
	andi	$k0, $k0, 0x1f
	beqz	$k0, 5f			/* ExcCode 0: interrupt */
	nop
	li	$k1, 2			/* TLB load */
	beq	$k0, $k1, 1f
	nop
	li	$k1, 3			/* TLB store */
	beq	$k0, $k1, 1f
	nop
	b	4f			/* everything else: report + halt */
	nop
1:	j	mips_tlb_refill_vector
	nop

	/*
	 * IP7 (CP0 Count/Compare) is the clock.  Exception entry already set
	 * EXL and cleared IE, so the "interrupt" test is ExcCode==0 above;
	 * here we only need to confirm that the pending line is the timer.
	 * The frame saves the same caller-saved set as the refill vector, so
	 * clock_irq() runs as an ordinary C call.  User mode is not enabled on
	 * this port yet, so the interrupted $sp is always a kernel stack.
	 * 中文：IP7（CP0 Count/Compare）是时钟。异常入口已置 EXL 并清 IE，
	 * 因此“是否中断”只看上面的 ExcCode==0，这里只需确认挂起的是定时器。
	 * 帧保存的寄存器集合与 refill 入口一致，clock_irq() 就是普通 C 调用。
	 * 本端口还没开用户态，被打断的 $sp 一定是内核栈。
	 */
5:	mfc0	$k0, $13
	andi	$k0, $k0, 0x8000	/* Cause.IP7 */
	beqz	$k0, 4f
	nop
	addiu	$sp, $sp, -80
	sw	$at, 0($sp)
	sw	$v0, 4($sp)
	sw	$v1, 8($sp)
	sw	$a0, 12($sp)
	sw	$a1, 16($sp)
	sw	$a2, 20($sp)
	sw	$a3, 24($sp)
	sw	$t0, 28($sp)
	sw	$t1, 32($sp)
	sw	$t2, 36($sp)
	sw	$t3, 40($sp)
	sw	$t4, 44($sp)
	sw	$t5, 48($sp)
	sw	$t6, 52($sp)
	sw	$t7, 56($sp)
	sw	$t8, 60($sp)
	sw	$t9, 64($sp)
	sw	$ra, 68($sp)
	mfhi	$k1
	sw	$k1, 72($sp)
	mflo	$k1
	sw	$k1, 76($sp)
	move	$a0, $zero		/* kernel context: no user frame */
	jal	_clock_irq
	nop
	lw	$k1, 76($sp)
	mtlo	$k1
	lw	$k1, 72($sp)
	mthi	$k1
	lw	$at, 0($sp)
	lw	$v0, 4($sp)
	lw	$v1, 8($sp)
	lw	$a0, 12($sp)
	lw	$a1, 16($sp)
	lw	$a2, 20($sp)
	lw	$a3, 24($sp)
	lw	$t0, 28($sp)
	lw	$t1, 32($sp)
	lw	$t2, 36($sp)
	lw	$t3, 40($sp)
	lw	$t4, 44($sp)
	lw	$t5, 48($sp)
	lw	$t6, 52($sp)
	lw	$t7, 56($sp)
	lw	$t8, 60($sp)
	lw	$t9, 64($sp)
	lw	$ra, 68($sp)
	addiu	$sp, $sp, 80
	eret
	nop

4:	addiu	$sp, $sp, -24
	sw	$ra, 0($sp)
	sw	$a0, 4($sp)
	sw	$a1, 8($sp)
	mfc0	$a0, $14		/* EPC */
	mfc0	$a1, $13		/* Cause */
	jal	_mips_trap
	nop
2:	b	2b
	nop

