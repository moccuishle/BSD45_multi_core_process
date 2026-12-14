/*
 * ucontext.h - machine context for BSD45/i386.
 *
 * The kernel does not deliver a ucontext to a signal handler yet (its signal
 * frame carries only the register set the handler needs to unwind), and
 * getcontext()/setcontext()/swapcontext() are not part of the ABI.  What this
 * header provides is the STRUCTURE SSCLI's PAL compiles against so that
 * arch/i386/context.c and exception/signal.c build in the guest: PAL only
 * reads/writes the general registers of uc_mcontext, and everything here is a
 * plain scalar, so no libc support code is needed.
 *
 * Field names follow the classic SysV <sys/ucontext.h> mcontext_t ("mc_eax",
 * not "gregs[REG_EAX]"), which is one of the two layouts PAL knows about --
 * pick it with HAVE_GREGSET_T 0 in the PAL config.
 * 中文：BSD45/i386 的机器上下文。内核目前不会把 ucontext 交给信号处理器
 * （信号帧里只带处理器展开所需的那组寄存器），getcontext()/setcontext()/
 * swapcontext() 也不在 ABI 里。本头文件提供的是 SSCLI PAL 编译时依赖的结构，
 * 让 arch/i386/context.c 和 exception/signal.c 能在客机里编过：PAL 只读写
 * uc_mcontext 的通用寄存器，这里全是普通标量，因此不需要任何 libc 支持代码。
 *
 * 字段名采用经典 SysV <sys/ucontext.h> 的 mcontext_t 风格（"mc_eax"，
 * 而不是 "gregs[REG_EAX]"），这是 PAL 认识的两种布局之一——在 PAL 配置里
 * 用 HAVE_GREGSET_T 0 选中它。
 */
#ifndef _UCONTEXT_H_
#define	_UCONTEXT_H_

#include <sys/types.h>

typedef struct __bsd45_mcontext {
	int	mc_trapno;
	int	mc_eax;
	int	mc_ebx;
	int	mc_ecx;
	int	mc_edx;
	int	mc_esi;
	int	mc_edi;
	int	mc_ebp;
	int	mc_esp;
	int	mc_eip;
	int	mc_cs;
	int	mc_ss;
	int	mc_eflags;
} mcontext_t;

typedef struct __bsd45_ucontext {
	mcontext_t	uc_mcontext;	/* saved machine registers */
	int		uc_flags;
	struct __bsd45_ucontext *uc_link;
	struct { void *ss_sp; size_t ss_size; int ss_flags; } uc_stack;
	int		uc_sigmask[4];
} ucontext_t;

__BEGIN_DECLS
/* Not implemented by this libc: declared so that callers fail to link rather
 * than fail to compile, which is the honest outcome. */
int	getcontext(ucontext_t *);
int	setcontext(const ucontext_t *);
int	swapcontext(ucontext_t *, const ucontext_t *);
void	makecontext(ucontext_t *, void (*)(void), int, ...);
__END_DECLS

#endif /* !_UCONTEXT_H_ */