/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * pmap_as.c - ARM port of the user address-space interface.
 *
 * The ARMv7-A short-descriptor page tables are not implemented yet (P3 step
 * 3 writes the real machine/pmap.h, frame.h, ...).  Until then this port
 * answers "no user page tables" instead of pretending to have an i386
 * layout: pmap_as_supported() is 0 and every operation fails honestly.
 * 中文：ARM 用户地址空间接口。ARMv7-A 短描述符页表尚未实现（P3 第 3 步写真正
 * 的 machine/pmap.h、frame.h 等）。在此之前本端口如实回答"没有用户页表"，
 * 不假装 i386 布局：pmap_as_supported() 为 0，所有操作如实失败。
 */
#include <sys/param.h>
#include <sys/systm.h>
#include <sys/types.h>

#include <sys/pmap_as.h>

int
pmap_as_supported(void)
{

	return (0);
}

pmap_as_t
pmap_as_create(void)
{

	return (0);
}

void
pmap_as_destroy(pmap_as_t as)
{

	(void)as;
}

int
pmap_as_map(pmap_as_t as, unsigned va, unsigned pa, int prot)
{

	(void)as; (void)va; (void)pa; (void)prot;
	return (-1);
}

int
pmap_as_map_if_absent(pmap_as_t as, unsigned va, unsigned pa, int prot)
{

	(void)as; (void)va; (void)pa; (void)prot;
	return (0);
}

int
pmap_as_replace(pmap_as_t as, unsigned va, unsigned pa, int prot)
{

	(void)as; (void)va; (void)pa; (void)prot;
	return (-1);
}

void
pmap_as_unmap(pmap_as_t as, unsigned va)
{

	(void)as; (void)va;
}

int
pmap_as_lookup(pmap_as_t as, unsigned va, struct pmap_pte *out)
{

	(void)as; (void)va;
	if (out != 0)
		out->pa = out->raw = 0;
	if (out != 0)
		out->present = out->writable = out->user = 0;
	if (out != 0)
		out->cow = out->zcomp = 0;
	return (0);
}

int
pmap_as_next(pmap_as_t as, unsigned from, unsigned limit, unsigned *va,
    struct pmap_pte *out)
{

	(void)as; (void)from; (void)limit; (void)va; (void)out;
	return (0);
}

void
pmap_as_make_cow(pmap_as_t as, unsigned va)
{

	(void)as; (void)va;
}

void
pmap_as_make_writable(pmap_as_t as, unsigned va)
{

	(void)as; (void)va;
}

void
pmap_as_set_compressed(pmap_as_t as, unsigned va, unsigned slot)
{

	(void)as; (void)va; (void)slot;
}

pmap_as_t
pmap_as_copy(pmap_as_t src)
{

	(void)src;
	return (0);
}

pmap_as_t
pmap_as_copy_cow(pmap_as_t src, unsigned *sharedp)
{

	(void)src;
	if (sharedp != 0)
		*sharedp = 0;
	return (0);
}

void
pmap_as_lock(void)
{
}

void
pmap_as_unlock(void)
{
}

void *
pmap_as_kmap(unsigned pa)
{

	(void)pa;
	return (0);
}

void *
pmap_as_kmap_alt(unsigned pa)
{

	(void)pa;
	return (0);
}

void
pmap_as_kern_map(unsigned long va, unsigned size, unsigned pa0)
{

	(void)va; (void)size; (void)pa0;
}

void
pmap_as_kern_clear(unsigned long va)
{

	(void)va;
}

unsigned
pmap_as_debug_pde(pmap_as_t as, unsigned idx, unsigned *presentp)
{

	(void)as; (void)idx;
	if (presentp != 0)
		*presentp = 0;
	return (0);
}

void
pmap_as_debug_dump(pmap_as_t as, unsigned eip, unsigned va, unsigned usp)
{

	(void)as; (void)eip; (void)va; (void)usp;
}
