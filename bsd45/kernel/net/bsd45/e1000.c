/*
 * e1000.c - minimal polling Intel 82540EM (VMware e1000) driver for BSD45.
 *
 * The driver is intentionally polled: net_sched.c calls net_driver_poll()
 * from the network kernel thread every tick (100 Hz), which drains the RX
 * descriptor ring and feeds frames into ether_input().  Transmit is
 * synchronous inside if_start(): the mbuf chain is copied into a DMA buffer,
 * one legacy TX descriptor is posted and the driver waits for DD with a
 * bounded spin.  No PCI interrupts are used.
 *
 * All hardware state is serialized by net_lock (the only callers are socket
 * syscalls and the net thread).  DMA rings and buffers are carved from the
 * KVA_NET arena and translated with hal_pmap_pte_frame(); each 2 KB buffer
 * is 2 KB aligned so it never crosses a physical page boundary.
 */
#include <sys/param.h>
#include <sys/systm.h>
#include <sys/types.h>
#include <sys/malloc.h>
#include <sys/socket.h>
#include <sys/socketvar.h>
#include <sys/sockio.h>
#include <sys/errno.h>
#include <sys/pmap_as.h>
#include <sys/platform.h>
#include <sys/mbuf.h>

#include <net/if.h>
#include <net/route.h>
#include <netinet/in.h>
#include <netinet/in_var.h>
#include <netinet/if_ether.h>

#include <machine/kva.h>

#include "arch/io.h"
#include "net_compat.h"

extern unsigned clock_get_ticks(void);
extern int in_control(struct socket *, u_long, caddr_t, struct ifnet *);
extern int ether_output(struct ifnet *, struct mbuf *, struct sockaddr *,
	    struct rtentry *);
extern void ether_ifattach(struct ifnet *);
extern void if_attach(struct ifnet *);
extern struct mbuf *m_devget(char *, int, int, struct ifnet *, void (*)());
extern void m_copydata(struct mbuf *, int, int, caddr_t);

#define	E1000_VENDOR		0x8086
#define	E1000_DEV_82540EM	0x100e
#define	E1000_DEV_82540EP	0x100f
#define	E1000_DEV_82544GC	0x1008

/* Register offsets (82540EM legacy descriptor layout). */
#define	E1000_CTRL		0x0000
#define	E1000_STATUS		0x0008
#define	E1000_EERD		0x0014
#define	E1000_ICR		0x00c0
#define	E1000_IMC		0x00d8
#define	E1000_RCTL		0x0100
#define	E1000_TCTL		0x0400
#define	E1000_TIPG		0x0410
#define	E1000_RDBAL		0x2800
#define	E1000_RDBAH		0x2804
#define	E1000_RDLEN		0x2808
#define	E1000_RDH		0x2810
#define	E1000_RDT		0x2818
#define	E1000_TDBAL		0x3800
#define	E1000_TDBAH		0x3804
#define	E1000_TDLEN		0x3808
#define	E1000_TDH		0x3810
#define	E1000_TDT		0x3818
#define	E1000_MTA		0x5200
#define	E1000_RAL		0x5400
#define	E1000_RAH		0x5404

#define	E1000_CTRL_SLU		0x00000040u
#define	E1000_CTRL_RST		0x04000000u
#define	E1000_CTRL_ASDE		0x00000020u
#define	E1000_STATUS_LU		0x00000002u

#define	E1000_RCTL_EN		0x00000002u
#define	E1000_RCTL_BAM		0x00008000u
#define	E1000_RCTL_SECRC	0x04000000u
#define	E1000_RCTL_UPE		0x00000008u
#define	E1000_RCTL_MPE		0x00000010u

#define	E1000_TCTL_EN		0x00000002u
#define	E1000_TCTL_PSP		0x00000008u
#define	E1000_TCTL_CT		0x00000100u
#define	E1000_TCTL_COLD		0x00040000u
#define	E1000_TCTL_RTLC		0x01000000u

#define	E1000_RXD_STAT_DD	0x01
#define	E1000_RXD_STAT_EOP	0x02
#define	E1000_TXD_CMD_EOP	0x01
#define	E1000_TXD_CMD_IFCS	0x02
#define	E1000_TXD_CMD_RS	0x08
#define	E1000_TXD_STAT_DD	0x01

#define	E1000_NRXD		64
#define	E1000_NTXD		64
#define	E1000_BUFSZ		2048

struct e1000_rx_desc {
	unsigned int	addr_lo;
	unsigned int	addr_hi;
	unsigned short	length;
	unsigned short	checksum;
	unsigned char	status;
	unsigned char	errors;
	unsigned short	special;
};

struct e1000_tx_desc {
	unsigned int	addr_lo;
	unsigned int	addr_hi;
	unsigned short	length;
	unsigned char	cso;
	unsigned char	cmd;
	unsigned char	status;
	unsigned char	css;
	unsigned short	special;
};

static volatile unsigned char *e1000_mmio;
static int e1000_up;
static int e1000_bus = -1, e1000_dev = -1, e1000_func = -1;
static unsigned e1000_bar0;
static struct arpcom e1000_ac;
static char e1000_name[] = "et";

static volatile struct e1000_rx_desc *e1000_rxring;
static volatile struct e1000_tx_desc *e1000_txring;
static unsigned char *e1000_rxbuf[E1000_NRXD];
static unsigned e1000_rxbuf_pa[E1000_NRXD];
static unsigned char *e1000_txbuf[E1000_NTXD];
static unsigned e1000_txbuf_pa[E1000_NTXD];
static int e1000_rx_next;
static int e1000_tx_next;

#define	E1000_READ(reg)		(*(volatile unsigned *)(e1000_mmio + (reg)))
#define	E1000_WRITE(reg, val)	(*(volatile unsigned *)(e1000_mmio + (reg)) = (unsigned)(val))

/* ----------------------------------------------------------- PCI config */

static unsigned
e1000_pci_addr(unsigned bus, unsigned dev, unsigned func, unsigned reg)
{
	return (0x80000000u | (bus << 16) | (dev << 11) | (func << 8) |
	    (reg & 0xfcu));
}

static unsigned
e1000_pci_read32(unsigned bus, unsigned dev, unsigned func, unsigned reg)
{
	hal_outl(0xcf8, e1000_pci_addr(bus, dev, func, reg));
	return (hal_inl(0xcfc));
}

static void
e1000_pci_write32(unsigned bus, unsigned dev, unsigned func, unsigned reg,
    unsigned val)
{
	hal_outl(0xcf8, e1000_pci_addr(bus, dev, func, reg));
	hal_outl(0xcfc, val);
}

static int
e1000_pci_probe(void)
{
	unsigned bus, dev, func, id, ven, did;

	for (bus = 0; bus < 4; bus++) {
		for (dev = 0; dev < 32; dev++) {
			for (func = 0; func < 8; func++) {
				id = e1000_pci_read32(bus, dev, func, 0);
				if (id == 0xffffffffu)
					continue;
				ven = id & 0xffffu;
				did = id >> 16;
				if (ven != E1000_VENDOR)
					continue;
				if (did != E1000_DEV_82540EM &&
				    did != E1000_DEV_82540EP &&
				    did != E1000_DEV_82544GC)
					continue;
				e1000_bus = (int)bus;
				e1000_dev = (int)dev;
				e1000_func = (int)func;
				printf("e1000: found 8086:%04x at pci %u:%u.%u\n",
				    did, bus, dev, func);
				return (0);
			}
		}
	}
	return (-1);
}

static void
e1000_delay_ms(unsigned ms)
{
	unsigned n = ms * 10000u;

	/* net_init() runs before clock_init(), so use port 0x80 I/O delay. */
	while (n-- != 0)
		(void)hal_inb(0x80);
}

/* ------------------------------------------------------------- EEPROM */

static int
e1000_eeprom_read(unsigned addr, unsigned short *val)
{
	unsigned i, v;

	E1000_WRITE(E1000_EERD, 1u | (addr << 8));
	for (i = 0; i < 100000u; i++) {
		v = E1000_READ(E1000_EERD);
		if (v & 0x10u) {
			*val = (unsigned short)((v >> 16) & 0xffffu);
			return (0);
		}
	}
	return (-1);
}

static void
e1000_read_mac(unsigned char *mac)
{
	unsigned short w0, w1, w2;
	unsigned ral, rah;
	int i;

	mac[0] = 0x00; mac[1] = 0x0c; mac[2] = 0x29;
	mac[3] = 0x45; mac[4] = 0x00; mac[5] = 0x01;
	if (e1000_eeprom_read(0, &w0) == 0 &&
	    e1000_eeprom_read(1, &w1) == 0 &&
	    e1000_eeprom_read(2, &w2) == 0) {
		mac[0] = w0 & 0xff; mac[1] = (w0 >> 8) & 0xff;
		mac[2] = w1 & 0xff; mac[3] = (w1 >> 8) & 0xff;
		mac[4] = w2 & 0xff; mac[5] = (w2 >> 8) & 0xff;
	}
	for (i = 0; i < 6; i++)
		if (mac[i] != 0 && mac[i] != 0xff)
			break;
	if (i == 6) {
		ral = E1000_READ(E1000_RAL);
		rah = E1000_READ(E1000_RAH);
		mac[0] = ral & 0xff; mac[1] = (ral >> 8) & 0xff;
		mac[2] = (ral >> 16) & 0xff; mac[3] = (ral >> 24) & 0xff;
		mac[4] = rah & 0xff; mac[5] = (rah >> 8) & 0xff;
	}
	/* Program RAL0/RAH0 with Address Valid so RX filtering matches. */
	ral = (unsigned)mac[0] | ((unsigned)mac[1] << 8) |
	    ((unsigned)mac[2] << 16) | ((unsigned)mac[3] << 24);
	rah = ((unsigned)mac[4] << 0) | ((unsigned)mac[5] << 8) |
	    0x80000000u;
	E1000_WRITE(E1000_RAL, ral);
	E1000_WRITE(E1000_RAH, rah);
}

/* ------------------------------------------------------------- DMA */

static void *
e1000_dma_ring(unsigned *pap)
{
	unsigned char *p, *a;

	p = (unsigned char *)malloc(8192, M_DEVBUF, M_WAITOK);
	if (p == 0)
		return (0);
	a = (unsigned char *)(((unsigned)p + 4095u) & ~4095u);
	*pap = hal_pmap_pte_frame((unsigned)a);
	if (*pap == 0)
		return (0);
	bzero(a, 4096);
	return (a);
}

static int
e1000_dma_bufs(unsigned char **bufs, unsigned *pas, int n)
{
	unsigned char *p, *a;
	int i;

	p = (unsigned char *)malloc((unsigned)(n * E1000_BUFSZ + 4096),
	    M_DEVBUF, M_WAITOK);
	if (p == 0)
		return (-1);
	a = (unsigned char *)(((unsigned)p + (E1000_BUFSZ - 1)) &
	    ~(unsigned)(E1000_BUFSZ - 1));
	for (i = 0; i < n; i++) {
		bufs[i] = a + i * E1000_BUFSZ;
		bzero(bufs[i], E1000_BUFSZ);
		pas[i] = hal_pmap_pte_frame((unsigned)bufs[i]) |
		    ((unsigned)bufs[i] & 0xfffu);
		if (pas[i] == 0)
			return (-1);
	}
	return (0);
}

/* ------------------------------------------------------------- TX */

static void
e1000_tx_mbuf(struct ifnet *ifp, struct mbuf *m)
{
	volatile struct e1000_tx_desc *d;
	unsigned len, t0;
	int idx = e1000_tx_next;

	len = (unsigned)m->m_pkthdr.len;
	if (len < sizeof(struct ether_header) || len > E1000_BUFSZ) {
		ifp->if_oerrors++;
		m_freem(m);
		return;
	}
	d = &e1000_txring[idx];
	m_copydata(m, 0, (int)len, (caddr_t)e1000_txbuf[idx]);
	d->addr_lo = e1000_txbuf_pa[idx];
	d->addr_hi = 0;
	d->length = (unsigned short)len;
	d->cso = 0;
	d->css = 0;
	d->special = 0;
	d->cmd = E1000_TXD_CMD_EOP | E1000_TXD_CMD_IFCS |
	    E1000_TXD_CMD_RS;
	d->status = 0;
	E1000_WRITE(E1000_TDT, (unsigned)((idx + 1) % E1000_NTXD));
	t0 = clock_get_ticks();
	while ((d->status & E1000_TXD_STAT_DD) == 0) {
		if ((unsigned)(clock_get_ticks() - t0) > 50u)
			break;
	}
	if (d->status & E1000_TXD_STAT_DD)
		ifp->if_opackets++;
	else {
		ifp->if_oerrors++;
		printf("e1000: tx timeout len %u\n", len);
	}
	m_freem(m);
	e1000_tx_next = (idx + 1) % E1000_NTXD;
}

static int
e1000_start(struct ifnet *ifp)
{
	struct mbuf *m;

	for (;;) {
		IF_DEQUEUE(&ifp->if_snd, m);
		if (m == 0)
			break;
		e1000_tx_mbuf(ifp, m);
	}
	return (0);
}

static int
e1000_ioctl(struct ifnet *ifp, u_long cmd, caddr_t data)
{
	(void)data;
	switch (cmd) {
	case SIOCSIFADDR: {
		struct in_ifaddr *ia = (struct in_ifaddr *)data;
		if (ia != 0)
			((struct arpcom *)ifp)->ac_ipaddr = ia->ia_addr.sin_addr;
		ifp->if_flags |= IFF_UP;
		break;
	}
	case SIOCSIFFLAGS:
		break;
	case SIOCADDMULTI:
	case SIOCDELMULTI:
		break;
	default:
		return (EINVAL);
	}
	return (0);
}

/* ------------------------------------------------------------- RX */

void
net_driver_poll(void)
{
	volatile struct e1000_rx_desc *d;
	struct ether_header eh;
	struct mbuf *m;
	unsigned char *buf;
	unsigned status, errors, len;
	int budget, idx;

	if (!e1000_up)
		return;
	for (budget = 0; budget < E1000_NRXD; budget++) {
		idx = e1000_rx_next;
		d = &e1000_rxring[idx];
		status = d->status;
		if ((status & E1000_RXD_STAT_DD) == 0)
			break;
		len = d->length;
		errors = d->errors;
		buf = e1000_rxbuf[idx];
		e1000_ac.ac_if.if_ipackets++;
		if ((status & E1000_RXD_STAT_EOP) && errors == 0 &&
		    len >= sizeof(struct ether_header) && len <= E1000_BUFSZ) {
			bcopy((caddr_t)buf, (caddr_t)&eh,
			    sizeof(struct ether_header));
			m = m_devget((char *)(buf + sizeof(struct ether_header)),
			    (int)(len - sizeof(struct ether_header)), 0,
			    &e1000_ac.ac_if, 0);
			if (m != 0) {
				e1000_ac.ac_if.if_ibytes += len;
				ether_input(&e1000_ac.ac_if, &eh, m);
			} else {
				e1000_ac.ac_if.if_iqdrops++;
			}
		} else {
			e1000_ac.ac_if.if_ierrors++;
		}
		d->status = 0;
		d->errors = 0;
		d->length = 0;
		E1000_WRITE(E1000_RDT, (unsigned)idx);
		e1000_rx_next = (idx + 1) % E1000_NRXD;
	}
}

int
net_driver_tx_pending(void)
{
	return (0);
}

/* ------------------------------------------------------------- setup */

static void
e1000_config_ip(void)
{
	struct socket so;
	struct ifreq ifr;
	struct sockaddr_in *sin;
	struct sockaddr_in dst, gw, mask;
	struct rtentry *rt;
	int error;

	bzero(&so, sizeof(so));
	so.so_state = SS_PRIV;
	bzero(&ifr, sizeof(ifr));
	ifr.ifr_name[0] = 'e';
	ifr.ifr_name[1] = 't';
	ifr.ifr_name[2] = '0';
	ifr.ifr_name[3] = 0;
	sin = (struct sockaddr_in *)&ifr.ifr_addr;
	sin->sin_len = sizeof(*sin);
	sin->sin_family = AF_INET;
	sin->sin_addr.s_addr = htonl(0xc0a84b64UL);	/* 192.168.75.100 */
	error = in_control(&so, SIOCSIFADDR, (caddr_t)&ifr, &e1000_ac.ac_if);
	if (error) {
		printf("e1000: et0 address config failed: %d\n", error);
		return;
	}
	bzero(&dst, sizeof(dst));
	bzero(&gw, sizeof(gw));
	bzero(&mask, sizeof(mask));
	dst.sin_len = sizeof(dst);
	dst.sin_family = AF_INET;
	dst.sin_addr.s_addr = 0;
	gw.sin_len = sizeof(gw);
	gw.sin_family = AF_INET;
	gw.sin_addr.s_addr = htonl(0xc0a84b02UL);	/* 192.168.75.2 */
	mask.sin_len = sizeof(mask);
	mask.sin_family = AF_INET;
	mask.sin_addr.s_addr = 0;
	rt = 0;
	error = rtrequest(RTM_ADD, (struct sockaddr *)&dst,
	    (struct sockaddr *)&gw, (struct sockaddr *)&mask,
	    RTF_UP | RTF_GATEWAY, &rt);
	if (error)
		printf("e1000: default route add failed: %d\n", error);
	else
		printf("e1000: et0 192.168.75.100/24 gw 192.168.75.2\n");
}

void
net_driver_init(void)
{
	unsigned cmd, ctrl, status, pa, i;
	unsigned char mac[6];

	if (e1000_pci_probe() != 0) {
		printf("e1000: no supported NIC found\n");
		return;
	}
	e1000_bar0 = e1000_pci_read32((unsigned)e1000_bus,
	    (unsigned)e1000_dev, (unsigned)e1000_func, 0x10) & ~0xfu;
	if (e1000_bar0 == 0 || e1000_bar0 == 0xfffffff0u) {
		printf("e1000: bad BAR0 %x\n", e1000_bar0);
		return;
	}
	cmd = e1000_pci_read32((unsigned)e1000_bus, (unsigned)e1000_dev,
	    (unsigned)e1000_func, 0x04);
	e1000_pci_write32((unsigned)e1000_bus, (unsigned)e1000_dev,
	    (unsigned)e1000_func, 0x04, cmd | 0x7u);	/* IO|MEM|BM */

	pmap_as_kern_map(KVA_E1000_MMIO, 0x20000u, e1000_bar0);
	pmap_as_kern_set_uncached(KVA_E1000_MMIO, 0x20000u);
	e1000_mmio = (volatile unsigned char *)KVA_E1000_MMIO;

	/* Stop interrupts, reset, wait for completion. */
	E1000_WRITE(E1000_IMC, 0xffffffffu);
	(void)E1000_READ(E1000_ICR);
	E1000_WRITE(E1000_CTRL, E1000_READ(E1000_CTRL) | E1000_CTRL_RST);
	for (i = 0; i < 100000u; i++) {
		if ((E1000_READ(E1000_CTRL) & E1000_CTRL_RST) == 0)
			break;
	}
	e1000_delay_ms(10);
	E1000_WRITE(E1000_IMC, 0xffffffffu);
	(void)E1000_READ(E1000_ICR);
	ctrl = E1000_READ(E1000_CTRL);
	ctrl &= ~E1000_CTRL_RST;
	ctrl |= E1000_CTRL_SLU | E1000_CTRL_ASDE;
	E1000_WRITE(E1000_CTRL, ctrl);
	for (i = 0; i < 100000u; i++) {
		status = E1000_READ(E1000_STATUS);
		if (status & E1000_STATUS_LU)
			break;
	}
	e1000_delay_ms(10);
	status = E1000_READ(E1000_STATUS);
	printf("e1000: bar0 %x status %08x ctrl %08x\n",
	    e1000_bar0, status, E1000_READ(E1000_CTRL));

	e1000_read_mac(mac);
	printf("e1000: mac %02x:%02x:%02x:%02x:%02x:%02x\n",
	    mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
	for (i = 0; i < 128u; i++)
		E1000_WRITE(E1000_MTA + i * 4u, 0);

	{
		unsigned char *a = (unsigned char *)e1000_dma_ring(&pa);
		if (a == 0) {
			printf("e1000: rx ring alloc failed\n");
			return;
		}
		e1000_rxring = (volatile struct e1000_rx_desc *)a;
	}
	{
		unsigned char *a = (unsigned char *)e1000_dma_ring(&pa);
		if (a == 0) {
			printf("e1000: tx ring alloc failed\n");
			return;
		}
		e1000_txring = (volatile struct e1000_tx_desc *)a;
	}
	if (e1000_dma_bufs(e1000_rxbuf, e1000_rxbuf_pa, E1000_NRXD) != 0) {
		printf("e1000: rx buffers alloc failed\n");
		return;
	}
	if (e1000_dma_bufs(e1000_txbuf, e1000_txbuf_pa, E1000_NTXD) != 0) {
		printf("e1000: tx buffers alloc failed\n");
		return;
	}

	/* RX ring */
	for (i = 0; i < E1000_NRXD; i++) {
		e1000_rxring[i].addr_lo = e1000_rxbuf_pa[i];
		e1000_rxring[i].addr_hi = 0;
		e1000_rxring[i].length = 0;
		e1000_rxring[i].checksum = 0;
		e1000_rxring[i].status = 0;
		e1000_rxring[i].errors = 0;
		e1000_rxring[i].special = 0;
	}
	pa = hal_pmap_pte_frame((unsigned)e1000_rxring);
	E1000_WRITE(E1000_RDBAL, pa);
	E1000_WRITE(E1000_RDBAH, 0);
	E1000_WRITE(E1000_RDLEN, E1000_NRXD * sizeof(struct e1000_rx_desc));
	E1000_WRITE(E1000_RDH, 0);
	E1000_WRITE(E1000_RDT, E1000_NRXD - 1);

	/* TX ring */
	for (i = 0; i < E1000_NTXD; i++) {
		e1000_txring[i].addr_lo = e1000_txbuf_pa[i];
		e1000_txring[i].addr_hi = 0;
		e1000_txring[i].length = 0;
		e1000_txring[i].cso = 0;
		e1000_txring[i].cmd = 0;
		e1000_txring[i].status = 0;
		e1000_txring[i].css = 0;
		e1000_txring[i].special = 0;
	}
	pa = hal_pmap_pte_frame((unsigned)e1000_txring);
	E1000_WRITE(E1000_TDBAL, pa);
	E1000_WRITE(E1000_TDBAH, 0);
	E1000_WRITE(E1000_TDLEN, E1000_NTXD * sizeof(struct e1000_tx_desc));
	E1000_WRITE(E1000_TDH, 0);
	E1000_WRITE(E1000_TDT, 0);

	/* Enable RX and TX. */
	E1000_WRITE(E1000_TIPG, 0x0060200au);
	E1000_WRITE(E1000_TCTL, E1000_TCTL_EN | E1000_TCTL_PSP |
	    E1000_TCTL_CT | E1000_TCTL_COLD | E1000_TCTL_RTLC);
	E1000_WRITE(E1000_RCTL, E1000_RCTL_EN | E1000_RCTL_BAM |
	    E1000_RCTL_SECRC);

	/* Attach to the Lite2 stack as et0. */
	bzero(&e1000_ac, sizeof(e1000_ac));
	bcopy((caddr_t)mac, (caddr_t)e1000_ac.ac_enaddr, 6);
	e1000_ac.ac_if.if_name = e1000_name;
	e1000_ac.ac_if.if_unit = 0;
	e1000_ac.ac_if.if_output = ether_output;
	e1000_ac.ac_if.if_start = e1000_start;
	e1000_ac.ac_if.if_ioctl = e1000_ioctl;
	e1000_ac.ac_if.if_mtu = ETHERMTU;
	e1000_ac.ac_if.if_flags = IFF_UP | IFF_RUNNING | IFF_BROADCAST |
	    IFF_MULTICAST;
	e1000_ac.ac_if.if_baudrate = 100000000;
	e1000_ac.ac_if.if_snd.ifq_maxlen = 64;
	if_attach(&e1000_ac.ac_if);
	ether_ifattach(&e1000_ac.ac_if);
	e1000_up = 1;
	e1000_config_ip();
	printf("e1000: et0 attached\n");
}
