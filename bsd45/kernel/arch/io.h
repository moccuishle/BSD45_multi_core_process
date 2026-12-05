/*
 * arch/io.h - port dispatcher for the port I/O and CPU-control header.
 *
 * Generic kernel code used to say `#include "arch/i386/io.h"`, which pinned
 * the whole tree to i386 even in files that contain no x86 code at all.  It
 * now says `#include "arch/io.h"` and this shim selects the directory the
 * build was configured for (-DARCH_<name>, set by build_kernel.sh/.ps1).
 *
 * Keeping the selection in one place means adding a port touches one file
 * instead of every caller.  Files inside a port directory keep including
 * their own concrete path, so each port stays self-contained.
 *
 * 中文：通用内核原来写 `#include "arch/i386/io.h"`，把整棵树钉死在 i386 上，
 * 即使那些文件本身一行 x86 代码都没有。现在统一写 `#include "arch/io.h"`，
 * 由本文件按构建时的 -DARCH_<name> 选择目录。端口内部文件仍然包含自己的具体路径，
 * 保持各端口自洽。
 */
#ifndef _ARCH_PORT_IO_H_
#define _ARCH_PORT_IO_H_

#if defined(ARCH_i386)
#include "arch/i386/io.h"
#elif defined(ARCH_amd64)
#include "arch/amd64/io.h"
#elif defined(ARCH_arm)
#include "arch/arm/io.h"
#elif defined(ARCH_mips)
#include "arch/mips/io.h"
#elif defined(ARCH_riscv)
#include "arch/riscv/io.h"
#elif defined(ARCH_sparc)
#include "arch/sparc/io.h"
#elif defined(ARCH_tahoe)
#include "arch/tahoe/io.h"
#elif defined(ARCH_vax)
#include "arch/vax/io.h"
#else
#error "no ARCH_<name> defined: build with -DARCH_i386 or the matching port"
#endif

#endif /* _ARCH_PORT_IO_H_ */
