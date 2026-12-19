#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/ptrace.h>
#include <errno.h>

#ifndef PT_GETREGS
#define PT_GETREGS 33
#define PT_SETREGS 34
#endif

int main(void)
{
	pid_t pid;
	int st, r;
	unsigned regs[16], word, bp;
	unsigned char *p;

	pid = fork();
	if (pid == 0) {
		ptrace(PT_TRACE_ME, 0, 0, 0);
		write(1, "child-before\n", 13);
		__asm__ __volatile__("int3");
		write(1, "child-after\n", 12);
		_exit(0);
	}
	printf("parent pid=%d\n", pid);
	r = wait(&st);
	printf("wait r=%d st=%x stopped=%d sig=%d exit=%d\n", r, st,
	    WIFSTOPPED(st), WIFSTOPPED(st) ? WSTOPSIG(st) : -1,
	    WIFEXITED(st) ? WEXITSTATUS(st) : -1);
	errno = 0;
	r = ptrace(PT_GETREGS, pid, (void *)regs, 0);
	printf("getregs r=%d errno=%d eax=%x ecx=%x edx=%x ebx=%x esp=%x ebp=%x esi=%x edi=%x eip=%x eflags=%x cs=%x ss=%x ds=%x es=%x\n",
	    r, errno, regs[0], regs[1], regs[2], regs[3], regs[4], regs[5],
	    regs[6], regs[7], regs[8], regs[9], regs[10], regs[11], regs[12], regs[13]);
	errno = 0;
	r = ptrace(PT_READ_I, pid, (void *)(regs[8] - 1), 0);
	printf("read eip-1 r=%x errno=%d\n", r, errno);
	p = (unsigned char *)&r;
	printf("byte=%x\n", p[0]);
	errno = 0;
	/* gdb-style breakpoint removal: read the word at the breakpoint,
	 * replace the 0xcc byte with a NOP, write the whole word back. */
	bp = regs[8] - 1;
	word = (unsigned)ptrace(PT_READ_I, pid, (void *)bp, 0);
	printf("bp=%x word=%x byte0=%x\n", bp, word, word & 0xff);
	errno = 0;
	word = (word & ~0xffu) | 0x90u;
	r = ptrace(PT_WRITE_D, pid, (void *)bp, word);
	printf("write90 r=%d errno=%d\n", r, errno);
	regs[8] = bp;
	errno = 0;
	r = ptrace(PT_SETREGS, pid, (void *)regs, 0);
	printf("setregs r=%d errno=%d\n", r, errno);
	errno = 0;
	r = ptrace(PT_CONTINUE, pid, (void *)1, 0);
	printf("cont r=%d errno=%d\n", r, errno);
	r = wait(&st);
	printf("wait2 r=%d st=%x exited=%d code=%d\n", r, st,
	    WIFEXITED(st), WIFEXITED(st) ? WEXITSTATUS(st) : -1);
	printf("done\n");
	return 0;
}
