/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

void showtree __P((union node *));
void trputc __P((int));
void trace __P((const char *, ...));
void trputs __P((char *));
void trargs __P((char **));
void opentrace __P((void));
