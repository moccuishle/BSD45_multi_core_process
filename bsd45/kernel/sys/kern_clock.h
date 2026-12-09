/*
 * kern_clock.h - split out of kernel/sys/usermode.c (S534).
 */
#ifndef _KERN_CLOCK_H_
#define _KERN_CLOCK_H_

struct process;
struct sysregs;
struct kthread;
struct pmap_pte;
struct kiocb;
struct file;
struct pipe;

long rtc_epoch(void);

#endif /* _KERN_CLOCK_H_ */
