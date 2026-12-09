/*
 * kern_tty.h - split out of kernel/sys/usermode.c (S534).
 */
#ifndef _KERN_TTY_H_
#define _KERN_TTY_H_

struct process;
struct sysregs;
struct kthread;
struct pmap_pte;
struct kiocb;
struct file;
struct pipe;

int console_read(char *buf, unsigned len);
int console_termios(unsigned arg, int get);

#endif /* _KERN_TTY_H_ */
