/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * kva.h - the kernel virtual address windows, i386 map (reference port).
 *
 * S488: these numbers used to be #define'd separately inside six files
 * (sys/usermode.c, fs/tmpfs.c, fs/vfs_bio.c, vm/pagecache.c, vm/zcomp.c,
 * thread/kthread.h).  Nothing owned the whole map, so nobody could see that
 * two subsystems had picked the same address.  They did: the per-CPU scratch
 * group starts at 0xFE300000 and the zcomp page pool was mapped there too.
 *
 * Rules for this file:
 *  - it is a *virtual* address map; physical addresses never appear here.
 *  - every window is a run of page-aligned VAs carved out of the kernel's
 *    12 MB identity region (KERNBASE..KERNBASE+12 MB, i.e. 0xFE000000..
 *    0xFEC00000) unless noted otherwise;
 *  - a new window goes in this table first, with its size and its owner, and
 *    the gap is checked against every other row - not against a comment in
 *    one file;
 *  - a port that maps the kernel differently replaces this whole file.
 *
 * Current map.  Only the windows whose extent is fixed in code carry a size;
 * the others are sized by a runtime count (NAIO, NPCACHE, URING entries,
 * tmpfs nodes) and grow *upward* from their base, so a window is really
 * "base .. next base":
 *
 *   0xFC000000  KSTACK_VA / KVA_KSTACK        16 MB, 1024 x 16 KB
 *   0xFE300000  KVA_SCRATCH_BASE              384 KB, 16 CPUs x 6 pages
 *   0xFE370000  KVA_ZCOMP                     64 pages (128 slots / 2) = 256 KB
 *   0xFB400000  KVA_CD_IMAGE                  12 MB (S576: moved here from
 *                                             0xFE400000, was 4 MB)
 *   0xFE500000  KVA_AIO                       NAIO pages
 *   0xFE600000  KVA_TMPFS                     16 pages per tmpfs node
 *   0xFE700000  KVA_URING                     one page per uring slot
 *   0xFE800000  KVA_BUF                       64 x 4 KB
 *   0xFE900000  KVA_PCACHE                    NPCACHE pages
 *   0xFEA00000  LAPIC_VA                      arch/i386/smp.c
 *   0xFEB00000  AP_TRAMP_WIN                  arch/i386/smp.c
 *   0xFEC00000  KVA_PAGE_REF                  2 MB ("2 B/page -> 4 GB")
 *   0xFEF00000  KTHREAD_TABLE_VA              TCB pool
 *   0xFB000000  KVA_PROC_TABLE                ~2.75 MB (1024 x sizeof process)
 *   0xFD000000  KVA_FD_SLOT                   512 KB (NPROC x 8 x 64 B)
 *   0xFD420000  KVA_FD_TABLE                  3.25 MB (NPROC x NFD x sizeof kfd, NFD=64)
 *
 * 0xFEC00000 is also the IOAPIC MMIO base on real x86.  They do not collide
 * here because one is a kernel VA and the other a physical address mapped by
 * arch/i386/ioapic.c - but a port that identity-maps the IOAPIC at that
 * address must move KVA_PAGE_REF first.
 */
#ifndef _MACHINE_KVA_H_
#define _MACHINE_KVA_H_

/* per-CPU scratch: 6 pages per CPU, 16 CPUs = 96 pages = 384 KB */
#define	KVA_SCRATCH_BASE	0xFE400000u /* kdb port: moved into old CD window (free after S576) */
#define	KVA_SCRATCH2_BASE	0xFE403000u	/* pages 3/4/5 of the same group */

/*
 * zcomp pool.  S488: this was 0xFE300000, the same address as the scratch
 * group; zcomp_init() is called from glue.c, so both were live and the later
 * pmap_map() silently repointed the VA.  Moved into the gap between the
 * scratch group (ends 0xFE360000) and the CD window (0xFE400000).
 * Not verified: nothing was rebuilt after the move.
 */
#define	KVA_ZCOMP		0xFE470000u

/*
 * VGA text pages: the identity map above KERNBASE covers them, so the kernel
 * VA is simply KERNBASE + physical.  S494: these two constants were written
 * directly in driver/pc/pccon.c; the map belongs in one place even when the
 * only user is a PC driver.
 */
#define	KVA_VGA_TEXT_COLOR	0xFE0B8000u	/* KERNBASE + 0xB8000 */
#define	KVA_VGA_TEXT_MONO	0xFE0B0000u	/* KERNBASE + 0xB0000 */

/*
 * S576: the CD image window used to be 0xFE400000..0xFE500000 (4 MB, one
 * PDE 0x3f9).  A 4 MB cap rejected any larger image with ENOMEM in
 * cd_map() - cee_wks (SSCLI CLR host) is 9.4 MB, so /mnt/tmp/cee_wks died
 * with sh's "not enough memory" before its first instruction ran.  (The
 * vmparam.h MAXTSIZ value was suspected first, but nothing in the exec
 * path reads it.)  The window now sits in the free gap between the
 * process table (0xFB000000, ends 0xFB1CA000) and the kstack pool
 * (0xFC000000): 12 MB at a 4 MB aligned base, PDEs 0x3ed..0x3ef, all
 * inside the 0x3ec..0x3fd range pmap_as_create() copies into every user
 * directory.
 *
 * The three PDEs must exist in kernel_pmap->pm_pdir before the first user
 * page directory is created: pmap_as_create() snapshots the PDE slots, and
 * syscalls/exec keep running on the caller's CR3 (no kernel CR3 switch).
 * cd_map() therefore pre-opens the two upper PDEs (slots 1 and 2) at its
 * first call, which is always the boot exec of /sbin/init, before
 * build_image()/user_pd_create().  pmap_as_kern_map() only allocates a PT
 * when the PDE is empty, so later growth of cd_mapped() fills PTEs in the
 * same, already shared, page tables.
 * 中文：S576：CD 映像窗口原在 0xFE400000..0xFE500000（4MB，单个 PDE 0x3f9）。
 * cd_map() 的 4MB 上限会让更大的映像直接 ENOMEM——cee_wks（SSCLI CLR 宿主）
 * 有 9.4MB，在第一条指令之前就被 sh 报 "not enough memory"。（先怀疑的
 * vmparam.h MAXTSIZ 在 exec 路径里根本没被读取。）窗口现移到进程表
 * (0xFB000000，止于 0xFB1CA000) 与内核栈池 (0xFC000000) 之间的空档：
 * 4MB 对齐基址、12MB，PDE 为 0x3ed..0x3ef，全部落在 pmap_as_create()
 * 会拷进每个用户页目录的 0x3ec..0x3fd 范围内。
 * 这三个 PDE 必须在第一个用户页目录创建之前就存在于 kernel_pmap->pm_pdir：
 * pmap_as_create() 只是快照 PDE 槽，而系统调用/exec 一直在调用者 CR3 下运行
 * （不切内核 CR3）。因此 cd_map() 在第一次调用时（必然是启动时 exec
 * /sbin/init，早于 build_image()/user_pd_create()）就预先开好上面两个 PDE
 * （槽 1、2）；pmap_as_kern_map() 只在 PDE 为空时才分配新页表，所以之后
 * cd_mapped() 的增长只是往同一批已共享的页表里填 PTE。
 */
#define	KVA_CD_IMAGE		0xFB400000u	/* S576: 12 MB window, 4 MB aligned */
#define	KVA_CD_IMAGE_SIZE	(12u * 1024 * 1024)
#define	KVA_AIO			0xFE500000u
#define	KVA_TMPFS		0xFE600000u
#define	KVA_URING		0xFE700000u
#define	KVA_BUF			0xFE800000u
#define	KVA_PCACHE		0xFE900000u
#define	KVA_PAGE_REF		0xFEC00000u	/* 2 MB: 2 B/page covers 4 GB */
#define	KVA_KSTACK		0xFC000000u	/* 16 MB below the image */
#define	KVA_KTHREAD_TABLE	0xFEF00000u
#define	KVA_PROC_TABLE		0xFB000000u	/* S524: 1024 process slots */
#define	KVA_FD_SLOT		0xFD000000u	/* S524: per-slot fd shard locks */
/*
 * S574: the eight pipe slots (NPIPE x sizeof(struct pipe) = 8 x 4136 B =
 * 33 KB) used to live in .bss.  That is small, but the image already ended
 * at 0xFE1FA000 with only a few pages to spare before the device window
 * (1 MB, based at atdevbase which tracks the image end) would reach the
 * scratch group at 0xFE300000 - adding one struct and one function crossed
 * it and the S462 boot guard panicked.  The pipe table now lives in the free
 * gap between the fd shard locks (0xFD000000, 512 KB) and the TCB pool
 * (0xFEF00000), so pipes[] costs the image nothing and the next change to
 * the pipe code cannot move atdevbase at all.
 * 中文：S574：8 个管道槽（NPIPE x sizeof(struct pipe) = 8 x 4136B = 33KB）
 * 原来在 .bss。镜像末尾已在 0xFE1FA000，距设备窗口（1MB，基址随镜像末尾走）
 * 压到 0xFE300000 的 scratch 只剩几页余量——本轮只加了一个结构体字段和一个
 * 函数就越界，S462 启动护栏当场 panic。现在管道表落在 fd 槽锁与 TCB 池之间
 * 的空档，镜像不再为它付账，以后改管道代码也不会再抬 atdevbase。
 */
#define	KVA_PIPE_TABLE		0xFD100000u	/* S574: NPIPE pipe slots */
/* S576: JLFS cylinder-group bitmap (<= JLFS_CGMAX = 512 KB, covers 2 GiB
 * images).  It used to come from malloc(), but the kernel heap in stubs.c is
 * a 256 KiB .bss arena, so a 1.5 GiB image (cgsize 395,776 bytes) failed to
 * mount with "jlfs: cannot allocate 395776-byte cg block".  The image cannot
 * grow its .bss either (atdevbase/scratch guard), so the bitmap gets its own
 * 4 MB-aligned window in the free gap 0xFD420000..0xFEF00000 and is mapped by
 * kern_table_alloc() at mount time, like the pipe/proc/kthread tables. */
#define	KVA_JLFS_CG		0xFD800000u	/* S576: JLFS cg bitmap window */
#ifndef KVA_NET
#define	KVA_NET			0xFA800000u	/* 4 MB network arena (PDE 0x3ea) */
#endif
/* S590: e1000 MMIO window (128 KB BAR0), free PDE 0x3eb after KVA_NET. */
#ifndef KVA_E1000_MMIO
#define	KVA_E1000_MMIO		0xFAC00000u
#endif

/*
 * S574 item 9: per-page free bitmap.  One bit per tracked physical page,
 * 1 = on the free list.  128 MB / 4 KiB = 32768 pages -> 4 KiB; a 4 GB
 * guest needs 128 KiB (32 pages), so the window sits in the same free gap
 * between the pipe table (0xFD100000, 33 KB) and the next fixed window.
 *
 * Gap check against every row above (i386 map):
 *   KSTACK      0xFC000000 + 16 MB  -> ends 0xFD000000
 *   FD_SLOT     0xFD000000 + 512 KB -> ends 0xFD080000
 *   PIPE_TABLE  0xFD100000 + 33 KB   -> ends ~0xFD109000
 *   FREE_BITMAP 0xFD400000 + 128 KB -> ends 0xFD420000
 *   PAGE_REF   0xFEC00000 + 2 MB    -> ends 0xFEE00000
 *   KTHREAD    0xFEF00000
 * The range 0xFD420000..0xFEF00000 carries no other window; 128 KiB fits.
 *
 * Alignment note: pmap_as_kern_map() only opens a fresh page-directory
 * entry at a 4 MB boundary; a non-aligned base reuses the PDE of an earlier
 * window, and that PDE may not exist yet when this table is mapped early in
 * main().  The bitmap base is therefore 4 MB aligned (0xFD400000) so it
 * opens its own PDE, exactly like FD_SLOT and PAGE_REF.
 * It does not touch the kheap/uheap/mmap split: those are heap/mmap budget
 * pools sized by mem_plan.c, not fixed kernel table VAs.  The bitmap, like
 * the COW refcount table and the pipe table above, takes its backing pages
 * from the bump pool and is mapped here by kern_table_alloc().
 * 中文：S574 第 9 项：每页 1 bit 的空闲位图。1 表示该页在空闲链表上。
 * 128MB/4KiB=32768 页 -> 4KiB；4GB guest 需 128KiB（32 页）。逐行核对上方
 * i386 窗口：KSTACK 止于 0xFD000000，FD_SLOT 止于 0xFD080000，管道表止于
 * ~0xFD109000，位图 0xFD400000+128KiB 止于 0xFD420000，其后直到 PAGE_REF
 * (0xFEC00000) / TCB 池 (0xFEF00000) 再无别的窗口。对齐说明：
 * pmap_as_kern_map() 只在 4MB 边界新建 PDE；非对齐基址会复用早先窗口的 PDE，
 * 而该 PDE 在 main() 早期建表时可能尚未存在。故位图基址按 4MB 对齐
 * (0xFD400000)，自建 PDE，与 FD_SLOT、PAGE_REF 一致。kheap/uheap/mmap 是
 * mem_plan.c 的堆/mmap 预算池，不是固定内核表 VA；位图从 bump 池取物理页、
 * 由 kern_table_alloc() 映射到此固定 VA。
 */
#define	KVA_FREE_BITMAP	0xFD400000u	/* S574 item 9: 1 bit/page, up to 128 KiB, 4 MB aligned */
/*
 * S577: per-process fd table moved out of struct process (pointer uk_fds)
 * so NFD can be 64 (PAL holds ~13 fds during CLR startup; NFD=16 gave only
 * 13 usable slots and open(hello.exe) failed with EMFILE).  NPROC x NFD x
 * sizeof(struct kfd) = 1024 x 64 x 52 = 3,407,872 B = 0x340000, mapped at
 * 0x420000..0x760000 inside the 4 MB PDE opened by KVA_FREE_BITMAP: right
 * after the bitmap (0xFD400000..0xFD420000) and before KVA_JLFS_CG
 * (0xFD800000).  page_free_bitmap_init() runs at glue.c:744, before
 * proc_table_init() at 907, so that PDE is already shared into the page
 * directories when the fd table is mapped.
 * 中文：S577 每进程 fd 表移出 struct process（uk_fds 改为指针），NFD 可增至
 * 64（CLR 启动时 PAL 占约 13 个 fd，NFD=16 只有 13 个可用槽，open(hello.exe)
 * 报 EMFILE）。表大小 1024x64x52=0x340000，映射在 KVA_FREE_BITMAP 已开的
 * 4MB 页表内 0x420000..0x760000：紧接空闲位图（0xFD400000..0xFD420000）、
 * 止于 KVA_JLFS_CG（0xFD800000）。page_free_bitmap_init 在 glue.c:744 先于
 * proc_table_init 的 907 运行，映射 fd 表时该 PDE 已被共享进用户页目录。
 */
#define	KVA_FD_TABLE	0xFD420000u

#endif /* !_MACHINE_KVA_H_ */
