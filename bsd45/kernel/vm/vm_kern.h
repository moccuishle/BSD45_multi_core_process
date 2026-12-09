/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/* Kernel memory management definitions. */

vm_map_t	buffer_map;
vm_map_t	exec_map;
vm_map_t	kernel_map;
vm_map_t	kmem_map;
vm_map_t	mb_map;
vm_map_t	phys_map;


/* ================= split from kernel/sys/usermode.c (S534) ================= */
void * kern_table_alloc(unsigned long va, unsigned size);
unsigned char * cd_map(unsigned size);
