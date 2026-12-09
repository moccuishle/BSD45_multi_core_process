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
/* $Header: /var/src/sys/netiso/RCS/clnp_stat.h,v 5.1 89/02/09 16:20:42 hagens Exp $ */
/* $Source: /var/src/sys/netiso/RCS/clnp_stat.h,v $ */


#ifndef __CLNP_STAT__
#define __CLNP_STAT__

/* 作用：clnp_stat 的运行统计计数器集合 */
struct clnp_stat {
	/* cns_total：网络协议栈字段 cns_total（类型 int） */
	int cns_total;			/* total pkts received */
	/* cns_toosmall：网络协议栈字段 cns_toosmall（类型 int） */
	int	cns_toosmall;		/* fixed part of header too small */
	/* cns_badhlen：网络协议栈字段 cns_badhlen（类型 int） */
	int	cns_badhlen;		/* header length is not reasonable */
	/* cns_badcsum：网络协议栈字段 cns_badcsum（类型 int） */
	int	cns_badcsum;		/* checksum on packet failed */
	/* cns_badaddr：网络协议栈字段 cns_badaddr（类型 int） */
	int cns_badaddr;		/* address fields were not reasonable */
	/* cns_badvers：网络协议栈字段 cns_badvers（类型 int） */
	int	cns_badvers;		/* incorrect version */
	/* cns_noseg：网络协议栈字段 cns_noseg（类型 int） */
	int cns_noseg;			/* segment information forgotten */
	/* cns_noproto：网络协议栈字段 cns_noproto（类型 int） */
	int cns_noproto;		/* incorrect protocol id */
	/* cns_delivered：网络协议栈字段 cns_delivered（类型 int） */
	int	cns_delivered;		/* packets consumed by protocol */
	/* cns_ttlexpired：网络协议栈字段 cns_ttlexpired（类型 int） */
	int	cns_ttlexpired;		/* ttl has expired */
	/* cns_forward：网络协议栈字段 cns_forward（类型 int） */
	int cns_forward;		/* forwarded packets */
	/* cns_sent：网络协议栈字段 cns_sent（类型 int） */
	int cns_sent;			/* total packets sent */
	/* cns_odropped：网络协议栈字段 cns_odropped（类型 int） */
	int cns_odropped;		/* o.k. packets discarded, e.g. ENOBUFS */
	/* cns_cantforward：网络协议栈字段 cns_cantforward（类型 int） */
	int cns_cantforward;	/* non-forwarded packets */
	/* cns_fragmented：网络协议栈字段 cns_fragmented（类型 int） */
	int cns_fragmented;		/* packets fragmented */
	/* cns_fragments：网络协议栈字段 cns_fragments（类型 int） */
	int cns_fragments;		/* fragments received */
	/* cns_fragdropped：网络协议栈字段 cns_fragdropped（类型 int） */
	int cns_fragdropped;	/* fragments discarded */
	/* cns_fragtimeout：网络协议栈字段 cns_fragtimeout（类型 int） */
	int cns_fragtimeout;	/* fragments timed out */
	/* cns_ofragments：网络协议栈字段 cns_ofragments（类型 int） */
	int cns_ofragments;		/* fragments generated */
	/* cns_cantfrag：网络协议栈字段 cns_cantfrag（类型 int） */
	int cns_cantfrag;		/* fragmentation prohibited */
	/* cns_reassembled：网络协议栈字段 cns_reassembled（类型 int） */
	int cns_reassembled;	/* packets reconstructed */
	/* cns_cachemiss：网络协议栈字段 cns_cachemiss（类型 int） */
	int	cns_cachemiss;		/* cache misses */
	/* cns_congest_set：网络协议栈字段 cns_congest_set（类型 int） */
	int cns_congest_set;	/* congestion experienced bit set */
	/* cns_congest_rcvd：网络协议栈字段 cns_congest_rcvd（类型 int） */
	int cns_congest_rcvd;	/* congestion experienced bit received */
	/* cns_er_inhist/CLNP_ERRORS：网络协议栈字段 cns_er_inhist（类型 int）；网络协议栈字段 CLNP_ERRORS（类型 int） */
	int cns_er_inhist[CLNP_ERRORS + 1];
	/* cns_er_outhist/CLNP_ERRORS：网络协议栈字段 cns_er_outhist（类型 int）；网络协议栈字段 CLNP_ERRORS（类型 int） */
	int cns_er_outhist[CLNP_ERRORS + 1];
} clnp_stat ;

#ifdef INCSTAT
#undef INCSTAT
#endif /* INCSTAT */
#define INCSTAT(x) clnp_stat./**/x/**/++

#endif /* __CLNP_STAT__ */
