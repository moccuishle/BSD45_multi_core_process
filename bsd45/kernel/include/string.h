/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * string.h - minimal freestanding C string API for the kernel.
 *
 * This header used to be written into build/inc by build_kernel.sh.  It is a
 * real source-tree header now (S506): no build step creates it.
 */
#ifndef _STRING_H_
#define _STRING_H_

#include <sys/types.h>

unsigned int	strlen(const char *);
int		strcmp(const char *, const char *);
int		strncmp(const char *, const char *, unsigned int);
int		bcmp(const void *, const void *, unsigned int);
void		bcopy(const void *, void *, unsigned int);
void		bzero(void *, unsigned int);
void *		memcpy(void *, const void *, unsigned int);
void *		memmove(void *, const void *, unsigned int);
void *		memset(void *, int, unsigned int);

#endif /* !_STRING_H_ */
