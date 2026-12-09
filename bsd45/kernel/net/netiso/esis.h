/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/***********************************************************
		Copyright IBM Corporation 1987

                      All Rights Reserved

Permission to use, copy, modify, and distribute this software and its 
documentation for any purpose and without fee is hereby granted, 
provided that the above copyright notice appear in all copies and that
both that copyright notice and this permission notice appear in 
supporting documentation, and that the name of IBM not be
used in advertising or publicity pertaining to distribution of the
software without specific, written prior permission.  

IBM DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE, INCLUDING
ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS, IN NO EVENT SHALL
IBM BE LIABLE FOR ANY SPECIAL, INDIRECT OR CONSEQUENTIAL DAMAGES OR
ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS,
WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION,
ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS
SOFTWARE.

******************************************************************/

/*
 * ARGO Project, Computer Sciences Dept., University of Wisconsin - Madison
 */
/*
 *	$Header: esis.h,v 4.7 88/09/15 11:24:18 hagens Exp $
 *	$Source: /usr/argo/sys/netiso/RCS/esis.h,v $
 */

#ifndef BYTE_ORDER
/*
 * Definitions for byte order,
 * according to byte significance from low address to high.
 */
#define	LITTLE_ENDIAN	1234	/* least-significant byte first */
#define	BIG_ENDIAN	4321	/* most-significant byte first (IBM, net) */
#define	PDP_ENDIAN	3412	/* LSB first in word, MSW first in long (pdp) */

#if defined(__BYTE_ORDER__) && defined(__ORDER_BIG_ENDIAN__) && \
    __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
#define	BYTE_ORDER	BIG_ENDIAN
#else
#define	BYTE_ORDER	LITTLE_ENDIAN
#endif
#endif /* BYTE_ORDER */

#define	SNPAC_AGE		60			/* seconds */
#define	ESIS_CONFIG		60			/* seconds */
#define	ESIS_HT			(ESIS_CONFIG * 2)

/*
 *	Fixed part of an ESIS header
 */
/* 作用：ES-IS 协议固定首部 */
struct esis_fixed {
	/* u_char/esis_proto_id：网络协议栈字段 u_char（类型 u_char）；esis：协议号：标识符 */
	u_char	esis_proto_id;		/* network layer protocol identifier */
	/* u_char/esis_hdr_len：网络协议栈字段 u_char（类型 u_char）；esis：hdr：数据长度（字节） */
	u_char	esis_hdr_len;		/* length indicator (octets) */
	/* u_char/esis_vers：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 esis_vers（类型 u_char） */
	u_char	esis_vers;			/* version/protocol identifier extension */
	/* u_char/esis_res1：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 esis_res1（类型 u_char） */
	u_char	esis_res1;			/* reserved */
	/* u_char/esis_type：网络协议栈字段 u_char（类型 u_char）；esis：类型 */
	u_char	esis_type;			/* type code */
/* technically, type should be &='d 0x1f */
#define ESIS_ESH	0x02		/* End System Hello */
#define ESIS_ISH	0x04		/* Intermediate System Hello */
#define ESIS_RD		0x06		/* Redirect */
	u_char	esis_ht_msb;		/* holding time (seconds) high byte */
	/* u_char/esis_ht_lsb：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 esis_ht_lsb（类型 u_char） */
	u_char	esis_ht_lsb;		/* holding time (seconds) low byte */
	/* u_char/esis_cksum_msb：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 esis_cksum_msb（类型 u_char） */
	u_char	esis_cksum_msb;		/* checksum high byte */
	/* u_char/esis_cksum_lsb：网络协议栈字段 u_char（类型 u_char）；网络协议栈字段 esis_cksum_lsb（类型 u_char） */
	u_char	esis_cksum_lsb;		/* checksum low byte */
};
/*
 * Values for ESIS datagram options
 */
#define ESISOVAL_NETMASK	0xe1	/* address mask option, RD PDU only */
#define ESISOVAL_SNPAMASK	0xe2	/* snpa mask option, RD PDU only */
#define ESISOVAL_ESCT		0xc6	/* end system conf. timer, ISH PDU only */


#define	ESIS_CKSUM_OFF		0x07
#define ESIS_CKSUM_REQUIRED(pdu)\
	((pdu->esis_cksum_msb != 0) || (pdu->esis_cksum_lsb != 0))

#define	ESIS_VERSION	1

/* 作用：esis_stat 的运行统计计数器集合 */
struct esis_stat {
	/* u_short/es_nomem：网络协议栈字段 u_short（类型 u_short）；附加段寄存器：nomem */
	u_short		es_nomem;			/* insufficient memory to send hello */
	/* u_short/es_badcsum：网络协议栈字段 u_short（类型 u_short）；附加段寄存器：badcsum */
	u_short		es_badcsum;			/* incorrect checksum */
	/* u_short/es_badvers：网络协议栈字段 u_short（类型 u_short）；附加段寄存器：badvers */
	u_short		es_badvers;			/* incorrect version number */
	/* u_short/es_badtype：网络协议栈字段 u_short（类型 u_short）；附加段寄存器：badtype */
	u_short		es_badtype;			/* unknown pdu type field */
	/* u_short/es_toosmall：网络协议栈字段 u_short（类型 u_short）；附加段寄存器：toosmall */
	u_short		es_toosmall;		/* packet too small */
	/* u_short/es_eshsent：网络协议栈字段 u_short（类型 u_short）；附加段寄存器：eshsent */
	u_short		es_eshsent;			/* ESH sent */
	/* u_short/es_eshrcvd：网络协议栈字段 u_short（类型 u_short）；附加段寄存器：eshrcvd */
	u_short		es_eshrcvd;			/* ESH rcvd */
	/* u_short/es_ishsent：网络协议栈字段 u_short（类型 u_short）；附加段寄存器：ishsent */
	u_short		es_ishsent;			/* ISH sent */
	/* u_short/es_ishrcvd：网络协议栈字段 u_short（类型 u_short）；附加段寄存器：ishrcvd */
	u_short		es_ishrcvd;			/* ISH rcvd */
	/* u_short/es_rdsent：网络协议栈字段 u_short（类型 u_short）；附加段寄存器：rdsent */
	u_short		es_rdsent;			/* RD sent */
	/* u_short/es_rdrcvd：网络协议栈字段 u_short（类型 u_short）；附加段寄存器：rdrcvd */
	u_short		es_rdrcvd;			/* RD rcvd */
};

#ifdef	KERNEL
struct esis_stat esis_stat;
#endif	/* KERNEL */
