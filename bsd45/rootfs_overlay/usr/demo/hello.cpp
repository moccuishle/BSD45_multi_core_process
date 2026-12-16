/*
 * hello.cpp -- S576 C4 acceptance test: exceptions, templates and static
 * construction, compiled inside the BSD45 guest (cfe -> C -> gcc 2.3.3 +
 * libedgrt.a).  Exit status 0 means every check ran and passed.
 */
#include <stdio.h>

class Marker {
public:
    int id;
    Marker(int i) : id(i) {}
    ~Marker() {}
};

template <class T>
class Pair {
    T a;
    T b;
public:
    Pair(T x, T y) : a(x), b(y) {}
    T first() const { return a; }
    T second() const { return b; }
    T sum() const { return a + b; }
};

class Base {
public:
    virtual int kind() const { return 1; }
    virtual ~Base() {}
};

class Derived : public Base {
    int k;
public:
    Derived(int x) : k(x) {}
    virtual int kind() const { return k; }
};

static int static_ctor_ran = 0;
static int static_dtor_ran = 0;

class GlobalInit {
public:
    int tag;
    GlobalInit() : tag(42) { static_ctor_ran = 1; printf("static ctor\n"); }
    ~GlobalInit() { static_dtor_ran = 1; printf("static dtor\n"); }
};

static GlobalInit global_init;

static int may_throw(int x)
{
    if (x < 0)
        throw Marker(-x);
    return x * 2;
}

int main()
{
    int ok = 1;
    int caught = 0;

    try {
        may_throw(-7);
        ok = 0;
    } catch (Marker &m) {
        caught = m.id;
    }

    Pair<int> p(20, 22);
    Derived d(5);
    Base *bp = &d;

    if (static_ctor_ran != 1) ok = 0;
    if (caught != 7) ok = 0;
    if (p.sum() != 42) ok = 0;
    if (bp->kind() != 5) ok = 0;
    if (static_dtor_ran != 0) ok = 0;
    if (global_init.tag != 42) ok = 0;

    printf("c4: ctor=%d caught=%d sum=%d kind=%d ok=%d\n",
           static_ctor_ran, caught, p.sum(), bp->kind(), ok);
    return ok ? 0 : 1;
}
