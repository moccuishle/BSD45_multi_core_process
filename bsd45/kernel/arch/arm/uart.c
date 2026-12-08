/*
 * uart.c - ARM console I/O: the generic COM1 port window over PL011.
 *
 * The portable console and serial drivers talk to an 16550 at 0x3f8..0x3ff,
 * but QEMU virt only has an ARM PL011 at 0x09000000 (identity-mapped by
 * locore.s).  S528 emulates the handful of 16550 registers those drivers
 * touch, so the shared console path produces output unchanged on ARM.
 * Accesses outside the COM1 window are treated as memory-mapped registers.
 *
 * 中文：通用控制台与串口驱动只认 0x3f8..0x3ff 的 16550，而 QEMU virt 只有
 * 0x09000000 的 PL011（由 locore.s 恒等映射）。本文件只模拟这些驱动真正用
 * 到的那几个 16550 寄存器，使通用控制台在 ARM 上原样出字；COM1 窗口以外的
 * 访问按内存映射寄存器处理。
 */
#include <sys/param.h>
#include <sys/types.h>

#include "arch/arm/io.h"

#define PL011_BASE	0x09000000u
#define PL011_DR	(*(volatile unsigned *)(PL011_BASE + 0x00))
#define PL011_FR	(*(volatile unsigned *)(PL011_BASE + 0x18))

#define COM1_BASE	0x3f8
#define COM1_RBR	0x3f8		/* receive buffer / transmit holding */
#define COM1_LSR	0x3fd		/* line status */
#define COM1_SCR	0x3ff		/* scratch */
#define COM1_END	0x3ff

/*
 * The x86 port space (below 64K) does not exist on ARM: probing drivers such
 * as ata or the keyboard controller must see "no device" (0xff), not perform
 * a memory access to an unmapped address.  Anything at or above 64K is a
 * memory-mapped register and is accessed directly.
 * 中文：ARM 没有 x86 端口空间。ata、键盘控制器等探测必须看到"无设备"（0xff），
 * 不能去访问未映射的低地址；64K 及以上按内存映射寄存器直接访问。
 */
#define PORT_SPACE_LIMIT	0x10000

/* LSR bits */
#define LSR_DR		0x01		/* data ready */
#define LSR_THRE	0x20		/* transmit holding empty */
#define LSR_TEMT	0x40		/* transmitter empty */

/* PL011 FR bits */
#define FR_RXFE		0x10		/* receive FIFO empty */
#define FR_TXFF		0x20		/* transmit FIFO full */

static unsigned char com1_scratch;

static int
com1_port(int port)
{
	return port >= COM1_BASE && port <= COM1_END;
}

unsigned char
hal_inb(int port)
{
	if (com1_port(port)) {
		unsigned fr, lsr;

		switch (port) {
		case COM1_RBR:
			/* 16550 ignores reads when the FIFO is empty */
			if ((PL011_FR & FR_RXFE) != 0)
				return 0;
			return (unsigned char)PL011_DR;
		case COM1_LSR:
			fr = PL011_FR;
			lsr = 0;
			if ((fr & FR_TXFF) == 0)
				lsr |= LSR_THRE | LSR_TEMT;
			if ((fr & FR_RXFE) == 0)
				lsr |= LSR_DR;
			return (unsigned char)lsr;
		case COM1_SCR:
			return com1_scratch;
		default:
			return 0;
		}
	}
	if (port < PORT_SPACE_LIMIT)
		return 0xff;		/* no such x86 port: report "absent" */
	return *(volatile unsigned char *)port;
}

void
hal_outb(int port, int value)
{
	if (com1_port(port)) {
		switch (port) {
		case COM1_RBR:
			PL011_DR = (unsigned)value;
			break;
		case COM1_SCR:
			com1_scratch = (unsigned char)value;
			break;
		default:
			/* divider, IER/FCR/MCR/LCR: PL011 is fixed at 115200 8N1 */
			break;
		}
		return;
	}
	if (port < PORT_SPACE_LIMIT)
		return;			/* no such x86 port: ignore the write */
	*(volatile unsigned char *)port = (unsigned char)value;
}

void
hal_outw(int port, unsigned value)
{
	if (com1_port(port)) {
		hal_outb(port, (int)(value & 0xff));
		return;
	}
	if (port < PORT_SPACE_LIMIT)
		return;
	*(volatile unsigned short *)port = (unsigned short)value;
}
