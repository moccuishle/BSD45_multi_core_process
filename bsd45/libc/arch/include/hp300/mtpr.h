/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

/*
 * simulated software interrupt register
 */

extern unsigned char ssir;

#define SIR_NET		0x1
#define SIR_CLOCK	0x2

#define siroff(x)	ssir &= ~(x)
#define setsoftnet()	ssir |= SIR_NET
#define setsoftclock()	ssir |= SIR_CLOCK
