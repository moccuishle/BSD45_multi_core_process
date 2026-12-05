/*
 * arch/cons.h - port dispatcher for the console driver header.
 *
 * pccon.c is the PC console driver and used to include
 * <i386/i386/cons.h> directly.  That path only exists on i386, so the include
 * now goes through this shim; every other port carries its own copy of the
 * header next to its cons.c.
 *
 * 中文：pccon.c 是 PC 控制台驱动，原来直接包含 <i386/i386/cons.h>，而那个路径
 * 只在 i386 下存在。现在统一走本 shim；其它端口在自己的 cons.c 旁边各带一份头文件。
 */
#ifndef _ARCH_PORT_CONS_H_
#define _ARCH_PORT_CONS_H_

#if defined(ARCH_i386)
#include "arch/i386/i386/cons.h"
#elif defined(ARCH_amd64)
#include "arch/amd64/cons.h"
#elif defined(ARCH_arm)
#include "arch/arm/cons.h"
#elif defined(ARCH_mips)
#include "arch/mips/cons.h"
#elif defined(ARCH_riscv)
#include "arch/riscv/cons.h"
#elif defined(ARCH_sparc)
#include "arch/sparc/cons.h"
#elif defined(ARCH_tahoe)
#include "arch/tahoe/cons.h"
#elif defined(ARCH_vax)
#include "arch/vax/cons.h"
#else
#error "no ARCH_<name> defined: build with -DARCH_i386 or the matching port"
#endif

#endif /* _ARCH_PORT_CONS_H_ */
