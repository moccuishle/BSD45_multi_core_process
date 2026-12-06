/*
 * com.h - number of ISA serial ports (COM1..COM4) configured for ARCH=mips.
 *
 * S506: this used to be written into build/gen by the build scripts.  It is a
 * real per-arch header now; 0 keeps the current "no ISA drivers attached"
 * configuration.
 */
#ifndef _ARCH_MIPS_COM_H_
#define _ARCH_MIPS_COM_H_

#define NCOM 0

#endif /* !_ARCH_MIPS_COM_H_ */