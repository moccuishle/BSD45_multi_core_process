/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * pmap_as.h - port-neutral user address-space (pmap) interface.
 *
 * sys/usermode.c used to *be* the i386 page directory / page table manager:
 * it held the PG_* bits, walked pm_pdir by hand and mapped page-table pages
 * through the per-CPU scratch windows.  That made the whole userland path
 * i386-only.  The layout knowledge now lives in arch/<port>/pmap_as.c and
 * generic code only sees the operations below and a translated PTE view.
 *
 * An address space is named by the physical address of its root structure
 * (i386: the page directory), which is exactly what CR3 wants on that port.
 * A port without hardware user page tables returns
 * pmap_as_supported() == 0 and fails every operation honestly - it does not
 * pretend to have an i386 layout.
 * 中文：pmap_as.h——与端口无关的用户地址空间接口。sys/usermode.c 原来就是
 * i386 的页目录/页表管理器（PG_* 位、手工遍历 pm_pdir、经每 CPU 暂存窗口映射
 * 页表页），用户态路径因此只能是 i386。现在布局知识在 arch/<port>/pmap_as.c，
 * 通用代码只看到下面的操作和翻译后的 PTE 视图。地址空间用根结构的物理地址
 * 命名（i386 即页目录，正好是 CR3 要的值）。没有硬件用户页表的端口返回
 * pmap_as_supported()==0 并如实失败，不假装 i386 布局。
 */
#ifndef _SYS_PMAP_AS_H_
#define _SYS_PMAP_AS_H_

#include <sys/types.h>

/* Root structure of one user address space (i386: page directory PA). */
typedef unsigned pmap_as_t;

/* User virtual addresses stop here; everything above is a kernel window. */
#define	PMAP_AS_USER_LIMIT	0xC0000000u

/*
 * A translated page-table entry.  `raw` is the port's native encoding and is
 * only for diagnostics; `pa` is the physical frame (for a compressed entry,
 * the compression slot number shifted by the page shift).
 * 翻译后的页表项。raw 是端口原生编码，仅供诊断；pa 是物理帧（压缩项时是
 * 压缩槽号左移页内偏移位数）。
 */
/* 作用：页表项的逻辑视图，便于架构无关代码检查权限与状态 */
struct pmap_pte {
	/* pa：系统接口定义字段 pa（类型 unsigned） */
	unsigned	pa;
	/* raw：系统接口定义字段 raw（类型 unsigned） */
	unsigned	raw;
	/* present：系统接口定义字段 present（类型 int） */
	int		present;	/* mapping exists and is usable */
	/* writable：系统接口定义字段 writable（类型 int） */
	int		writable;	/* hardware write permission */
	/* user：系统接口定义字段 user（类型 int） */
	int		user;		/* user-accessible */
	/* cow：系统接口定义字段 cow（类型 int） */
	int		cow;		/* software copy-on-write marker */
	/* zcomp：系统接口定义字段 zcomp（类型 int） */
	int		zcomp;		/* software compressed-page entry */
};

/* ---- address-space lifecycle ---- */
int	pmap_as_supported(void);
pmap_as_t pmap_as_create(void);
void	pmap_as_destroy(pmap_as_t as);

/* ---- mapping operations (all take the pmap lock internally) ---- */
int	pmap_as_map(pmap_as_t as, unsigned va, unsigned pa, int prot);
int	pmap_as_map_if_absent(pmap_as_t as, unsigned va, unsigned pa, int prot);
int	pmap_as_replace(pmap_as_t as, unsigned va, unsigned pa, int prot);
void	pmap_as_unmap(pmap_as_t as, unsigned va);
int	pmap_as_lookup(pmap_as_t as, unsigned va, struct pmap_pte *out);
int	pmap_as_next(pmap_as_t as, unsigned from, unsigned limit,
	    unsigned *va, struct pmap_pte *out);

/* ---- PTE state changes used by COW and compression ---- */
void	pmap_as_make_cow(pmap_as_t as, unsigned va);
void	pmap_as_make_writable(pmap_as_t as, unsigned va);
void	pmap_as_set_compressed(pmap_as_t as, unsigned va, unsigned slot);

/* ---- cloning ---- */
pmap_as_t pmap_as_copy(pmap_as_t src);
pmap_as_t pmap_as_copy_cow(pmap_as_t src, unsigned *sharedp);

/*
 * ---- lock ----
 * One global, recursive-on-owning-CPU lock around every user page-table
 * write.  Generic code takes it for compound sequences (fault handling,
 * teardown, reclaim); each mapping operation also takes it on its own.
 */
void	pmap_as_lock(void);
void	pmap_as_unlock(void);

/* ---- kernel scratch mappings of one physical page (per CPU) ---- */
void   *pmap_as_kmap(unsigned pa);
void   *pmap_as_kmap_alt(unsigned pa);

/* ---- kernel window mappings ---- */
/*
 * `va' is unsigned long because kernel windows live above 4 GiB on amd64
 * (KERNBASE 0xFFFFFFFF80000000); truncating to unsigned mapped the window
 * page at the low 2 GiB alias instead of inside the kernel half.
 * 中文：va 用 unsigned long：amd64 的内核窗口在 4GiB 以上，截断成 unsigned
 * 会把窗口页映射到低 2GiB 别名而不是内核高半区。
 */
void	pmap_as_kern_map(unsigned long va, unsigned size, unsigned pa0);
void	pmap_as_kern_clear(unsigned long va);
void	pmap_as_kern_set_uncached(unsigned long va, unsigned size);

/* ---- diagnostics ---- */
unsigned pmap_as_debug_pde(pmap_as_t as, unsigned idx, unsigned *presentp);
void	pmap_as_debug_dump(pmap_as_t as, unsigned pc, unsigned va,
	    unsigned usp);

#endif /* !_SYS_PMAP_AS_H_ */
