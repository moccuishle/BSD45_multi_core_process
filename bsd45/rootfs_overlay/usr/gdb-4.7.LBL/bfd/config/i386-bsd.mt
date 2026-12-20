# Target:  Intel 386 running BSD45 (ELF32), plus i386bsd a.out.
# BSD45 S577: no trad_core_vec (trad-core.o needs host kernel-private headers).
TDEFAULTS = -DDEFAULT_VECTOR=elf_little_vec \
	-DSELECT_ARCHITECTURES=bfd_i386_arch \
	-DSELECT_VECS='&elf_little_vec,&i386bsd_vec'
TDEPFILES= i386bsd.o elf.o
BFD_MACHINES = cpu-i386.o
