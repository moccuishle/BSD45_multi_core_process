extern int printf (const char *, ...);

int
main (int argc, char **argv)
{
	printf ("hello from a BSD45 ELF32 binary\n");
	printf ("argc = %d\n", argc);
	return 0;
}
