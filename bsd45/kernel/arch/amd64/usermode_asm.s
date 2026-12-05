/*
 * usermode_asm.s - AMD64 ring 3 entry, syscall stub and context resume.
 *
 * The 16-field struct sysregs from include/sys/platform.h is the shared
 * cross-architecture ABI (16 machine words).  Field order matches the i386
 * twin so generic C code needs no changes:
 *
 *   ds es edi esi ebp esp ebx edx ecx eax eip cs eflags uesp ss
 *
 * Symbols carry a leading underscore because the C side is compiled with
 * -fleading-underscore (tools-find.sh), as in the i386 ELF build.
 * Real long-mode user transition uses swapgs/sysret; these entry points
 * expose the same symbol names the kernel expects.
 */
	.text

/* void enter_user(unsigned long pd, unsigned long entry, unsigned long rsp) */
	.globl	_enter_user
	.type	_enter_user,@function
	.align	16
_enter_user:
	movq	%rdi, %rax		/* page table (CR3) */
	movq	%rsi, %r11		/* entry RIP */
	movq	%rdx, %r12		/* user RSP */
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
	iretq
	.size	_enter_user,.-_enter_user

/* void syscall_entry(void) - syscall through the syscall gate */
	.globl	_syscall_entry
	.type	_syscall_entry,@function
	.align	16
_syscall_entry:
	swapgs
	pushq	%rsp
	pushq	%r11			/* saved RFLAGS */
	pushq	%rcx			/* saved RIP */
	pushq	%r15
	pushq	%r14
	pushq	%r13
	pushq	%r12
	pushq	%rbp
	pushq	%rbx
	pushq	%r10
	pushq	%r9
	pushq	%r8
	pushq	%rdi
	pushq	%rsi
	pushq	%rdx
	cld
	movq	%rsp, %rdi
	call	_syscall_dispatch
	popq	%rdx
	popq	%rsi
	popq	%rdi
	popq	%r8
	popq	%r9
	popq	%r10
	popq	%rbx
	popq	%rbp
	popq	%r12
	popq	%r13
	popq	%r14
	popq	%r15
	popq	%rcx
	popq	%r11
	addq	$8, %rsp
	swapgs
	sysretq
	.size	_syscall_entry,.-_syscall_entry

/*
 * void resume_user(unsigned long pd, struct sysregs *r)
 * rdi = pd, rsi = saved context.  pd == 0 keeps the current CR3.
 */
	.globl	_resume_user
	.type	_resume_user,@function
	.align	16
_resume_user:
	movq	%rdi, %rax		/* pd */
	movq	%rsi, %r10		/* saved context */
	pushq	128(%r10)		/* ss */
	pushq	120(%r10)		/* uesp */
	pushq	112(%r10)		/* eflags */
	pushq	104(%r10)		/* cs */
	pushq	96(%r10)		/* eip */
	testq	%rax, %rax
	jz	1f
	movq	%rax, %cr3
1:
	movq	80(%r10), %rax		/* user eax */
	iretq
	.size	_resume_user,.-_resume_user

/* void irq0_entry(void) - timer interrupt */
	.globl	_irq0_entry
	.type	_irq0_entry,@function
	.align	16
_irq0_entry:
	pushq	%rsp
	pushq	%r11
	pushq	%rcx
	pushq	%r15
	pushq	%r14
	pushq	%r13
	pushq	%r12
	pushq	%rbp
	pushq	%rbx
	pushq	%r10
	pushq	%r9
	pushq	%r8
	pushq	%rdi
	pushq	%rsi
	pushq	%rdx
	pushq	%rax
	cld
	movq	%rsp, %rdi
	call	_clock_irq
	popq	%rax
	popq	%rdx
	popq	%rsi
	popq	%rdi
	popq	%r8
	popq	%r9
	popq	%r10
	popq	%rbx
	popq	%rbp
	popq	%r12
	popq	%r13
	popq	%r14
	popq	%r15
	popq	%rcx
	popq	%r11
	addq	$8, %rsp
	iretq
	.size	_irq0_entry,.-_irq0_entry
	.section	.note.GNU-stack,"",@progbits
