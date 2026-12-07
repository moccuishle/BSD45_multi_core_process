/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * phy_page.h - physical page allocator exported to the pmap layer.
 *
 * The allocator lives in sys/usermode.c (the bump allocator and its free
 * list), but arch/<port>/pmap_as.c needs it to build page tables and to
 * clone address spaces.  pmap -> phy_page_alloc is the normal direction of
 * this dependency: the pmap layer consumes physical pages, it does not own
 * the machine's memory.  The names are intentionally *not* vm_page_*: the
 * legacy 4.5BSD vm_page_alloc(vm_object_t, off) still exists in vm/vm_page.c
 * and the two must never collide at link time.
 * 中文：物理页分配器导出给 pmap 层。分配器仍在 sys/usermode.c（bump 分配器
 * 与空闲链表），而 arch/<port>/pmap_as.c 建页表、克隆地址空间时需要它。
 * pmap -> phy_page_alloc 是正常依赖方向：pmap 消费物理页，不拥有内存。
 * 名字刻意不用 vm_page_*：4.5BSD 的 vm_page_alloc(vm_object_t, off) 还在
 * vm/vm_page.c 里，两者绝不能在链接期撞名。
 */
#ifndef _SYS_PHY_PAGE_H_
#define _SYS_PHY_PAGE_H_

#include <sys/types.h>

unsigned	phy_page_alloc(void);
void		phy_page_free(unsigned pa);
void		phy_page_put(unsigned pa);
void		phy_page_ref_inc(unsigned pa);
unsigned	phy_page_ref_get(unsigned pa);

#endif /* !_SYS_PHY_PAGE_H_ */
