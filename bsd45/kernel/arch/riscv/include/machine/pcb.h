/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * Intel 386 process control block
 */
#include <machine/tss.h>
#include <machine/npx.h>

/* 作用：进程控制块的机器相关部分，保存上下文切换所需的寄存器与状态 */
struct pcb {
	/* i386tss/pcb_tss：进程/信号上下文字段 i386tss（类型 struct）；进程控制块：任务状态段 */
	struct	i386tss pcb_tss;
#define	pcb_ksp	pcb_tss.tss_esp0
#define	pcb_ptd	pcb_tss.tss_cr3
#define	pcb_cr3	pcb_ptd
#define	pcb_pc	pcb_tss.tss_eip
#define	pcb_psl	pcb_tss.tss_eflags
#define	pcb_usp	pcb_tss.tss_esp
#define	pcb_fp	pcb_tss.tss_ebp
#ifdef	notyet
	u_char	pcb_iomap[NPORT/sizeof(u_char)]; /* i/o port bitmap */
#endif
	struct	save87	pcb_savefpu;	/* floating point state for 287/387 */
	/* emcsts/pcb_saveemc：进程/信号上下文字段 emcsts（类型 struct）；进程控制块：saveemc */
	struct	emcsts	pcb_saveemc;	/* Cyrix EMC state */
/*
 * Software pcb (extension)
 */
	/* pcb_flags：进程控制块：标志位集合 */
	int	pcb_flags;
#define	FP_WASUSED	0x01	/* floating point has been used in this proc */
#define	FP_NEEDSSAVE	0x02	/* needs save on next context switch */
#define	FP_NEEDSRESTORE	0x04	/* need restore on next DNA fault */
#define	FP_USESEMC	0x08	/* process uses EMC memory-mapped mode */
#define	FM_TRAP		0x10	/* process entered kernel on a trap frame */
	short	pcb_iml;	/* interrupt mask level */
	/* caddr_t/pcb_onfault：进程/信号上下文字段 caddr_t（类型 caddr_t）；进程控制块：onfault */
	caddr_t	pcb_onfault;	/* copyin/out fault recovery */
	/* pcb_sigc：进程控制块：sigc */
	long	pcb_sigc[8];	/* XXX signal code trampoline */
	/* pcb_cmap2：进程控制块：cmap2 */
	int	pcb_cmap2;	/* XXX temporary PTE - will prefault instead */
};

/*
 * The pcb is augmented with machine-dependent additional data for
 * core dumps. For the i386: ???
 */
/* 作用：机器相关核心转储信息 */
struct md_coredump {
        /* pad：体系结构相关代码字段 pad（类型 int） */
        int     pad;		/* XXX? -- cgd */
};

#ifdef KERNEL
struct pcb *curpcb;		/* our current running pcb */
#endif
