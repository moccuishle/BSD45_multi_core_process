/*
 * hello.cc - the smallest useful cfront 1.0 input.
 *
 * A class with an inline constructor and member function, a global and
 * main(): enough to exercise the parser, the class table, name mangling and
 * the C printer without needing any of the 1985 library.
 */

class point {
	int x;
	int y;
public:
	point(int a, int b) { x = a; y = b; }
	int sum() { return x + y; }
};

int result;

int main()
{
	point p(2, 3);

	result = p.sum();
	return result;
}
