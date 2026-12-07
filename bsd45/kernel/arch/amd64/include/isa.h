/*
 * isa.h - number of ISA bus devices configured for ARCH=i386.
 *
 * S506: this used to be written into build/gen by the build scripts.  It is a
 * real per-arch header now; 0 keeps the current "no ISA drivers attached"
 * configuration.
 */
#ifndef _ARCH_I386_ISA_H_
#define _ARCH_I386_ISA_H_

#define NISA 0

#endif /* !_ARCH_I386_ISA_H_ */