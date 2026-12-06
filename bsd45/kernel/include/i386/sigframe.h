/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 *
 * sigframe.h - the signal frame handed to a user handler, i386 definition.
 *
 * S491: this struct and the sigreturn trampoline bytes used to be written
 * inside the generic sys/usermode.c.  Both are pure i386:
 *
 *  - the struct mirrors the register set the kernel saves for the handler and
 *    the words `sigreturn` reads back to restore it, so its layout is fixed by
 *    that port's push/iret order, not by anything generic;
 *  - the trampoline is eight bytes of instruction encodings
 *    (movl $103,%eax ; int $0x80 ; hlt).  Opcode bytes are the least portable
 *    thing that can appear in a C file, so they live here.
 *
 * A port supplies its own file: a different struct layout, and its own
 * "call syscall 103 and return" sequence (on a port without `int 0x80` that is
 * whatever trap instruction it has).
 */
#ifndef _MACHINE_SIGFRAME_H_
#define _MACHINE_SIGFRAME_H_

struct sigframe {
	unsigned	magic;
	unsigned	sig;
	unsigned	mask;
	unsigned	eax, ebx, ecx, edx, esi, edi, ebp;
	unsigned	ds, es;
	unsigned	eip, cs, eflags, uesp, ss;
};

#define	SIGFRAME_MAGIC	0x53494746	/* "SIGF" - deliberately port-independent */
#define	SIGFRAME_SIZE	(sizeof(struct sigframe))

/*
 * The trampoline the handler returns into: sigreturn is syscall 103 on this
 * port, reached with `int $0x80`; `hlt` only runs if sigreturn ever returns.
 */
#define	SIGTRAMP_LEN	8
#define	SIGTRAMP_BYTES	{ 0xb8, 0x67, 0x00, 0x00, 0x00,	/* movl $103,%eax */ \
			  0xcd, 0x80,			/* int $0x80      */ \
			  0xf4 }			/* hlt            */

#endif /* !_MACHINE_SIGFRAME_H_ */
