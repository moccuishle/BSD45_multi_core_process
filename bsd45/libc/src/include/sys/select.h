/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

#ifndef _SYS_SELECT_H_
#define	_SYS_SELECT_H_

/*
 * Used to maintain information about processes that wish to be
 * notified when I/O becomes possible.
 */
struct selinfo {
	pid_t	si_pid;		/* process to be notified */
	short	si_flags;	/* see below */
};
#define	SI_COLL	0x0001		/* collision occurred */

#ifdef KERNEL
struct process;

void	selrecord __P((struct process *selector, struct selinfo *));
void	selwakeup __P((struct selinfo *));
#endif

#endif /* !_SYS_SELECT_H_ */
