/*
 * vm_mmap.h - split out of kernel/sys/usermode.c (S534).
 */
#ifndef _VM_MMAP_H_
#define _VM_MMAP_H_

struct process;
struct sysregs;
struct kthread;
struct pmap_pte;
struct kiocb;
struct file;
struct pipe;

int do_mmap(unsigned addr, unsigned len, int prot, int flags, int fd);
int do_munmap(unsigned addr, unsigned len);
int do_msync(unsigned addr, unsigned len);
void mmap_teardown(struct process *p);
int mmap_copy_fork(struct process *child, struct process *parent);

#endif /* _VM_MMAP_H_ */
