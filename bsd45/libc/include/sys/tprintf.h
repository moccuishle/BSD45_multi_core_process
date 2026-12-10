/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

typedef struct session *tpr_t;

tpr_t	tprintf_open __P((struct process *));
void	tprintf_close __P((tpr_t));

void	tprintf __P((tpr_t, const char *fmt, ...));
