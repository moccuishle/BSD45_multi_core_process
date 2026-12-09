/*
 * hello64.s - S533/A3 minimal ELF64 user program.
 *
 * The kernel enters it at 0x08048000 with the SysV initial stack
 * [argc][argv..][NULL][envp..][NULL].  It exercises the whole ring-3 path:
 * ELF64 load, 8-byte argument block, iretq to ring 3, int 0x80 write/exit.
 * The argc digit comes from the stack, so a wrong slot width shows up here.
 * 中文：S533/A3 的最小 ELF64 用户程序。内核在 0x08048000 入口、按 SysV 初始栈
 * [argc][argv..][NULL][envp..][NULL] 进入；它验证整条用户态路径：ELF64 装载、
 * 8 字节参数块、iretq 进 ring3、int 0x80 write/exit。argc 数字取自初始栈，
 * 槽宽写错会在这里暴露。
 */
	.text
	.globl	_start
_start:
	movq	(%rsp), %rbx		/* argc on the initial stack */
	leaq	msg(%rip), %rsi
	movl	$msg_len, %edx
	movl	$1, %edi		/* fd 1 = console */
	movl	$4, %eax		/* write */
	int	$0x80
	movb	$0x30, digit(%rip)
	addb	%bl, digit(%rip)	/* '0' + argc */
	leaq	digit(%rip), %rsi
	movl	$2, %edx
	movl	$1, %edi
	movl	$4, %eax
	int	$0x80
	movl	$0, %edi
	movl	$1, %eax		/* exit(0) */
	int	$0x80
1:	jmp	1b

	.section .rodata
msg:
	.ascii	"hello from ELF64 user mode, argc="
	.set	msg_len, . - msg

	.data
digit:
	.byte	0x30, 0x0a
