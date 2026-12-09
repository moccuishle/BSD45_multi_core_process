/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifndef _SYS_SELECT_H_
#define	_SYS_SELECT_H_

/*
 * Used to maintain information about processes that wish to be
 * notified when I/O becomes possible.
 */
/* 作用：select/poll 等待信息 */
struct selinfo {
	/* pid_t/si_pid：进程 ID：t；x86 源变址低16位：进程 ID */
	pid_t	si_pid;		/* process to be notified */
	/* si_flags：x86 源变址低16位：标志位集合 */
	short	si_flags;	/* see below */
};
#define	SI_COLL	0x0001		/* collision occurred */

#ifdef KERNEL
struct process;

void	selrecord __P((struct process *selector, struct selinfo *));
void	selwakeup __P((struct selinfo *));
#endif

#endif /* !_SYS_SELECT_H_ */
