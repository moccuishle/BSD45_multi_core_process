/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * Machine-dependent part of the proc structure for hp300.
 */
/* 作用：机器相关的进程状态扩展 */
struct mdproc {
	/* md_flags：md：标志位集合 */
	int	md_flags;		/* machine-dependent flags */
	/* md_regs：进程机器相关状态字段 md_regs（类型 int） */
	int	*md_regs;		/* registers on current frame */
};

/* md_flags */
#define	MDP_AST		0x0001	/* async trap pending */
