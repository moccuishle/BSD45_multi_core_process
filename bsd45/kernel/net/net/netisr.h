/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * The networking code runs off software interrupts.
 *
 * You can switch into the network by doing splnet() and return by splx().
 * The software interrupt level for the network is higher than the software
 * level for the clock (so you can enter the network in routines called
 * at timeout time).
 */
/*
 * Software network interrupts use the generic netisr machinery below; no
 * port-specific processor register is needed here.
 * 中文：网络软中断走下面的通用 netisr 机制，这里不需要任何端口专用处理器寄存器。
 */

/*
 * Each ``pup-level-1'' input queue has a bit in a ``netisr'' status
 * word which is used to de-multiplex a single software
 * interrupt used for scheduling the network code to calls
 * on the lowest level routine of each protocol.
 */
#define	NETISR_RAW	0		/* same as AF_UNSPEC */
#define	NETISR_IP	2		/* same as AF_INET */
#define	NETISR_IMP	3		/* same as AF_IMPLINK */
#define	NETISR_NS	6		/* same as AF_NS */
#define	NETISR_ISO	7		/* same as AF_ISO */
#define	NETISR_CCITT	10		/* same as AF_CCITT */
#define	NETISR_ARP	18		/* same as AF_LINK */

/*
 * All ports use the generic software-interrupt counter below; there is no
 * per-architecture ``setsoftnet'' processor register any more.
 * 中文：所有端口统一使用下面的通用软中断计数，不再有按架构区分的
 * setsoftnet 处理器寄存器。
 */
#define	NETISR_SCLK	11		/* softclock */
#define	NETISR_AST	12		/* ast -- resched */

#define	schednetisr(anisr)	{\
	if(netisr == 0) { \
		softem++; \
	} \
	netisr |= 1<<(anisr); \
	net_netisr_scheduled(); \
}
#ifndef LOCORE
#ifdef KERNEL
int	softem;
void	schednetisr_dummy_decl(void);
void	net_netisr_scheduled(void);
#endif
#endif

#ifndef LOCORE
#ifdef KERNEL
int	netisr;				/* scheduling bits for network */
#endif
#endif
