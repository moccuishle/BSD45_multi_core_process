/*
 * arch/atomic.h - port dispatcher for the atomic operations header.
 *
 * Same idea as arch/io.h: callers include this and the build's -DARCH_<name>
 * decides which port's definitions are used.  Each port keeps its own
 * include guard, so including both this shim and a concrete arch header is
 * harmless.
 *
 * 中文：与 arch/io.h 同一思路：调用方只包含本文件，由构建时的 -DARCH_<name>
 * 决定用哪个端口的定义。各端口有自己的 include guard，所以同时包含本 shim 和
 * 具体端口头文件也不会重复定义。
 */
#ifndef _ARCH_PORT_ATOMIC_H_
#define _ARCH_PORT_ATOMIC_H_

#if defined(ARCH_i386)
#include "arch/i386/atomic.h"
#elif defined(ARCH_amd64)
#include "arch/amd64/atomic.h"
#elif defined(ARCH_arm)
#include "arch/arm/atomic.h"
#elif defined(ARCH_mips)
#include "arch/mips/atomic.h"
#elif defined(ARCH_riscv)
#include "arch/riscv/atomic.h"
#elif defined(ARCH_sparc)
#include "arch/sparc/atomic.h"
#elif defined(ARCH_tahoe)
#include "arch/tahoe/atomic.h"
#elif defined(ARCH_vax)
#include "arch/vax/atomic.h"
#else
#error "no ARCH_<name> defined: build with -DARCH_i386 or the matching port"
#endif

#endif /* _ARCH_PORT_ATOMIC_H_ */
