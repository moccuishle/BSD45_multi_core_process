class A {
public:
	int v;
	A();
};
A::A() { v = 7; }
int main() { A a; return a.v; }

