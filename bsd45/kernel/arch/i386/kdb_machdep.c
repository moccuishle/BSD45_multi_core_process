/*
 * kdb_machdep.c - i386 BSD45 machine-dependent layer for kdb.
 *
 * Registers live in kdb_regs; breakpoints are 0xCC bytes managed by the
 * generic layer (kdb_arm/kdb_disarm); single step uses EFLAGS.TF.  All memory
 * probes recover from kernel faults through kdb_fault_recover() in trap.c.
 */
#include <sys/param.h>
#include <sys/systm.h>
#include <machine/frame.h>
#include <machine/trap.h>
#include <machine/psl.h>
#include <arch/io.h>

#include "../../kdb/kdb.h"

extern int setjmp(label_t *);
extern void longjmp(label_t *, int);
extern unsigned rcr2(void);

struct kdb_regs kdb_regs;

volatile int kdb_in_probe;
static label_t kdb_probe_jmp;
static volatile unsigned kdb_probe_val;
unsigned kdb_stepping, kdb_step_over;

const struct kdb_reglist kdbreglist[] = {
	{ "eax",	&kdb_regs.eax },
	{ "ecx",	&kdb_regs.ecx },
	{ "edx",	&kdb_regs.edx },
	{ "ebx",	&kdb_regs.ebx },
	{ "esp",	&kdb_regs.esp },
	{ "ebp",	&kdb_regs.ebp },
	{ "esi",	&kdb_regs.esi },
	{ "edi",	&kdb_regs.edi },
	{ "eip",	&kdb_regs.eip },
	{ "eflags",	&kdb_regs.eflags },
	{ "cs",		&kdb_regs.cs },
	{ "ss",		&kdb_regs.ss },
	{ "ds",		&kdb_regs.ds },
	{ "es",		&kdb_regs.es },
	{ "fs",		&kdb_regs.fs },
	{ "gs",		&kdb_regs.gs },
	{ "cr2",	&kdb_regs.cr2 },
	{ 0, 0 }
};

/*
 * Called from trap() when a kernel fault happens while inside a kdb probe.
 */
int
kdb_fault_recover(void)
{

	if (!kdb_in_probe)
		return (0);
	kdb_in_probe = 0;
	longjmp(&kdb_probe_jmp, 1);
	return (1);	/* NOTREACHED */
}

unsigned
kdbpeek(kdb_addr_t addr)
{

	kdb_probe_val = 0;
	if (setjmp(&kdb_probe_jmp) == 0) {
		kdb_in_probe = 1;
		kdb_probe_val = *(volatile unsigned *)addr;
		kdb_in_probe = 0;
	} else {
		kdb_in_probe = 0;
		kdbmkfault = 1;
		kdb_probe_val = 0;
	}
	return (kdb_probe_val);
}

void
kdbpoke(kdb_addr_t addr, unsigned v)
{

	if (setjmp(&kdb_probe_jmp) == 0) {
		kdb_in_probe = 1;
		*(volatile unsigned *)addr = v;
		kdb_in_probe = 0;
	} else {
		kdb_in_probe = 0;
		kdbmkfault = 1;
	}
}

unsigned
kdbget(kdb_addr_t addr, int space)
{

	(void)space;
	return (kdbpeek(addr));
}

void
kdbput(kdb_addr_t addr, int space, unsigned v)
{

	(void)space;
	kdbpoke(addr, v);
}

unsigned
kdbchkget(kdb_addr_t addr, int space)
{
	unsigned w;

	w = kdbget(addr, space);
	kdbchkerr();
	return (w);
}

unsigned
kdbbchkget(kdb_addr_t addr, int space)
{

	return (kdbchkget(addr, space) & 0xff);
}

/* ---------------- serial console (COM1, polled, lock-free) ------------ */

#define COM1		0x3f8
#define COM1_LSR	0x3fd

int
kdb_serial_putc(int c)
{
	int i;

	for (i = 0; i < 200000; i++) {
		if (hal_inb(COM1_LSR) & 0x20)
			break;
	}
	hal_outb(COM1, c);
	return (0);
}

static void
kdb_serial_flush(void)
{

	while (hal_inb(COM1_LSR) & 0x01)
		(void)hal_inb(COM1);
}

int
kdbreadc(void)
{
	int c;

	for (;;) {
		if (hal_inb(COM1_LSR) & 0x01) {
			c = hal_inb(COM1);
			if (c == '\r')
				c = '\n';
			return (c & 0xff);
		}
	}
}

/* ---------------- trap descriptions ---------------- */

void
kdbprinttrap(long type, long code)
{

	if (type <= 0)
		return;
	kdbprintf("kdb: ");
	switch ((int)type) {
	case T_DIVIDE:		kdbprintf("divide error"); break;
	case T_TRCTRAP:		kdbprintf("trace trap"); break;
	case T_NMI:		kdbprintf("nmi"); break;
	case T_BPTFLT:		kdbprintf("breakpoint"); break;
	case T_OFLOW:		kdbprintf("overflow"); break;
	case T_BOUND:		kdbprintf("bounds check"); break;
	case T_PRIVINFLT:	kdbprintf("invalid opcode"); break;
	case T_DNA:		kdbprintf("device not available"); break;
	case T_DOUBLEFLT:	kdbprintf("double fault"); break;
	case T_FPOPFLT:		kdbprintf("coprocessor overrun"); break;
	case T_TSSFLT:		kdbprintf("invalid tss"); break;
	case T_SEGNPFLT:	kdbprintf("segment not present"); break;
	case T_STKFLT:		kdbprintf("stack fault"); break;
	case T_PROTFLT:		kdbprintf("general protection"); break;
	case T_PAGEFLT:		kdbprintf("page fault"); break;
	default:		kdbprintf("trap %d", (int)type); break;
	}
	if (code)
		kdbprintf(" err=%x", (int)code);
	if (kdb_regs.cr2)
		kdbprintf(" cr2=%R", kdb_regs.cr2);
	kdbprintf("\n");
}

/* ---------------- register context helpers ---------------- */

static void
kdb_fill_regs(struct trapframe *tf)
{

	kdb_regs.eax = (unsigned)tf->tf_eax;
	kdb_regs.ecx = (unsigned)tf->tf_ecx;
	kdb_regs.edx = (unsigned)tf->tf_edx;
	kdb_regs.ebx = (unsigned)tf->tf_ebx;
	kdb_regs.esp = (unsigned)tf->tf_isp;
	kdb_regs.ebp = (unsigned)tf->tf_ebp;
	kdb_regs.esi = (unsigned)tf->tf_esi;
	kdb_regs.edi = (unsigned)tf->tf_edi;
	kdb_regs.eip = (unsigned)tf->tf_eip;
	kdb_regs.eflags = (unsigned)tf->tf_eflags;
	kdb_regs.cs = (unsigned)tf->tf_cs;
	kdb_regs.ss = (unsigned)tf->tf_ss;
	kdb_regs.ds = (unsigned)tf->tf_ds;
	kdb_regs.es = (unsigned)tf->tf_es;
	kdb_regs.trapno = (unsigned)tf->tf_trapno;
	kdb_regs.err = (unsigned)tf->tf_err;
	kdb_regs.cr2 = (tf->tf_trapno == T_PAGEFLT) ? rcr2() : 0;
}

static void
kdb_store_regs(struct trapframe *tf)
{

	tf->tf_eax = (int)kdb_regs.eax;
	tf->tf_ecx = (int)kdb_regs.ecx;
	tf->tf_edx = (int)kdb_regs.edx;
	tf->tf_ebx = (int)kdb_regs.ebx;
	tf->tf_isp = (int)kdb_regs.esp;
	tf->tf_ebp = (int)kdb_regs.ebp;
	tf->tf_esi = (int)kdb_regs.esi;
	tf->tf_edi = (int)kdb_regs.edi;
	tf->tf_eip = (int)kdb_regs.eip;
	tf->tf_eflags = (int)kdb_regs.eflags;
}

static void
kdb_zero_regs(void)
{

	kdb_regs.eax = kdb_regs.ecx = kdb_regs.edx = kdb_regs.ebx = 0;
	kdb_regs.esp = kdb_regs.ebp = kdb_regs.esi = kdb_regs.edi = 0;
	kdb_regs.eip = kdb_regs.eflags = 0;
	kdb_regs.cs = kdb_regs.ss = kdb_regs.ds = kdb_regs.es = 0;
	kdb_regs.fs = kdb_regs.gs = 0;
	kdb_regs.trapno = kdb_regs.err = kdb_regs.cr2 = 0;
}

/*
 * Trap entry from kernel mode (called by trap.c before the panic dump for
 * breakpoint/trace traps, at the end of the dump for fatal traps).
 * Returns 1 if the trap frame was resumed, 0 if the caller should halt.
 */
int
kdb_trap(struct trapframe *tf)
{
	unsigned trapno;
	unsigned f;
	int mode;

	if (kdb_in_probe)
		kdb_fault_recover();

	trapno = (unsigned)tf->tf_trapno;
	kdb_fill_regs(tf);
	if (trapno == T_BPTFLT)
		kdb_regs.eip -= 1;

	/* completing a hardware single step? */
	if (trapno == T_TRCTRAP && kdb_stepping) {
		kdb_stepping = 0;
		kdb_regs.eflags &= ~PSL_T;
		tf->tf_eflags &= ~PSL_T;
		if (kdb_step_over) {
			kdb_step_over = 0;
			kdb_arm();
			kdb_store_regs(tf);
			return (1);
		}
	}

	kdb_disarm();
	kdb_serial_flush();
	kdbadrflg = 0;
	f = cpu_save_flags_cli();
	mode = kdb_main((int)trapno, (int)tf->tf_err);
	if (mode == KDB_PANIC) {
		(void)f;
		return (0);
	}
	if (mode == KDB_SINGLE) {
		kdb_regs.eflags |= PSL_T;
		kdb_stepping = 1;
		kdb_step_over = 0;
	} else {
		if (kdbadrflg)
			kdb_regs.eip = kdbdot;
		if (kdbscanbkpt((kdb_addr_t)kdb_regs.eip) != 0) {
			kdb_regs.eflags |= PSL_T;
			kdb_stepping = 1;
			kdb_step_over = 1;
		} else {
			kdb_regs.eflags &= ~PSL_T;
			kdb_arm();
		}
	}
	kdb_store_regs(tf);
	return (1);
}

/*
 * On-demand entry from the kernel monitor (`kdb' command).
 */
void
kdb_enter(void)
{
	unsigned f, old;
	int mode;

	kdb_zero_regs();
	kdb_regs.eip = (unsigned)__builtin_return_address(0);
	kdb_regs.esp = cpu_read_esp();
	kdb_regs.ebp = (unsigned)__builtin_frame_address(0);
	kdb_regs.eflags = 0x202;
	kdb_disarm();
	kdb_serial_flush();
	kdbadrflg = 0;
	kdbprintf("kdb: entered\n");
	kdbprintf("stopped at%16t");
	kdbprintpc();
	f = cpu_save_flags_cli();
	mode = kdb_main(0, 0);
	if (mode == KDB_SINGLE) {
		kdb_arm();
		kdb_stepping = 1;
		kdb_step_over = 0;
		cpu_restore_flags(f);
		__asm__ __volatile__("pushfl; orl $0x100,(%%esp); popfl" ::: "memory");
		return;
	}
	if (mode == KDB_PANIC) {
		cpu_restore_flags(f);
		return;
	}
	kdb_arm();
	old = f;
	(void)old;
	cpu_restore_flags(f);
}

/*
 * Called from panic() after the panic text has been printed; the console is
 * already in emergency mode.  Returns when the user types :c or :k.
 */
void
kdb_panic_entry(void)
{
	int mode;

	kdb_zero_regs();
	kdb_regs.eip = (unsigned)__builtin_return_address(0);
	kdb_regs.esp = cpu_read_esp();
	kdb_regs.ebp = (unsigned)__builtin_frame_address(0);
	kdb_regs.eflags = 0;
	kdb_disarm();
	kdb_serial_flush();
	kdbadrflg = 0;
	kdbprintf("kdb: panic\n");
	kdbprintf("stopped at%16t");
	kdbprintpc();
	(void)cpu_save_flags_cli();
	mode = kdb_main(0, 0);
	(void)mode;
}

/*
 * Fallback used by trap.c after a fatal kernel dump: run the prompt once
 * more so the user can continue (retry) or :k to halt.
 */
void
kdb_loop_halt(struct trapframe *tf)
{

	(void)kdb_trap(tf);
}
