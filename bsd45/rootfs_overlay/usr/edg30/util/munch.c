/*
 * munch.c -- collect EDG file-scope constructor/destructor routines from
 * BSD45 a.out object files and emit a _ctors/_dtors table.
 *
 * Why this exists: EDG 3.0's C generator marks __sti__<module> routines
 * with __attribute__((constructor)), but the guest gcc 2.3.3 ignores that
 * attribute.  Its a.out objects still carry the __sti__/__std__ symbols, so
 * scanning the nlist symbol tables and emitting the table the EDG runtime
 * expects (lib_src/munch_ctors.c, munch_dtors.c) calls them before/after
 * main via _main().
 *
 * usage (inside the guest):  munch *.o > munch.c
 * Build with the guest gcc 2.3.3 and link munch.o before libedgrt.a.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXNAMES 2048

static char ctor[MAXNAMES][128];
static char dtor[MAXNAMES][128];
static int nctor = 0, ndtor = 0;

static unsigned long
u32(unsigned char *p)
{
    return (unsigned long)p[0] | ((unsigned long)p[1] << 8) |
           ((unsigned long)p[2] << 16) | ((unsigned long)p[3] << 24);
}

static void
add(char tab[MAXNAMES][128], int *n, char *nm)
{
    int i;
    for (i = 0; i < *n; i++)
        if (strcmp(tab[i], nm) == 0)
            return;
    if (*n >= MAXNAMES)
        return;
    strncpy(tab[*n], nm, 127);
    tab[*n][127] = '\0';
    (*n)++;
}

int
main(int argc, char **argv)
{
    int fi, i;

    for (fi = 1; fi < argc; fi++) {
        FILE *f;
        long sz;
        unsigned char *b;
        unsigned long magic, text, data, syms, tr, dr, symoff, stroff;
        char *nm;

        f = fopen(argv[fi], "rb");
        if (!f) {
            fprintf(stderr, "munch: cannot open %s\n", argv[fi]);
            continue;
        }
        fseek(f, 0, SEEK_END);
        sz = ftell(f);
        fseek(f, 0, SEEK_SET);
        if (sz < 32) {
            fclose(f);
            continue;
        }
        b = (unsigned char *)malloc((unsigned long)sz);
        if (!b) {
            fprintf(stderr, "munch: out of memory\n");
            fclose(f);
            return 1;
        }
        if (fread(b, 1, (size_t)sz, f) != (size_t)sz) {
            fclose(f);
            free(b);
            continue;
        }
        fclose(f);
        magic = u32(b);
        if (magic != 0x107 && magic != 0x108 && magic != 0x10b) {
            free(b);
            continue;
        }
        text = u32(b + 4);
        data = u32(b + 8);
        syms = u32(b + 16);
        tr = u32(b + 24);
        dr = u32(b + 28);
        symoff = 32 + text + data + tr + dr;
        stroff = symoff + syms;
        if (symoff >= (unsigned long)sz || stroff > (unsigned long)sz) {
            free(b);
            continue;
        }
        for (i = 0; i + 12 <= (int)syms; i += 12) {
            unsigned long strx = u32(b + symoff + i);
            unsigned char typ = b[symoff + i + 4];
            if (strx == 0 || stroff + strx >= (unsigned long)sz)
                continue;
            if ((typ & 1) == 0)
                continue;
            if ((typ & 0x0e) != 0x04)
                continue;
            nm = (char *)(b + stroff + strx);
            if (strncmp(nm, "___sti__", 8) == 0)
                add(ctor, &nctor, nm + 1);
            else if (strncmp(nm, "___std__", 8) == 0)
                add(dtor, &ndtor, nm + 1);
            else if (strncmp(nm, "__sti__", 7) == 0)
                add(ctor, &nctor, nm);
            else if (strncmp(nm, "__std__", 7) == 0)
                add(dtor, &ndtor, nm);
        }
        free(b);
    }

    printf("typedef void (*PFV)();\n\n");
    for (i = 0; i < nctor; i++)
        printf("void %s();\n", ctor[i]);
    for (i = 0; i < ndtor; i++)
        printf("void %s();\n", dtor[i]);
    printf("\nPFV _ctors[] = {\n");
    for (i = 0; i < nctor; i++)
        printf("    %s,\n", ctor[i]);
    printf("    0\n};\n\nPFV _dtors[] = {\n");
    for (i = 0; i < ndtor; i++)
        printf("    %s,\n", dtor[i]);
    printf("    0\n};\n");
    return 0;
}
