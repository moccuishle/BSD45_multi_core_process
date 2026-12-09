/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * Descriptor associated with each open bpf file.
 */
/* 作用：BPF 设备实例状态 */
struct bpf_d {
	/* bpf_d/bd_next：网络协议栈字段 bpf_d（类型 struct）；bd：指向下一个节点 */
	struct bpf_d	*bd_next;	/* Linked list of descriptors */
	/*
	 * Buffer slots: two mbuf clusters buffer the incoming packets.
	 *   The model has three slots.  Sbuf is always occupied.
	 *   sbuf (store) - Receive interrupt puts packets here.
	 *   hbuf (hold) - When sbuf is full, put cluster here and
	 *                 wakeup read (replace sbuf with fbuf).
	 *   fbuf (free) - When read is done, put cluster here.
	 * On receiving, if sbuf is full and fbuf is 0, packet is dropped.
	 */
	/* caddr_t/bd_sbuf：网络协议栈字段 caddr_t（类型 caddr_t）；网络协议栈字段 bd_sbuf（类型 caddr_t） */
	caddr_t		bd_sbuf;	/* store slot */
	/* caddr_t/bd_hbuf：网络协议栈字段 caddr_t（类型 caddr_t）；网络协议栈字段 bd_hbuf（类型 caddr_t） */
	caddr_t		bd_hbuf;	/* hold slot */
	/* caddr_t/bd_fbuf：网络协议栈字段 caddr_t（类型 caddr_t）；网络协议栈字段 bd_fbuf（类型 caddr_t） */
	caddr_t		bd_fbuf;	/* free slot */
	/* bd_slen：bd：长度 */
	int 		bd_slen;	/* current length of store buffer */
	/* bd_hlen：网络协议栈字段 bd_hlen（类型 int） */
	int 		bd_hlen;	/* current length of hold buffer */

	/* bd_bufsize：网络协议栈字段 bd_bufsize（类型 int） */
	int		bd_bufsize;	/* absolute length of buffers */

	/* bpf_if/bd_bif：bpf：网络接口；网络协议栈字段 bd_bif（类型 struct） */
	struct bpf_if *	bd_bif;		/* interface descriptor */
	/* u_long/bd_rtout：u：超长名称计数；网络协议栈字段 bd_rtout（类型 u_long） */
	u_long		bd_rtout;	/* Read timeout in 'ticks' */
	/* bpf_insn/bd_filter：网络协议栈字段 bpf_insn（类型 struct）；网络协议栈字段 bd_filter（类型 struct） */
	struct bpf_insn *bd_filter; 	/* filter code */
	/* u_long/bd_rcount：u：超长名称计数；网络协议栈字段 bd_rcount（类型 u_long） */
	u_long		bd_rcount;	/* number of packets received */
	/* u_long/bd_dcount：u：超长名称计数；网络协议栈字段 bd_dcount（类型 u_long） */
	u_long		bd_dcount;	/* number of packets dropped */

	/* u_char/bd_promisc：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 bd_promisc（类型 u_char） */
	u_char		bd_promisc;	/* true if listening promiscuously */
	/* u_char/bd_state：网络协议栈字段 u_char（类型 u_char）；bd：状态 */
	u_char		bd_state;	/* idle, waiting, or timed out */
	/* u_char/bd_immediate：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 bd_immediate（类型 u_char） */
	u_char		bd_immediate;	/* true to return on packet arrival */
#if BSD < 199103
	u_char		bd_selcoll;	/* true if selects collide */
	/* bd_timedout：网络协议栈字段 bd_timedout（类型 int） */
	int		bd_timedout;
	/* process/bd_selproc：网络协议栈字段 process（类型 struct）；网络协议栈字段 bd_selproc（类型 struct） */
	struct process *	bd_selproc;	/* process that last selected us */
#else
	u_char		bd_pad;		/* explicit alignment */
	/* selinfo/bd_sel：网络协议栈字段 selinfo（类型 struct）；网络协议栈字段 bd_sel（类型 struct） */
	struct selinfo	bd_sel;		/* bsd select info */
#endif
};

/*
 * Descriptor associated with each attached hardware interface.
 */
/* 作用：BPF 监听的网络接口条目 */
struct bpf_if {
	/* bpf_if/bif_next：bpf：网络接口；bif：指向下一个节点 */
	struct bpf_if *bif_next;	/* list of all interfaces */
	/* bpf_d/bif_dlist：网络协议栈字段 bpf_d（类型 struct）；网络协议栈字段 bif_dlist（类型 struct） */
	struct bpf_d *bif_dlist;	/* descriptor list */
	/* bpf_if/bif_driverp：bpf：网络接口；网络协议栈字段 bif_driverp（类型 struct） */
	struct bpf_if **bif_driverp;	/* pointer into softc */
	/* u_int/bif_dlt：网络协议栈字段 u_int（类型 u_int）；网络协议栈字段 bif_dlt（类型 u_int） */
	u_int bif_dlt;			/* link layer type */
	/* u_int/bif_hdrlen：网络协议栈字段 u_int（类型 u_int）；网络协议栈字段 bif_hdrlen（类型 u_int） */
	u_int bif_hdrlen;		/* length of header (with padding) */
	/* ifnet/bif_ifp：网络协议栈字段 ifnet（类型 struct）；bif：网络接口指针 */
	struct ifnet *bif_ifp;		/* correspoding interface */
};

#ifdef KERNEL
int	 bpf_setf __P((struct bpf_d *, struct bpf_program *));
#endif
