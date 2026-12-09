/*
 * vm_meter.h - split out of kernel/sys/usermode.c (S534).
 */
#ifndef _VM_METER_H_
#define _VM_METER_H_

struct process;
struct sysregs;
struct kthread;
struct pmap_pte;
struct kiocb;
struct file;
struct pipe;

void console_pte_check(void);
void page_pt_report(const char *what, unsigned pa, void *ret);
void page_low_report(const char *what, unsigned pa, void *ret);
void mem_report(void);

#endif /* _VM_METER_H_ */
