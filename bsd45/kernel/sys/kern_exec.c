/*
 * kern_exec.c - split out of kernel/sys/usermode.c (S534).
 * 由 usermode.c 按 4.5BSD 模块拆分，逻辑与拆分前逐行等价。
 */
#include <sys/um_private.h>

/* static forward declarations (same file only) */
static int load_elf32(unsigned pdpa, const unsigned char *img, unsigned len, unsigned *entry);
static int load_elf64(unsigned pdpa, const unsigned char *img, unsigned len, unsigned *entry);
static int load_elf(unsigned pdpa, const unsigned char *img, unsigned len, unsigned *entry);
static void stk_put(char *pg, unsigned off, unsigned val, unsigned w);
static unsigned build_args(unsigned pdpa, char **argv, int argc, char **envp, int envc);
static unsigned build_image(const unsigned char *img, unsigned len, unsigned *entry, char **argv, int argc, char **envp, int envc, unsigned *uesp);


/*
 * Map one PT_LOAD segment.  Both ELF classes reduce to the same page loop: a
 * segment is page-congruent but not necessarily page-aligned (ld -m elf_i386
 * gives .data a p_vaddr like 0x080550e0), so pages start at the page holding
 * p_vaddr and the file bytes land at their in-page offset.
 * 中文：映射一个 PT_LOAD 段。两种 ELF 类别都归结为同一个按页循环：段是页同余
 * 但不一定页对齐（ld -m elf_i386 的 .data 会有 0x080550e0 这样的 p_vaddr），
 * 所以从包含 p_vaddr 的那一页开始映射，文件字节落进页内偏移。
 */
int
map_segment(unsigned pdpa, const unsigned char *img, unsigned off,
    unsigned vaddr, unsigned filesz, unsigned memsz, unsigned flags)
{
	unsigned prot = PROT_READ |
	    ((flags & 2) ? PROT_WRITE : 0) |
	    ((flags & 1) ? PROT_EXEC : 0);
	unsigned poff = vaddr & (PAGE_SIZE - 1);
	unsigned base = vaddr - poff;
	unsigned fbase, n;

	if (off < poff) {
		printf("exec: segment off %x below vaddr page offset %x\n",
		    off, poff);
		return (0);
	}
	fbase = off - poff;		/* file offset of vaddr's page */
	for (n = 0; n < memsz + poff; n += PAGE_SIZE) {
		unsigned pa = page_alloc();
		char *dst;
		unsigned chunk = memsz + poff - n;
		unsigned pos = fbase + n;	/* file offset of this page */
		unsigned fend = off + filesz;	/* segment's file end */

		if (pa == 0)
			return (0);
		page_diag_exec++;		/* S557: 段页计入 exec */
		if (chunk > PAGE_SIZE)
			chunk = PAGE_SIZE;
		zero_page(pa);
		dst = pmap_as_kmap(pa);
		if (pos < fend) {
			unsigned c = fend - pos;

			if (c > chunk)
				c = chunk;
			bcopy(img + pos, dst, c);
		}
		if (user_map_prot(pdpa, base + n, pa, prot) != 0) {
			page_put(pa);	/* current page was not installed */
			return (0);
		}
	}
	return (1);
}


/* 中文：把 ELF32 映像的 PT_LOAD 段逐页映射到指定页目录并回写入口地址 */
/* EN: Map an ELF32 image's PT_LOAD segments into the page directory and write back the entry
 * point
 */
static int
load_elf32(unsigned pdpa, const unsigned char *img, unsigned len, unsigned *entry)
{
	const unsigned *eh = (const unsigned *)img;
	unsigned phoff = eh[7];
	unsigned phnum = *(const unsigned short *)(img + 0x2c);
	unsigned i;

	(void)len;
	*entry = eh[6];
	for (i = 0; i < phnum; i++) {
		const unsigned *ph = (const unsigned *)(img + phoff + i * 32);
		unsigned type = ph[0], off = ph[1], vaddr = ph[2];
		unsigned filesz = ph[4], memsz = ph[5];

		if (type != 1)
			continue;
		if (!map_segment(pdpa, img, off, vaddr, filesz, memsz, ph[6]))
			return (0);
	}
	return (1);
}


/* 中文：把 ELF64 映像的 PT_LOAD 段逐页映射到指定页目录并回写入口地址 */
/* EN: Map an ELF64 image's PT_LOAD segments into the page directory and write back the entry
 * point
 */
static int
load_elf64(unsigned pdpa, const unsigned char *img, unsigned len, unsigned *entry)
{
	const struct elf64_phdr *ph;
	unsigned long e_entry = *(const unsigned long *)(img + 0x18);
	unsigned long phoff = *(const unsigned long *)(img + 0x20);
	unsigned phentsize = *(const unsigned short *)(img + 0x36);
	unsigned phnum = *(const unsigned short *)(img + 0x38);
	unsigned i;

	if ((e_entry >> 32) != 0) {
		printf("exec: ELF64 entry %x%08x above 4GB\n",
		    (unsigned)(e_entry >> 32), (unsigned)e_entry);
		return (0);
	}
	if (phnum == 0 || phnum > 32 ||
	    phentsize < sizeof(struct elf64_phdr) ||
	    phoff + (unsigned long)phnum * phentsize > len) {
		printf("exec: bad ELF64 program headers\n");
		return (0);
	}
	*entry = (unsigned)e_entry;
	for (i = 0; i < phnum; i++) {
		unsigned long vaddr, filesz, memsz, off;

		ph = (const struct elf64_phdr *)(img + phoff +
		    (unsigned long)i * phentsize);
		if (ph->p_type != 1)
			continue;
		vaddr = ph->p_vaddr;
		filesz = ph->p_filesz;
		memsz = ph->p_memsz;
		off = ph->p_offset;
		if (((vaddr | filesz | memsz | off) >> 32) != 0) {
			printf("exec: ELF64 segment above 4GB\n");
			return (0);
		}
		if (!map_segment(pdpa, img, (unsigned)off, (unsigned)vaddr,
		    (unsigned)filesz, (unsigned)memsz, ph->p_flags))
			return (0);
	}
	return (1);
}


/*
 * Pick the parser from the image's EI_CLASS and insist that it matches what
 * this port's user mode can actually run (hal_exec_ptr_size(): 4 or 8).  The
 * class byte belongs to the ELF format, not to an instruction set, so generic
 * code still names no machine.
 * 中文：按映像的 EI_CLASS 选解析器，并要求它与本端口用户态真正能跑的一致
 * （hal_exec_ptr_size()：4 或 8）。类别字节属于 ELF 格式而非指令集，通用层
 * 仍然不出现机器名字。
 */
static int
load_elf(unsigned pdpa, const unsigned char *img, unsigned len, unsigned *entry)
{
	unsigned cls;

	*entry = 0;
	if (len < 64 || img[0] != 0x7f || img[1] != 'E' ||
	    img[2] != 'L' || img[3] != 'F') {
		printf("exec: not an ELF image\n");
		return (0);
	}
	cls = img[4];			/* EI_CLASS */
	if (cls == 2 && hal_exec_ptr_size() == 8)
		return (load_elf64(pdpa, img, len, entry));
	if (cls == 1 && hal_exec_ptr_size() == 4)
		return (load_elf32(pdpa, img, len, entry));
	printf("exec: ELF class %u does not match this port's %u-byte userland\n",
	    cls, hal_exec_ptr_size());
	return (0);
}


/*
 * EN: Store one initial-stack word.  argv/envp slots are one pointer wide,
 * which is the port's business (4 or 8 bytes); user VAs always fit in 32
 * bits here, so the high half is zero.
 * 中文：写入一个初始栈字。argv/envp 槽是一个指针宽，宽度属于端口（4 或 8
 * 字节）；本树的用户 VA 都在 32 位内，高半部分写 0。
 */
static void
stk_put(char *pg, unsigned off, unsigned val, unsigned w)
{

	*(unsigned *)(pg + off) = val;
	if (w == 8)
		*(unsigned *)(pg + off + 4) = 0;
}


/*
 * Lay out argc/argv/envp on a fresh page mapped at USER_ARG_PAGE.
 * Returns the user ESP to start with.  The slot width comes from the port, so
 * an ELF64 userland gets 8-byte words and 16-byte entry alignment while the
 * 32-bit ports keep their 4-byte layout.
 * 中文：在新用户栈上布局 argc/argv/envp 与指针数组，映射参数页并返回初始 ESP。
 * 槽宽来自端口：ELF64 用户态得到 8 字节字与 16 字节入口对齐，32 位端口保持
 * 4 字节布局。
 */
static unsigned
build_args(unsigned pdpa, char **argv, int argc, char **envp, int envc)
{
	unsigned pa = page_alloc();
	char *pg;
	unsigned esp = USER_STACK_TOP;
	unsigned aptr[MAXARG], eptr[MAXENV];
	unsigned w = hal_exec_ptr_size();
	unsigned off, nslots;
	int i, n;

	if (pa == 0)
		return (0);
	page_diag_exec++;		/* S557: 参数页计入 exec */
	zero_page(pa);
	pg = pmap_as_kmap(pa);

	for (i = 0; i < envc; i++) {
		n = strlen(envp[i]) + 1;
		esp -= n;
		bcopy(envp[i], pg + (esp - USER_ARG_PAGE), n);
		eptr[i] = esp;
	}
	for (i = 0; i < argc; i++) {
		n = strlen(argv[i]) + 1;
		esp -= n;
		bcopy(argv[i], pg + (esp - USER_ARG_PAGE), n);
		aptr[i] = esp;
	}
	/*
	 * Pointer block: [argc][argv..][NULL][envp..][NULL].  It goes below the
	 * strings and is aligned down as a whole, so argc lands on the ABI's
	 * entry alignment (16 for ELF64, 4 for ELF32) without moving the
	 * strings above it.
	 * 中文：指针块 [argc][argv..][NULL][envp..][NULL] 放在字符串下方并整体
	 * 向下对齐，使 argc 落在 ABI 的入口对齐上（ELF64 为 16，ELF32 为 4），
	 * 上面的字符串不动。
	 */
	nslots = 1 + argc + 1 + envc + 1;
	esp -= nslots * w;
	esp &= ~((w == 8) ? 15u : 3u);

	off = esp - USER_ARG_PAGE;
	stk_put(pg, off, (unsigned)argc, w);
	off += w;
	for (i = 0; i < argc; i++) {
		stk_put(pg, off, aptr[i], w);
		off += w;
	}
	stk_put(pg, off, 0, w);			/* argv NULL */
	off += w;
	for (i = 0; i < envc; i++) {
		stk_put(pg, off, eptr[i], w);
		off += w;
	}
	stk_put(pg, off, 0, w);			/* envp NULL */

	if (user_map(pdpa, USER_ARG_PAGE, pa) != 0)
		return (0);
	return (esp);
}


/* 中文：从 ELF 映像构建可执行用户映像：创建页目录、加载 ELF 段、压入 argv/envp，返回页目录与入口/栈指针 */
/* EN: Build an executable user image from an ELF blob: create a page directory, load ELF
 * segments, push argv/envp, returning the PD and entry/stack pointers
 */
static unsigned
build_image(const unsigned char *img, unsigned len, unsigned *entry,
    char **argv, int argc, char **envp, int envc, unsigned *uesp)
{
	unsigned pd = user_pd_create();

	if (pd == 0)
		return (0);
	if (!load_elf(pd, img, len, entry)) {
		as_diag_leak++;
		return (0);
	}
	/*
	 * The stack is demand-paged too: only the argument page is mapped
	 * here; the first push below USER_STACK_TOP faults in a zero page.
	 * 栈也按需分页：这里只映射参数页；首次向 USER_STACK_TOP 以下压栈时
	 * 由缺页处理分配零页。
	 */
	*uesp = build_args(pd, argv, argc, envp, envc);
	if (*uesp == 0) {
		as_diag_leak++;
		return (0);
	}
	return (pd);
}


/* 中文：exec 核心：经 VFS 读取可执行文件到内核窗口，从用户态复制 argv/envp，构建新映像并切换地址空间与上下文；vfork 子进程唤醒父进程 */
/* EN: exec core: read the executable via VFS into a kernel window, copy argv/envp from user,
 * build a new image and switch address space and context; a vfork child wakes its parent
 */
int
exec_image(const char *path, unsigned uargv, unsigned uenvp, struct sysregs *r)
{
	struct file *f;
	const unsigned char *img;
	unsigned len;
	unsigned pd, entry, esp, oldpd;
	char *argv[MAXARG], *envp[MAXENV];
	static char argbuf[EXEC_ARGBUF];
	int argc = 0, envc = 0;
	unsigned p, n;
	char *b = argbuf;

	/*
	 * Prefer the ISO9660 root: S4 moved /sbin/init and /bin/sh onto the
	 * CD.  The embedded ramfs images stay as a fallback for a kernel
	 * booted without a disc.
	 */
	f = 0;
	{
		struct vnode *vp = 0;
		unsigned char *buf;
		int rv;

		if (vfs_namei(path, &vp) < 0 || vp->type != VREG)
			return (-ENOENT);
		len = vp->size;
		buf = cd_map(len);
		if (buf == 0) {
			vn_put(vp);
			return (-ENOMEM);
		}
		rv = vp->ops->read(vp, 0, buf, len);
		if (rv < 0 || (unsigned)rv != len) {
			vn_put(vp);
			return (-EIO);
		}
		img = buf;
		vn_put(vp);
	}

	if (uargv != 0) {
		while (argc < MAXARG && user_word(uargv, &p) == 0 && p != 0) {
			if (b + EXEC_STRMAX > argbuf + sizeof(argbuf))
				break;
			n = user_str(p, b, EXEC_STRMAX);
			if ((int)n < 0)
				return (-EFAULT);
			argv[argc++] = b;
			b += n + 1;
			uargv += 4;
		}
	}
	/*
	 * S562: pass the caller's environment through.  This used to be
	 * ignored and replaced by a hard-coded "PATH=/bin:/sbin" on every
	 * execve(), so a child shell imported that value last and overwrote
	 * the PATH its parent had exported: scripts could not find anything
	 * outside /bin (gcc lives in /usr/bin), which made the in-guest
	 * kernel build die with "gcc: not found".  The default is now only
	 * added when the caller supplies no PATH at all (pid 1 still gets
	 * the hard-coded one from the start path below).
	 * 中文：透传调用者的环境。原实现每次 execve 都丢掉用户 envp 并硬塞
	 * "PATH=/bin:/sbin"，子 shell 导入时后写覆盖父 shell 导出的 PATH，
	 * 于是脚本找不到 /usr/bin/gcc（客户机构建因此 "gcc: not found"）。
	 * 现在仅在调用者完全没有 PATH 时才补默认值。
	 */
	if (uenvp != 0) {
		while (envc < MAXENV && user_word(uenvp, &p) == 0 && p != 0) {
			if (b + EXEC_STRMAX > argbuf + sizeof(argbuf))
				break;
			n = user_str(p, b, EXEC_STRMAX);
			if ((int)n < 0)
				return (-EFAULT);
			envp[envc++] = b;
			b += n + 1;
			uenvp += 4;
		}
	}
	{
		int i, seen = 0;

		for (i = 0; i < envc; i++)
			if (envp[i][0] == 'P' && envp[i][1] == 'A' &&
			    envp[i][2] == 'T' && envp[i][3] == 'H' &&
			    envp[i][4] == '=')
				seen = 1;
		if (!seen)
			envp[envc++] = "PATH=/bin:/sbin";
	}
	/*
	 * build_args() lays the strings and the pointer block out in ONE page
	 * mapped at USER_ARG_PAGE and writes them with plain stores.  Nothing
	 * checked the total length, so a long enough command line walked off the
	 * end of that page and scribbled on whatever followed it in the page
	 * allocator.  Refuse it with E2BIG instead: a build recipe that wraps
	 * `gcc ...` or `ar ...` in one shell string is a legitimate long argv,
	 * but about 4 KB is all this layout can hold.
	 * 中文：build_args() 把字符串和指针块都放在 USER_ARG_PAGE 这一页里，用
	 * 普通写指令直接写。原来不检查总长度，命令行够长就会越过该页末尾，写到
	 * 页分配器给别人的内存上。现在超长直接返回 E2BIG：构建配方把整条
	 * `gcc ...`/`ar ...` 塞进一个 shell 字符串是完全正常的长 argv，但这套
	 * 布局最多只能容纳约 4 KB。
	 */
	{
		unsigned need = (1 + argc + 1 + envc + 1) *
		    hal_exec_ptr_size();
		int i;

		for (i = 0; i < argc; i++)
			need += strlen(argv[i]) + 1;
		for (i = 0; i < envc; i++)
			need += strlen(envp[i]) + 1;
		if (need > PAGE_SIZE) {
			printf("execve %s: argv too long (%u > %u)\n",
			    path, need, PAGE_SIZE);
			return (-E2BIG);
		}
	}

	pd = build_image(img, len, &entry, argv, argc, envp, envc, &esp);
	if (pd == 0) {
		printf("execve %s: image rejected\n", path);
		return (-ENOEXEC);
	}
	/* S17: the old address space is replaced, drop its mmap references */
	mmap_teardown(cur);
	/*
	 * S432: remember the address space being replaced.  It used to be
	 * overwritten here and never released, so every execve() leaked its
	 * page directory and all of its page tables back to nobody: measured
	 * at 12 pages (48 KB) per execve on this kernel, which is why a soak
	 * of 200 vs 400 identical rounds grew 8455 -> 15655 pages in use.
	 * S432：记下被替换掉的地址空间。原来这里直接覆盖、从不释放，于是每次
	 * execve() 都漏掉一整个页目录和它的全部页表：实测每次约 12 页（48KB），
	 * 200 轮与 400 轮同样负载下"在用页"从 8455 涨到 15655，正是这个比例。
	 */
	oldpd = cur->uk_pd;
	cur->uk_pd = pd;
	cur->uk_brk_mapped = USER_HEAP_START;
	KDEBUG("execve %s: entry %x esp %x pd %x argc %d\n",
	    path, entry, esp, pd, argc);
	hal_address_space_activate(pd);
	cur_pd = pd;
	/*
	 * Only release it once CR3 is on the new space (free_address_space()
	 * requires that) and only when nobody else still maps it: a vfork
	 * child shares its parent's directory, and the parent is resumed from
	 * this very function a few lines below.
	 * 只有 CR3 已经切到新空间（free_address_space() 要求这一点）、且没有
	 * 别人还映射着它时才释放：vfork 的子进程与父进程共用同一个页目录，而
	 * 父进程正是在下面几行被恢复的。
	 */
	if (debug_kernel) {
		unsigned pr, v20, v2ff;

		v20 = pmap_as_debug_pde(pd, 0x20, &pr);
		v2ff = pmap_as_debug_pde(pd, 0x2ff, &pr);
		printf("execve watch pd %x before-free pde20 %x pde2ff %x present %d\n",
		    pd, v20, v2ff, pr);
	}
	if (oldpd != 0 && oldpd != pd && oldpd != hal_address_space_idle() &&
	    !cur->uk_pd_pinned && !pd_shared_with_other(oldpd, cur)) {
		page_diag_exec_free++;	/* S557: 真正被释放的旧地址空间 */
		free_address_space(oldpd, "execve");
	} else if (oldpd != 0) {
		page_diag_exec_skip++;	/* S557: 跳过的旧地址空间（会整块泄漏） */
	}
	if (debug_kernel) {
		unsigned pr, v20, v2ff;

		v20 = pmap_as_debug_pde(pd, 0x20, &pr);
		v2ff = pmap_as_debug_pde(pd, 0x2ff, &pr);
		printf("execve watch pd %x after-free  pde20 %x pde2ff %x present %d\n",
		    pd, v20, v2ff, pr);
	}
	tf_pc(r) = entry;
	tf_sp(r) = esp;
	tf_ret(r) = 0;
	/* S577/gdb: a traced process stops with SIGTRAP right after execve so
	 * the debugger can read the new image/symbols before it runs.
	 * A traced vfork child (gdb's fork_inferior uses vfork and expects two
	 * exec traps: /bin/sh, then the target) must wake its vfork parent
	 * first so the debugger returns from vfork() and can wait4() the stop. */
	if (cur->uk_vfork_child) {
		struct process *pp = proc_find(cur->uk_ppid);
		int traced = cur->uk_ptrace;

		cur->uk_vfork_child = 0;
		if (pp != 0 && pp->uk_state == P_BLOCKED && pp->uk_vfork_wait) {
			pp->uk_vfork_wait = 0;
			tf_ret(&pp->uk_regs) = cur->uk_pid;
			proc_wake(pp);
			if (traced)
				ptrace_stop_current(r, SIGTRAP);
			cur->uk_regs = *r;
			cur->uk_state = P_RUN;
			/*
			 * S435: the vfork child has just become runnable in
			 * user mode (the image is built and *r holds its entry
			 * point), but it is still KT_RUNNING on this CPU.  This
			 * function then jumps straight into the parent, so the
			 * child must be put back on a run queue *before* the
			 * switch - exactly the "switching away from t" case
			 * sched_leave() exists for.  Leaving it KT_RUNNING with
			 * t_runq_cpu == -1 produced the test_proc stop:
			 * `tid 3 pid 3 user state 4+cs oncpu 0 rq -1` next to a
			 * blocked parent, and sched_rq_sweep() cannot repair it
			 * any more (S435 only requeues *unowned* TCBs, and this
			 * one still names cpu0 as its owner).
			 * 中文：vfork 子进程此时已经可进用户态（映像已建好，*r 里就是
			 * 入口），但状态仍是本核的 KT_RUNNING。下面直接跳到父进程，所以
			 * 必须在切换前把子进程放回运行队列——正是 sched_leave() 的
			 * "本核正从 t 切走"场景。若留成 KT_RUNNING / rq -1，就是
			 * test_proc 的停机现场：父进程已阻塞，子进程
			 * `state 4+cs oncpu 0 rq -1`，而 S435 的 sweep 只补"无主"的
			 * TCB，它的属主仍写着 cpu0，永远修不到。
			 */
			/*
			 * The BKL is a spinlock, so holding it also bumped this
			 * TCB's t_preempt_cnt (KT_CRITICAL_SECTION).  The normal
			 * syscall return releases it at syscall_dispatch()'s
			 * exit, but this path never goes there: it jumps
			 * straight into the parent.  Drop it here, while
			 * cur_thread is still the child, or the child would keep
			 * preempt_cnt 1 forever and could never be preempted
			 * (the trace showed `running tid 3 state 4 cs 1`).
			 * 中文：BKL 是自旋锁，持有它同时抬高了本 TCB 的
			 * t_preempt_cnt（KT_CRITICAL_SECTION）。正常系统调用在
			 * syscall_dispatch() 出口释放，但这条路径直接跳进父进程、根本
			 * 不经过那里。必须趁 cur_thread 还是子进程时放掉，否则子进程
			 * 的 preempt_cnt 永远是 1，再也无法被抢占（轨迹里的
			 * `running tid 3 state 4 cs 1` 就是它）。
			 */
			smp_bkl_drop();
			sched_leave(cur_thread, cpu_id());
			/*
			 * S437: the direct jump is only safe when this CPU can
			 * claim the parent's TCB.  With placement on, the parent
			 * may still be owned by the CPU it blocked on; claiming
			 * would fail, and resuming it here would put two CPUs on
			 * one kernel stack.  In that case leave it queued for
			 * its owner and let this child return from execve into
			 * its new image - the normal syscall exit does the rest.
			 * 中文：只有本核能 claim 父 TCB 时才能直接跳。开了投放后，
			 * 父进程可能仍属于它阻塞时所在的核；claim 会失败，从这里
			 * resume 就是两核同栈。失败时把它留给属主核排队，本子进程
			 * 按正常 execve 返回到新映像即可。
			 */
			if (pp->uk_p_thread != 0 &&
			    sched_running(pp->uk_p_thread, cpu_id())) {
				cur = pp;
				cur_thread = pp->uk_p_thread;
				hal_kernel_stack_set(cur_thread->t_stack_top);
				resume_user(pp->uk_pd, &pp->uk_regs);
			}
		} else if (traced) {
			ptrace_stop_current(r, SIGTRAP);
		}
	} else if (cur->uk_ptrace) {
		ptrace_stop_current(r, SIGTRAP);
	}
	return (0);
}


/* 中文：启动首个用户程序：经 VFS 读取并构建映像，初始化 pid 1 进程与主线程，安装系统调用门后经 enter_user 切到用户态 */
/* EN: Start the first user program: read and build the image via VFS, init pid 1 and its main
 * thread, install the syscall gate and switch to user mode via enter_user
 */
void
start_prog(const char *path, const char *script)
{
	struct file *f;
	const unsigned char *img;
	unsigned len;
	unsigned pd, entry, esp;
	char *argv[4];
	int argc;
	char *envp[2];

	img = 0;
	len = 0;
	{
		struct vnode *vp = 0;
		unsigned char *buf;
		int rv;

		if (vfs_namei(path, &vp) < 0 || vp->type != VREG) {
			printf("no image for %s (vp=%x type=%d)\n", path,
			    (unsigned)vp, vp ? (int)vp->type : -1);
			return;
		}
		len = vp->size;
		buf = cd_map(len);
		if (buf == 0) {
			printf("no window for %s\n", path);
			vn_put(vp);
			return;
		}
		rv = vp->ops->read(vp, 0, buf, len);
		vn_put(vp);
		if (rv < 0 || (unsigned)rv != len) {
			printf("read failed for %s\n", path);
			return;
		}
		printf("exec %s: via vnode (%d bytes)\n", path, len);
		img = buf;
	}
	argv[0] = (char *)path;
	argc = 1;
	if (script != 0) {
		argv[argc++] = "-c";
		argv[argc++] = (char *)script;
	}
	envp[0] = "PATH=/bin:/sbin";

	pd = build_image(img, len, &entry, argv, argc, envp, 1, &esp);
	if (pd == 0) {
		printf("start %s: image rejected\n", path);
		return;
	}

	/* pid 1: the first user process, no parent */
	bzero(procs, (unsigned)NPROC * (unsigned)sizeof(struct process));
	cur = &procs[0];
	cur->uk_fds = &fd_table[0];
	cur->uk_state = P_RUN;
	cur->uk_pid = 1;
	cur->uk_ppid = 0;
	cur->uk_pd = pd;
	cur->uk_brk_mapped = USER_HEAP_START;
	cur->uk_p_mmap_base = mmap_base;
	cur->uk_p_cwd[0] = '/';
	cur->uk_p_cwd[1] = 0;
	proc_setcomm(cur, path);
	{
		int fd;

		for (fd = 0; fd < 3; fd++) {
			cur->uk_fds[fd].used = 1;
			cur->uk_fds[fd].type = FD_CONSOLE;
			cur->uk_fds[fd].rw = (fd == 0) ? 1 : 2;
			/* S576: fcntl(F_GETFL) = O_RDONLY(0) / O_WRONLY(1) */
			cur->uk_fds[fd].flags = (fd == 0) ? 0 : 1;
			cur->uk_fds[fd].pipeidx = -1;
			cur->uk_fds[fd].node = -1;
		}
	}
	next_pid = 2;
	(void)proc_add_thread(cur, 1);
	cur->uk_p_next_tid = TID_USER_BASE + 1 * TID_STRIDE;
	if (cur->uk_p_thread != 0) {
		hal_kernel_stack_set(cur->uk_p_thread->t_stack_top);
		/*
		 * S413: the pid-1 TCB becomes runnable only now that its
		 * address space, stack and registers are all in place.
		 *
		 * S434: it then goes straight into ring 3 below, without ever
		 * passing through the scheduler - so it must not stay on the
		 * queue it was just put on (a queued TCB offered to an AP
		 * would be a second CPU on the same kernel stack, which is
		 * exactly how the first SMP port died, during init's execve).
		 * sched_running() makes the three facts one: this CPU owns it,
		 * it is off every queue, and it is KT_RUNNING.  The CPU's
		 * cur_thread is set too, so the first clock tick can preempt
		 * init instead of finding no current TCB.
		 * S413：地址空间、栈、寄存器都就位后，pid 1 的 TCB 才变可运行。
		 * S434：它随后直接进 ring3，不经过调度器——所以不能留在刚挂上的队列里
		 * （把队列里的 TCB 交给 AP，就是两个核跑同一张内核栈，S413 第一版正是
		 * 死在 init 的 execve 期间）。sched_running() 把三件事一次做完：本核
		 * 持有它、它不在任何队列上、状态为 KT_RUNNING；同时设好本核的
		 * cur_thread，让第一个时钟中断就能正常抢占 init，而不是看不到当前 TCB。
		 */
		sched_running(cur->uk_p_thread, cpu_id());
		cur_thread = cur->uk_p_thread;
		cpus[cpu_id()].ci_curthread = cur->uk_p_thread;
	}

	syscall_gate_init();
	printf("exec %s: entry %x pd %x\n", path, entry, pd);
	enter_user(pd, entry, esp);
}


/* 中文：启动用户态入口：以 /sbin/init 和给定脚本调用 start_prog */
/* EN: Userland startup entry: call start_prog with /sbin/init and the given script */
void
start_userland(const char *script)
{

	start_prog("/sbin/init", script);
}
