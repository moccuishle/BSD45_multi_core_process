/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * The first few FILEs are statically allocated; others are dynamically
 * allocated and linked in via this glue structure.
 */
struct glue {
	struct	glue *next;
	int	niobs;
	FILE	*iobs;
} __sglue;
