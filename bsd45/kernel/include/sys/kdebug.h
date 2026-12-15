/*
 * kdebug.h - kernel diagnostic print switch.
 *
 * DEBUG_KERNEL is the compile-time default for the runtime flag
 * debug_kernel (0 = off).  When off, every KDEBUG(...) print and every
 * diagnostic probe block is skipped, so the serial console stays clean.
 * The flag can be flipped at runtime from userland:
 *
 *	kdebug on | off | status		(/bin/kdebug)
 *
 * which issues syscall 448 and sets debug_kernel.  Building with
 * -DDEBUG_KERNEL=1 only changes the power-on default; the switch still
 * works the same way.
 *
 * 中文：内核诊断打印开关。DEBUG_KERNEL 是运行时标志 debug_kernel 的
 * 编译期默认值（0 关闭）；关闭时所有 KDEBUG(...) 及诊断探针块都跳过，
 * 串口输出保持干净。用户态可用 /bin/kdebug on|off|status 通过 448 号
 * 系统调用随时开关。编译加 -DDEBUG_KERNEL=1 只改上电默认值。
 */
#ifndef _SYS_KDEBUG_H_
#define _SYS_KDEBUG_H_

#ifndef DEBUG_KERNEL
#define DEBUG_KERNEL 0
#endif

/* Runtime switch (defined in kern_syscall.c, default DEBUG_KERNEL). */
extern int debug_kernel;

#define	KDEBUG(...)	do { if (debug_kernel) printf(__VA_ARGS__); } while (0)

#endif /* _SYS_KDEBUG_H_ */
