/*
 * Copyright (c) 2026 jialiang.  All rights reserved.
 */

extern int pendingsigs;

int trapcmd __P((int, char **));
void clear_traps __P((void)); 
long setsignal __P((int)); 
void ignoresig __P((int));
void onsig __P((int));
void dotrap __P((void));
void setinteractive __P((int));
void exitshell __P((int)); 
