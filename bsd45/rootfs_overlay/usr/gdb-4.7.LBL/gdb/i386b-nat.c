/* Native-dependent code for BSD45 (i386), for GDB 4.7.
 *
 * S577/gdb: the stock i386b-nat.c read registers out of a BSD/386
 * `struct user` through PT_READ_U.  BSD45 has no u-area layout and no
 * PT_READ_U; its kernel exposes PT_GETREGS / PT_SETREGS (33/34) returning
 * the 16 registers in exactly REGISTER_NAMES order:
 *   eax ecx edx ebx esp ebp esi edi eip eflags cs ss ds es fs gs
 */

#include "defs.h"
#include "inferior.h"
#include <sys/ptrace.h>
#include <errno.h>

void
fetch_inferior_registers (regno)
     int regno;
{
  unsigned int regs[NUM_REGS];
  int i;

  if (ptrace (PT_GETREGS, inferior_pid, (PTRACE_ARG3_TYPE) regs, 0) < 0)
    perror_with_name ("fetch_inferior_registers: ptrace PT_GETREGS");

  for (i = 0; i < NUM_REGS; i++)
    supply_register (i, (char *) &regs[i]);
}

void
store_inferior_registers (regno)
     int regno;
{
  unsigned int regs[NUM_REGS];
  int i;

  if (ptrace (PT_GETREGS, inferior_pid, (PTRACE_ARG3_TYPE) regs, 0) < 0)
    perror_with_name ("store_inferior_registers: ptrace PT_GETREGS");

  if (regno >= 0)
    {
      if (regno < NUM_REGS)
	regs[regno] = *(unsigned int *) &registers[REGISTER_BYTE (regno)];
    }
  else
    {
      for (i = 0; i < NUM_REGS; i++)
	regs[i] = *(unsigned int *) &registers[REGISTER_BYTE (i)];
      /* do not let a full store disturb non-general registers? keep all */
    }

  if (ptrace (PT_SETREGS, inferior_pid, (PTRACE_ARG3_TYPE) regs, 0) < 0)
    perror_with_name ("store_inferior_registers: ptrace PT_SETREGS");
}

int
i386_register_u_addr (blockend, regnum)
     int blockend;
     int regnum;
{
  return (blockend + 4 * regnum);
}

void
fetch_core_registers (upage, size, which, reg_addr)
     char *upage;
     unsigned size;
     int which;
     unsigned reg_addr;
{
  (void) upage; (void) size; (void) which; (void) reg_addr;
}
