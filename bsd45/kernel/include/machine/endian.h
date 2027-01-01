/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * machine/endian.h - byte order of the target.
 *
 * This was generated per ARCH by the build scripts.  It is a real header now
 * (S506); the compiler already knows the target byte order, so no per-port
 * copy is needed.
 */
#ifndef _MACHINE_ENDIAN_H_
#define _MACHINE_ENDIAN_H_

#define	_LITTLE_ENDIAN	1234
#define	_BIG_ENDIAN	4321
#define	_PDP_ENDIAN	3412

#if defined(__BYTE_ORDER__) && defined(__ORDER_BIG_ENDIAN__) && \
    __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
#define	_BYTE_ORDER	_BIG_ENDIAN
#else
#define	_BYTE_ORDER	_LITTLE_ENDIAN
#endif

#define	LITTLE_ENDIAN	_LITTLE_ENDIAN
#define	BIG_ENDIAN	_BIG_ENDIAN
#define	PDP_ENDIAN	_PDP_ENDIAN
#define	BYTE_ORDER	_BYTE_ORDER

/*
 * Byte-order conversion helpers used by the 4.4BSD network stack.  They were
 * missing from this minimal header, so a kernel build treated ntohs()/htonl()
 * and HTONS()/NTOHL() as implicit function calls and left undefined symbols
 * at link time.  Provide the usual C implementations plus the in-place
 * macros the Lite2 network sources expect.
 */
static __inline unsigned short
__bsd45_swap16(unsigned short x)
{
	return ((unsigned short)((x << 8) | (x >> 8)));
}

static __inline unsigned long
__bsd45_swap32(unsigned long x)
{
	return ((unsigned long)(((x & 0xffUL) << 24) |
	    ((x & 0xff00UL) << 8) | ((x & 0xff0000UL) >> 8) |
	    ((x & 0xff000000UL) >> 24)));
}

#define	ntohs(x)	__bsd45_swap16((unsigned short)(x))
#define	htons(x)	__bsd45_swap16((unsigned short)(x))
#define	ntohl(x)	__bsd45_swap32((unsigned long)(x))
#define	htonl(x)	__bsd45_swap32((unsigned long)(x))

#define	NTOHS(x)	((x) = (u_short)ntohs((u_short)(x)))
#define	HTONS(x)	((x) = (u_short)htons((u_short)(x)))
#define	NTOHL(x)	((x) = (u_long)ntohl((u_long)(x)))
#define	HTONL(x)	((x) = (u_long)htonl((u_long)(x)))

#endif /* !_MACHINE_ENDIAN_H_ */
