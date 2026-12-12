/*
 * vm_fault.h - split out of kernel/sys/usermode.c (S534).
 */
#ifndef _VM_FAULT_H_
#define _VM_FAULT_H_

struct process;
struct sysregs;
struct kthread;
struct pmap_pte;
struct kiocb;
struct file;
struct pipe;

int mmap_fault(unsigned va);
int zcomp_refault(unsigned va);
int demand_page(unsigned va);
int vm_prepare_fork(void);
int cow_fault(unsigned va);
int user_page_fault(unsigned va, unsigned err);
void cow_print(void);
void user_fault(int sig, unsigned pc, unsigned va, unsigned usp, unsigned err);
int user_pte_val(unsigned pdpa, unsigned va, struct pmap_pte *p, const char *who);

#endif /* _VM_FAULT_H_ */
