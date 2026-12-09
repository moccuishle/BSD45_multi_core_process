/* minimal freestanding user program: write(1,...) / exit(0) via int 0x80 */
#if defined(__amd64__)
/* S533/A4: amd64 kernel ABI reads edi/esi/edx for the first three args. */
static int sys_write(int fd, const void *buf, unsigned len){
    int r;
    __asm__ volatile("int $0x80" : "=a"(r) : "a"(4), "D"(fd), "S"(buf), "d"(len) : "memory");
    return r;
}
static void sys_exit(int code){
    __asm__ volatile("int $0x80" :: "a"(1), "D"(code));
    for(;;);
}
void _start(void){
    const char *m = "hello from user mode (ELF64 amd64)\r\n";
    sys_write(1, m, 36);
    sys_exit(0);
}
#else
static int sys_write(int fd, const void *buf, unsigned len){
    int r;
    __asm__ volatile("int $0x80" : "=a"(r) : "a"(4), "b"(fd), "c"(buf), "d"(len) : "memory");
    return r;
}
static void sys_exit(int code){
    __asm__ volatile("int $0x80" :: "a"(1), "b"(code));
    for(;;);
}
void start(void){
    const char *m = "hello from user mode (ELF32 i386)\r\n";
    sys_write(1, m, 35);
    sys_exit(0);
}
#endif
