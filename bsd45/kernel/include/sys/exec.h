/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#include <machine/exec.h>

/*
 * The following structure is found at the top of the user stack of each
 * user process. The ps program uses it to locate argv and environment
 * strings. Programs that wish ps to display other information may modify
 * it; normally ps_argvstr points to the text for argv[0], and ps_nargvstr
 * is the same as the program's argc. The fields ps_envstr and ps_nenvstr
 * are the equivalent for the environment.
 */
/* 作用：用户态进程参数字符串布局 */
struct ps_strings {
	/* ps_argvstr：处理器状态字：argvstr */
	char	*ps_argvstr;	/* first of 0 or more argument strings */
	/* ps_nargvstr：处理器状态字：nargvstr */
	int	ps_nargvstr;	/* the number of argument strings */
	/* ps_envstr：处理器状态字：envstr */
	char	*ps_envstr;	/* first of 0 or more environment strings */
	/* ps_nenvstr：处理器状态字：nenvstr */
	int	ps_nenvstr;	/* the number of environment strings */
};

/*
 * Address of ps_strings structure (in user space).
 */
#define	PS_STRINGS \
	((struct ps_strings *)(USRSTACK - sizeof(struct ps_strings)))
