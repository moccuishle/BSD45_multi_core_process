/*
 * vm_init.h - split out of kernel/sys/usermode.c (S534).
 */
#ifndef _VM_INIT_H_
#define _VM_INIT_H_

struct process;
struct sysregs;
struct kthread;
struct pmap_pte;
struct kiocb;
struct file;
struct pipe;

void page_ref_init(void);
void page_free_bitmap_init(void);

#endif /* _VM_INIT_H_ */
