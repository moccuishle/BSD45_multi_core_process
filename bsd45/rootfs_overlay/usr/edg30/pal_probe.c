/*
 * pal_probe.c - find which PAL_Initialize step fails on BSD45.
 *
 * Usage: pal_probe 0   -> call PAL_Initialize(argc, argv) and print its result
 *        pal_probe 1   -> walk the same init steps one by one, printing each
 *                         return value (declarations mirror pal/unix/init/pal.c)
 * Built and run inside the guest; links against cee_partial.o so the EDG-built
 * PAL C++ modules (LOADInitializeModules/VIRTUALInitialize) resolve.
 */
extern int printf(const char *fmt, ...);

extern int PAL_Initialize(int argc, char **argv);
extern int TLSInitialize(void);
extern int MiscInitialize(void);
extern int DBG_init_channels(void);
extern int CODEPAGEInit(void);
extern int INIT_InitPalConfigDir(void);
extern int SHMInitialize(void);
extern int HMGRInitHandleManager(void);
extern int MutexInitialize(void);
extern int PROCCreateInitialProcess(void *cmdline, void *exe_path);
extern int SEHInitialize(void);
extern int MAPInitialize(void);
extern int LOADInitializeModules(void *exe_path);
extern int VIRTUALInitialize(void);
extern int SOCKInitWinSock(void);
extern int FILEInitStdHandles(void);
extern int MsgBoxInitialize(void);
extern int CRTInitStdStreams(void);
extern int WFMOInitialize(void);
extern int IdentityInitialize(void);
extern int LOADGetLibRotorPalSoFileName(char *buf);
extern unsigned int getuid(void);
extern void *getpwuid(unsigned int uid);
extern int mkdir(const char *path, int mode);
extern int access(const char *path, int mode);
extern int errno;
extern char *realpath(const char *path, char *resolved);
extern void *PAL_RegisterLibraryW(const unsigned short *name);

static int
step(const char *name, int r)
{
    printf("%s=%d\n", name, r);
    return r;
}

int
main(int argc, char **argv)
{
    static unsigned short exepath[] = { '/','m','n','t','/','t','m','p','/','p','a','l','_','p','r','o','b','e',0 };
    static unsigned short cmdline[] = { '/','m','n','t','/','t','m','p','/','p','a','l','_','p','r','o','b','e',0 };
    int r;

    if (argc > 1 && argv[1][0] == '0') {
        r = PAL_Initialize(argc, argv);
        printf("PAL_Initialize=%d\n", r);
        return 0;
    }
    printf("probe start argc=%d\n", argc);
    step("TLSInitialize", TLSInitialize());
    step("MiscInitialize", MiscInitialize());
    step("DBG_init_channels", DBG_init_channels());
    {
        char sbuf[300];
        int sr;

        sbuf[0] = 0;
        sr = LOADGetLibRotorPalSoFileName(sbuf);
        printf("LOADGetLib=%d buf=%s\n", sr, sbuf);
        printf("getuid=%d getpwuid=%p\n", (int)getuid(), getpwuid(getuid()));
        errno = 0;
        sr = mkdir("/tmp/.rotor-test-x", 0700);
        printf("mkdir tmp=%d errno=%d\n", sr, errno);
        errno = 0;
        sr = access("/tmp/.rotor-test-x", 7);
        printf("access tmp=%d errno=%d\n", sr, errno);
        errno = 0;
        sr = mkdir("/mnt/tmp/.rotor-test-y", 0700);
        printf("mkdir mnt=%d errno=%d\n", sr, errno);
        sbuf[0] = 0;
        {
            char *rp = realpath("/mnt/tmp/./pal_probe", sbuf);
            printf("realpath=%p buf=%s\n", rp, sbuf);
        }
        {
            static unsigned short wn[] = { 'r','o','t','o','r','_','p','a','l','r','t',0 };
            printf("PAL_RegisterLibraryW=%p\n", PAL_RegisterLibraryW(wn));
        }
    }
    step("CODEPAGEInit", CODEPAGEInit());
    step("INIT_InitPalConfigDir", INIT_InitPalConfigDir());
    step("SHMInitialize", SHMInitialize());
    step("HMGRInitHandleManager", HMGRInitHandleManager());
    step("MutexInitialize", MutexInitialize());
    step("PROCCreateInitialProcess", PROCCreateInitialProcess(cmdline, exepath));
    step("SEHInitialize", SEHInitialize());
    step("MAPInitialize", MAPInitialize());
    step("LOADInitializeModules", LOADInitializeModules(exepath));
    step("VIRTUALInitialize", VIRTUALInitialize());
    step("SOCKInitWinSock", SOCKInitWinSock());
    step("FILEInitStdHandles", FILEInitStdHandles());
    step("MsgBoxInitialize", MsgBoxInitialize());
    step("CRTInitStdStreams", CRTInitStdStreams());
    step("WFMOInitialize", WFMOInitialize());
    step("IdentityInitialize", IdentityInitialize());
    printf("probe done\n");
    return 0;
}
