/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * 386 Segmentation Data Structures and definitions
 *	William F. Jolitz (william@ernie.berkeley.edu) 6/20/1989
 */

/*
 * S513: this header never had an include guard, so a file that includes both
 * <machine/cpu.h> (which pulls it) and <machine/segments.h> redefined every
 * descriptor structure.  Add the guard rather than depending on include order.
 */
#ifndef _MACHINE_SEGMENTS_H_
#define _MACHINE_SEGMENTS_H_

/*
 * Selectors
 */

#define	ISPL(s)	((s)&3)		/* what is the priority level of a selector */
#define	SEL_KPL	0		/* kernel priority level */
#define	SEL_UPL	3		/* user priority level */
#define	ISLDT(s)	((s)&SEL_LDT)	/* is it local or global */
#define	SEL_LDT	4		/* local descriptor table */
#define	IDXSEL(s)	(((s)>>3) & 0x1fff)		/* index of selector */
#define	LSEL(s,r)	(((s)<<3) | SEL_LDT | r)	/* a local selector */
#define	GSEL(s,r)	(((s)<<3) | r)			/* a global selector */

/*
 * Memory and System segment descriptors
 */
/*
 * Memory and System segment descriptors - exactly 8 bytes.
 *
 * gcc 2.3.3 does not honour __attribute__((packed)) and never lets a bitfield
 * share a 32-bit unit: 16+24 bits already needs a second unit and the
 * remaining 23 bits a third, so the bitfield version came out 12 bytes.
 * That made union descriptor 12 bytes and gdt[] 12-byte strided, which shifted
 * every GDT entry by 4 bytes; the in-guest kernel then #DF'd on its first
 * `mov %ax,%ds' right after lgdt.  The hardware layout is two little-endian
 * 32-bit words and ssdtosd() already writes offsets 0 and 4, so it is spelled
 * that way here (no code accesses the individual sd_* fields).
 */
/* 作用：段描述符，描述段的基址、界限、权限与类型 */
struct	segment_descriptor	{
	/* sd_ll：limit[15:0] | base[15:0]<<16 */
	unsigned sd_ll;			/* limit (lsb) + base (lsb) */
	/* sd_hh：base[23:16] | type/dpl/p<<8 | hilimit<<16 | flags<<20 */
	unsigned sd_hh;			/* base (msb) + access + limit/flag (msb) */
};

/*
 * Gate descriptors (e.g. indirect descriptors)
 */
/* 作用：门描述符，描述调用门/中断门的目标选择子与偏移 */
struct	gate_descriptor	{
	/* gd_looffset：描述符：偏移低16位 */
	unsigned gd_looffset:16 ;	/* gate offset (lsb) */
	/* gd_selector：描述符：段选择子 */
	unsigned gd_selector:16 ;	/* gate segment selector */
	/* gd_stkcpy：描述符：栈复制字数 */
	unsigned gd_stkcpy:5 ;		/* number of stack wds to cpy */
	/* gd_xx：描述符：保留位 */
	unsigned gd_xx:3 ;		/* unused */
	/* gd_type：描述符：类型 */
	unsigned gd_type:5 ;		/* segment type */
	/* gd_dpl：描述符：描述符特权级 */
	unsigned gd_dpl:2 ;		/* segment descriptor priority level */
	/* gd_p：门存在位（present） */
	unsigned gd_p:1 ;		/* segment descriptor present */
	/* gd_hioffset：描述符：偏移高16位 */
	unsigned gd_hioffset:16 ;	/* gate offset (msb) */
} __attribute__((packed)) ;

/*
 * Generic descriptor
 */
union	descriptor	{
	struct	segment_descriptor sd;
	struct	gate_descriptor gd;
};
#define	d_type	gd.gd_type

	/* system segments and gate types */
#define	SDT_SYSNULL	 0	/* system null */
#define	SDT_SYS286TSS	 1	/* system 286 TSS available */
#define	SDT_SYSLDT	 2	/* system local descriptor table */
#define	SDT_SYS286BSY	 3	/* system 286 TSS busy */
#define	SDT_SYS286CGT	 4	/* system 286 call gate */
#define	SDT_SYSTASKGT	 5	/* system task gate */
#define	SDT_SYS286IGT	 6	/* system 286 interrupt gate */
#define	SDT_SYS286TGT	 7	/* system 286 trap gate */
#define	SDT_SYSNULL2	 8	/* system null again */
#define	SDT_SYS386TSS	 9	/* system 386 TSS available */
#define	SDT_SYSNULL3	10	/* system null again */
#define	SDT_SYS386BSY	11	/* system 386 TSS busy */
#define	SDT_SYS386CGT	12	/* system 386 call gate */
#define	SDT_SYSNULL4	13	/* system null again */
#define	SDT_SYS386IGT	14	/* system 386 interrupt gate */
#define	SDT_SYS386TGT	15	/* system 386 trap gate */

	/* memory segment types */
#define	SDT_MEMRO	16	/* memory read only */
#define	SDT_MEMROA	17	/* memory read only accessed */
#define	SDT_MEMRW	18	/* memory read write */
#define	SDT_MEMRWA	19	/* memory read write accessed */
#define	SDT_MEMROD	20	/* memory read only expand dwn limit */
#define	SDT_MEMRODA	21	/* memory read only expand dwn limit accessed */
#define	SDT_MEMRWD	22	/* memory read write expand dwn limit */
#define	SDT_MEMRWDA	23	/* memory read write expand dwn limit acessed */
#define	SDT_MEME	24	/* memory execute only */
#define	SDT_MEMEA	25	/* memory execute only accessed */
#define	SDT_MEMER	26	/* memory execute read */
#define	SDT_MEMERA	27	/* memory execute read accessed */
#define	SDT_MEMEC	28	/* memory execute only conforming */
#define	SDT_MEMEAC	29	/* memory execute only accessed conforming */
#define	SDT_MEMERC	30	/* memory execute read conforming */
#define	SDT_MEMERAC	31	/* memory execute read accessed conforming */

/* is memory segment descriptor pointer ? */
#define ISMEMSDP(s)	((s->d_type) >= SDT_MEMRO && (s->d_type) <= SDT_MEMERAC)

/* is 286 gate descriptor pointer ? */
#define IS286GDP(s)	(((s->d_type) >= SDT_SYS286CGT \
				 && (s->d_type) < SDT_SYS286TGT))

/* is 386 gate descriptor pointer ? */
#define IS386GDP(s)	(((s->d_type) >= SDT_SYS386CGT \
				&& (s->d_type) < SDT_SYS386TGT))

/* is gate descriptor pointer ? */
#define ISGDP(s)	(IS286GDP(s) || IS386GDP(s))

/* is segment descriptor pointer ? */
#define ISSDP(s)	(ISMEMSDP(s) || !ISGDP(s))

/* is system segment descriptor pointer ? */
#define ISSYSSDP(s)	(!ISMEMSDP(s) && !ISGDP(s))

/*
 * Software definitions are in this convenient format,
 * which are translated into inconvenient segment descriptors
 * when needed to be used by the 386 hardware
 */

/* 作用：软件构造的段描述符（用于动态设置 GDT/LDT） */
struct	soft_segment_descriptor	{
	/* ssd_base：ssd：基址 */
	unsigned ssd_base ;		/* segment base address  */
	/* ssd_limit：ssd：界限/上限 */
	unsigned ssd_limit ;		/* segment extent */
	/* ssd_type：ssd：类型 */
	unsigned ssd_type:5 ;		/* segment type */
	/* ssd_dpl：ssd：描述符特权级 */
	unsigned ssd_dpl:2 ;		/* segment descriptor priority level */
	/* ssd_p：ssd：指针 */
	unsigned ssd_p:1 ;		/* segment descriptor present */
	/* ssd_xx：ssd：保留位 */
	unsigned ssd_xx:4 ;		/* unused */
	/* ssd_xx1：段/门描述符字段 ssd_xx1（类型 unsigned） */
	unsigned ssd_xx1:2 ;		/* unused */
	/* ssd_def32：ssd：32位默认操作数标志 */
	unsigned ssd_def32:1 ;		/* default 32 vs 16 bit size */
	/* ssd_gran：ssd：粒度标志 */
	unsigned ssd_gran:1 ;		/* limit granularity (byte/page units)*/
};

extern ssdtosd() ;	/* to decode a ssd */
extern sdtossd() ;	/* to encode a sd */

/*
 * region descriptors, used to load gdt/idt tables before segments yet exist
 */
/* 作用：段表区域描述符（GDTR/LDTR 使用的基址与界限） */
/*
 * Must be exactly 6 bytes: lgdt/lidt read limit:16 followed by base:32.
 * gcc 2.3.3 does not honour __attribute__((packed)) for this struct: it
 * pads before the 4-byte pointer, which puts the base at offset 4 and makes
 * the in-guest kernel #DF on its first `mov %ax,%ds'.  Three 16-bit members
 * give the hardware layout on every compiler, so the base is carried as two
 * halves and filled in at run time (see init386()).
 */
struct region_descriptor {
	/* rd_limit：rd：界限/上限 */
	unsigned short rd_limit;	/* segment extent */
	/* rd_base：rd：基址（低 16 位 + 高 16 位） */
	unsigned short rd_base_lo;	/* base address, low 16 bits */
	unsigned short rd_base_hi;	/* base address, high 16 bits */
};

/*
 * Segment Protection Exception code bits
 */

#define	SEGEX_EXT	0x01	/* recursive or externally induced */
#define	SEGEX_IDT	0x02	/* interrupt descriptor table */
#define	SEGEX_TI	0x04	/* local descriptor table */
				/* other bits are affected descriptor index */
#define SEGEX_IDX(s)	((s)>>3)&0x1fff)

#endif /* !_MACHINE_SEGMENTS_H_ */
