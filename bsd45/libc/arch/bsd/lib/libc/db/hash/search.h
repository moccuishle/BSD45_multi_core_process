/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/* Backward compatibility to hsearch interface. */
typedef struct entry {
	char *key;
	char *data;
} ENTRY;

typedef enum {
	FIND, ENTER
} ACTION;

int	 hcreate __P((unsigned int));
void	 hdestroy __P((void));
ENTRY	*hsearch __P((ENTRY, ACTION));
