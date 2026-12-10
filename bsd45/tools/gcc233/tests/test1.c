/* test1.c - 宿主编译出来的 gcc-2.3.3 cc1 的冒烟用例（i386-bsd 目标）
   覆盖：函数定义/调用、全局、指针、数组、结构、循环、switch、递归。 */

int g_counter;
char *g_name = "bsd45";

struct point {
	int x;
	int y;
};

int add (int a, int b)
{
	return a + b;
}

int sum_array (int *v, int n)
{
	int i, s;

	s = 0;
	for (i = 0; i < n; i++)
		s += v[i];
	return s;
}

int classify (int c)
{
	switch (c) {
	case 0:
		return 10;
	case 1:
	case 2:
		return 20;
	default:
		return 30;
	}
}

struct point *move (struct point *p, int dx, int dy)
{
	p->x += dx;
	p->y += dy;
	return p;
}

int fact (int n)
{
	if (n <= 1)
		return 1;
	return n * fact (n - 1);
}

int main (void)
{
	int v[4];
	struct point p;

	v[0] = 1;
	v[1] = 2;
	v[2] = 3;
	v[3] = 4;
	p.x = 0;
	p.y = 0;
	g_counter = add (sum_array (v, 4), classify (2));
	move (&p, 3, 4);
	return g_counter + p.x + p.y + fact (5) + g_name[0];
}
