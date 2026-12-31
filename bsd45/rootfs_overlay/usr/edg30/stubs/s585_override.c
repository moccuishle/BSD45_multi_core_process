/* S585 override definitions linked after the prebuilt cee_partial.o (guest ld keeps the last definition).
 * The bsd45_clr snapshot has no rebuildable full cee_partial (its saved
 * object files are older than the working runtime), so the changed stubs
 * live in this small object; guest ld --allow-multiple-definitions picks
 * the last definition, so this object goes right before run_host.o. */

extern void *malloc(unsigned int);
extern unsigned int strlen(const char *);
extern char *strcpy(char *, const char *);
extern int strcmp(const char *, const char *);
extern void *memcpy(void *, const void *, unsigned int);
extern int errno;
extern unsigned int inet_addr(const char *cp);
extern int fstat(int fd, void *sb);
extern void *FILEAcquireFileStruct(void *handle);
extern void FILEReleaseFileStruct(void *handle, void *file_data);
extern void SetLastError(unsigned int err);

int h_errno = 0;

struct x_hostent {
    char *h_name;
    char **h_aliases;
    int h_addrtype;
    int h_length;
    char **h_addr_list;
};
static char x_host_name[] = "localhost";
static char x_host_addr[4] = { 127, 0, 0, 1 };
static char *x_host_aliases[1] = { 0 };
static char *x_host_addrs[2] = { x_host_addr, 0 };
static struct x_hostent x_host_ent = {
    x_host_name, x_host_aliases, 2, 4, x_host_addrs
};

void *gethostbyname(const char *name)
{
    unsigned int a;

    if (name == 0) {
        h_errno = 1;
        return (void *)0;
    }
    if (strcmp(name, "localhost") == 0) {
        h_errno = 0;
        return (void *)&x_host_ent;
    }
    a = inet_addr(name);
    if (a != 0xffffffffu) {
        *(unsigned int *)x_host_addr = a;
        h_errno = 0;
        return (void *)&x_host_ent;
    }
    h_errno = 1;
    return (void *)0;
}

void *gethostbyaddr(const char *addr, int len, int type)
{
    if (addr != 0 && len == 4 && type == 2 &&
        (unsigned char)addr[0] == 127 && (unsigned char)addr[1] == 0 &&
        (unsigned char)addr[2] == 0 && (unsigned char)addr[3] == 1) {
        h_errno = 0;
        return (void *)&x_host_ent;
    }
    h_errno = 1;
    return (void *)0;
}

static char x_c_locale[] = "C";
char *setlocale(int category, const char *locale)
{
    if (category < 0 || category > 5)
        return (char *)0;
    if (locale == 0)
        return x_c_locale;
    if (locale[0] == 0 || strcmp(locale, "C") == 0 ||
        strcmp(locale, "POSIX") == 0)
        return x_c_locale;
    return (char *)0;
}

struct x_lconv {
    char *decimal_point;
    char *thousands_sep;
    char *grouping;
    char *int_curr_symbol;
    char *currency_symbol;
    char *mon_decimal_point;
    char *mon_thousands_sep;
    char *mon_grouping;
    char *positive_sign;
    char *negative_sign;
    char int_frac_digits;
    char frac_digits;
    char p_cs_precedes;
    char p_sep_by_space;
    char n_cs_precedes;
    char n_sep_by_space;
    char p_sign_posn;
    char n_sign_posn;
};
void *localeconv(void)
{
    static char x_dot[] = ".";
    static char x_empty[] = "";
    static struct x_lconv x_lc = {
        x_dot, x_empty, x_empty, x_empty, x_empty, x_empty,
        x_empty, x_empty, x_empty, x_empty,
        127, 127, 127, 127, 127, 127, 127, 127
    };
    return (void *)&x_lc;
}

int GetFileInformationByHandle(void *hFile, void *lpInfo)
{
    void *file_data;
    unsigned char *info = (unsigned char *)lpInfo;
    unsigned char sb[96];
    unsigned int i, mode;
    unsigned long long sz;
    int fd;

    if (lpInfo == 0 || hFile == 0)
        return 0;
    file_data = FILEAcquireFileStruct(hFile);
    if (file_data == 0) {
        SetLastError(6);
        return 0;
    }
    fd = *(int *)((char *)file_data + 16);
    if (fstat(fd, sb) != 0) {
        FILEReleaseFileStruct(hFile, file_data);
        SetLastError(6);
        return 0;
    }
    FILEReleaseFileStruct(hFile, file_data);
    for (i = 0; i < 52; i++)
        info[i] = 0;
    mode = (unsigned)sb[8] | ((unsigned)sb[9] << 8);
    *(unsigned int *)(info + 0) =
        ((mode & 0170000) == 0040000) ? 0x10u : 0x80u;
    *(unsigned int *)(info + 28) = *(unsigned int *)(sb + 0);
    sz = (unsigned long long)(*(unsigned int *)(sb + 48)) |
         ((unsigned long long)(*(unsigned int *)(sb + 52)) << 32);
    *(unsigned int *)(info + 32) = (unsigned int)(sz >> 32);
    *(unsigned int *)(info + 36) = (unsigned int)sz;
    *(unsigned int *)(info + 40) = (unsigned int)sb[10] | ((unsigned)sb[11] << 8);
    *(unsigned int *)(info + 44) = 0;
    *(unsigned int *)(info + 48) = *(unsigned int *)(sb + 4);
    return 1;
}

