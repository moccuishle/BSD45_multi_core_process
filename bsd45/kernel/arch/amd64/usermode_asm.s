/*
 * usermode_asm.s - AMD64 ring 3 entry, syscall stub and context resume.
 *
 * struct sysregs is the shared cross-architecture ABI (17 machine words):
 *
 *   ds es fs gs edi esi ebp esp ebx edx ecx eax eip cs eflags uesp ss
 *
 * Field order matches the i386 twin so generic C code needs no changes.
 * Symbols carry a leading underscore because the C side is compiled with
 * -fleading-underscore (tools-find.sh), as in the i386 ELF build.
 * S533/A2: syscall and timer entry are IDT gates (int 0x80 and vector 0x20),
 * so they build the shared struct sysregs frame and iretq; the SYSCALL/SYSRET
 * fast path is not wired up on this port (no STAR/LSTAR setup).
 * S533/A3: enter_user/resume_user take 32-bit arguments from generic code, so
 * they load through the 32-bit registers (SysV leaves the upper halves
 * undefined) and enter_user also installs the user data selectors.
 * 中文：系统调用与时钟入口是 IDT 门（int 0x80 与 0x20 号向量），因此构建共享的
 * struct sysregs 帧并 iretq；本端口尚未接通 SYSCALL/SYSRET 快路径（未设置
 * STAR/LSTAR）。enter_user/resume_user 的实参来自通用层的 32 位值，故经 32 位
 * 寄存器装载（SysV 不保证高半部分），enter_user 同时装好用户数据选择子。
 */
	.text

/* void enter_user(unsigned long pd, unsigned long entry, unsigned long rsp) */
	.globl	_enter_user
	.type	_enter_user,@function
	.align	16
_enter_user:
	movl	%edi, %eax		/* page table (CR3); upper half zeroed */
	movl	%esi, %r11d		/* entry RIP */
	movl	%edx, %r12d		/* user RSP */
	movq	%rax, %cr3
	movl	$0x2b, %eax		/* user SS | RPL3 */
	movl	$0x23, %ecx		/* user CS | RPL3 */
	pushq	%rax
	pushq	%r12
	pushfq
	popq	%r10
	orq	$0x200, %r10		/* IF=1 */
	pushq	%r10
	pushq	%rcx
	pushq	%r11
	/* DS/ES/FS/GS = user data so the ring-3 code starts with a consistent state. */
	movw	%ax, %ds
	movw	%ax, %es
	movw	%ax, %fs
	movw	%ax, %gs
	iretq
	.size	_enter_user,.-_enter_user

/* void syscall_entry(void) - int 0x80 system call gate */
	.globl	_syscall_entry
	.type	_syscall_entry,@function
	.align	16
_syscall_entry:
	cld
	/*
	 * S533/A2: this is an IDT gate, not the SYSCALL instruction.  The CPU
	 * has already switched to the ring-0 stack from TSS.RSP0 and pushed
	 * SS, RSP, RFLAGS, CS, RIP - exactly the last five words of struct
	 * sysregs.  Push the other twelve in the struct's order and the frame
	 * is the shared cross-architecture ABI, so syscall_dispatch() needs no
	 * port-specific knowledge.
	 * 中文：这是 IDT 门，不是 SYSCALL 指令。CPU 已按 TSS.RSP0 切到内核栈并
	 * 压入 SS、RSP、RFLAGS、CS、RIP——正是 struct sysregs 的最后五个字。再按
	 * 结构顺序压其余十二个字，帧就是跨架构共享 ABI，syscall_dispatch() 无需
	 * 任何端口知识。
	 */
	pushq	%r15
	pushq	%r14
	pushq	%r13
	pushq	%r12
	pushq	%rax
	pushq	%rcx
	pushq	%rdx
	pushq	%rbx
	pushq	%rsp			/* sysregs.esp: informational label */
	pushq	%rbp
	pushq	%rsi
	pushq	%rdi
	pushq	$0x2b			/* gs */
	pushq	$0x2b			/* fs */
	pushq	$0x2b			/* es */
	pushq	$0x2b			/* ds */
	movq	%rsp, %rbx		/* frame; rbx is saved in it */
	andq	$-16, %rsp		/* C ABI: 16-byte aligned at call */
	movq	%rbx, %rdi
	call	_syscall_dispatch
	movq	%rbx, %rsp
	addq	$32, %rsp		/* ds es fs gs */
	popq	%rdi
	popq	%rsi
	popq	%rbp
	addq	$8, %rsp		/* esp slot */
	popq	%rbx
	popq	%rdx
	popq	%rcx
	popq	%rax			/* syscall return value */
	/* rsp now points at the r12 slot; step over the four saved words. */
	movq	0(%rsp), %r12
	movq	8(%rsp), %r13
	movq	16(%rsp), %r14
	movq	24(%rsp), %r15
	addq	$32, %rsp
	iretq
	.size	_syscall_entry,.-_syscall_entry

/*
 * void resume_user(unsigned long pd, struct sysregs *r)
 * rdi = pd, rsi = saved context.  pd == 0 keeps the current CR3.
 *
 * S533/A4: restore every general register the A2 sysregs frame saved, not
 * just eax.  A preempted or freshly spawned thread resumes with the register
 * file it was switched out with, and the data selectors must be the user
 * ones (the kernel has been running with 0x10).
 * 中文：按 A2 的 sysregs 帧恢复全部通用寄存器，而不只是 eax；被抢占/新建的
 * 线程要以切出时的寄存器现场继续，同时把数据段选择子恢复为用户段（内核里
 * 一直是 0x10）。
 */
	.globl	_resume_user
	.type	_resume_user,@function
	.align	16
_resume_user:
	movl	%edi, %eax		/* pd; upper half zeroed */
	movq	%rsi, %r10		/* saved context */
	movl	$0x2b, %r11d		/* user data selector */
	movw	%r11w, %ds
	movw	%r11w, %es
	movw	%r11w, %fs
	movw	%r11w, %gs
	pushq	160(%r10)		/* ss */
	pushq	152(%r10)		/* uesp */
	pushq	144(%r10)		/* eflags */
	pushq	136(%r10)		/* cs */
	pushq	128(%r10)		/* eip */
	testl	%eax, %eax
	jz	1f
	movq	%rax, %cr3
1:
	movq	32(%r10), %rdi
	movq	40(%r10), %rsi
	movq	48(%r10), %rbp
	movq	64(%r10), %rbx
	movq	72(%r10), %rdx
	movq	80(%r10), %rcx
	movq	96(%r10), %r12
	movq	104(%r10), %r13
	movq	112(%r10), %r14
	movq	120(%r10), %r15
	movq	88(%r10), %rax		/* user eax (tf_ret) */
	iretq
	.size	_resume_user,.-_resume_user

/*
 * void irq0_entry(void) - timer interrupt
 *
 * S533/A2: build a struct sysregs frame, not an ad-hoc push list.  From ring
 * 3 the hardware tail already is [eip cs eflags uesp ss]; from ring 0 it is
 * three words and the uesp/ss slots fall above the frame, which is fine:
 * clock_irq() only looks at them after checking cs&3 == 3.
 * 中文：构建 struct sysregs 帧，而不是随手压一串寄存器。来自 ring3 时硬件尾部
 * 已是 [eip cs eflags uesp ss]；来自 ring0 时只有三个字，uesp/ss 槽落在帧外，
 * 这没关系：clock_irq() 只在 cs&3==3 之后才看它们。
 */
	.globl	_irq0_entry
	.type	_irq0_entry,@function
	.align	16
_irq0_entry:
	cld
	pushq	%r15
	pushq	%r14
	pushq	%r13
	pushq	%r12
	pushq	%rax
	pushq	%rcx
	pushq	%rdx
	pushq	%rbx
	pushq	%rsp			/* sysregs.esp: informational label */
	pushq	%rbp
	pushq	%rsi
	pushq	%rdi
	pushq	$0x2b			/* gs */
	pushq	$0x2b			/* fs */
	pushq	$0x2b			/* es */
	pushq	$0x2b			/* ds */
	movq	%rsp, %rbx		/* frame; rbx is saved in it */
	andq	$-16, %rsp		/* C ABI: 16-byte aligned at call */
	movq	%rbx, %rdi
	call	_clock_irq
	movq	%rbx, %rsp
	addq	$32, %rsp		/* ds es fs gs */
	popq	%rdi
	popq	%rsi
	popq	%rbp
	addq	$8, %rsp		/* esp slot */
	popq	%rbx
	popq	%rdx
	popq	%rcx
	popq	%rax
	/* rsp now points at the r12 slot; step over the four saved words. */
	movq	0(%rsp), %r12
	movq	8(%rsp), %r13
	movq	16(%rsp), %r14
	movq	24(%rsp), %r15
	addq	$32, %rsp
	iretq
	.size	_irq0_entry,.-_irq0_entry
	.section	.note.GNU-stack,"",@progbits
