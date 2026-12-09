/*
 * vm_glue.c - split out of kernel/sys/usermode.c (S534).
 * 由 usermode.c 按 4.5BSD 模块拆分，逻辑与拆分前逐行等价。
 */
#include <sys/um_private.h>

int ucopyin(void *udaddr, void *kaddr, unsigned len);

int ucopyout(void *kaddr, void *udaddr, unsigned len);

int user_ok(unsigned p, unsigned len);

int user_ok_w(unsigned p, unsigned len);


/* ------------------------------------------------------------------ ramfs */

/* 中文：安全读取用户字符串到内核缓冲 dst：校验地址已映射并逐字节拷贝，遇 NUL 返回长度，越界或无映射返回 -1 */
/* EN: Safely read a user string into kernel buffer dst: verify pages are mapped and copy
 * bytes, return length at NUL or -1 if invalid
 */
int
user_str(unsigned p, char *dst, int max)
{
	int i;

	if (p < USER_LOAD || p >= 0xC0000000 || max <= 1)
		return (-1);
	for (i = 0; i < max - 1; i++) {
		if (user_getpa(cur->uk_pd, (p + i) & ~(PAGE_SIZE - 1)) == 0)
			return (-1);
		dst[i] = ((const char *)p)[i];
		if (dst[i] == 0)
			return (i);
	}
	dst[max - 1] = 0;
	return (-1);
}


/* 中文：从用户地址安全读取一个机器字到 vp，成功返回 0，失败返回 -1 */
/* EN: Safely read one machine word from a user address into vp, returning 0 on success or -1
 * on failure
 */
int
user_word(unsigned p, unsigned *vp)
{

	if (ucopyin((void *)p, vp, sizeof(*vp)) < 0)
		return (-1);
	return (0);
}


/* --------------------------------------------------------------- process */

int user_ok(unsigned p, unsigned len);


/* 中文：校验用户缓冲 [p,p+len) 可读：逐页检查映射，必要时补页/COW 私有化，全部有效返回 1，否则 0 */
/* EN: Validate that user buffer [p,p+len) is readable: check each page's mapping,
 * demand-fault/COW as needed, return 1 if all valid else 0
 */
int
user_ok(unsigned p, unsigned len)
{
	unsigned a;

	if (len == 0)
		return (1);
	if (p < USER_LOAD || p >= 0xC0000000)
		return (0);
	if (len > 0xC0000000 - p)
		return (0);
	/*
	 * Walk the page tables instead of trusting the address range: a bad
	 * pointer inside the user window must return EFAULT, not fault in the
	 * kernel (os.md mechanism 1, access_ok + copy_from_user).
	 */
	for (a = p; a < p + len; a = (a + PAGE_SIZE) & ~(PAGE_SIZE - 1)) {
		struct pmap_pte pte;

		if (!user_pte_val(cur->uk_pd, a, &pte, "user_ok") ||
		    !pte.present) {
			/*
			 * A legal heap address below brk is demand-paged here,
			 * so syscall buffers on untouched heap work without a
			 * user fault; anything else is EFAULT.
			 * brk 以下的合法堆地址在此按需映射，系统调用缓冲区
			 * 可直接使用未触碰的堆页；其它地址仍返回 EFAULT。
			 */
			if (!zcomp_refault(a) && !demand_page(a) &&
			    !mmap_fault(a & ~(PAGE_SIZE - 1)))
				return (0);
			if (!user_pte_val(cur->uk_pd, a, &pte,
			    "user_ok.demand") || !pte.present)
				return (0);
		}
		if (pte.cow) {
			/* output paths write here: give the page a private copy */
			if (!user_page_fault(a, 7))
				return (0);
			if (!user_pte_val(cur->uk_pd, a, &pte,
			    "user_ok.cow") || !pte.present)
				return (0);
		}
	}
	return (1);
}


/* Like user_ok(), but the kernel is going to write: the PTE must be RW. */
/* 中文：校验用户缓冲可写：在 user_ok 基础上额外要求每页 PTE 具 PG_RW，全部满足返回 1 */
/* EN: Validate that a user buffer is writable: on top of user_ok, additionally require PG_RW
 * on every page's PTE, returning 1 if all satisfied
 */
int
user_ok_w(unsigned p, unsigned len)
{
	unsigned a;

	if (!user_ok(p, len))
		return (0);
	for (a = p; a < p + len; a = (a + PAGE_SIZE) & ~(PAGE_SIZE - 1)) {
		struct pmap_pte pte;

		if (!user_pte_val(cur->uk_pd, a, &pte, "user_ok_w") ||
		    !pte.writable)
			return (0);
	}
	return (1);
}


/*
 * Page-validating user copies (os.md mechanism 1).  Named ucopy* to avoid
 * the 4.5BSD locore.s copyin/copyout assembly, which uses pcb_onfault and
 * is not wired into this port; the contract is the same: 0 or -EFAULT.
 */
/* 中文：校验用户地址后从用户缓冲拷贝 len 字节到内核 kaddr，成功返回 0，否则 -EFAULT */
/* EN: After validating the user address, copy len bytes from user buffer into kernel kaddr;
 * returns 0 or -EFAULT
 */
int
ucopyin(void *udaddr, void *kaddr, unsigned len)
{

	if (!user_ok((unsigned)udaddr, len))
		return (-EFAULT);
	bcopy(udaddr, kaddr, len);
	return (0);
}


/* 中文：校验用户地址可写后从内核 kaddr 拷贝 len 字节到用户缓冲，成功返回 0，否则 -EFAULT */
/* EN: After validating the user address is writable, copy len bytes from kernel kaddr into the
 * user buffer; returns 0 or -EFAULT
 */
int
ucopyout(void *kaddr, void *udaddr, unsigned len)
{

	if (!user_ok_w((unsigned)udaddr, len))
		return (-EFAULT);
	bcopy(kaddr, udaddr, len);
	return (0);
}
