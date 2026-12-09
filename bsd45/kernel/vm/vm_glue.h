/*
 * vm_glue.h - split out of kernel/sys/usermode.c (S534).
 */
#ifndef _VM_GLUE_H_
#define _VM_GLUE_H_

struct process;
struct sysregs;
struct kthread;
struct pmap_pte;
struct kiocb;
struct file;
struct pipe;

int user_str(unsigned p, char *dst, int max);
int user_word(unsigned p, unsigned *vp);
int user_ok(unsigned p, unsigned len);
int user_ok_w(unsigned p, unsigned len);
int ucopyin(void *udaddr, void *kaddr, unsigned len);
int ucopyout(void *kaddr, void *udaddr, unsigned len);

#endif /* _VM_GLUE_H_ */
