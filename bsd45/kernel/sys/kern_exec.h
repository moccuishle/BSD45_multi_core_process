/*
 * kern_exec.h - split out of kernel/sys/usermode.c (S534).
 */
#ifndef _KERN_EXEC_H_
#define _KERN_EXEC_H_

struct process;
struct sysregs;
struct kthread;
struct pmap_pte;
struct kiocb;
struct file;
struct pipe;

int map_segment(unsigned pdpa, const unsigned char *img, unsigned off, unsigned vaddr, unsigned filesz, unsigned memsz, unsigned flags);
int exec_image(const char *path, unsigned uargv, unsigned uenvp, struct sysregs *r);
void start_prog(const char *path, const char *script);
void start_userland(const char *script);

#endif /* _KERN_EXEC_H_ */
